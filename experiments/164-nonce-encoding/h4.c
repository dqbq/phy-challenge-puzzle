/* Seat 164 H4/H5: orientation + mixed encoding. Spec: reports/h4-orientation-mixed.md (written before test). C only, no scalar printed. */
#include <stdio.h>
#include <stdlib.h>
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

static int load_fq(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) return 0;
    char line[2048], group[64] = "";
    nfq = 0;
    while (fgets(line, sizeof line, f)) {
        if (strncmp(line, "# group:", 8) == 0) {
            snprintf(group, sizeof group, "%s", line + 9);
            group[strcspn(group, "\r\n")] = 0;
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

/* ---- EC check (constants from tools/oracle.c) ---- */
static const char *TARGET_HEX =
    "02425afdd1716149faf414b6fdb96d5e7afc8ce42496042f4df559c80a7c6650eb";
static const char *R_HEX =
    "4775bc7c8b5905e441664185f426656bbc8e05c0e780e02f1f9b3c940d06b2f8";
static EC_GROUP *grp; static BN_CTX *bctx;
static long attempts = 0, hits = 0;

static void check_candidate(const unsigned char bytes[32],
                            const char *family, const char *ori_name) {
    BIGNUM *sc = BN_bin2bn(bytes, 32, NULL);
    EC_POINT *pt = EC_POINT_new(grp);
    attempts++;
    if (sc && pt && !BN_is_zero(sc) &&
        EC_POINT_mul(grp, pt, sc, NULL, NULL, bctx)) {
        unsigned char buf[33]; char hex[67];
        size_t n = EC_POINT_point2oct(grp, pt,
                                      POINT_CONVERSION_COMPRESSED,
                                      buf, sizeof buf, bctx);
        if (n == 33) {
            for (int i = 0; i < 33; i++) sprintf(hex + 2 * i, "%02x", buf[i]);
            if (strcmp(hex, TARGET_HEX) == 0) {
                printf("HIT as-d family=%s ori=%s\n", family, ori_name);
                hits++;
            }
            if (strcmp(hex + 2, R_HEX) == 0) {
                printf("HIT as-k family=%s ori=%s\n", family, ori_name);
                hits++;
            }
        }
    }
    BN_clear_free(sc); EC_POINT_free(pt);
}

/* bitstream helpers */
typedef struct { unsigned char bits[4096]; int n; } Stream;
static void put_bit(Stream *s, int b) { s->bits[s->n++] = b & 1; }
static void put_bits(Stream *s, int v, int w) {
    for (int i = w - 1; i >= 0; i--) put_bit(s, (v >> i) & 1);
}
static void pack256(const Stream *s, int offset, unsigned char out[32]) {
    memset(out, 0, 32);
    for (int i = 0; i < 256; i++)
        if (s->bits[offset + i]) out[i / 8] |= 0x80 >> (i % 8);
}
static void variants(const Stream *s, int offset, const char *family,
                     const char *ori_name, int comp_ori_done) {
    (void)comp_ori_done;
    unsigned char cand[32], rev[32];
    pack256(s, offset, cand);
    check_candidate(cand, family, ori_name);
    /* byte-order reversed */
    for (int i = 0; i < 32; i++) rev[i] = cand[31 - i];
    check_candidate(rev, family, ori_name);
    /* stream bit-reversed (within the 256-bit window) */
    Stream r; r.n = 256;
    for (int i = 0; i < 256; i++) r.bits[i] = s->bits[offset + 255 - i];
    pack256(&r, 0, rev);
    check_candidate(rev, family, ori_name);
    for (int i = 0; i < 32; i++) cand[i] = rev[31 - i];
    check_candidate(cand, family, ori_name);
}

static int pair_idx[124], pair_pidx[124], npairs = 0;
static int exc_inner[4], exc_outer[4], nexc = 0;
static int orientation(int which, int idx, int pidx) {
    if (which == 0) return idx > pidx;
    if (which == 1) return (idx >> 10) & 1;
    return idx & 1;
}
static const char *ORI_NAMES[3] = {"cmp", "msb", "lsb"};

int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: h4 <transcription.csv> <17.0=emoji-test.txt>\n"); return 2; }
    if (!load_transcription(argv[1])) { fprintf(stderr, "transcription fail\n"); return 1; }
    const char *emoji_path = argv[2];
    for (int a = 2; a < argc; a++) {
        char *eq = strchr(argv[a], '=');
        if (eq && strncmp(argv[a], "17.0", 4) == 0) emoji_path = eq + 1;
        else if (eq && a == 2) emoji_path = eq + 1;
    }
    if (!load_fq(emoji_path)) { fprintf(stderr, "emoji-test fail\n"); return 1; }
    grp = EC_GROUP_new_by_curve_name(NID_secp256k1);
    bctx = BN_CTX_new();
    if (!grp || !bctx) return 2;

    int arm_a[128], arm_b[128], na = 0, nb = 0, tile_idx[256];
    for (int i = 0; i < 256; i++) {
        if (tiles[i].arm == 'A') arm_a[na++] = i; else arm_b[nb++] = i;
        tile_idx[i] = idx_of(tiles[i].seq);
    }
    for (int arm = 0; arm < 2; arm++) {
        int *idxs = arm ? arm_b : arm_a;
        for (int k = 0; k < 64; k++) {
            int ix = tile_idx[idxs[k]], iy = tile_idx[idxs[127 - k]];
            if (ix >= 0 && ix < 2048 && iy >= 0 && iy < 2048) {
                if (iy != partner(ix)) {
                    fprintf(stderr, "structure assert fail arm %d k %d\n", arm, k);
                    return 1;
                }
                pair_idx[npairs] = ix; pair_pidx[npairs] = iy; npairs++;
            } else if (nexc < 4) {
                exc_inner[nexc] = ix; exc_outer[nexc] = iy; nexc++;
            }
        }
    }
    if (npairs != 124 || nexc != 4) {
        fprintf(stderr, "pairs=%d exc=%d\n", npairs, nexc); return 1;
    }
    printf("{\"seat\":164,\"track\":\"H4/H5\",\"pairs\":124,\"exceptions\":4,");

    for (int ori = 0; ori < 3; ori++) {
        for (int comp = 0; comp < 2; comp++) {
            /* F1/F2: ori + one index bit, + 8 exception bits = 256 */
            for (int bitpos = 0; bitpos < 2; bitpos++) {
                Stream s; s.n = 0;
                for (int i = 0; i < 124; i++) {
                    put_bit(&s, orientation(ori, pair_idx[i], pair_pidx[i]) ^ comp);
                    put_bit(&s, (pair_idx[i] >> (bitpos ? 10 : 0)) & 1);
                }
                for (int e = 0; e < 4; e++) {
                    put_bit(&s, (exc_inner[e] > exc_outer[e]) ^ comp);
                    put_bit(&s, exc_inner[e] & 1);
                }
                variants(&s, 0, bitpos ? "F2-ori+bit10" : "F1-ori+bit0",
                         ORI_NAMES[ori], comp);
            }
            /* F3 interleave, first/last 256 */
            {
                Stream s; s.n = 0;
                for (int i = 0; i < 124; i++) {
                    put_bits(&s, pair_idx[i], 11);
                    put_bit(&s, orientation(ori, pair_idx[i], pair_pidx[i]) ^ comp);
                }
                variants(&s, 0, "F3-interleave-first", ORI_NAMES[ori], comp);
                variants(&s, s.n - 256, "F3-interleave-last", ORI_NAMES[ori], comp);
            }
            /* F4 concat both orders */
            for (int order = 0; order < 2; order++) {
                Stream s; s.n = 0;
                if (order == 0) {
                    for (int i = 0; i < 124; i++)
                        put_bit(&s, orientation(ori, pair_idx[i], pair_pidx[i]) ^ comp);
                    for (int i = 0; i < 124; i++) put_bits(&s, pair_idx[i] & 3, 2);
                } else {
                    for (int i = 0; i < 124; i++) put_bits(&s, pair_idx[i] & 3, 2);
                    for (int i = 0; i < 124; i++)
                        put_bit(&s, orientation(ori, pair_idx[i], pair_pidx[i]) ^ comp);
                }
                variants(&s, 0, order ? "F4-concat-low2+ori" : "F4-concat-ori+low2",
                         ORI_NAMES[ori], comp);
            }
            /* F6 ori-xor byte, first 32 pairs */
            for (int hi = 0; hi < 2; hi++) {
                unsigned char cand[32];
                for (int i = 0; i < 32; i++) {
                    int o = orientation(ori, pair_idx[i], pair_pidx[i]) ^ comp;
                    cand[i] = (unsigned char)((hi ? (pair_idx[i] >> 3)
                                                  : (pair_idx[i] & 0xFF))
                                              ^ (o ? 0xFF : 0x00));
                }
                Stream s; s.n = 0;
                for (int i = 0; i < 32; i++) put_bits(&s, cand[i], 8);
                variants(&s, 0, hi ? "F6-xor-hibyte" : "F6-xor-lowbyte",
                         ORI_NAMES[ori], comp);
            }
        }
        /* F5 mixed radix, mod curve order (no variants) */
        {
            BIGNUM *acc = BN_new(), *tmp = BN_new(), *ord = BN_new();
            EC_GROUP_get_order(grp, ord, bctx);
            BN_zero(acc);
            for (int i = 0; i < 124; i++) {
                BN_mul_word(acc, 4096);
                BN_add_word(acc, pair_idx[i] * 2 +
                            orientation(ori, pair_idx[i], pair_pidx[i]));
                BN_mod(acc, acc, ord, bctx);
            }
            unsigned char cand[32] = {0};
            BN_bn2binpad(acc, cand, 32);
            check_candidate(cand, "F5-mixed-radix-4096", ORI_NAMES[ori]);
            BN_zero(acc);
            for (int i = 0; i < 124; i++) {
                BN_mul_word(acc, 4);
                BN_add_word(acc, orientation(ori, pair_idx[i], pair_pidx[i]) * 2
                            + (pair_idx[i] & 1));
            }
            int excbyte = 0;
            for (int e = 0; e < 4; e++) {
                if (exc_inner[e] > exc_outer[e]) excbyte |= 0x80 >> e;
                if (exc_inner[e] & 1) excbyte |= 0x08 >> e;
            }
            BN_mul_word(acc, 256); BN_add_word(acc, excbyte);
            BN_mod(acc, acc, ord, bctx);
            memset(cand, 0, 32); BN_bn2binpad(acc, cand, 32);
            check_candidate(cand, "F5-mixed-radix-4+exc", ORI_NAMES[ori]);
            BN_free(acc); BN_free(tmp); BN_free(ord);
        }
    }
    printf("\"candidates\":%ld,\"oracle_checks\":%ld,\"hits\":%ld,"
           "\"verdict\":\"%s\"}\n",
           attempts, attempts * 2, hits, hits ? "HIT" : "MISS");
    fprintf(stderr, "H4/H5 candidates=%ld hits=%ld\n", attempts, hits);
    return 0;
}
