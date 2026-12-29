/* Seat 171 Layer B: 11-bit tree / T(i)=2047-bitrev11(i) audit.
 * Canonical board 123/124 (seat167), Emoji 17.0 fq CLDR order,
 * 0-based, strip FE0F, within-arm pairing.
 * Args: transcription.csv 17.0=<emoji-test.txt>
 * Tests (pre-registered, see reports/layer-b-tree.md):
 *  1. Pivot 129: definitional consequence of within-arm pairing?
 *  2. Per-level (bit 10..0) distribution: arm, inner/outer,
 *     tone, group; T-induced constraints stated, not rediscovered.
 *  3. Walsh-Hadamard occupancy vs orbit-preserving null
 *     (124 random T-orbits, both leaves occupied): excess only
 *     counts as structure beyond the proven mirror relation.
 * No candidate generation, no scalar/key/WIF output.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAXTILES 256
#define MAXENT 8192
#define MAXCP 16
#define MAXGROUPS 16
typedef struct { int cp[MAXCP], n; } Seq;
typedef struct { int index; char arm; Seq seq; char tone[32]; } Tile;
typedef struct { Seq seq; int group; } Entry;
static Tile tiles[MAXTILES]; static int ntiles;
static Entry entries[MAXENT]; static int nentries;
static char groups[MAXGROUPS][64]; static int ngroups;

static Seq parse_hex_seq(const char *s) {
    Seq q; q.n = 0;
    while (*s && q.n < MAXCP) {
        while (*s == ' ') s++;
        if (!*s) break;
        char *end = NULL;
        long v = strtol(s, &end, 16);
        if (end == s) break;
        q.cp[q.n++] = (int)v; s = end;
    }
    return q;
}
static Seq strip_fe0f(Seq q) {
    Seq r; r.n = 0;
    for (int i = 0; i < q.n; i++)
        if (q.cp[i] != 0xFE0F) r.cp[r.n++] = q.cp[i];
    return r;
}
static int seq_eq(Seq a, Seq b) {
    if (a.n != b.n) return 0;
    for (int i = 0; i < a.n; i++) if (a.cp[i] != b.cp[i]) return 0;
    return 1;
}
static int bitrev11(int x) {
    int r = 0;
    for (int i = 0; i < 11; i++) { r = (r << 1) | (x & 1); x >>= 1; }
    return r;
}
static int Tmap(int x) { return 2047 - bitrev11(x); }
static int copy_bounded(char *dst, size_t dst_size, const char *src,
                        size_t len) {
    if (len >= dst_size) return -1;
    memcpy(dst, src, len); dst[len] = '\0'; return 0;
}
static int copy_group(char *dst, size_t dst_size, const char *src) {
    size_t len = strlen(src);
    while (len > 0 && (src[len-1] == '\n' || src[len-1] == '\r' ||
                       src[len-1] == ' ')) len--;
    while (*src == ' ') { src++; len--; }
    if (len == 0 || len >= dst_size) return -1;
    memcpy(dst, src, len); dst[len] = '\0'; return 0;
}
static const struct { int pos; const char *cps; } DIFFS[] = {
    {9,   "1F9D1 1F3FC 200D 1F430 200D 1F9D1 1F3FE"},
    {30,  "26F9 1F3FB FE0F 200D 2640 FE0F"},
    {52,  "1F468 1F3FF 200D 1F430 200D 1F468 1F3FE"},
    {78,  "26F9 1F3FC FE0F"},
    {171, "2639"},
    {187, "1F574 1F3FE"},
    {243, "1F441"},
    {244, "1F469 1F3FC 200D 1F430 200D 1F469 1F3FD"},
    {255, "1F468 1F3FE 200D 1F527"},
};
static int load_transcription(const char *path) {
    FILE *f = fopen(path, "r"); if (!f) return 0;
    char line[2048]; ntiles = 0;
    if (!fgets(line, sizeof line, f)) { fclose(f); return 0; }
    while (fgets(line, sizeof line, f)) {
        /* index,arm,glyph,codepoints_hex,name,skin_tone,... */
        char *fields[7]; int nf = 0; char *p = line;
        while (nf < 7) {
            fields[nf++] = p;
            char *c = strchr(p, ','); if (!c) break;
            *c = '\0'; p = c + 1;
        }
        if (nf < 6) continue;
        if (ntiles >= MAXTILES) break;
        Tile *t = &tiles[ntiles];
        t->index = atoi(fields[0]);
        t->arm = fields[1][0];
        t->seq = parse_hex_seq(fields[3]);
        if (copy_bounded(t->tone, sizeof t->tone, fields[5],
                         strlen(fields[5])) != 0) {
            fclose(f); return 0;
        }
        ntiles++;
    }
    fclose(f);
    return ntiles == 256;
}
static int group_id(const char *name) {
    for (int i = 0; i < ngroups; i++)
        if (strcmp(groups[i], name) == 0) return i;
    if (ngroups >= MAXGROUPS) return -1;
    if (copy_bounded(groups[ngroups], sizeof groups[ngroups],
                     name, strlen(name)) != 0) return -1;
    return ngroups++;
}
static int load_fq(const char *path) {
    FILE *f = fopen(path, "r"); if (!f) return 0;
    char line[2048], group[64] = ""; nentries = 0; ngroups = 0;
    int gid = -1;
    while (fgets(line, sizeof line, f)) {
        if (strncmp(line, "# group:", 8) == 0) {
            if (copy_group(group, sizeof group, line + 9) != 0) {
                fclose(f); return 0;
            }
            gid = group_id(group);
            if (gid < 0) { fclose(f); return 0; }
            continue;
        }
        if (line[0] == '#' || !strchr(line, ';')) continue;
        if (!strstr(line, "; fully-qualified")) continue;
        if (nentries >= MAXENT) break;
        char *semi = strchr(line, ';');
        char code[256];
        if (copy_bounded(code, sizeof code, line,
                         (size_t)(semi - line)) != 0) {
            fclose(f); return 0;
        }
        for (int i = (int)strlen(code) - 1; i >= 0 && code[i] == ' '; i--)
            code[i] = '\0';
        entries[nentries].seq = strip_fe0f(parse_hex_seq(code));
        entries[nentries].group = gid;
        nentries++;
    }
    fclose(f);
    return nentries > 0;
}
static int fq_index(Seq q) {
    q = strip_fe0f(q);
    for (int i = 0; i < nentries; i++)
        if (seq_eq(entries[i].seq, q)) return i;
    return -1;
}
/* deterministic LCG for null controls */
static unsigned long long rng_state = 88172645463325252ULL;
static unsigned rng_next(void) {
    rng_state = rng_state * 6364136223846793005ULL + 1442695040888963407ULL;
    return (unsigned)(rng_state >> 33);
}
static int wht_max(const int *occ, int *best_mask) {
    static int w[2048];
    for (int i = 0; i < 2048; i++) w[i] = occ[i];
    for (int len = 1; len < 2048; len <<= 1)
        for (int i = 0; i < 2048; i += len << 1)
            for (int j = 0; j < len; j++) {
                int u = w[i + j], v = w[i + j + len];
                w[i + j] = u + v; w[i + j + len] = u - v;
            }
    int best = 0; *best_mask = 0;
    for (int m = 1; m < 2048; m++) {
        int a = w[m] < 0 ? -w[m] : w[m];
        if (a > best) { best = a; *best_mask = m; }
    }
    return best;
}
int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "usage: layerb <transcription.csv> "
                        "17.0=<emoji-test.txt>\n");
        return 2;
    }
    const char *emoji_path = NULL;
    for (int a = 2; a < argc; a++)
        if (strncmp(argv[a], "17.0=", 5) == 0) emoji_path = argv[a] + 5;
    if (!emoji_path) { fprintf(stderr, "17.0= arg required\n"); return 2; }
    if (!load_transcription(argv[1])) {
        fprintf(stderr, "transcription load failed (%d)\n", ntiles);
        return 1;
    }
    if (!load_fq(emoji_path)) {
        fprintf(stderr, "emoji-test load failed\n"); return 1;
    }
    for (size_t d = 0; d < sizeof DIFFS / sizeof DIFFS[0]; d++)
        tiles[DIFFS[d].pos - 1].seq = parse_hex_seq(DIFFS[d].cps);
    tiles[189 - 1].seq = parse_hex_seq("2764 FE0F");
    tiles[251 - 1].seq = parse_hex_seq("1F977 1F3FC");

    int idx[MAXTILES], grp[MAXTILES];
    for (int i = 0; i < ntiles; i++) {
        idx[i] = fq_index(tiles[i].seq);
        grp[i] = idx[i] >= 0 ? entries[idx[i]].group : -1;
        if (idx[i] < 0) {
            fprintf(stderr, "unjoined pos %d\n", tiles[i].index);
            return 1;
        }
    }
    /* arm order 1..128 per arm; partner = same arm, order 129-o */
    int order[MAXTILES], partner[MAXTILES];
    int ca = 0, cb = 0;
    for (int i = 0; i < ntiles; i++)
        order[i] = (tiles[i].arm == 'A') ? ++ca : ++cb;
    for (int i = 0; i < ntiles; i++) {
        partner[i] = -1;
        for (int j = 0; j < ntiles; j++)
            if (tiles[j].arm == tiles[i].arm &&
                order[j] == 129 - order[i]) partner[i] = j;
    }
    int eligible = 0, matched = 0, exceptions = 0;
    int pair_arm_sum_ok = 0, pairs = 0;
    int exc_pos[8], nexc = 0;
    for (int i = 0; i < ntiles; i++) {
        if (order[i] > 64) continue; /* count each pair once */
        pairs++;
        if (order[i] + order[partner[i]] == 129) pair_arm_sum_ok++;
        if (idx[i] < 2048 && idx[partner[i]] < 2048) {
            eligible++;
            if (idx[partner[i]] == Tmap(idx[i])) matched++;
        } else {
            exceptions++;
            if (nexc < 8) exc_pos[nexc++] = tiles[i].index;
            if (nexc < 8) exc_pos[nexc++] = tiles[partner[i]].index;
        }
    }
    /* sort exception draw positions, gaps */
    for (int i = 0; i < nexc; i++)
        for (int j = i + 1; j < nexc; j++)
            if (exc_pos[j] < exc_pos[i]) {
                int t = exc_pos[i]; exc_pos[i] = exc_pos[j];
                exc_pos[j] = t;
            }
    printf("{\"seat\":171,\"layer\":\"B-tree\",\"fq\":%d,"
           "\"eligible\":%d,\"matched\":%d,\"exception_pairs\":%d,"
           "\"pairs\":%d,\"pair_arm_order_sum129\":%d}\n",
           nentries, eligible, matched, exceptions, pairs,
           pair_arm_sum_ok);
    printf("{\"pivot\":{\"exception_draw_positions\":[");
    for (int i = 0; i < nexc; i++)
        printf("%s%d", i ? "," : "", exc_pos[i]);
    printf("],\"gaps\":[");
    for (int i = 1; i < nexc; i++)
        printf("%s%d", i > 1 ? "," : "", exc_pos[i] - exc_pos[i-1]);
    printf("],\"note\":\"arm-order sum 129 and gap palindrome are "
           "definitional for any complete within-arm pairs\"}}\n");

    /* leaf 129 in index tree */
    int occ[2048] = {0};
    for (int i = 0; i < ntiles; i++)
        if (idx[i] < 2048) occ[idx[i]] = 1;
    printf("{\"leaf129\":{\"occupied\":%d,\"T129\":%d,"
           "\"T129_occupied\":%d,\"bits\":\"00010000001\","
           "\"branch_boundary\":0}}\n",
           occ[129], Tmap(129), occ[Tmap(129)]);

    /* per-level distribution, regular tiles only */
    for (int b = 10; b >= 0; b--) {
        int ones = 0, onesA = 0, onesB = 0, inner = 0, outer = 0;
        int tone = 0, notone = 0, nreg = 0;
        int gones[MAXGROUPS] = {0}, gtot[MAXGROUPS] = {0};
        for (int i = 0; i < ntiles; i++) {
            if (idx[i] >= 2048) continue;
            nreg++;
            int bit = (idx[i] >> b) & 1;
            if (grp[i] >= 0) { gtot[grp[i]]++; if (bit) gones[grp[i]]++; }
            if (!bit) continue;
            ones++;
            if (tiles[i].arm == 'A') onesA++; else onesB++;
            if (order[i] <= 64) inner++; else outer++;
            if (strcmp(tiles[i].tone, "default") != 0 &&
                tiles[i].tone[0]) tone++; else notone++;
        }
        printf("{\"level_bit\":%d,\"n_regular\":%d,\"ones\":%d,"
               "\"expected_random_distinct\":%.1f,\"armA\":%d,"
               "\"armB\":%d,\"inner\":%d,\"outer\":%d,"
               "\"tone_ones\":%d,\"notone_ones\":%d,\"groups\":[",
               b, nreg, ones, nreg / 2.0, onesA, onesB, inner, outer,
               tone, notone);
        int first = 1;
        for (int g = 0; g < ngroups; g++) {
            if (!gtot[g]) continue;
            printf("%s{\"%s\":[%d,%d]}", first ? "" : ",",
                   groups[g], gones[g], gtot[g]);
            first = 0;
        }
        printf("]}\n");
    }
    /* T-constraint check: ones_b + ones_{10-b} vs matched pairs */
    printf("{\"t_constraint\":\"partner bit_b = NOT bit_{10-b}; "
           "level counts are not independent evidence\"}\n");

    /* Walsh-Hadamard occupancy vs orbit-preserving null */
    int best_mask = 0;
    int obs = wht_max(occ, &best_mask);
    int orbit_rep[1024], norb = 0;
    for (int i = 0; i < 2048; i++)
        if (i < Tmap(i)) orbit_rep[norb++] = i;
    int ctrl_max = 0, ctrl_over = 0;
    double ctrl_sum = 0;
    const int TRIALS = 500;
    for (int t = 0; t < TRIALS; t++) {
        int perm[1024];
        for (int i = 0; i < norb; i++) perm[i] = orbit_rep[i];
        for (int i = norb - 1; i > 0; i--) {
            int j = (int)(rng_next() % (unsigned)(i + 1));
            int tmp = perm[i]; perm[i] = perm[j]; perm[j] = tmp;
        }
        int cocc[2048] = {0};
        for (int i = 0; i < 124; i++) {
            cocc[perm[i]] = 1;
            cocc[Tmap(perm[i])] = 1;
        }
        int bm = 0;
        int cm = wht_max(cocc, &bm);
        ctrl_sum += cm;
        if (cm > ctrl_max) ctrl_max = cm;
        if (cm >= obs) ctrl_over++;
    }
    printf("{\"wht\":{\"observed_max\":%d,\"best_mask\":%d,"
           "\"null\":\"124 random T-orbits both leaves\","
           "\"trials\":%d,\"control_mean\":%.2f,\"control_max\":%d,"
           "\"control_ge_observed\":%d,"
           "\"verdict\":\"%s\"}}\n",
           obs, best_mask, TRIALS, ctrl_sum / TRIALS, ctrl_max,
           ctrl_over,
           ctrl_over == 0 ? "EXCESS_BEYOND_MIRROR" : "NO_EXCESS");
    return 0;
}
