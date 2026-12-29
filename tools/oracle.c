/* Phy Challenge oracle in C (OpenSSL EC), for fast candidate checks.
 *
 * Usage:
 *   oracle selftest          known-answer tests + bench
 *   oracle check-d <hex>     HIT iff d*G == target pubkey (d never echoed)
 *   oracle check-k <hex>     HIT iff x(k*G) == signature r
 *   oracle bench <n>         n scalar multiplications, timed
 *
 * Never prints a candidate scalar. HIT is the only positive output.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <openssl/bn.h>
#include <openssl/ec.h>
#include <openssl/obj_mac.h>

static const char *TARGET_PUBKEY_HEX =
    "02425afdd1716149faf414b6fdb96d5e7afc8ce42496042f4df559c80a7c6650eb";
static const char *SIG_R_HEX =
    "4775bc7c8b5905e441664185f426656bbc8e05c0e780e02f1f9b3c940d06b2f8";
static const char *G2_X_HEX =
    "c6047f9441ed7d6d3045406e95c07cd85c778e4b8cef3ca7abac09b95c709ee5";

static EC_GROUP *group;
static BN_CTX *ctx;

static EC_POINT *mul_g(const BIGNUM *scalar) {
    EC_POINT *pt = EC_POINT_new(group);
    if (!pt) return NULL;
    if (!EC_POINT_mul(group, pt, scalar, NULL, NULL, ctx)) {
        EC_POINT_free(pt);
        return NULL;
    }
    return pt;
}

static int point_x_hex(const EC_POINT *pt, char *out, size_t outlen) {
    BIGNUM *x = BN_new();
    if (!x) return 0;
    int ok = EC_POINT_get_affine_coordinates(group, pt, x, NULL, ctx);
    if (ok) {
        char *h = BN_bn2hex(x);
        if (h) {
            size_t len = strlen(h);
            size_t pad = len < 64 ? 64 - len : 0;
            memset(out, '0', pad);
            for (size_t i = 0; i < len && pad + i + 1 < outlen; i++) {
                char c = h[i];
                out[pad + i] = (c >= 'A' && c <= 'F') ? c + 32 : c;
            }
            out[pad + len] = '\0';
            OPENSSL_free(h);
        } else ok = 0;
    }
    BN_free(x);
    return ok;
}

static int check_d(const BIGNUM *d) {
    EC_POINT *pt = mul_g(d);
    if (!pt) return -1;
    unsigned char buf[33];
    size_t n = EC_POINT_point2oct(group, pt, POINT_CONVERSION_COMPRESSED,
                                  buf, sizeof buf, ctx);
    EC_POINT_free(pt);
    if (n != 33) return -1;
    char hex[67];
    for (int i = 0; i < 33; i++) sprintf(hex + 2 * i, "%02x", buf[i]);
    return strcmp(hex, TARGET_PUBKEY_HEX) == 0;
}

static int check_k(const BIGNUM *k) {
    EC_POINT *pt = mul_g(k);
    if (!pt) return -1;
    char xhex[65];
    int ok = point_x_hex(pt, xhex, sizeof xhex);
    EC_POINT_free(pt);
    if (!ok) return -1;
    return strcmp(xhex, SIG_R_HEX) == 0;
}

static double bench(long n) {
    BIGNUM *scalar = BN_new();
    BN_set_word(scalar, 0x12345678UL);
    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    volatile int sink = 0;
    for (long i = 0; i < n; i++) {
        BN_add_word(scalar, 1);
        EC_POINT *pt = mul_g(scalar);
        sink += pt ? 1 : 0;
        EC_POINT_free(pt);
    }
    clock_gettime(CLOCK_MONOTONIC, &t1);
    BN_free(scalar);
    (void)sink;
    return (t1.tv_sec - t0.tv_sec) + (t1.tv_nsec - t0.tv_nsec) / 1e9;
}

int main(int argc, char **argv) {
    group = EC_GROUP_new_by_curve_name(NID_secp256k1);
    ctx = BN_CTX_new();
    if (!group || !ctx) { fprintf(stderr, "init failed\n"); return 2; }

    if (argc >= 2 && strcmp(argv[1], "selftest") == 0) {
        BIGNUM *one = BN_new(); BN_set_word(one, 1);
        BIGNUM *two = BN_new(); BN_set_word(two, 2);
        EC_POINT *g2 = mul_g(two);
        char xhex[65];
        if (!g2 || !point_x_hex(g2, xhex, sizeof xhex) ||
            strcmp(xhex, G2_X_HEX) != 0) {
            printf("SELFTEST FAIL 2G x\n"); return 1;
        }
        if (check_d(one) != 0) { printf("SELFTEST FAIL check-d(1)\n"); return 1; }
        if (check_k(one) != 0) { printf("SELFTEST FAIL check-k(1)\n"); return 1; }
        double secs = bench(2000);
        printf("SELFTEST OK 2G/check-d/check-k; bench 2000 mul in %.3fs "
               "(%.0f mul/s)\n", secs, 2000.0 / secs);
        return 0;
    }
    if (argc == 3 && (strcmp(argv[1], "check-d") == 0 ||
                      strcmp(argv[1], "check-k") == 0)) {
        BIGNUM *scalar = NULL;
        if (!BN_hex2bn(&scalar, argv[2]) || !scalar) {
            printf("MISS\n"); return 0;
        }
        int hit = (argv[1][6] == 'd') ? check_d(scalar) : check_k(scalar);
        BN_clear_free(scalar);
        printf(hit == 1 ? "HIT\n" : "MISS\n");
        return hit == 1 ? 0 : 1;
    }
    if (argc == 3 && strcmp(argv[1], "bench") == 0) {
        long n = atol(argv[2]);
        double secs = bench(n);
        printf("bench %ld mul in %.3fs (%.0f mul/s)\n", n, secs, n / secs);
        return 0;
    }
    fprintf(stderr, "usage: oracle selftest|check-d <hex>|check-k <hex>|bench <n>\n");
    return 2;
}
