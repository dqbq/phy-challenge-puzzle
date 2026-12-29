/* Experiment #4 Track A board-as-verifier (seat 165).
 * Spec: reports/track-a-board-verifier.md (written before test).
 * T1 orbit uniformity, T2 orientation, T3 unicode composition,
 * T4 global invariants, T5 adjacent diffs + shuffle control,
 * T6 exception-marker determinism. Measurements only:
 * no candidates, no scalar/key/WIF output. Both pos-189
 * readings measured (pink corrected / red original).
 * Loader shared with seats 162/164 (corrected transcription,
 * pos189 set per variant in main). C only; CI runs it.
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

static double chi2_crit_001(int df) { /* Wilson-Hilferty, z=3.090 */
    double t = 1.0 - 2.0 / (9.0 * df) + 3.090 * sqrt(2.0 / (9.0 * df));
    return df * t * t * t;
}
static int cmp_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}
static uint64_t rng_state;
static uint32_t rng_next(void) { /* control shuffles only */
    rng_state = rng_state * 6364136223846793005ULL + 1442695040888963407ULL;
    return (uint32_t)(rng_state >> 33);
}

static void analyze_variant(const char *vname) {
    int idx[256];
    for (int i = 0; i < 256; i++) idx[i] = idx_of(tiles[i].seq);
    /* pairs: arm A k -> draw 2k+1, arm B k -> draw 2k+2 (1-based);
       partner within arm k' = 127-k */
    int free_idx[124], orbit[124], nf = 0, matched = 0, regular = 0;
    int arm_orbit[2][64], arm_free_n[2] = {0, 0};
    int ori_total = 0, ori_arm[2] = {0, 0}, bit10_total = 0;
    for (int arm = 0; arm < 2; arm++)
        for (int k = 0; k < 64; k++) arm_orbit[arm][k] = -1;
    for (int arm = 0; arm < 2; arm++) {
        for (int k = 0; k < 64; k++) {
            int inner = idx[2 * k + arm];            /* 0-based draw */
            int outer = idx[2 * (127 - k) + arm];
            if (inner < 0 || outer < 0 || inner >= 2048 || outer >= 2048)
                continue;                            /* exception pair */
            regular++;
            if (outer == partner(inner)) matched++;
            free_idx[nf] = inner;
            orbit[nf] = inner < outer ? inner : outer;
            arm_orbit[arm][k] = orbit[nf];
            nf++; arm_free_n[arm]++;
            if (inner > outer) { ori_total++; ori_arm[arm]++; }
            if (inner & 1024) bit10_total++;
        }
    }
    printf("{\"variant\":\"%s\",\"regular_pairs\":%d,\"matched\":%d,"
           "\"free\":%d,\"arm_free\":[%d,%d]}\n",
           vname, regular, matched, nf, arm_free_n[0], arm_free_n[1]);
    if (nf != 124) { printf("{\"error\":\"free!=124\"}\n"); return; }
    /* orbit id := rank of min(idx,partner) among 1024 orbit minima */
    {
        int mins[1024], nm = 0;
        for (int x = 0; x < 2048; x++) {
            int p = partner(x), mn = x < p ? x : p, seen = 0;
            for (int i = 0; i < nm; i++) if (mins[i] == mn) seen = 1;
            if (!seen) mins[nm++] = mn;
        }
        qsort(mins, nm, sizeof(int), cmp_int);
        for (int i = 0; i < nf; i++) {
            int r = 0;
            while (r < nm && mins[r] < orbit[i]) r++;
            orbit[i] = r;
        }
        for (int arm = 0; arm < 2; arm++)
            for (int k = 0; k < 64; k++)
                if (arm_orbit[arm][k] >= 0) {
                    int r = 0;
                    while (r < nm && mins[r] < arm_orbit[arm][k]) r++;
                    arm_orbit[arm][k] = r;
                }
        printf("{\"orbit_count\":%d}\n", nm);
    }

    /* T1 orbit uniformity */
    int bit_ones[10] = {0};
    for (int i = 0; i < nf; i++)
        for (int b = 0; b < 10; b++) if (orbit[i] & (1 << b)) bit_ones[b]++;
    printf("{\"T1_orbit_bit_ones\":[");
    for (int b = 0; b < 10; b++) printf("%s%d", b ? "," : "", bit_ones[b]);
    printf("],\"expected\":62.0}\n");
    double worst_ratio = 0; int worst_m = 0;
    for (int m = 2; m <= 16; m++) {
        int cnt[16] = {0};
        for (int i = 0; i < nf; i++) cnt[orbit[i] % m]++;
        double exp = (double)nf / m, chi2 = 0;
        for (int r = 0; r < m; r++)
            chi2 += (cnt[r] - exp) * (cnt[r] - exp) / exp;
        double ratio = chi2 / chi2_crit_001(m - 1);
        if (ratio > worst_ratio) { worst_ratio = ratio; worst_m = m; }
        printf("{\"T1_residue_mod\":%d,\"chi2\":%.2f,\"df\":%d,"
               "\"crit001\":%.2f}\n", m, chi2, m - 1, chi2_crit_001(m - 1));
    }
    int sorted[124]; memcpy(sorted, orbit, sizeof sorted);
    qsort(sorted, nf, sizeof(int), cmp_int);
    double gap_mean = 0, gap_var = 0; int gap_max = 0;
    for (int i = 1; i < nf; i++) {
        int g = sorted[i] - sorted[i - 1];
        gap_mean += g; if (g > gap_max) gap_max = g;
    }
    gap_mean /= (nf - 1);
    for (int i = 1; i < nf; i++) {
        double d = (sorted[i] - sorted[i - 1]) - gap_mean;
        gap_var += d * d;
    }
    gap_var /= (nf - 1);
    printf("{\"T1_gaps\":{\"mean\":%.3f,\"var\":%.3f,\"max\":%d,"
           "\"worst_residue_mod\":%d,\"worst_chi2_ratio\":%.3f}}\n",
           gap_mean, gap_var, gap_max, worst_m, worst_ratio);

    /* T2 orientation */
    int runs = 1;
    for (int i = 1; i < nf; i++) {
        int a = free_idx[i] > partner(free_idx[i]);
        int b = free_idx[i - 1] > partner(free_idx[i - 1]);
        if (a != b) runs++;
    }
    printf("{\"T2_orientation\":{\"total\":%d,\"arm\":[%d,%d],"
           "\"bit10\":%d,\"runs\":%d,\"expected_runs\":~63}}\n",
           ori_total, ori_arm[0], ori_arm[1], bit10_total, runs);

    /* T3 composition vs fq[0..2047] pool */
    char groups[16][64]; int ng = 0, pool_g[16] = {0}, free_g[16] = {0};
    for (int i = 0; i < 2048 && i < nfq; i++) {
        int g = 0;
        while (g < ng && strcmp(groups[g], fq[i].group)) g++;
        if (g == ng && ng < 16) {
            size_t gl = strlen(fq[i].group);
            if (gl >= sizeof groups[ng]) { fprintf(stderr, "group too long\n"); exit(2); }
            memcpy(groups[ng], fq[i].group, gl + 1); ng++;
        }
        if (g < 16) pool_g[g]++;
    }
    for (int i = 0; i < nf; i++)
        for (int g = 0; g < ng; g++)
            if (!strcmp(groups[g], fq[free_idx[i]].group)) free_g[g]++;
    double chi2g = 0;
    for (int g = 0; g < ng; g++) {
        double exp = 124.0 * pool_g[g] / 2048.0;
        if (exp > 0) chi2g += (free_g[g] - exp) * (free_g[g] - exp) / exp;
        printf("{\"T3_group\":\"%s\",\"pool\":%d,\"free\":%d,"
               "\"expected\":%.2f}\n", groups[g], pool_g[g], free_g[g], exp);
    }
    printf("{\"T3_group_chi2\":%.2f,\"df\":%d,\"crit001\":%.2f}\n",
           chi2g, ng - 1, ng > 1 ? chi2_crit_001(ng - 1) : 0.0);
    int pool_len[6] = {0}, free_len[6] = {0};
    for (int i = 0; i < 2048 && i < nfq; i++) {
        int l = strip_fe0f(fq[i].seq).n; if (l > 5) l = 5;
        pool_len[l]++;
    }
    for (int i = 0; i < nf; i++) {
        int l = strip_fe0f(fq[free_idx[i]].seq).n; if (l > 5) l = 5;
        free_len[l]++;
    }
    double chi2l = 0; int cats = 0;
    for (int l = 1; l <= 5; l++) {
        double exp = 124.0 * pool_len[l] / 2048.0;
        if (exp >= 1.0) {
            cats++;
            chi2l += (free_len[l] - exp) * (free_len[l] - exp) / exp;
        }
        printf("{\"T3_cplen\":%d,\"pool\":%d,\"free\":%d,"
               "\"expected\":%.2f}\n", l, pool_len[l], free_len[l], exp);
    }
    printf("{\"T3_cplen_chi2\":%.2f,\"df\":%d,\"crit001\":%.2f}\n",
           chi2l, cats - 1, cats > 1 ? chi2_crit_001(cats - 1) : 0.0);

    /* T4 global invariants */
    int xor_all = 0, sum_all = 0, xor_orbit = 0, sum_orbit = 0;
    int xor_arm[2] = {0, 0}, sum_arm[2] = {0, 0}, pos = 0;
    for (int arm = 0; arm < 2; arm++)
        for (int i = 0; i < arm_free_n[arm]; i++, pos++) {
            xor_all ^= free_idx[pos]; sum_all += free_idx[pos];
            xor_arm[arm] ^= free_idx[pos]; sum_arm[arm] += free_idx[pos];
            xor_orbit ^= orbit[pos]; sum_orbit += orbit[pos];
        }
    printf("{\"T4_invariants\":{\"xor_all\":%d,\"sum_mod2048\":%d,"
           "\"xor_arm\":[%d,%d],\"sum_arm_mod2048\":[%d,%d],"
           "\"xor_orbit\":%d,\"sum_orbit_mod2048\":%d}}\n",
           xor_all, sum_all % 2048, xor_arm[0], xor_arm[1],
           sum_arm[0] % 2048, sum_arm[1] % 2048,
           xor_orbit, sum_orbit % 2048);

    /* T5 adjacent diffs vs shuffle control */
    static const int mods[3] = {8, 16, 32};
    for (int mi = 0; mi < 3; mi++) {
        int m = mods[mi], obs = 0;
        for (int i = 1; i < nf; i++)
            if (((free_idx[i] - free_idx[i - 1]) % m + m) % m == 0) obs++;
        int ge = 0, shuf[124];
        rng_state = 0x9E3779B97F4A7C15ULL + (uint64_t)m;
        for (int s = 0; s < 1000; s++) {
            memcpy(shuf, free_idx, sizeof shuf);
            for (int i = nf - 1; i > 0; i--) {
                int j = (int)(rng_next() % (uint32_t)(i + 1));
                int t = shuf[i]; shuf[i] = shuf[j]; shuf[j] = t;
            }
            int c = 0;
            for (int i = 1; i < nf; i++)
                if (((shuf[i] - shuf[i - 1]) % m + m) % m == 0) c++;
            if (c >= obs) ge++;
        }
        printf("{\"T5_adjacent_diff0_mod\":%d,\"observed\":%d,"
               "\"expected\":%.2f,\"shuffle_p_ge\":%.3f}\n",
               m, obs, 123.0 / m, (ge + 1) / 1001.0);
    }

    /* T6 exception-marker determinism (arm B neighbours) */
    static const int exc_k[4] = {18, 23, 44, 47};
    int hits[3] = {0, 0, 0};
    for (int e = 0; e < 4; e++) {
        int k = exc_k[e];
        int a = arm_orbit[1][k - 1], b = arm_orbit[1][k + 1];
        int f[3] = {(a + b) % 64, ((a - b) % 64 + 64) % 64,
                    (a ^ b) % 64};
        for (int j = 0; j < 3; j++) if (f[j] == k) hits[j]++;
        printf("{\"T6_exception_k\":%d,\"neigh_orbits\":[%d,%d],"
               "\"formulas_mod64\":[%d,%d,%d]}\n", k, a, b, f[0], f[1], f[2]);
    }
    printf("{\"T6_hits_per_formula\":[%d,%d,%d],\"signal_needs\":3}\n",
           hits[0], hits[1], hits[2]);
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "usage: tracka <transcription.csv> <17.0=emoji-test>\n");
        return 2;
    }
    if (!load_transcription(argv[1])) return 1;
    const char *emoji_path = argv[2];
    for (int a = 2; a < argc; a++)
        if (strncmp(argv[a], "17.0=", 5) == 0) emoji_path = argv[a] + 5;
    if (!load_fq(emoji_path)) return 1;
    printf("{\"track\":\"165-A-board-verifier\",\"fq_entries\":%d}\n", nfq);
    tiles[189 - 1].seq = parse_hex_seq("1FA77");   /* pink, corrected */
    analyze_variant("pos189-pink");
    tiles[189 - 1].seq = parse_hex_seq("2764");    /* red, original */
    analyze_variant("pos189-red");
    printf("{\"track\":\"165-A\",\"verdict\":\"MEASUREMENTS_ONLY\"}\n");
    return 0;
}
