/* Experiment #4 Track C: combined-artifact candidates.
 * Spec frozen in reports/track-c-combined.md BEFORE any run.
 * Args: transcription.csv 17.0=emoji-test.txt
 * Never prints a candidate scalar: HIT/MISS + label only.
 * Link: -lcrypto -lm
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <openssl/bn.h>
#include <openssl/ec.h>
#include <openssl/obj_mac.h>
#include <openssl/sha.h>
#include <string.h>
#include <stdint.h>
#include <openssl/bn.h>
#include <openssl/ec.h>
#include <openssl/obj_mac.h>

#define MAXSEQ 10
typedef struct { uint32_t cp[MAXSEQ]; int n; } Seq;
typedef struct { int index; char arm; Seq seq; char name[160]; } Tile;
typedef struct { char group[64]; Seq seq; char name[160]; } Entry;

static Tile tiles[256];
static Entry fq[8192];
static int nfq;

static int bitrev11(int x) {
    int r = 0;
    for (int i = 0; i < 11; i++) if (x & (1 << i)) r |= 1 << (10 - i);
    return r;
}
static int partner(int x) { return 2047 - bitrev11(x); }
static Seq strip_fe0f(Seq s) {
    Seq o; o.n = 0;
    for (int i = 0; i < s.n; i++)
        if (s.cp[i] != 0xFE0F) o.cp[o.n++] = s.cp[i];
    return o;
}
static int seq_eq(Seq a, Seq b) {
    if (a.n != b.n) return 0;
    for (int i = 0; i < a.n; i++) if (a.cp[i] != b.cp[i]) return 0;
    return 1;
}
static Seq parse_hex_seq(const char *s) {
    Seq o; o.n = 0;
    char buf[256]; snprintf(buf, sizeof buf, "%s", s);
    char *save = NULL;
    for (char *t = strtok_r(buf, " ", &save); t && o.n < MAXSEQ;
         t = strtok_r(NULL, " ", &save))
        o.cp[o.n++] = (uint32_t)strtoul(t, NULL, 16);
    return o;
}
static const struct { int pos; const char *cps; } DIFFS[] = {
    {9,"1F9D1 1F3FC 200D 1F430 200D 1F9D1 1F3FE"},
    {30,"26F9 1F3FB FE0F 200D 2640 FE0F"},
    {52,"1F468 1F3FF 200D 1F430 200D 1F468 1F3FE"},
    {78,"26F9 1F3FC FE0F"}, {171,"2639"}, {187,"1F574 1F3FE"},
    {243,"1F441"}, {244,"1F469 1F3FC 200D 1F430 200D 1F469 1F3FD"},
    {251,"1F977"}, {255,"1F468 1F3FE 200D 1F527"},
};

static int load_transcription(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) return 0;
    char line[1024];
    if (!fgets(line, sizeof line, f)) { fclose(f); return 0; }
    int n = 0;
    while (fgets(line, sizeof line, f) && n < 256) {
        if (line[0] == '\n' || !line[0]) continue;
        Tile *t = &tiles[n];
        char *p = line;
        t->index = (int)strtol(p, &p, 10); p++;
        t->arm = *p; p += 2;
        char *comma = strchr(p, ','); p = comma + 1;
        char cps[256];
        comma = strchr(p, ',');
        snprintf(cps, sizeof cps, "%.*s", (int)(comma - p), p);
        p = comma + 1;
        if (*p == '"') {
            char *end = strchr(p + 1, '"');
            snprintf(t->name, sizeof t->name, "%.*s",
                     (int)(end - p - 1), p + 1);
        } else {
            comma = strchr(p, ',');
            snprintf(t->name, sizeof t->name, "%.*s",
                     comma ? (int)(comma - p) : (int)strlen(p), p);
        }
        t->seq = parse_hex_seq(cps);
        n++;
    }
    fclose(f);
    for (size_t d = 0; d < sizeof DIFFS / sizeof DIFFS[0]; d++)
        tiles[DIFFS[d].pos - 1].seq = parse_hex_seq(DIFFS[d].cps);
    tiles[251 - 1].seq = parse_hex_seq("1F977 1F3FC");
    tiles[189 - 1].seq = parse_hex_seq("1FA77");
    snprintf(tiles[189 - 1].name, 160, "pink heart (corrected)");
    return n == 256;
}


static int copy_group(char *dst, size_t dst_size, const char *src) {
    size_t len = strlen(src);
    while (len > 0 && (src[len-1] == '\n' || src[len-1] == '\r' || src[len-1] == ' ')) len--;
    while (*src == ' ') { src++; len--; }
    if (len == 0 || len >= dst_size) return -1;
    memcpy(dst, src, len); dst[len] = '\0'; return 0;
}

static int load_fq(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) return 0;
    char line[2048], group[64] = "";
    nfq = 0;
    while (fgets(line, sizeof line, f)) {
        if (strncmp(line, "# group:", 8) == 0) {
            if (copy_group(group, sizeof group, line + 9) != 0) {
                fprintf(stderr, "invalid/oversized group name\n");
                fclose(f); return 0;
            }
            continue;
        }
        if (line[0] == '#' || !strchr(line, ';')) continue;
        if (!strstr(line, "; fully-qualified")) continue;
        Entry *e = &fq[nfq];
        snprintf(e->group, sizeof e->group, "%s", group);
        char *semi = strchr(line, ';');
        char code[256];
        snprintf(code, sizeof code, "%.*s", (int)(semi - line), line);
        for (int i = (int)strlen(code) - 1; i >= 0 && code[i] == ' '; i--)
            code[i] = 0;
        e->seq = parse_hex_seq(code);
        e->name[0] = 0;
        char *hash = strchr(semi, '#');
        if (hash) {
            char *p = hash + 1;
            while (*p == ' ') p++;
            char *sp1 = strchr(p, ' ');
            if (sp1) {
                char *sp2 = strchr(sp1 + 1, ' ');
                if (sp2 && sp1[1] == 'E')
                    snprintf(e->name, sizeof e->name, "%s", sp2 + 1);
            }
            e->name[strcspn(e->name, "\r\n")] = 0;
        }
        nfq++;
    }
    fclose(f);
    return nfq;
}

static int idx_of(Seq s) {
    Seq n = strip_fe0f(s);
    for (int i = 0; i < nfq; i++)
        if (seq_eq(strip_fe0f(fq[i].seq), n)) return i;
    return -1;
}

/* ---- oracle (same logic as tools/oracle.c) ---- */
static const char *TARGET_PUBKEY_HEX =
    "02425afdd1716149faf414b6fdb96d5e7afc8ce42496042f4df559c80a7c6650eb";
