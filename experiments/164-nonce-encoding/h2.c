/* Experiment #3 H2/H3: permutation + rank nonce-encoding family.
 * Spec: reports/h2-permutation-rank.md (written before test).
 * C only, OpenSSL EC oracle checks copied minimal from tools/oracle.c.
 * Candidate scalars are NEVER printed: HIT + family label only.
 * Family: 201 candidates x 2 pos-189 variants, deduped, each
 * checked as k (x(kG)=r) and as d (dG=target pubkey).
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
typedef struct { int index; char arm; Seq seq; } Tile;
typedef struct { Seq seq; } Entry;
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
static int load_transcription(const char *path, int pink189) {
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
        t->seq = parse_hex_seq(cps);
        n++;
    }
    fclose(f);
    for (size_t d = 0; d < sizeof DIFFS / sizeof DIFFS[0]; d++)
        tiles[DIFFS[d].pos - 1].seq = parse_hex_seq(DIFFS[d].cps);
    tiles[251 - 1].seq = parse_hex_seq("1F977 1F3FC");
    tiles[189 - 1].seq = parse_hex_seq(pink189 ? "1FA77" : "2764 FE0F");
    return n == 256;
}
static int load_fq(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) return 0;
    char line[2048];
    nfq = 0;
    while (fgets(line, sizeof line, f)) {
        if (line[0] == '#' || !strchr(line, ';')) continue;
        if (!strstr(line, "; fully-qualified")) continue;
        char *semi = strchr(line, ';');
        char code[256];
        snprintf(code, sizeof code, "%.*s", (int)(semi - line), line);
        for (int i = (int)strlen(code) - 1; i >= 0 && code[i] == ' '; i--)
            code[i] = 0;
        fq[nfq].seq = parse_hex_seq(code);
        nfq++;
        if (nfq >= 8192) break;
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

/* --- oracle (minimal, from tools/oracle.c) --- */
static const char *TARGET_PUBKEY_HEX =
    "02425afdd1716149faf414b6fdb96d5e7afc8ce42496042f4df559c80a7c6650eb";
static const char *SIG_R_HEX =
    "4775bc7c8b5905e441664185f426656bbc8e05c0e780e02f1f9b3c940d06b2f8";
