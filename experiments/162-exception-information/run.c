/* Seat 162: Experiment #2 — exception & information analysis.
 * C only. Input: transcription.csv + Emoji 17.0 emoji-test.txt.
 * Corrected transcription (seat 161): seat114 diffs + ninja tone
 * kept + pink heart. Outputs JSON: exception pair table with
 * indices/geometry, regular-pair index statistics, orbit counting,
 * information estimates under stated assumptions, s-byte table.
 * No scalar/key/WIF. No nonce candidates generated.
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

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "usage: run <transcription.csv> <emoji-test-17.txt>\n");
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

    int arm_a[128], arm_b[128], na = 0, nb = 0;
    int tile_idx[256];
    for (int i = 0; i < 256; i++) {
        if (tiles[i].arm == 'A') arm_a[na++] = i; else arm_b[nb++] = i;
        tile_idx[i] = idx_of(tiles[i].seq);
    }
    const double GOLDEN = 137.50776405003785;
    printf("{\n  \"seat\": 162,\n  \"fq_entries\": %d,\n", nfq);

    /* exception + regular pair table */
    int regular = 0, matched = 0, exc = 0;
    int idx_min = 99999, idx_max = -1, distinct[8192] = {0};
    printf("  \"exception_pairs\": [");
    for (int arm = 0; arm < 2; arm++) {
        int *idxs = arm ? arm_b : arm_a;
        for (int k = 0; k < 64; k++) {
            int x = idxs[k], y = idxs[127 - k];
            int ix = tile_idx[x], iy = tile_idx[y];
            if (ix >= 0 && ix < 2048 && iy >= 0 && iy < 2048) {
                regular++;
                if (iy == partner(ix)) matched++;
                if (ix < idx_min) idx_min = ix;
                if (iy < idx_min) idx_min = iy;
                if (ix > idx_max) idx_max = ix;
                if (iy > idx_max) idx_max = iy;
                distinct[ix] = 1; distinct[iy] = 1;
            } else {
                double thx = fmod(tiles[x].index * GOLDEN, 360.0);
                double thy = fmod(tiles[y].index * GOLDEN, 360.0);
                printf("%s{\"arm\":\"%c\",\"k\":%d,\"positions\":[%d,%d],"
                       "\"names\":[\"%s\",\"%s\"],\"codepoints\":[\"",
                       exc ? "," : "", arm ? 'B' : 'A', k,
                       tiles[x].index, tiles[y].index,
                       tiles[x].name, tiles[y].name);
                for (int j = 0; j < tiles[x].seq.n; j++)
                    printf("%s%04X", j ? " " : "", tiles[x].seq.cp[j]);
                printf("\",\"");
                for (int j = 0; j < tiles[y].seq.n; j++)
                    printf("%s%04X", j ? " " : "", tiles[y].seq.cp[j]);
                printf("\"],\"idx\":[%d,%d],\"idx_minus_2048\":[%d,%d],"
                       "\"groups\":[\"%s\",\"%s\"],"
                       "\"radius_sqrt_n_over_256\":[%.4f,%.4f],"
                       "\"theta_deg\":[%.2f,%.2f],"
                       "\"theta_diff_deg\":%.2f}",
                       ix, iy, ix - 2048, iy - 2048,
                       ix >= 0 ? fq[ix].group : "?",
                       iy >= 0 ? fq[iy].group : "?",
                       sqrt(tiles[x].index / 256.0),
                       sqrt(tiles[y].index / 256.0), thx, thy,
                       fabs(thx - thy));
                exc++;
            }
        }
    }
    printf("],\n");
    int ndistinct = 0;
    for (int i = 0; i < 8192; i++) ndistinct += distinct[i];
    printf("  \"regular_pairs\": %d, \"matched\": %d, \"exception_pairs_count\": %d,\n",
           regular, matched, exc);
    printf("  \"regular_idx_min\": %d, \"regular_idx_max\": %d, "
           "\"regular_distinct_idx\": %d,\n", idx_min, idx_max, ndistinct);

    /* orbit counting on 0..2047 */
    int fixed = 0, orbits = 0, seen[2048] = {0};
    for (int x = 0; x < 2048; x++) {
        if (partner(x) == x) fixed++;
        if (!seen[x]) { orbits++; seen[x] = 1; seen[partner(x)] = 1; }
    }
    printf("  \"partner_fixed_points\": %d, \"partner_orbits_0_2047\": %d,\n",
           fixed, orbits);

    /* information estimates, assumptions stated in FINDINGS */
    /* per pair: orbit choice (log2 1024 = 10) + orientation (1) = 11 */
    double bits_per_pair_orbit = log2d(orbits) + 1.0;
    double bits_regular = regular * bits_per_pair_orbit;
    double bits_exc_positions = nCr_log2(64, 4); /* arm B by design */
    int pool = nfq - 2048;
    double bits_exc_identity = 0;
    for (int i = 0; i < 8; i++) bits_exc_identity += log2d(pool - i);
    printf("  \"info\": {\"bits_per_regular_pair_orbit_uniform\": %.3f,"
           "\"bits_124_regular\": %.1f,"
           "\"bits_exception_positions_choose4of64_armB\": %.2f,"
           "\"fq_pool_ge_2048\": %d,"
           "\"bits_exception_identity_ordered8_from_pool\": %.1f,"
           "\"bits_total_upper_estimate\": %.1f},\n",
           bits_per_pair_orbit, bits_regular, bits_exc_positions, pool,
           bits_exc_identity,
           bits_regular + bits_exc_positions + bits_exc_identity);

    /* s bytes vs exception structure table (no candidates) */
    static const int s_bytes[9] = {0x5b,0x89,0x0b,0x29,0x2b,0xa1,0xab,0xd9,0xb1};
    printf("  \"s_significant_bytes\": [");
    for (int i = 0; i < 9; i++) printf("%s%d", i ? "," : "", s_bytes[i]);
    printf("],\n  \"exception_k\": [18,23,44,47],\n");
    printf("  \"verdict\": \"%s\"\n}\n",
           (regular == 124 && matched == 124 && exc == 4)
               ? "STRUCTURE_CONFIRMED" : "STRUCTURE_MISMATCH");
    fprintf(stderr, "SEAT162 regular=%d matched=%d exceptions=%d orbits=%d fixed=%d\n",
            regular, matched, exc, orbits, fixed);
    return 0;
}