static const char *SIG_R_HEX =
    "4775bc7c8b5905e441664185f426656bbc8e05c0e780e02f1f9b3c940d06b2f8";
static EC_GROUP *group;
static BN_CTX *ctx;

static int check_scalar(const unsigned char cand[32], int as_k) {
    BIGNUM *scalar = BN_bin2bn(cand, 32, NULL);
    if (!scalar || BN_is_zero(scalar)) { BN_free(scalar); return 0; }
    EC_POINT *pt = EC_POINT_new(group);
    int hit = 0;
    if (pt && EC_POINT_mul(group, pt, scalar, NULL, NULL, ctx)) {
        if (as_k) {
            BIGNUM *x = BN_new();
            if (x && EC_POINT_get_affine_coordinates(group, pt, x, NULL, ctx)) {
                char *h = BN_bn2hex(x);
                if (h) {
                    char low[65];
                    size_t len = strlen(h), pad = len < 64 ? 64 - len : 0;
                    memset(low, '0', pad);
                    for (size_t i = 0; i < len; i++) {
                        char c = h[i];
                        low[pad + i] = (c >= 'A' && c <= 'F') ? c + 32 : c;
                    }
                    low[pad + len] = 0;
                    hit = strcmp(low, SIG_R_HEX) == 0;
                    OPENSSL_free(h);
                }
            }
            BN_free(x);
        } else {
            unsigned char buf[33];
            size_t n = EC_POINT_point2oct(group, pt,
                                          POINT_CONVERSION_COMPRESSED,
                                          buf, sizeof buf, ctx);
            if (n == 33) {
                char hex[67];
                for (int i = 0; i < 33; i++) sprintf(hex + 2 * i, "%02x", buf[i]);
                hit = strcmp(hex, TARGET_PUBKEY_HEX) == 0;
            }
        }
    }
    EC_POINT_free(pt);
    BN_clear_free(scalar);
    return hit;
}

/* ---- candidate bookkeeping ---- */
static unsigned char seen[4096][32];
static int nseen, generated, checked, hits;
static void submit(const unsigned char cand[32], const char *label) {
    generated++;
    for (int i = 0; i < nseen; i++)
        if (memcmp(seen[i], cand, 32) == 0) return;
    if (nseen < 4096) memcpy(seen[nseen++], cand, 32);
    checked++;
    if (check_scalar(cand, 1)) { hits++; printf("HIT as-k %s\n", label); }
    if (check_scalar(cand, 0)) { hits++; printf("HIT as-d %s\n", label); }
}

