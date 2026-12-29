/* Exp5 R2: R = aQ + bG for frozen source-supported coefficients.
 * Spec: reports/r2-point-relations.md (frozen before test).
 * HIT_R / HIT_NEG_R / MISS only; candidate scalar never printed.
 * Args ignored (transcription/emoji paths accepted for CI uniformity).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/bn.h>
#include <openssl/ec.h>
#include <openssl/obj_mac.h>

static const char *Q_HEX =
    "02425afdd1716149faf414b6fdb96d5e7afc8ce42496042f4df559c80a7c6650eb";
static const char *R_X_HEX =
    "4775bc7c8b5905e441664185f426656bbc8e05c0e780e02f1f9b3c940d06b2f8";
static const char *S_HEX = "5b890b292ba1abd9b1";
static const char *G_X_HEX =
    "79be667ef9dcbbac55a06295ce870b07029bfcdb2dce28d959f2815b16f81798";

static EC_GROUP *group;
static BN_CTX *ctx;
static EC_POINT *Qpt, *Rpt, *negRpt;

static int hex2bytes(const char *hex, unsigned char *out, size_t n) {
    if (strlen(hex) != 2 * n) return 0;
    for (size_t i = 0; i < n; i++) {
        unsigned v;
        if (sscanf(hex + 2 * i, "%2x", &v) != 1) return 0;
        out[i] = (unsigned char)v;
    }
    return 1;
}
static EC_POINT *point_from_compressed_hex(const char *hex) {
    unsigned char buf[33];
    if (!hex2bytes(hex, buf, 33)) return NULL;
    EC_POINT *p = EC_POINT_new(group);
    if (!p) return NULL;
    if (!EC_POINT_oct2point(group, p, buf, 33, ctx)) {
        EC_POINT_free(p); return NULL;
    }
    return p;
}
/* P = a*Q + b*G ; classify vs R / -R : 1 HIT_R, 2 HIT_NEG_R, 0 MISS, -1 err */
static int classify(const BIGNUM *a, const BIGNUM *b,
                    const EC_POINT *target, const EC_POINT *neg_target) {
    EC_POINT *p = EC_POINT_new(group);
    if (!p) return -1;
    int ok = EC_POINT_mul(group, p, b, Qpt, a, ctx);
    int res = -1;
    if (ok && !EC_POINT_is_at_infinity(group, p)) {
        if (EC_POINT_cmp(group, p, target, ctx) == 0) res = 1;
        else if (EC_POINT_cmp(group, p, neg_target, ctx) == 0) res = 2;
        else res = 0;
    } else if (ok) res = 0; /* infinity: a=b=0, a miss */
    EC_POINT_free(p);
    return res;
}
static BIGNUM *bn_small(long v) {
    BIGNUM *b = BN_new();
    if (!b) return NULL;
    if (v >= 0) BN_set_word(b, (BN_ULONG)v);
    else { BN_set_word(b, (BN_ULONG)(-v)); BN_set_negative(b, 1); }
    return b;
}

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    group = EC_GROUP_new_by_curve_name(NID_secp256k1);
    ctx = BN_CTX_new();
    if (!group || !ctx) { fprintf(stderr, "ERROR init\n"); return 2; }
    Qpt = point_from_compressed_hex(Q_HEX);
    char rcomp[67]; snprintf(rcomp, sizeof rcomp, "02%s", R_X_HEX);
    Rpt = point_from_compressed_hex(rcomp); /* recid 0: even y */
    if (!Qpt || !Rpt) { fprintf(stderr, "ERROR point decode\n"); return 2; }
    negRpt = EC_POINT_dup(Rpt, group);
    if (!negRpt || !EC_POINT_invert(group, negRpt, ctx)) return 2;

    /* selftest: a=0,b=1 -> G ; a=1,b=0 -> Q */
    BIGNUM *zero = bn_small(0), *one = bn_small(1);
    EC_POINT *g = EC_POINT_new(group);
    if (!g || !EC_POINT_mul(group, g, one, Qpt, zero, ctx)) return 2;
    unsigned char gbuf[33];
    if (EC_POINT_point2oct(group, g, POINT_CONVERSION_COMPRESSED,
                           gbuf, 33, ctx) != 33) return 2;
    char ghex[67];
    for (int i = 0; i < 33; i++) sprintf(ghex + 2 * i, "%02x", gbuf[i]);
    char gwant[67]; snprintf(gwant, sizeof gwant, "02%s", G_X_HEX);
    if (strcmp(ghex, gwant) != 0) { printf("R2 SELFTEST FAIL G\n"); return 1; }
    EC_POINT *q2 = EC_POINT_new(group);
    if (!q2 || !EC_POINT_mul(group, q2, zero, Qpt, one, ctx) ||
        EC_POINT_cmp(group, q2, Qpt, ctx) != 0) {
        printf("R2 SELFTEST FAIL Q\n"); return 1;
    }
    printf("R2 selftest OK\n");

    static const long vals[] = {0,1,2,4,8,9,11,17,18,23,39,44,47,64,124,128,256};
    long S[33]; int ns = 0;
    S[ns++] = 0;
    for (size_t i = 1; i < sizeof vals / sizeof vals[0]; i++) {
        S[ns++] = vals[i]; S[ns++] = -vals[i];
    }
    long tested = 0, hit_r = 0, hit_neg = 0, errors = 0;
    for (int i = 0; i < ns; i++) for (int j = 0; j < ns; j++) {
        BIGNUM *a = bn_small(S[i]), *b = bn_small(S[j]);
        int r = classify(a, b, Rpt, negRpt);
        tested++;
        if (r == 1) { hit_r++; printf("HIT_R F1 a=%ld b=%ld\n", S[i], S[j]); }
        else if (r == 2) { hit_neg++; printf("HIT_NEG_R F1 a=%ld b=%ld\n", S[i], S[j]); }
        else if (r < 0) errors++;
        BN_clear_free(a); BN_clear_free(b);
    }
    /* F2: a in {s,-s,r,-r}, b in S */
    BIGNUM *s_bn = NULL, *r_bn = NULL;
    BN_hex2bn(&s_bn, S_HEX); BN_hex2bn(&r_bn, R_X_HEX);
    const char *anames[4] = {"s", "-s", "r", "-r"};
    for (int i = 0; i < 4; i++) {
        BIGNUM *a = BN_dup(i < 2 ? s_bn : r_bn);
        if (i % 2 == 1) BN_set_negative(a, 1);
        for (int j = 0; j < ns; j++) {
            BIGNUM *b = bn_small(S[j]);
            int r = classify(a, b, Rpt, negRpt);
            tested++;
            if (r == 1) { hit_r++; printf("HIT_R F2 a=%s b=%ld\n", anames[i], S[j]); }
            else if (r == 2) { hit_neg++; printf("HIT_NEG_R F2 a=%s b=%ld\n", anames[i], S[j]); }
            else if (r < 0) errors++;
            BN_clear_free(b);
        }
        BN_clear_free(a);
    }
    /* negative control: target x = r+1 */
    long control_hits = -1;
    BIGNUM *rx1 = BN_dup(r_bn); BN_add_word(rx1, 1);
    char *rx1hex = BN_bn2hex(rx1);
    if (rx1hex && strlen(rx1hex) == 64) {
        char ccomp[67]; snprintf(ccomp, sizeof ccomp, "02%s", rx1hex);
        for (int i = 0; ccomp[i]; i++)
            if (ccomp[i] >= 'A' && ccomp[i] <= 'F') ccomp[i] += 32;
        EC_POINT *cpt = point_from_compressed_hex(ccomp);
        if (cpt) {
            EC_POINT *ncpt = EC_POINT_dup(cpt, group);
            EC_POINT_invert(group, ncpt, ctx);
            control_hits = 0;
            for (int i = 0; i < ns; i++) for (int j = 0; j < ns; j++) {
                BIGNUM *a = bn_small(S[i]), *b = bn_small(S[j]);
                int r = classify(a, b, cpt, ncpt);
                if (r == 1 || r == 2) control_hits++;
                BN_clear_free(a); BN_clear_free(b);
            }
            EC_POINT_free(cpt); EC_POINT_free(ncpt);
        }
    }
    printf("{\"track\":\"R2-point-relations\",\"tested\":%ld,"
           "\"hit_R\":%ld,\"hit_neg_R\":%ld,\"errors\":%ld,"
           "\"control_hits\":%ld,\"verdict\":\"%s\"}\n",
           tested, hit_r, hit_neg, errors, control_hits,
           (hit_r || hit_neg) ? "HIT" : "MISS");
    return errors ? 2 : 0;
}
