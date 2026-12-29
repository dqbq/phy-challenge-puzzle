/* Seat 164: cryptographic verification harness (Experiment #3).
 *
 * Reads candidate scalars as hex lines on stdin, one per line:
 *     <hex>
 *     <label>\t<hex>        label: [A-Za-z0-9_-]+ only, else dropped
 * Blank lines and lines starting with '#' are skipped.
 *
 * Each candidate is checked BOTH ways from a single scalar
 * multiplication P = x*G:
 *   as k:  x(P) == signature r        (decisive, needs no z)
 *   as d:  compress(P) == target pubkey
 * Output: only HIT lines (role, line number, sanitized label) and a
 * final summary count. A candidate scalar is NEVER echoed, on hit
 * or miss. Invalid lines are counted, not printed.
 *
 * Usage:
 *   verify            stream mode (stdin)
 *   verify selftest   known-answer tests (2G, check(1) miss)
 *   verify bench <n>  n synthetic multiplications, timed
 *
 * Build (CI): cc -O3 -march=native -o verify verify.c -lcrypto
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
static const char *ORDER_N_HEX =
    "fffffffffffffffffffffffffffebaaedce6af48a03bbfd25e8cd0364141";
static const char *G2_X_HEX =
    "c6047f9441ed7d6d3045406e95c07cd85c778e4b8cef3ca7abac09b95c709ee5";

static EC_GROUP *group;
static BN_CTX *ctx;
static BIGNUM *order_n;
static unsigned char target_pubkey[33];
static unsigned char sig_r[32];

static int hexval(int c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}
static void hex_decode(const char *hex, unsigned char *out, size_t n) {
    for (size_t i = 0; i < n; i++)
        out[i] = (unsigned char)(hexval(hex[2 * i]) * 16 +
                                 hexval(hex[2 * i + 1]));
}

/* One multiplication, both checks. Returns bitmask: 1 = k-hit
 * (x(P) == r), 2 = d-hit (compress(P) == target), 0 = miss,
 * -1 = error/invalid scalar. */
static int check_both(const BIGNUM *x, EC_POINT *pt) {
    if (BN_is_zero(x) || BN_is_negative(x) ||
        BN_cmp(x, order_n) >= 0)
        return -1;
    if (!EC_POINT_mul(group, pt, x, NULL, NULL, ctx)) return -1;
    unsigned char buf[33];
    size_t n = EC_POINT_point2oct(group, pt, POINT_CONVERSION_COMPRESSED,
                                  buf, sizeof buf, ctx);
    if (n != 33) return -1;
    int hits = 0;
    if (memcmp(buf + 1, sig_r, 32) == 0) hits |= 1;
    if (memcmp(buf, target_pubkey, 33) == 0) hits |= 2;
    return hits;
}

static int label_ok(const char *s, size_t len) {
    if (len == 0 || len > 64) return 0;
    for (size_t i = 0; i < len; i++)
        if (!isalnum((unsigned char)s[i]) && s[i] != '_' && s[i] != '-')
            return 0;
    return 1;
}

