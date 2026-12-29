/* Experiment #3 H1: direct 11-bit index encodings.
 * Spec frozen in reports/h1-direct.md BEFORE any run:
 * 48 base sequences x 44 encodings = 2112 candidates, each checked
 * as k and as d. Input: transcription.csv + emoji-test 17.0 path
 * (plain or 17.0=path among argv, as seat 162).
 * Never prints a candidate scalar: HIT/MISS + family label only.
 * Link: -lcrypto -lm
 */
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
static int build_bits(const int *seq, int n, int width, int lsb_first,
                      int (*extract)(int), unsigned char *bits) {
    int nb = 0;
    for (int i = 0; i < n; i++) {
        int v = extract ? extract(seq[i]) : seq[i];
        for (int b = 0; b < width; b++) {
            int bit = lsb_first ? (v >> b) & 1 : (v >> (width - 1 - b)) & 1;
            bits[nb++] = (unsigned char)bit;
        }
    }
    return nb;
}
static int ex_low2(int v) { return v & 3; }
static int ex_high2(int v) { return v >> 9; }
static int ex_mid2(int v) { return (v >> 4) & 3; }
static int ex_low3(int v) { return v & 7; }
static int ex_high3(int v) { return v >> 8; }

typedef struct { int arm, k, inner_pos, inner_idx, outer_idx; } Pair;

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "usage: h1 <transcription.csv> <emoji-test-17.txt>\n");
        return 2;
    }
    if (!load_transcription(argv[1])) { fprintf(stderr, "transcription fail\n"); return 1; }
    const char *emoji_path = argv[2];
    for (int a = 2; a < argc; a++) {
        char *eq = strchr(argv[a], '=');
        if (eq && strncmp(argv[a], "17.0", 4) == 0) emoji_path = eq + 1;
        else if (eq && a == 2) emoji_path = eq + 1;
    }
    if (!load_fq(emoji_path)) { fprintf(stderr, "emoji-test fail\n"); return 1; }
    group = EC_GROUP_new_by_curve_name(NID_secp256k1);
    ctx = BN_CTX_new();
    if (!group || !ctx) { fprintf(stderr, "ec init fail\n"); return 2; }

    int arm_idx[2][128], arm_n[2] = {0, 0};
    for (int i = 0; i < 256; i++)
        arm_idx[tiles[i].arm == 'B'][arm_n[tiles[i].arm == 'B']++] = i;
    if (arm_n[0] != 128 || arm_n[1] != 128) {
        fprintf(stderr, "arm sizes %d/%d\n", arm_n[0], arm_n[1]);
        return 1;
    }

    const char *order_names[3] = {"arm-major", "k-major", "draw"};
    const char *endpoint_names[4] = {"inner", "outer", "min", "max"};
    const char *reading_names[2] = {"pink", "red"};

    for (int reading = 0; reading < 2; reading++) {
        tiles[189 - 1].seq = parse_hex_seq(reading ? "2764" : "1FA77");
        int tile_idx[256];
        for (int i = 0; i < 256; i++) tile_idx[i] = idx_of(tiles[i].seq);
        Pair pairs[128];
        int npairs = 0, exc_idx[8], nexc = 0;
        for (int arm = 0; arm < 2; arm++)
            for (int k = 0; k < 64; k++) {
                int x = arm_idx[arm][k], y = arm_idx[arm][127 - k];
                int ix = tile_idx[x], iy = tile_idx[y];
                if (ix >= 0 && ix < 2048 && iy >= 0 && iy < 2048) {
                    pairs[npairs++] = (Pair){arm, k, tiles[x].index, ix, iy};
                } else {
                    /* exception glyphs collected in draw order below */
                    (void)0;
                }
            }
        /* exception pad bits: 8 glyphs in draw-position order */
        {
            int pos[8], m = 0;
            for (int arm = 0; arm < 2; arm++)
                for (int k = 0; k < 64; k++) {
                    int x = arm_idx[arm][k], y = arm_idx[arm][127 - k];
                    int ix = tile_idx[x], iy = tile_idx[y];
                    if (!(ix >= 0 && ix < 2048 && iy >= 0 && iy < 2048)) {
                        pos[m] = tiles[x].index; exc_idx[m++] = ix;
                        pos[m] = tiles[y].index; exc_idx[m++] = iy;
                    }
                }
            nexc = m;
            for (int i = 0; i < nexc; i++)
                for (int j = i + 1; j < nexc; j++)
                    if (pos[j] < pos[i]) {
                        int tp = pos[i]; pos[i] = pos[j]; pos[j] = tp;
                        int tv = exc_idx[i]; exc_idx[i] = exc_idx[j]; exc_idx[j] = tv;
                    }
        }
        if (npairs != 124 || nexc != 8) {
            fprintf(stderr, "reading %s pairs=%d exc=%d\n",
                    reading_names[reading], npairs, nexc);
            return 1;
        }

        for (int order = 0; order < 3; order++)
        for (int rev = 0; rev < 2; rev++)
        for (int endpoint = 0; endpoint < 4; endpoint++) {
            Pair ord[124];
            int no = 0;
            if (order == 0) {
                for (int i = 0; i < npairs; i++) ord[no++] = pairs[i];
            } else if (order == 1) {
                for (int k = 0; k < 64; k++)
                    for (int arm = 0; arm < 2; arm++)
                        for (int i = 0; i < npairs; i++)
                            if (pairs[i].arm == arm && pairs[i].k == k)
                                ord[no++] = pairs[i];
            } else {
                for (int i = 0; i < npairs; i++) ord[no++] = pairs[i];
                for (int i = 0; i < no; i++)
                    for (int j = i + 1; j < no; j++)
                        if (ord[j].inner_pos < ord[i].inner_pos) {
                            Pair t = ord[i]; ord[i] = ord[j]; ord[j] = t;
                        }
            }
            int seq[124];
            for (int i = 0; i < 124; i++) {
                Pair *p = &ord[rev ? 123 - i : i];
                seq[i] = endpoint == 0 ? p->inner_idx
                       : endpoint == 1 ? p->outer_idx
                       : endpoint == 2 ? (p->inner_idx < p->outer_idx
                                          ? p->inner_idx : p->outer_idx)
                                       : (p->inner_idx > p->outer_idx
                                          ? p->inner_idx : p->outer_idx);
            }
            char base[128];
            snprintf(base, sizeof base, "%s%s/%s/%s",
                     order_names[order], rev ? "-rev" : "",
                     endpoint_names[endpoint], reading_names[reading]);
            char label[192];
            unsigned char bits[2048], cand[32];

            /* A: 11-bit MSB, transforms x windows */
            int nb = build_bits(seq, 124, 11, 0, NULL, bits);
            const char *win_names[3] = {"first", "last", "mid"};
            int win_off[3] = {0, nb - 256, (nb - 256) / 2};
            for (int tr = 0; tr < 3; tr++) {
                unsigned char tb[2048];
                for (int i = 0; i < nb; i++)
                    tb[i] = tr == 0 ? bits[i]
                          : tr == 1 ? bits[nb - 1 - i] : !bits[i];
                for (int w = 0; w < 3; w++) {
                    pack_window(tb, win_off[w], cand);
                    snprintf(label, sizeof label, "%s A-%s-%s", base,
                             tr == 0 ? "id" : tr == 1 ? "revbits" : "invert",
                             win_names[w]);
                    submit(cand, label);
                }
            }
            /* B: 11-bit LSB per index */
            build_bits(seq, 124, 11, 1, NULL, bits);
            for (int w = 0; w < 3; w++) {
                pack_window(bits, win_off[w], cand);
                snprintf(label, sizeof label, "%s B-lsb-%s", base, win_names[w]);
                submit(cand, label);
            }
            /* C: XOR folds of A-identity stream */
            build_bits(seq, 124, 11, 0, NULL, bits);
            memset(cand, 0, 32);
            for (int i = 0; i < nb; i++)
                if (bits[i]) cand[(i % 256) / 8] ^= 0x80 >> ((i % 256) % 8);
            snprintf(label, sizeof label, "%s C-xorfold256", base);
            submit(cand, label);
            {
                unsigned char stream_bytes[171];
                memset(stream_bytes, 0, sizeof stream_bytes);
                for (int i = 0; i < nb; i++)
                    if (bits[i]) stream_bytes[i / 8] |= 0x80 >> (i % 8);
                memset(cand, 0, 32);
                for (int i = 0; i < (nb + 7) / 8; i++)
                    cand[i % 32] ^= stream_bytes[i];
                snprintf(label, sizeof label, "%s C-xorfoldbyte", base);
                submit(cand, label);
            }
            /* D2: 2 bits/pair + pad */
            int (*ex2[3])(int) = {ex_low2, ex_high2, ex_mid2};
            const char *ex2_names[3] = {"low2", "high2", "mid2"};
            for (int s = 0; s < 3; s++)
            for (int pad = 0; pad < 2; pad++)
            for (int place = 0; place < 2; place++) {
                unsigned char db[256];
                build_bits(seq, 124, 2, 0, ex2[s], db + (place ? 8 : 0));
                for (int i = 0; i < 8; i++)
                    db[(place ? 0 : 248) + i] =
                        pad == 0 ? (unsigned char)(exc_idx[i] & 1) : 0;
                pack_window(db, 0, cand);
                snprintf(label, sizeof label, "%s D2-%s-%s-%s", base,
                         ex2_names[s], pad == 0 ? "excpad" : "zeropad",
                         place ? "padstart" : "padend");
                submit(cand, label);
            }
            /* D3: 3 bits/pair windows */
            int (*ex3[2])(int) = {ex_low3, ex_high3};
            const char *ex3_names[2] = {"low3", "high3"};
            for (int s = 0; s < 2; s++) {
                int n3 = build_bits(seq, 124, 3, 0, ex3[s], bits);
                pack_window(bits, 0, cand);
                snprintf(label, sizeof label, "%s D3-%s-first", base, ex3_names[s]);
                submit(cand, label);
                pack_window(bits, n3 - 256, cand);
                snprintf(label, sizeof label, "%s D3-%s-last", base, ex3_names[s]);
                submit(cand, label);
            }
            /* E: byte streams */
            for (int s = 0; s < 3; s++)
            for (int w = 0; w < 3; w++) {
                unsigned char bytes[124];
                for (int i = 0; i < 124; i++)
                    bytes[i] = s == 0 ? seq[i] & 0xFF
                             : s == 1 ? seq[i] >> 3 : (seq[i] >> 2) & 0xFF;
                int off = w == 0 ? 0 : w == 1 ? 124 - 32 : 46;
                memcpy(cand, bytes + off, 32);
                snprintf(label, sizeof label, "%s E-byte%d-%s", base, s,
                         win_names[w]);
                submit(cand, label);
            }
            /* F: arithmetic scalars mod n */
            {
                BIGNUM *n = BN_new(), *acc = BN_new(), *tmp = BN_new();
                BN_hex2bn(&n, "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFEBAAEDCE6AF48A03BBFD25E8CD0364141");
                const char *f_names[5] = {"sum", "wsum", "wsum-rev",
                                          "sumsq", "prod"};
                for (int f = 0; f < 5; f++) {
                    if (f == 4) BN_one(acc); else BN_zero(acc);
                    for (int i = 0; i < 124; i++) {
                        if (f == 0) BN_set_word(tmp, seq[i]);
                        else if (f == 1) BN_set_word(tmp, (BN_ULONG)(i + 1) * seq[i]);
                        else if (f == 2) BN_set_word(tmp, (BN_ULONG)(124 - i) * seq[i]);
                        else if (f == 3) BN_set_word(tmp, (BN_ULONG)seq[i] * seq[i]);
                        else BN_set_word(tmp, seq[i] + 1);
                        if (f == 4) BN_mod_mul(acc, acc, tmp, n, ctx);
                        else BN_add(acc, acc, tmp);
                    }
                    if (f != 4) BN_mod(acc, acc, n, ctx);
                    memset(cand, 0, 32);
                    BN_bn2binpad(acc, cand, 32);
                    snprintf(label, sizeof label, "%s F-%s", base, f_names[f]);
                    submit(cand, label);
                }
                BN_free(n); BN_free(acc); BN_free(tmp);
            }
        }
    }
    printf("H1 generated=%d unique_checked=%d oracle_checks=%d hits=%d\n",
           generated, checked, checked * 2, hits);
    printf("H1 VERDICT: %s\n", hits ? "HIT_FOUND" : "FAMILY_DEAD");
    return 0;
}
