/* Experiment #3 track REDUNDANCY/SEED EXPANSION (seat 164).
 * Spec before test (reports/redundancy.md): generation hypotheses
 * G1 AP/quadratic mod 2048, G2 LCG mod 2048, G3 LFSR/xorshift
 * (Berlekamp-Massey), G4 GF(2) linear code constraint, G5 A/B
 * cross-arm modular relation. Pre-registered signal thresholds:
 * AP or LCG exact matches > n/2; BM complexity < bits/4;
 * GF(2) rank < 11. Below threshold = clean negative.
 * C only. No scalar/key/WIF output; no seed candidate is emitted
 * (none can emerge below threshold; oracle check not invoked).
 * Loader shared with seat 162 (corrected transcription).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>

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
static double log2d(double x) { return log(x) / log(2.0); }
static double nCr_log2(int n, int r) {
    double s = 0;
    for (int i = 1; i <= r; i++) s += log2d((double)(n - r + i) / i);
    return s;
}


static int gcdi(int a, int b) { while (b) { int t = a % b; a = b; b = t; } return a; }
static int mod2048(int x) { x %= 2048; return x < 0 ? x + 2048 : x; }

static void analyze(const char *name, int *seq, int n, int *signal) {
    int seen[2048] = {0}, nd = 0, g = 0;
    for (int i = 1; i < n; i++) {
        int d = mod2048(seq[i] - seq[i - 1]);
        if (!seen[d]) { seen[d] = 1; nd++; }
        g = gcdi(g, d);
    }
    int best_ap = 0;
    for (int i = 1; i < n; i++) {
        int a = mod2048(seq[i] - seq[i - 1]);
        int b = mod2048(seq[0] - a);
        int cnt = 0;
        for (int j = 0; j < n; j++)
            if (mod2048(a * (j + 1) + b) == seq[j]) cnt++;
        if (cnt > best_ap) best_ap = cnt;
    }
    int best_lcg = 0;
    for (int a = 0; a < 2048; a++) {
        int c = mod2048(seq[1] - a * seq[0]);
        int cnt = 0;
        for (int j = 1; j < n; j++)
            if (mod2048(a * seq[j - 1] + c) == seq[j]) cnt++;
        if (cnt > best_lcg) best_lcg = cnt;
    }
    int seen2[2048] = {0}, nd2 = 0;
    for (int i = 2; i < n; i++) {
        int d = mod2048(seq[i] - 2 * seq[i - 1] + seq[i - 2]);
        if (!seen2[d]) { seen2[d] = 1; nd2++; }
    }
    if (best_ap > n / 2 || best_lcg > (n - 1) / 2) *signal = 1;
    printf("    {\"seq\":\"%s\",\"n\":%d,\"distinct_diffs\":%d,"
           "\"gcd_diffs\":%d,\"ap_best_matches\":%d,"
           "\"lcg2048_best_transitions\":%d,\"distinct_second_diffs\":%d}",
           name, n, nd, g, best_ap, best_lcg, nd2);
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "usage: redundancy <transcription.csv> <17.0=emoji-test>\n");
        return 2;
    }
    if (!load_transcription(argv[1])) return 1;
    const char *emoji_path = argv[2];
    for (int a = 2; a < argc; a++) {
        char *eq = strchr(argv[a], '=');
        if (eq && strncmp(argv[a], "17.0", 4) == 0) emoji_path = eq + 1;
        else if (eq && a == 2) emoji_path = eq + 1;
    }
    if (!load_fq(emoji_path)) return 1;

    int arm_a[128], arm_b[128], na = 0, nb = 0, tile_idx[256];
    for (int i = 0; i < 256; i++) {
        if (tiles[i].arm == 'A') arm_a[na++] = i; else arm_b[nb++] = i;
        tile_idx[i] = idx_of(tiles[i].seq);
    }
    int A[64], B[64], Br[64], nbr = 0, C[124], nc = 0, D[248], nd = 0;
    for (int k = 0; k < 64; k++) {
        A[k] = tile_idx[arm_a[k]];
        B[k] = tile_idx[arm_b[k]];
        if (B[k] < 2048) Br[nbr++] = B[k];
        C[nc++] = A[k];
        if (B[k] < 2048) C[nc++] = B[k];
    }
    for (int i = 0; i < 256; i++)
        if (tile_idx[i] < 2048) D[nd++] = tile_idx[i];

    int signal = 0;
    printf("{\n  \"track\": \"redundancy-seed-expansion\",\n  \"sequences\": [\n");
    analyze("A-first", A, 64, &signal); printf(",\n");
    analyze("B-first-regular", Br, nbr, &signal); printf(",\n");
    analyze("combined-first-draw", C, nc, &signal); printf(",\n");
    analyze("all-regular-draw", D, nd, &signal); printf("\n  ],\n");

    /* G5: A vs B same-k relations */
    int sx[2048] = {0}, ss[2048] = {0}, sd[2048] = {0};
    int ndx = 0, nds = 0, ndd = 0, nab = 0;
    for (int k = 0; k < 64; k++) if (B[k] < 2048) {
        nab++;
        int x = A[k] ^ B[k], s = mod2048(A[k] + B[k]),
            d = mod2048(A[k] - B[k]);
        if (!sx[x]) { sx[x] = 1; ndx++; }
        if (!ss[s]) { ss[s] = 1; nds++; }
        if (!sd[d]) { sd[d] = 1; ndd++; }
    }
    printf("  \"ab_same_k\": {\"n\":%d,\"distinct_xor\":%d,"
           "\"distinct_sum\":%d,\"distinct_diff\":%d},\n",
           nab, ndx, nds, ndd);

    /* G4: GF(2) rank + bit ones of combined first indices */
    int basis[11] = {0}, rank = 0;
    for (int i = 0; i < nc; i++) {
        int v = C[i];
        for (int bit = 10; bit >= 0; bit--) if (v & (1 << bit)) {
            if (basis[bit]) v ^= basis[bit];
            else { basis[bit] = v; rank++; break; }
        }
    }
    if (rank < 11) signal = 1;
    printf("  \"gf2_rank_first_indices\": %d,\n  \"bit_ones\": [", rank);
    for (int bit = 0; bit < 11; bit++) {
        int c = 0;
        for (int i = 0; i < nc; i++) if (C[i] & (1 << bit)) c++;
        printf("%s%d", bit ? "," : "", c);
    }
    printf("],\n");

    /* G3: Berlekamp-Massey, MSB-first bitstream of combined firsts */
    static int bits[1364], Cp[1365], Bp[1365], T[1365];
    int nbits = 0;
    for (int i = 0; i < nc; i++)
        for (int bit = 10; bit >= 0; bit--)
            bits[nbits++] = (C[i] >> bit) & 1;
    int L = 0, m = 1;
    Cp[0] = Bp[0] = 1;
    for (int n = 0; n < nbits; n++) {
        int d = bits[n];
        for (int i = 1; i <= L; i++) d ^= Cp[i] & bits[n - i];
        if (d) {
            memcpy(T, Cp, sizeof T);
            for (int i = 0; i + m <= nbits; i++) Cp[i + m] ^= Bp[i];
            if (2 * L <= n) { L = n + 1 - L; memcpy(Bp, T, sizeof T); m = 1; }
            else m++;
        } else m++;
    }
    if (L < nbits / 4) signal = 1;
    printf("  \"bm_linear_complexity\": %d, \"bm_bits\": %d,\n", L, nbits);
    printf("  \"seed_candidate\": null,\n");
    printf("  \"verdict\": \"%s\"\n}\n",
           signal ? "SIGNAL" : "NO_SIMPLE_GENERATOR_SIGNAL");
    fprintf(stderr, "REDUNDANCY verdict=%s bm=%d/%d rank=%d\n",
            signal ? "SIGNAL" : "NO_SIMPLE_GENERATOR_SIGNAL",
            L, nbits, rank);
    return 0;
}