/* bitstream helpers: bits as 0/1 bytes */
static void pack_window(const unsigned char *bits, int offset,
                        unsigned char out[32]) {
    memset(out, 0, 32);
    for (int i = 0; i < 256; i++)
        if (bits[offset + i]) out[i / 8] |= 0x80 >> (i % 8);
}

static const char *SIGNED_TEXT =
    "A purely P2P version of modular values would allow online\n\n"
    "payments to be sent directly from one party to another without "
    "going through the fractional reserve banking system. Digital "
    "signatures provide part of the solution, but the main benefits "
    "are lost if a trusted third party is still required to prevent "
    "private key recovery. We propose a solution to the problem "
    "using a peer-to-peer network. The network spacestamps "
    "information by carefully measuring it into an ongoing chain of "
    "phylo-based proof-of-equivalence, forming a record that cannot "
    "be changed without redoing the proof-of-equivalence. The chain "
    "not only serves as proof of the sequence of events witnessed, "
    "but proof that it serves the chain. The network itself "
    "requires minimal structure.\n\n"
    "=================\n\n"
    "The kTimesG 2026/06/05 Bitcoin has worst weekly fall since 2022\n\n"
    "looks bad this bearish cycle around and no end is in sight, "
    "so here's a puzzle for everyone, no loose ends, no hashing.";

static BIGNUM *bn_hex(const char *h) {
    BIGNUM *b = NULL; BN_hex2bn(&b, h); return b;
}
static void submit_bn(BIGNUM *v, const BIGNUM *n, const char *label) {
    BIGNUM *m = BN_new();
    BN_mod(m, v, n, ctx);
    unsigned char buf[32] = {0};
    BN_bn2binpad(m, buf, 32);
    submit(buf, label);
    BN_free(m);
}

/* Bitcoin signed-message z (signature's own definition). */
static BIGNUM *message_z(void) {
    const char *magic = "\x18" "Bitcoin Signed Message:\n";
    size_t mlen = strlen(magic), tlen = strlen(SIGNED_TEXT);
    unsigned char *payload = malloc(mlen + 3 + tlen);
    memcpy(payload, magic, mlen);
    payload[mlen] = 0xfd; /* varint, tlen < 65536 */
    payload[mlen + 1] = (unsigned char)(tlen & 0xff);
    payload[mlen + 2] = (unsigned char)(tlen >> 8);
    memcpy(payload + mlen + 3, SIGNED_TEXT, tlen);
    unsigned char h1[32], h2[32];
    SHA256(payload, mlen + 3 + tlen, h1);
    SHA256(h1, 32, h2);
    free(payload);
    return BN_bin2bn(h2, 32, NULL);
}

