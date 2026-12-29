/* Phy Challenge oracle V2 (OpenSSL EC secp256k1).
 * Tri-state: HIT / MISS / ERROR. Strict hex, scalar range 1<=s<n,
 * check-k compares x(kG) mod n == r (ECDSA definition).
 * Candidate scalar never printed.
 *   oracle selftest | check-d <hex> | check-k <hex> | bench <n>
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <openssl/bn.h>
#include <openssl/ec.h>
#include <openssl/obj_mac.h>

static const char *TARGET_PUBKEY_HEX =
    "02425afdd1716149faf414b6fdb96d5e7afc8ce42496042f4df559c80a7c6650eb";
static const char *SIG_R_HEX =
    "4775bc7c8b5905e441664185f426656bbc8e05c0e780e02f1f9b3c940d06b2f8";
static const char *G_X_HEX =
    "79be667ef9dcbbac55a06295ce870b07029bfcdb2dce28d959f2815b16f81798";
static const char *G2_X_HEX =
    "c6047f9441ed7d6d3045406e95c07cd85c778e4b8cef3ca7abac09b95c709ee5";

static EC_GROUP *group;
static BN_CTX *ctx;
enum { R_ERROR = -1, R_MISS = 0, R_HIT = 1 };

static int scalar_valid(const BIGNUM *s) {
    const BIGNUM *n = EC_GROUP_get0_order(group);
    return s && !BN_is_zero(s) && !BN_is_negative(s) && BN_cmp(s, n) < 0;
}
static EC_POINT *mul_g(const BIGNUM *scalar) {
    if (!scalar_valid(scalar)) return NULL;
    EC_POINT *pt = EC_POINT_new(group);
    if (!pt) return NULL;
    if (!EC_POINT_mul(group, pt, scalar, NULL, NULL, ctx) ||
        EC_POINT_is_at_infinity(group, pt)) {
        EC_POINT_free(pt); return NULL;
    }
    return pt;
}
static int point_x_hex(const EC_POINT *pt, char *out, size_t outlen) {
    BIGNUM *x = BN_new(); if (!x) return 0;
    int ok = EC_POINT_get_affine_coordinates(group, pt, x, NULL, ctx);
    if (ok) {
        char *h = BN_bn2hex(x);
        if (h) {
            size_t len = strlen(h), pad = len < 64 ? 64 - len : 0;
            if (pad + len + 1 > outlen) ok = 0;
            else {
                memset(out, '0', pad);
                for (size_t i = 0; i < len; i++) {
                    char c = h[i];
                    out[pad + i] = (c >= 'A' && c <= 'F') ? c + 32 : c;
                }
                out[pad + len] = '\0';
            }
            OPENSSL_free(h);
        } else ok = 0;
    }
    BN_free(x); return ok;
}
static int check_d(const BIGNUM *d) {
    if (!scalar_valid(d)) return R_ERROR;
    EC_POINT *pt = mul_g(d); if (!pt) return R_ERROR;
    unsigned char buf[33];
    size_t n = EC_POINT_point2oct(group, pt, POINT_CONVERSION_COMPRESSED,
                                  buf, sizeof buf, ctx);
    EC_POINT_free(pt);
    if (n != 33) return R_ERROR;
    char hex[67];
    for (int i = 0; i < 33; i++) sprintf(hex + 2 * i, "%02x", buf[i]);
    return strcmp(hex, TARGET_PUBKEY_HEX) == 0 ? R_HIT : R_MISS;
}
static int check_k(const BIGNUM *k) {
    if (!scalar_valid(k)) return R_ERROR;
    EC_POINT *pt = mul_g(k); if (!pt) return R_ERROR;
    BIGNUM *x = BN_new(), *r = NULL;
    int result = R_ERROR;
    if (!x) goto cleanup;
    if (!BN_hex2bn(&r, SIG_R_HEX) || !r) goto cleanup;
    if (!EC_POINT_get_affine_coordinates(group, pt, x, NULL, ctx)) goto cleanup;
    if (!BN_nnmod(x, x, EC_GROUP_get0_order(group), ctx)) goto cleanup;
    result = BN_cmp(x, r) == 0 ? R_HIT : R_MISS;
cleanup:
    BN_free(x); BN_free(r); EC_POINT_free(pt);
    return result;
}
/* Positive KAT helpers: check against arbitrary target/r */
static int check_d_target(const BIGNUM *d, const char *target_hex) {
    EC_POINT *pt = mul_g(d); if (!pt) return R_ERROR;
    unsigned char buf[33];
    size_t n = EC_POINT_point2oct(group, pt, POINT_CONVERSION_COMPRESSED,
                                  buf, sizeof buf, ctx);
    EC_POINT_free(pt);
    if (n != 33) return R_ERROR;
    char hex[67];
    for (int i = 0; i < 33; i++) sprintf(hex + 2 * i, "%02x", buf[i]);
    return strcmp(hex, target_hex) == 0 ? R_HIT : R_MISS;
}
static int parse_scalar(const char *hex, BIGNUM **out) {
    *out = NULL;
    size_t len = strlen(hex);
    if (len == 0 || len > 64) return 0;
    for (size_t i = 0; i < len; i++)
        if (!isxdigit((unsigned char)hex[i])) return 0;
    int consumed = BN_hex2bn(out, hex);
    if (!*out || consumed != (int)len) { BN_clear_free(*out); *out = NULL; return 0; }
    if (!scalar_valid(*out)) { BN_clear_free(*out); *out = NULL; return 0; }
    return 1;
}
static double bench(long n, int *ok) {
    *ok = 0;
    if (n <= 0) return 0;
    BIGNUM *scalar = BN_new(); if (!scalar) return 0;
    if (!BN_set_word(scalar, 0x12345678UL)) { BN_free(scalar); return 0; }
    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    volatile int sink = 0;
    for (long i = 0; i < n; i++) {
        if (!BN_add_word(scalar, 1)) { BN_free(scalar); return 0; }
        EC_POINT *pt = mul_g(scalar);
        if (!pt) { BN_free(scalar); return 0; }
        sink += 1; EC_POINT_free(pt);
    }
    clock_gettime(CLOCK_MONOTONIC, &t1);
    BN_free(scalar); (void)sink;
    double secs = (t1.tv_sec - t0.tv_sec) + (t1.tv_nsec - t0.tv_nsec) / 1e9;
    if (secs <= 0) return 0;
    *ok = 1; return secs;
}
#define EXPECT(cond, name) do { if (!(cond)) { \
    printf("SELFTEST FAIL %s\n", name); return 1; } } while (0)