static int stream_mode(void) {
    char line[4096];
    long lineno = 0, tested = 0, invalid = 0, hits = 0;
    EC_POINT *pt = EC_POINT_new(group);
    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    while (fgets(line, sizeof line, stdin)) {
        lineno++;
        /* strip trailing whitespace */
        size_t len = strlen(line);
        while (len && isspace((unsigned char)line[len - 1]))
            line[--len] = 0;
        if (len == 0 || line[0] == '#') continue;
        const char *hex = line;
        char label[65] = "";
        char *tab = strchr(line, '\t');
        if (tab) {
            if (label_ok(line, (size_t)(tab - line)))
                snprintf(label, sizeof label, "%.*s",
                         (int)(tab - line), line);
            hex = tab + 1;
            while (*hex == ' ' || *hex == '\t') hex++;
        }
        if (strncmp(hex, "0x", 2) == 0 || strncmp(hex, "0X", 2) == 0)
            hex += 2;
        /* validate hex digits only, <= 64 of them */
        size_t hlen = strlen(hex);
        int ok = hlen > 0 && hlen <= 64;
        for (size_t i = 0; ok && i < hlen; i++)
            if (hexval((unsigned char)hex[i]) < 0) ok = 0;
        if (!ok) { invalid++; continue; }
        BIGNUM *x = NULL;
        if (!BN_hex2bn(&x, hex) || !x) { invalid++; continue; }
        int r = check_both(x, pt);
        BN_clear_free(x);
        if (r < 0) { invalid++; continue; }
        tested++;
        if (r & 1) {
            hits++;
            printf("HIT k line=%ld label=%s\n", lineno,
                   label[0] ? label : "-");
            fflush(stdout);
        }
        if (r & 2) {
            hits++;
            printf("HIT d line=%ld label=%s\n", lineno,
                   label[0] ? label : "-");
            fflush(stdout);
        }
    }
    clock_gettime(CLOCK_MONOTONIC, &t1);
    double secs = (t1.tv_sec - t0.tv_sec) +
                  (t1.tv_nsec - t0.tv_nsec) / 1e9;
    printf("SUMMARY tested=%ld invalid=%ld hits=%ld seconds=%.3f "
           "candidates_per_sec=%.0f\n",
           tested, invalid, hits, secs,
           secs > 0 ? tested / secs : 0.0);
    EC_POINT_free(pt);
    return hits ? 0 : 1;
}

static double bench(long n) {
    BIGNUM *x = BN_new();
    BN_set_word(x, 0x12345678UL);
    EC_POINT *pt = EC_POINT_new(group);
    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    volatile int sink = 0;
    for (long i = 0; i < n; i++) {
        BN_add_word(x, 1);
        sink += check_both(x, pt);
    }
    clock_gettime(CLOCK_MONOTONIC, &t1);
    BN_free(x);
    EC_POINT_free(pt);
    (void)sink;
    return (t1.tv_sec - t0.tv_sec) + (t1.tv_nsec - t0.tv_nsec) / 1e9;
}

int main(int argc, char **argv) {
    group = EC_GROUP_new_by_curve_name(NID_secp256k1);
    ctx = BN_CTX_new();
    order_n = NULL;
    if (!group || !ctx || !BN_hex2bn(&order_n, ORDER_N_HEX)) {
        fprintf(stderr, "init failed\n");
        return 2;
    }
    hex_decode(TARGET_PUBKEY_HEX, target_pubkey, 33);
    hex_decode(SIG_R_HEX, sig_r, 32);

    if (argc == 1) return stream_mode();
    if (argc == 2 && strcmp(argv[1], "selftest") == 0) {
        BIGNUM *one = BN_new(); BN_set_word(one, 1);
        BIGNUM *two = BN_new(); BN_set_word(two, 2);
        EC_POINT *pt = EC_POINT_new(group);
        unsigned char buf[33], g2x[32];
        hex_decode(G2_X_HEX, g2x, 32);
        if (!EC_POINT_mul(group, pt, two, NULL, NULL, ctx) ||
            EC_POINT_point2oct(group, pt, POINT_CONVERSION_COMPRESSED,
                               buf, sizeof buf, ctx) != 33 ||
            memcmp(buf + 1, g2x, 32) != 0) {
            printf("SELFTEST FAIL 2G x\n"); return 1;
        }
        if (check_both(one, pt) != 0) {
            printf("SELFTEST FAIL check(1) must miss both\n"); return 1;
        }
        BIGNUM *zero = BN_new(); BN_zero(zero);
        if (check_both(zero, pt) != -1) {
            printf("SELFTEST FAIL check(0) must be invalid\n"); return 1;
        }
        double secs = bench(2000);
        printf("SELFTEST OK 2G/check(1)/check(0); bench 2000 "
               "candidates (both roles, 1 mul each) in %.3fs "
               "(%.0f candidates/s)\n", secs, 2000.0 / secs);
        return 0;
    }
    if (argc == 3 && strcmp(argv[1], "bench") == 0) {
        long n = atol(argv[2]);
        double secs = bench(n);
        printf("bench %ld candidates in %.3fs (%.0f candidates/s)\n",
               n, secs, n / secs);
        return 0;
    }
    fprintf(stderr, "usage: verify [selftest|bench <n>] < candidates\n");
    return 2;
}