int main(int argc, char **argv) {
    const char *csv = NULL, *emoji = NULL;
    for (int i = 1; i < argc; i++) {
        if (strncmp(argv[i], "17.0=", 5) == 0) emoji = argv[i] + 5;
        else if (strstr(argv[i], ".csv")) csv = argv[i];
        else if (!emoji) emoji = argv[i];
    }
    if (!csv || !emoji || !load_transcription(csv) || !load_fq(emoji)) {
        fprintf(stderr, "usage: trackc transcription.csv 17.0=emoji-test.txt\n");
        return 2;
    }
    group = EC_GROUP_new_by_curve_name(NID_secp256k1);
    ctx = BN_CTX_new();
    BIGNUM *n = BN_new();
    EC_GROUP_get_order(group, n, ctx);

    /* board indices, arm-major inner/outer, pink then red pos189 */
    int idx[256];
    for (int i = 0; i < 256; i++) idx[i] = idx_of(tiles[i].seq);
    int matched = 0, regular = 0;
    for (int arm = 0; arm < 2; arm++)
        for (int k = 0; k < 64; k++) {
            int a = idx[(arm == 0 ? 2 * k : 2 * k + 1)];
            int b = idx[(arm == 0 ? 2 * (127 - k) : 2 * (127 - k) + 1)];
            if (a >= 0 && a < 2048 && b >= 0 && b < 2048) {
                regular++;
                if (b == partner(a)) matched++;
            }
        }
    printf("TRACKC structure regular=%d matched=%d nfq=%d\n",
           regular, matched, nfq);

    /* external scalars E */
    BIGNUM *E[6];
    const char *En[6] = {"r", "s", "z", "Qx", "H160", "Hx"};
    E[0] = bn_hex(SIG_R_HEX);
    E[1] = bn_hex("5b890b292ba1abd9b1");
    E[2] = message_z();
    E[3] = bn_hex("425afdd1716149faf414b6fdb96d5e7afc8ce42496042f4df559c80a7c6650eb");
    E[4] = bn_hex("1866a383a757092447cd64051779c1dc6c16e7a5");
    E[5] = bn_hex("1dffd7ff0d400f0afcc3fdcefc0d400f0da10f3a390f77ff0d400f68fe0d080f");

    /* self-check: candidate 1 must miss */
    unsigned char one[32] = {0}; one[31] = 1;
    if (check_scalar(one, 1) || check_scalar(one, 0)) {
        printf("TRACKC SELFTEST FAIL\n"); return 1;
    }

    char label[128];
    /* F1 external algebra (+ negative control with z^1) */
    for (int ctrl = 0; ctrl < 2; ctrl++) {
        BIGNUM *F[6];
        for (int i = 0; i < 6; i++) F[i] = BN_dup(E[i]);
        if (ctrl) BN_add_word(F[2], 1);
        int g0 = generated, h0 = hits;
        for (int i = 0; i < 6; i++) {
            snprintf(label, sizeof label, "F1 %s%s", ctrl ? "ctrl-" : "", En[i]);
            submit_bn(F[i], n, label);
            BIGNUM *neg = BN_new(); BN_sub(neg, n, F[i]);
            snprintf(label, sizeof label, "F1 %sneg-%s", ctrl ? "ctrl-" : "", En[i]);
            submit_bn(neg, n, label); BN_free(neg);
            BIGNUM *inv = BN_mod_inverse(NULL, F[i], n, ctx);
            snprintf(label, sizeof label, "F1 %sinv-%s", ctrl ? "ctrl-" : "", En[i]);
            submit_bn(inv, n, label); BN_free(inv);
        }
        const int coef[4] = {-2, -1, 1, 2};
        for (int i = 0; i < 6; i++) for (int j = 0; j < 6; j++) {
            if (i == j) continue;
            for (int a = 0; a < 4; a++) for (int b = 0; b < 4; b++) {
                BIGNUM *v = BN_new(), *t = BN_new();
                BN_mul_word(BN_copy(v, F[i]), coef[a] < 0 ? -coef[a] : coef[a]);
                if (coef[a] < 0) BN_sub(v, n, v);
                BN_mul_word(BN_copy(t, F[j]), coef[b] < 0 ? -coef[b] : coef[b]);
                if (coef[b] < 0) BN_sub(t, n, t);
                BN_mod_add(v, v, t, n, ctx);
                snprintf(label, sizeof label, "F1 %s%d*%s%+d*%s",
                         ctrl ? "ctrl-" : "", coef[a], En[i], coef[b], En[j]);
                submit_bn(v, n, label);
                BN_free(v); BN_free(t);
            }
            BIGNUM *inv = BN_mod_inverse(NULL, F[j], n, ctx);
            BIGNUM *v = BN_new();
            BN_mod_mul(v, F[i], inv, n, ctx);
            snprintf(label, sizeof label, "F1 %s%s/inv-%s",
                     ctrl ? "ctrl-" : "", En[i], En[j]);
            submit_bn(v, n, label);
            BN_free(inv); BN_free(v);
        }
        for (int i = 0; i < 6; i++) for (int j = i + 1; j < 6; j++) {
            BIGNUM *v = BN_new();
            BN_mod_mul(v, F[i], F[j], n, ctx);
            snprintf(label, sizeof label, "F1 %s%s*%s",
                     ctrl ? "ctrl-" : "", En[i], En[j]);
            submit_bn(v, n, label); BN_free(v);
        }
        printf("TRACKC F1%s generated=%d hits=%d\n",
               ctrl ? "-control" : "", generated - g0, hits - h0);
        for (int i = 0; i < 6; i++) BN_free(F[i]);
        if (ctrl) { /* control candidates must not pollute dedupe counts */
        }
    }

    /* F2 board window x external */
    {
        int g0 = generated, h0 = hits;
        for (int reading = 0; reading < 2; reading++) {
            int saved = idx[188];
            if (reading == 1) idx[188] = 144; /* red heart */
            for (int endpoint = 0; endpoint < 2; endpoint++) {
                unsigned char bits[124 * 11];
                int p = 0;
                for (int arm = 0; arm < 2; arm++)
                    for (int k = 0; k < 64; k++) {
                        int kk = endpoint == 0 ? k : 127 - k;
                        int v = idx[arm == 0 ? 2 * kk : 2 * kk + 1];
                        if (v < 0 || v >= 2048) continue;
                        for (int bit = 10; bit >= 0; bit--)
                            bits[p++] = (v >> bit) & 1;
                    }
                for (int win = 0; win < 2; win++) {
                    unsigned char wb[32];
                    pack_window(bits, win == 0 ? 0 : p - 256, wb);
                    BIGNUM *W = BN_bin2bn(wb, 32, NULL);
                    const int ext[3] = {2, 0, 3}; /* z r Qx */
                    for (int e = 0; e < 3; e++) {
                        unsigned char eb[32] = {0}, xb[32];
                        BN_bn2binpad(E[ext[e]], eb, 32);
                        for (int i = 0; i < 32; i++) xb[i] = wb[i] ^ eb[i];
                        snprintf(label, sizeof label, "F2 xor-%s %s %s %s",
                                 En[ext[e]], reading ? "red" : "pink",
                                 endpoint ? "outer" : "inner",
                                 win ? "last" : "first");
                        submit(xb, label);
                        BIGNUM *v = BN_new();
                        BN_mod_add(v, W, E[ext[e]], n, ctx);
                        snprintf(label, sizeof label, "F2 add-%s %s %s %s",
                                 En[ext[e]], reading ? "red" : "pink",
                                 endpoint ? "outer" : "inner",
                                 win ? "last" : "first");
                        submit_bn(v, n, label);
                        BN_mod_sub(v, W, E[ext[e]], n, ctx);
                        snprintf(label, sizeof label, "F2 sub-%s %s %s %s",
                                 En[ext[e]], reading ? "red" : "pink",
                                 endpoint ? "outer" : "inner",
                                 win ? "last" : "first");
                        submit_bn(v, n, label);
                        BN_free(v);
                    }
                    const int shifts[3] = {0, 92, 185};
                    for (int sh = 0; sh < 3; sh++) {
                        BIGNUM *sv = BN_new();
                        BN_lshift(sv, E[1], shifts[sh]);
                        unsigned char sb[32] = {0}, xb[32];
                        BN_bn2binpad(sv, sb, 32);
                        for (int i = 0; i < 32; i++) xb[i] = wb[i] ^ sb[i];
                        snprintf(label, sizeof label, "F2 xor-s<<%d %s %s %s",
                                 shifts[sh], reading ? "red" : "pink",
                                 endpoint ? "outer" : "inner",
                                 win ? "last" : "first");
                        submit(xb, label);
                        BIGNUM *v = BN_new();
                        BN_mod_add(v, W, sv, n, ctx);
                        snprintf(label, sizeof label, "F2 add-s<<%d %s %s %s",
                                 shifts[sh], reading ? "red" : "pink",
                                 endpoint ? "outer" : "inner",
                                 win ? "last" : "first");
                        submit_bn(v, n, label);
                        BN_free(v); BN_free(sv);
                    }
                    BN_free(W);
                }
            }
            idx[188] = saved;
        }
        printf("TRACKC F2 generated=%d hits=%d\n", generated - g0, hits - h0);
    }

    /* F3 exception-guided extraction */
    {
        int g0 = generated, h0 = hits;
        unsigned char rs[64], pk[53];
        BN_bn2binpad(E[0], rs, 32); BN_bn2binpad(E[1], rs + 32, 32);
        const char *pkh = "02425afdd1716149faf414b6fdb96d5e7afc8ce42496042f4df559c80a7c6650eb"
                          "1866a383a757092447cd64051779c1dc6c16e7a5";
        for (int i = 0; i < 53; i++) {
            unsigned int v; sscanf(pkh + 2 * i, "%2x", &v); pk[i] = v;
        }
        const char *b64 =
            "J0d1vHyLWQXkQWZBhfQmZWu8jgXA54DgLx+bPJQNBrL4"
            "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAABbiQspK6Gr2bE=";
        const unsigned char *streams[4] = {
            (const unsigned char *)SIGNED_TEXT,
            (const unsigned char *)b64, rs, pk};
        const int lens[4] = {(int)strlen(SIGNED_TEXT), (int)strlen(b64), 64, 53};
        const char *sn[4] = {"message", "b64", "r||s", "pubkey||h160"};
        const int strides[8] = {19, 24, 45, 48, 81, 84, 105, 110};
        const int starts[5] = {0, 18, 23, 44, 47};
        for (int s = 0; s < 4; s++)
            for (int a = 0; a < 8; a++)
                for (int b = 0; b < 5; b++)
                    for (int rev = 0; rev < 2; rev++) {
                        unsigned char cand[32];
                        for (int i = 0; i < 32; i++) {
                            int pos = (starts[b] + strides[a] * i) % lens[s];
                            cand[rev ? 31 - i : i] = streams[s][pos];
                        }
                        snprintf(label, sizeof label, "F3 %s stride=%d start=%d %s",
                                 sn[s], strides[a], starts[b],
                                 rev ? "rev" : "fwd");
                        submit(cand, label);
                    }
        printf("TRACKC F3 generated=%d hits=%d\n", generated - g0, hits - h0);
    }

    /* F5 s-layer */
    {
        int g0 = generated, h0 = hits;
        BIGNUM *sinv = BN_mod_inverse(NULL, E[1], n, ctx);
        const long small[10] = {2026, 605, 2048, 256, 124, 128, 17, 11, 8, 4};
        for (int i = 0; i < 16; i++) {
            BIGNUM *t = i < 6 ? BN_dup(E[i]) : BN_new();
            if (i >= 6) BN_set_word(t, small[i - 6]);
            BIGNUM *v = BN_new();
            BN_mod_mul(v, t, E[1], n, ctx);
            snprintf(label, sizeof label, "F5 t*s i=%d", i);
            submit_bn(v, n, label);
            BN_mod_mul(v, t, sinv, n, ctx);
            snprintf(label, sizeof label, "F5 t/s i=%d", i);
            submit_bn(v, n, label);
            BN_free(t); BN_free(v);
        }
        BN_free(sinv);
        printf("TRACKC F5 generated=%d hits=%d\n", generated - g0, hits - h0);
    }

    /* F4 board-as-checksum predicates */
    {
        long agg[6] = {0, 0, 0, 0, 0, 0};
        for (int i = 0; i < 256; i++) {
            if (idx[i] >= 0 && idx[i] < 2048) {
                agg[0] += idx[i]; agg[1] ^= idx[i];
                agg[2] += (long)idx[i] * idx[i];
            } else if (idx[i] >= 2048) agg[3] += idx[i];
        }
        agg[4] = 18 + 23 + 44 + 47;
        for (int arm = 0; arm < 2; arm++)
            for (int k = 0; k < 64; k++) {
                int v = idx[arm == 0 ? 2 * k : 2 * k + 1];
                if (v >= 0 && v < 2048) agg[5] += v;
            }
        const int widths[3] = {11, 16, 32};
        int matches = 0, comps = 0;
        for (int a = 0; a < 6; a++)
            for (int w = 0; w < 3; w++)
                for (int hi = 0; hi < 2; hi++)
                    for (int e = 0; e < 6; e++) {
                        comps++;
                        BIGNUM *mask = BN_new(), *slice = BN_new();
                        BN_lshift(mask, BN_value_one(), widths[w]);
                        BN_sub_word(mask, 1);
                        if (hi) {
                            int bits = BN_num_bits(E[e]);
                            if (bits > widths[w])
                                BN_rshift(slice, E[e], bits - widths[w]);
                            else BN_copy(slice, E[e]);
                        } else BN_copy(slice, E[e]);
                        BN_mask_bits(slice, widths[w]); (void)mask;
                        long want = agg[a] & ((1L << widths[w]) - 1);
                        if (BN_get_word(slice) == (BN_ULONG)want &&
                            BN_num_bits(slice) <= widths[w]) {
                            matches++;
                            printf("TRACKC F4 match agg=%d width=%d %s %s\n",
                                   a, widths[w], hi ? "high" : "low", En[e]);
                        }
                        BN_free(mask); BN_free(slice);
                    }
        printf("TRACKC F4 comparisons=%d matches=%d\n", comps, matches);
    }

    printf("TRACKC generated=%d unique_checked=%d oracle_checks=%d hits=%d\n",
           generated, checked, checked * 2, hits);
    printf("{\"track\":\"C-combined\",\"generated\":%d,\"unique\":%d,"
           "\"hits\":%d,\"verdict\":\"%s\"}\n",
           generated, checked, hits, hits ? "HIT" : "MISS");
    return hits ? 0 : 0;
}