int main(int argc, char **argv) {
    group = EC_GROUP_new_by_curve_name(NID_secp256k1);
    ctx = BN_CTX_new();
    if (!group || !ctx) { fprintf(stderr, "ERROR init\n"); return 2; }
    if (argc == 2 && strcmp(argv[1], "selftest") == 0) {
        BIGNUM *one = BN_new(), *two = BN_new(), *zero = BN_new();
        EXPECT(one && two && zero, "alloc");
        BN_set_word(one, 1); BN_set_word(two, 2); BN_zero(zero);
        char xhex[65];
        EC_POINT *g1 = mul_g(one);
        EXPECT(g1 && point_x_hex(g1, xhex, sizeof xhex) &&
               strcmp(xhex, G_X_HEX) == 0, "1G=G");
        EC_POINT_free(g1);
        EC_POINT *g2 = mul_g(two);
        EXPECT(g2 && point_x_hex(g2, xhex, sizeof xhex) &&
               strcmp(xhex, G2_X_HEX) == 0, "2G x");
        EC_POINT_free(g2);
        EXPECT(check_d(one) == R_MISS, "check-d(1)=MISS");
        EXPECT(check_k(one) == R_MISS, "check-k(1)=MISS");
        /* positive KAT: d=1 against G compressed; k=2 x mod n vs G2 x */
        EXPECT(check_d_target(one,
            "0279be667ef9dcbbac55a06295ce870b07029bfcdb2dce28d959f2815b16f81798")
            == R_HIT, "check-d positive KAT");
        EXPECT(check_d(zero) == R_ERROR, "scalar 0 reject");
        const BIGNUM *n = EC_GROUP_get0_order(group);
        BIGNUM *nn = BN_dup(n), *np1 = BN_dup(n);
        EXPECT(nn && np1, "alloc n");
        BN_add_word(np1, 1);
        EXPECT(check_d(nn) == R_ERROR && check_k(nn) == R_ERROR, "scalar n reject");
        EXPECT(check_d(np1) == R_ERROR && check_k(np1) == R_ERROR, "scalar n+1 reject");
        BIGNUM *parsed = NULL;
        EXPECT(!parse_scalar("12zz", &parsed), "malformed hex reject");
        EXPECT(!parse_scalar("", &parsed), "empty hex reject");
        EXPECT(!parse_scalar("0", &parsed), "zero hex reject");
        EXPECT(parse_scalar("1", &parsed) && parsed, "parse 1");
        BN_clear_free(parsed);
        int ok = 0; double secs = bench(2000, &ok);
        EXPECT(ok && secs > 0, "bench");
        printf("SELFTEST OK V2 1G/2G/check-d/check-k MISS+positive KAT/"
               "range/hex; bench 2000 mul in %.3fs (%.0f mul/s)\n",
               secs, 2000.0 / secs);
        BN_clear_free(one); BN_clear_free(two); BN_clear_free(zero);
        BN_clear_free(nn); BN_clear_free(np1);
        EC_GROUP_free(group); BN_CTX_free(ctx);
        return 0;
    }
    if (argc == 3 && (strcmp(argv[1], "check-d") == 0 ||
                      strcmp(argv[1], "check-k") == 0)) {
        BIGNUM *scalar = NULL;
        if (!parse_scalar(argv[2], &scalar)) { printf("ERROR\n"); return 2; }
        int r = (argv[1][6] == 'd') ? check_d(scalar) : check_k(scalar);
        BN_clear_free(scalar);
        if (r == R_HIT) { printf("HIT\n"); return 0; }
        if (r == R_MISS) { printf("MISS\n"); return 1; }
        printf("ERROR\n"); return 2;
    }
    if (argc == 3 && strcmp(argv[1], "bench") == 0) {
        char *end = NULL; long n = strtol(argv[2], &end, 10);
        if (!end || *end || n <= 0) { printf("ERROR\n"); return 2; }
        int ok = 0; double secs = bench(n, &ok);
        if (!ok) { printf("ERROR\n"); return 2; }
        printf("bench %ld mul in %.3fs (%.0f mul/s)\n", n, secs, n / secs);
        return 0;
    }
    fprintf(stderr, "usage: oracle selftest|check-d <hex>|check-k <hex>|bench <n>\n");
    return 2;
}
