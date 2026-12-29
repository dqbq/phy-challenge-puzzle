/* Seat 167 Track 1: verify canonical transcription counts.
 * Canonical = seat002 CSV + seat114 diffs EXCEPT pos251 (ninja
 * medium-light kept, independently supported), pos189 = red
 * heart 2764 FE0F (R5 RED verdict). Seat002 CSV not modified.
 * Args: transcription.csv 17.0=<emoji-test.txt> [more ignored]
 * Pinned: Emoji 17.0 fq CLDR order, 0-based, strip FE0F,
 * within-arm pairing k<->127-k, idx(partner)=2047-bitrev11(idx).
 * Prints counts/mismatches only. No scalar/key/WIF.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXTILES 256
#define MAXENT 8192
#define MAXCP 16
typedef struct { int cp[MAXCP], n; } Seq;
typedef struct { int index; char arm; Seq seq; } Tile;
typedef struct { Seq seq; } Entry;
static Tile tiles[MAXTILES]; static int ntiles;
static Entry entries[MAXENT]; static int nentries;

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
static int copy_bounded(char *dst, size_t dst_size, const char *src,
                        size_t len) {
    if (len >= dst_size) return -1;
    memcpy(dst, src, len); dst[len] = '\0'; return 0;
}
/* Seat114 diffs applied in canonical revision (pos251 excluded:
 * seat002 medium-light ninja kept). Data transcribed from seat161. */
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
        /* index,arm,glyph,codepoints_hex,name,... */
        char *fields[5]; int nf = 0; char *p = line;
        while (nf < 5) {
            fields[nf++] = p;
            char *c = strchr(p, ','); if (!c) break;
            *c = '\0'; p = c + 1;
        }
        if (nf < 4) continue;
        Tile *t = &tiles[ntiles];
        t->index = atoi(fields[0]);
        t->arm = fields[1][0];
        t->seq = parse_hex_seq(fields[3]);
        if (++ntiles >= MAXTILES) break;
    }
    fclose(f);
    return ntiles == 256;
}
static int load_fq(const char *path) {
    FILE *f = fopen(path, "r"); if (!f) return 0;
    char line[2048]; nentries = 0;
    while (fgets(line, sizeof line, f)) {
        if (line[0] == '#' || !strchr(line, ';')) continue;
        if (!strstr(line, "; fully-qualified")) continue;
        char *semi = strchr(line, ';');
        char code[256];
        if (copy_bounded(code, sizeof code, line,
                         (size_t)(semi - line)) != 0) {
            fclose(f); return 0;
        }
        for (int i = (int)strlen(code) - 1; i >= 0 && code[i] == ' '; i--)
            code[i] = '\0';
        entries[nentries].seq = strip_fe0f(parse_hex_seq(code));
        if (++nentries >= MAXENT) break;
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
int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "usage: track1 <transcription.csv> "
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
    /* canonical revision in memory only */
    for (size_t d = 0; d < sizeof DIFFS / sizeof DIFFS[0]; d++)
        tiles[DIFFS[d].pos - 1].seq = parse_hex_seq(DIFFS[d].cps);
    /* pos189 red heart explicit; pos251 ninja medium-light explicit */
    tiles[189 - 1].seq = parse_hex_seq("2764 FE0F");
    tiles[251 - 1].seq = parse_hex_seq("1F977 1F3FC");

    int arm_idx[2][128], na = 0, nb = 0;
    for (int i = 0; i < ntiles; i++) {
        if (tiles[i].arm == 'A') arm_idx[0][na++] = i;
        else if (tiles[i].arm == 'B') arm_idx[1][nb++] = i;
    }
    if (na != 128 || nb != 128) {
        fprintf(stderr, "arm sizes %d/%d\n", na, nb); return 1;
    }
    int idx[MAXTILES], joined = 0;
    for (int i = 0; i < ntiles; i++) {
        idx[i] = fq_index(tiles[i].seq);
        if (idx[i] >= 0) joined++;
    }
    int eligible = 0, matched = 0, exceptions = 0;
    printf("{\"seat\":167,\"track\":1,\"fq_entries\":%d,\"joined\":%d,"
           "\"pos189_idx\":%d,\"pos67_idx\":%d,\"pos251_idx\":%d,"
           "\"mismatches\":[", nentries, joined,
           idx[189 - 1], idx[67 - 1], idx[251 - 1]);
    int first = 1;
    for (int arm = 0; arm < 2; arm++)
        for (int k = 0; k < 64; k++) {
            int i = arm_idx[arm][k], j = arm_idx[arm][127 - k];
            if (idx[i] < 0 || idx[j] < 0 ||
                idx[i] >= 2048 || idx[j] >= 2048) { exceptions++; continue; }
            eligible++;
            int pred = 2047 - bitrev11(idx[i]);
            if (pred == idx[j]) matched++;
            else {
                printf("%s{\"arm\":\"%c\",\"k\":%d,\"positions\":[%d,%d],"
                       "\"idx\":[%d,%d],\"predicted_partner\":%d}",
                       first ? "" : ",", arm ? 'B' : 'A', k,
                       tiles[i].index, tiles[j].index,
                       idx[i], idx[j], pred);
                first = 0;
            }
        }
    /* Track B anomaly stats: distinct indices, index gap,
     * distinct mirror orbits among eligible pairs. */
    int distinct = 0, gap_hi = -1, max_regular = -1;
    for (int i = 0; i < ntiles; i++) {
        int seen = 0;
        for (int j = 0; j < i; j++) if (idx[j] == idx[i]) seen = 1;
        if (!seen) distinct++;
        if (idx[i] >= 2048 && (gap_hi < 0 || idx[i] < gap_hi))
            gap_hi = idx[i];
        if (idx[i] < 2048 && idx[i] > max_regular) max_regular = idx[i];
    }
    int orbits[1024] = {0}, distinct_orbits = 0;
    for (int arm = 0; arm < 2; arm++)
        for (int k = 0; k < 64; k++) {
            int i = arm_idx[arm][k];
            if (idx[i] < 0 || idx[i] >= 2048) continue;
            int partner = 2047 - bitrev11(idx[i]);
            int orbit = idx[i] < partner ? idx[i] : partner;
            /* orbit id: rank-free marker via min value bucket */
            int found = 0;
            for (int o = 0; o < distinct_orbits; o++)
                if (orbits[o] == orbit) found = 1;
            if (!found && distinct_orbits < 1024)
                orbits[distinct_orbits++] = orbit;
        }
    printf("],\"eligible\":%d,\"matched\":%d,\"exception_pairs\":%d,"
           "\"distinct_indices\":%d,\"max_regular_idx\":%d,"
           "\"min_exception_idx\":%d,\"distinct_orbits\":%d,"
           "\"verdict\":\"TRACKB_ANOMALY_COUNTS\"}\n",
           eligible, matched, exceptions, distinct, max_regular,
           gap_hi, distinct_orbits);
    /* Canonical expectation: joined 256, eligible 124,
     * exception_pairs 4, sole mismatch pair 67/189 (matched 123).
     * Independent evidential core remains 122/124 pre-correction;
     * this instrument reports the canonical count, CI decides. */
    return (joined == 256 && eligible == 124 && exceptions == 4)
               ? 0 : 1;
}