static const char *ORDER_N_HEX =
    "fffffffffffffffffffffffffffffffebaaedce6af48a03bbfd25e8cd0364141";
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
static int check_d_bn(const BIGNUM *d) {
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
static int check_k_bn(const BIGNUM *k) {
    EC_POINT *pt = mul_g(k);
    if (!pt) return -1;
    BIGNUM *x = BN_new();
    int ok = x && EC_POINT_get_affine_coordinates(group, pt, x, NULL, ctx);
    EC_POINT_free(pt);
    if (!ok) { BN_free(x); return -1; }
    char *h = BN_bn2hex(x);
    BN_free(x);
    if (!h) return -1;
    char out[65];
    size_t len = strlen(h), pad = len < 64 ? 64 - len : 0;
    memset(out, '0', pad);
    for (size_t i = 0; i < len; i++) {
        char c = h[i];
        out[pad + i] = (c >= 'A' && c <= 'F') ? c + 32 : c;
    }
    out[pad + len] = '\0';
    OPENSSL_free(h);
    return strcmp(out, SIG_R_HEX) == 0;
}

/* --- candidate store --- */
#define MAXCAND 1024
static unsigned char cand[MAXCAND][32];
static char cand_label[MAXCAND][96];
static int ncand, ngenerated;
static void add_candidate(const unsigned char bytes[32], const char *label) {
    ngenerated++;
    for (int i = 0; i < ncand; i++)
        if (memcmp(cand[i], bytes, 32) == 0) return;
    if (ncand >= MAXCAND) return;
    memcpy(cand[ncand], bytes, 32);
    snprintf(cand_label[ncand], 96, "%s", label);
    ncand++;
}
static void add_bn_candidate(BIGNUM *v, const char *label) {
    unsigned char bytes[32] = {0};
    BN_bn2binpad(v, bytes, 32);
    add_candidate(bytes, label);
}

static void pack7(const int *seq, int n, int lsb_first,
                  unsigned char *out, int outlen) {
    memset(out, 0, outlen);
    int bitpos = 0;
    for (int i = 0; i < n; i++) {
        int v = seq[i] & 0x7F;
        for (int b = 0; b < 7; b++) {
            int bit = lsb_first ? ((v >> b) & 1) : ((v >> (6 - b)) & 1);
            if (bit && bitpos / 8 < outlen)
                out[bitpos / 8] |= (unsigned char)(1 << (7 - bitpos % 8));
            bitpos++;
        }
    }
}

static void gen_for_variant(const char *vname) {
    int arm_a[128], arm_b[128], na = 0, nb = 0, tile_idx[256];
    for (int i = 0; i < 256; i++) {
        if (tiles[i].arm == 'A') arm_a[na++] = i; else arm_b[nb++] = i;
        tile_idx[i] = idx_of(tiles[i].seq);
    }
    /* 124 regular pairs, canonical order A k0..63 then B k0..63 */
    int pa[124], np = 0;
    for (int arm = 0; arm < 2; arm++) {
        int *idxs = arm ? arm_b : arm_a;
        for (int k = 0; k < 64; k++) {
            int ix = tile_idx[idxs[k]];
            int iy = tile_idx[idxs[127 - k]];
            if (ix >= 0 && ix < 2048 && iy >= 0 && iy < 2048 &&
                iy == partner(ix))
                pa[np++] = ix;
        }
    }
    if (np != 124) {
        fprintf(stderr, "%s: regular pairs %d != 124\n", vname, np);
        return;
    }
    const char *rep_names[3] = {"a", "orbit_min", "orbit_max"};
    const char *seq_names[4] = {"rank", "lehmer", "invpos", "rankdiff"};
    BIGNUM *order_n = NULL;
    BN_hex2bn(&order_n, ORDER_N_HEX);

    for (int rep = 0; rep < 3; rep++) {
        int vals[124];
        for (int i = 0; i < 124; i++) {
            int a = pa[i], b = partner(a);
            vals[i] = rep == 0 ? a : rep == 1 ? (a < b ? a : b)
                                              : (a > b ? a : b);
        }
        int rank[124], lehmer[124], invpos[124], rankdiff[123];
        for (int i = 0; i < 124; i++) {
            int r = 0;
            for (int j = 0; j < 124; j++) if (vals[j] < vals[i]) r++;
            rank[i] = r;
            invpos[r] = i;
        }
        long inversions = 0;
        for (int i = 0; i < 124; i++) {
            int c = 0;
            for (int j = i + 1; j < 124; j++) if (rank[j] < rank[i]) c++;
            lehmer[i] = c;
            inversions += c;
        }
        for (int i = 0; i < 123; i++)
            rankdiff[i] = (rank[i + 1] - rank[i] + 124) % 124;

        const int *seqs[4] = {rank, lehmer, invpos, rankdiff};
        int seq_len[4] = {124, 124, 124, 123};
        for (int s = 0; s < 4; s++) {
            const int *seq = seqs[s];
            int n = seq_len[s];
            int offs[4] = {0, 31, 62, 92};
            if (s == 3) { offs[1] = 30; offs[2] = 61; offs[3] = 91; }
            for (int o = 0; o < 4; o++)
                for (int rev = 0; rev < 2; rev++) {
                    unsigned char bytes[32];
                    for (int i = 0; i < 32; i++) {
                        int v = seq[offs[o] + i] & 0xFF;
                        bytes[rev ? 31 - i : i] = (unsigned char)v;
                    }
                    char label[96];
                    snprintf(label, sizeof label, "%s/%s/%s/win%d%s",
                             vname, rep_names[rep], seq_names[s],
                             offs[o], rev ? "r" : "");
                    add_candidate(bytes, label);
                }
            unsigned char packed[128];
            int revseq[124];
            for (int i = 0; i < n; i++) revseq[i] = seq[n - 1 - i];
            struct { const int *q; int lsb; int tail; const char *tag; }
            packs[6] = {
                {seq, 0, 0, "p7msb-head"}, {seq, 0, 1, "p7msb-tail"},
                {seq, 1, 0, "p7lsb-head"}, {seq, 1, 1, "p7lsb-tail"},
                {revseq, 0, 0, "p7msb-rev-head"},
                {revseq, 0, 1, "p7msb-rev-tail"},
            };
            for (int p = 0; p < 6; p++) {
                pack7(packs[p].q, n, packs[p].lsb, packed, sizeof packed);
                int total = (n * 7 + 7) / 8;
                unsigned char bytes[32];
                memcpy(bytes, packed + (packs[p].tail ? total - 32 : 0), 32);
                char label[96];
                snprintf(label, sizeof label, "%s/%s/%s/%s",
                         vname, rep_names[rep], seq_names[s], packs[p].tag);
                add_candidate(bytes, label);
            }
        }

        /* factorial / mixed-radix big integers */
        const int *digit_seqs[3];
        int lehmer_rev[124];
        for (int i = 0; i < 124; i++) lehmer_rev[i] = lehmer[123 - i];
        digit_seqs[0] = lehmer;
        digit_seqs[1] = lehmer_rev;
        digit_seqs[2] = rank;
        const char *digit_names[3] = {"lehmer", "lehmer-rev", "rankdigits"};
        for (int d = 0; d < 3; d++) {
            BIGNUM *v = BN_new();
            BN_zero(v);
            for (int i = 0; i < 124; i++) {
                BN_mul_word(v, (BN_ULONG)(124 - i));
                BN_add_word(v, (BN_ULONG)digit_seqs[d][i]);
            }
            const char *red_names[3] = {"modn", "low256", "high256"};
            for (int r = 0; r < 3; r++) {
                BIGNUM *w = BN_dup(v);
                if (r == 0) BN_mod(w, w, order_n, ctx);
                else if (r == 1) BN_mask_bits(w, 256);
                else {
                    int bits = BN_num_bits(w);
                    if (bits > 256) BN_rshift(w, w, bits - 256);
                }
                char label[96];
                snprintf(label, sizeof label, "%s/%s/factorial-%s-%s",
                         vname, rep_names[rep], digit_names[d],
                         red_names[r]);
                add_bn_candidate(w, label);
                BN_free(w);
            }
            BN_free(v);
        }

        /* inversion scalars */
        long total_pairs = 124L * 123 / 2;
        long inv_vals[2] = {inversions, total_pairs - inversions};
        const char *inv_names[2] = {"inversions", "coinversions"};
        for (int t = 0; t < 2; t++) {
            BIGNUM *v = BN_new();
            BN_set_word(v, (BN_ULONG)inv_vals[t]);
            char label[96];
            snprintf(label, sizeof label, "%s/%s/%s",
                     vname, rep_names[rep], inv_names[t]);
            add_bn_candidate(v, label);
            BN_free(v);
        }
        fprintf(stderr, "%s/%s inversions=%ld parity=%ld\n",
                vname, rep_names[rep], inversions, inversions & 1L);
    }
    BN_free(order_n);
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "usage: h2 <transcription.csv> <17.0=emoji-test.txt>\n");
        return 2;
    }
    const char *emoji_path = argv[2];
    for (int a = 2; a < argc; a++) {
        char *eq = strchr(argv[a], '=');
        if (eq && strncmp(argv[a], "17.0", 4) == 0) emoji_path = eq + 1;
        else if (eq && a == 2) emoji_path = eq + 1;
    }
    if (!load_fq(emoji_path)) { fprintf(stderr, "emoji-test fail\n"); return 1; }
    group = EC_GROUP_new_by_curve_name(NID_secp256k1);
    ctx = BN_CTX_new();
    if (!group || !ctx) { fprintf(stderr, "oracle init fail\n"); return 2; }

    const char *variants[2] = {"pink189", "red189"};
    for (int v = 0; v < 2; v++) {
        if (!load_transcription(argv[1], v == 0)) {
            fprintf(stderr, "transcription fail\n");
            return 1;
        }
        gen_for_variant(variants[v]);
    }

    int hits = 0;
    for (int i = 0; i < ncand; i++) {
        BIGNUM *scalar = BN_bin2bn(cand[i], 32, NULL);
        int hk = check_k_bn(scalar);
        int hd = check_d_bn(scalar);
        if (hk == 1 || hd == 1) {
            printf("HIT %s role=%s\n", cand_label[i],
                   hk == 1 && hd == 1 ? "k+d" : hk == 1 ? "k" : "d");
            hits++;
        }
        BN_clear_free(scalar);
    }
    printf("{\"track\":\"H2H3-permutation-rank\",\"generated\":%d,"
           "\"unique_candidates\":%d,\"oracle_checks\":%d,\"hits\":%d}\n",
           ngenerated, ncand, ncand * 2, hits);
    return hits ? 0 : 0;
}
