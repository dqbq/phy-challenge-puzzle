/* Seat 167 Track 2: Unicode differential audit.
 * Canonical rule (seat 161, pinned): fully-qualified entries of
 * emoji-test.txt in file (CLDR) order, 0-based index, strip U+FE0F
 * from both list entries and board sequences before lookup,
 * first occurrence wins on normalized duplicates.
 * Board: seat002 transcription + seat114 DIFFS + pos251 ninja
 * medium-light tone; pos189 stays RED heart (seat163/166 grey
 * verdict), NOT the formula-predicted pink heart. Hence the
 * expected 17.0 mirror count is 123/124 eligible, not 124/124.
 * Usage: track2 <transcription.csv> <version=emoji-test.txt>...
 * Prints one JSON object per version: fq size, present/missing,
 * within-arm mirror matched/eligible, and index differential
 * vs 17.0 (changed positions with idx17/idxv/delta).
 * Measurement only. No scalar/key/WIF. C only, CI-run.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <ctype.h>

#define MAXSEQ 10
#define MAXTILES 256
#define MAXENT 8192
#define MAXVER 16
#define MAPSIZE 32768

typedef struct { uint32_t cp[MAXSEQ]; int n; } Seq;
typedef struct { int pos; char arm; Seq seq; } Tile;
typedef struct { char group[64]; Seq seq; } Entry;

static Tile tiles[MAXTILES];
static Entry entries[MAXENT];
static int nentries;
static char file_version[64];

static int copy_group(char *dst, size_t dst_size, const char *src) {
    size_t len = strlen(src);
    while (len > 0 && (src[len-1] == '\n' || src[len-1] == '\r' ||
                       src[len-1] == ' '))
        len--;
    while (*src == ' ') { src++; if (len) len--; }
    if (len == 0 || len >= dst_size) return -1;
    memcpy(dst, src, len);
    dst[len] = '\0';
    return 0;
}
static int copy_span(char *dst, size_t dst_size, const char *src, size_t len) {
    if (len >= dst_size) return -1;
    memcpy(dst, src, len);
    dst[len] = '\0';
    return 0;
}
static int bitrev11(int x) {
    int r = 0;
    for (int i = 0; i < 11; i++) if (x & (1 << i)) r |= 1 << (10 - i);
    return r;
}
static Seq strip_fe0f(Seq s) {
    Seq out; out.n = 0;
    for (int i = 0; i < s.n; i++)
        if (s.cp[i] != 0xFE0F) out.cp[out.n++] = s.cp[i];
    return out;
}
static int seq_eq(Seq a, Seq b) {
    if (a.n != b.n) return 0;
    for (int i = 0; i < a.n; i++) if (a.cp[i] != b.cp[i]) return 0;
    return 1;
}
static uint64_t seq_hash(Seq s) {
    uint64_t h = 1469598103934665603ULL;
    for (int i = 0; i < s.n; i++) {
        h ^= s.cp[i] + 0x9e3779b97f4a7c15ULL;
        h *= 1099511628211ULL;
    }
    return h;
}
typedef struct { Seq key; int val; int used; } Slot;
static Slot map[MAPSIZE];
static void map_clear(void) { memset(map, 0, sizeof map); }
static void map_put_first(Seq key, int val) {
    uint64_t h = seq_hash(key) & (MAPSIZE - 1);
    while (map[h].used) {
        if (seq_eq(map[h].key, key)) return;
        h = (h + 1) & (MAPSIZE - 1);
    }
    map[h].used = 1; map[h].key = key; map[h].val = val;
}
static int map_get(Seq key) {
    uint64_t h = seq_hash(key) & (MAPSIZE - 1);
    while (map[h].used) {
        if (seq_eq(map[h].key, key)) return map[h].val;
        h = (h + 1) & (MAPSIZE - 1);
    }
    return -1;
}
static int parse_hex_seq(const char *s, Seq *out) {
    out->n = 0;
    const char *p = s;
    while (*p) {
        while (*p == ' ') p++;
        if (!*p) break;
        if (!isxdigit((unsigned char)*p)) return 0;
        char *end = NULL;
        unsigned long v = strtoul(p, &end, 16);
        if (end == p || v > 0x10FFFFUL || out->n >= MAXSEQ) return 0;
        out->cp[out->n++] = (uint32_t)v;
        p = end;
    }
    return out->n > 0;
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
    {251, "1F977"},
    {255, "1F468 1F3FE 200D 1F527"},
};
static int load_transcription(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) { fprintf(stderr, "cannot open transcription\n"); return 0; }
    char line[1024];
    if (!fgets(line, sizeof line, f)) { fclose(f); return 0; }
    int n = 0;
    while (fgets(line, sizeof line, f)) {
        if (line[0] == '\n' || line[0] == '\0') continue;
        if (n >= MAXTILES) { fclose(f); return 0; }
        char *p = line, *end = NULL;
        long pos = strtol(p, &end, 10);
        if (end == p || *end != ',') { fclose(f); return 0; }
        p = end + 1;
        if ((*p != 'A' && *p != 'B') || p[1] != ',') { fclose(f); return 0; }
        tiles[n].pos = (int)pos;
        tiles[n].arm = *p;
        p += 2;
        char *comma = strchr(p, ',');       /* glyph field */
        if (!comma) { fclose(f); return 0; }
        p = comma + 1;
        comma = strchr(p, ',');             /* codepoints field */
        if (!comma) { fclose(f); return 0; }
        char cps[256];
        if (copy_span(cps, sizeof cps, p, (size_t)(comma - p)) != 0 ||
            !parse_hex_seq(cps, &tiles[n].seq)) { fclose(f); return 0; }
        n++;
    }
    fclose(f);
    if (n != MAXTILES) return 0;
    for (size_t d = 0; d < sizeof DIFFS / sizeof DIFFS[0]; d++)
        if (!parse_hex_seq(DIFFS[d].cps, &tiles[DIFFS[d].pos - 1].seq))
            return 0;
    if (!parse_hex_seq("1F977 1F3FC", &tiles[251 - 1].seq)) return 0;
    return 1;
}
static int load_fq(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) return 0;
    char line[2048], group[64] = "";
    file_version[0] = '\0';
    nentries = 0;
    while (fgets(line, sizeof line, f)) {
        if (strncmp(line, "# Version:", 10) == 0) {
            if (copy_group(file_version, sizeof file_version, line + 10) != 0)
                file_version[0] = '\0';
            continue;
        }
        if (strncmp(line, "# group:", 8) == 0) {
            if (copy_group(group, sizeof group, line + 9) != 0) {
                fprintf(stderr, "invalid/oversized group name\n");
                fclose(f);
                return 0;
            }
            continue;
        }
        if (line[0] == '#' || !strchr(line, ';')) continue;
        if (!strstr(line, "; fully-qualified")) continue;
        if (nentries >= MAXENT) { fclose(f); return 0; }
        Entry *e = &entries[nentries];
        if (copy_span(e->group, sizeof e->group, group, strlen(group)) != 0) {
            fclose(f);
            return 0;
        }
        char *semi = strchr(line, ';');
        char code[256];
        if (copy_span(code, sizeof code, line, (size_t)(semi - line)) != 0 ||
            !parse_hex_seq(code, &e->seq)) { fclose(f); return 0; }
        nentries++;
    }
    fclose(f);
    return nentries;
}
static void print_cps(Seq s) {
    for (int i = 0; i < s.n; i++)
        printf("%s%04X", i ? " " : "", s.cp[i]);
}
int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "usage: track2 <transcription.csv> "
                        "<version=emoji-test.txt>...\n");
        return 2;
    }
    if (!load_transcription(argv[1])) {
        fprintf(stderr, "transcription load failed\n");
        return 2;
    }
    int nv = argc - 2;
    if (nv > MAXVER) { fprintf(stderr, "too many versions\n"); return 2; }
    static char versions[MAXVER][16];
    static char paths[MAXVER][512];
    static char fvers[MAXVER][64];
    static int idx[MAXVER][MAXTILES];
    static int fq_n[MAXVER];
    int ref = -1;
    for (int v = 0; v < nv; v++) {
        const char *arg = argv[2 + v];
        const char *eq = strchr(arg, '=');
        if (!eq || copy_span(versions[v], sizeof versions[v], arg,
                             (size_t)(eq - arg)) != 0 ||
            copy_span(paths[v], sizeof paths[v], eq + 1,
                      strlen(eq + 1)) != 0) {
            fprintf(stderr, "bad version=path argument\n");
            return 2;
        }
        if (strcmp(versions[v], "17.0") == 0) ref = v;
        fq_n[v] = load_fq(paths[v]);
        if (!fq_n[v]) {
            fprintf(stderr, "emoji-test load failed for %s\n", versions[v]);
            return 2;
        }
        if (copy_span(fvers[v], sizeof fvers[v], file_version,
                      strlen(file_version)) != 0)
            fvers[v][0] = '\0';
        map_clear();
        for (int i = 0; i < nentries; i++)
            map_put_first(strip_fe0f(entries[i].seq), i);
        for (int i = 0; i < MAXTILES; i++)
            idx[v][i] = map_get(strip_fe0f(tiles[i].seq));
    }
    if (ref < 0) {
        fprintf(stderr, "17.0 reference version required\n");
        return 2;
    }
    printf("{\"seat\":167,\"track\":\"unicode-differential\","
           "\"board\":\"seat114+ninja-tone,pos189-red\","
           "\"rule\":\"fq CLDR order,0-based,strip FE0F\"}\n");
    for (int v = 0; v < nv; v++) {
        int present = 0, eligible = 0, matched = 0;
        int changed = 0, unchanged = 0, miss_v = 0, miss_ref = 0;
        int dmin = 0, dmax = 0;
        long abs_sum = 0;
        for (int i = 0; i < MAXTILES; i++) {
            if (idx[v][i] >= 0) present++;
            if (idx[v][i] >= 0 && idx[ref][i] >= 0) {
                int d = idx[v][i] - idx[ref][i];
                if (d) {
                    changed++;
                    if (changed == 1 || d < dmin) dmin = d;
                    if (changed == 1 || d > dmax) dmax = d;
                    abs_sum += d < 0 ? -d : d;
                } else unchanged++;
            } else if (idx[v][i] < 0 && idx[ref][i] >= 0) miss_v++;
            else if (idx[v][i] >= 0 && idx[ref][i] < 0) miss_ref++;
        }
        for (int arm = 0; arm < 2; arm++) {
            int order[128], m = 0;
            for (int i = 0; i < MAXTILES; i++)
                if (tiles[i].arm == (arm ? 'B' : 'A')) order[m++] = i;
            if (m != 128) { fprintf(stderr, "arm size error\n"); return 2; }
            for (int k = 0; k < 64; k++) {
                int ia = idx[v][order[k]], ib = idx[v][order[127 - k]];
                if (ia < 0 || ib < 0 || ia >= 2048 || ib >= 2048) continue;
                eligible++;
                if (ib == 2047 - bitrev11(ia)) matched++;
            }
        }
        printf("{\"version\":\"%s\",\"file_version\":\"%s\",\"fq\":%d,"
               "\"present\":%d,\"missing\":%d,\"matched\":%d,"
               "\"eligible\":%d,\"vs17\":{\"changed\":%d,\"unchanged\":%d,"
               "\"missing_in_version\":%d,\"missing_in_17\":%d,"
               "\"delta_min\":%d,\"delta_max\":%d,\"abs_delta_sum\":%ld},"
               "\"missing_positions\":[",
               versions[v], fvers[v], fq_n[v], present, MAXTILES - present,
               matched, eligible, changed, unchanged, miss_v, miss_ref,
               dmin, dmax, abs_sum);
        int first = 1;
        for (int i = 0; i < MAXTILES; i++)
            if (idx[v][i] < 0) {
                printf("%s%d", first ? "" : ",", tiles[i].pos);
                first = 0;
            }
        printf("],\"changed_positions\":[");
        first = 1;
        for (int i = 0; i < MAXTILES; i++) {
            if (idx[v][i] < 0 || idx[ref][i] < 0 ||
                idx[v][i] == idx[ref][i]) continue;
            printf("%s{\"pos\":%d,\"arm\":\"%c\",\"cps\":\"",
                   first ? "" : ",", tiles[i].pos, tiles[i].arm);
            print_cps(tiles[i].seq);
            printf("\",\"idx17\":%d,\"idx\":%d,\"delta\":%d}",
                   idx[ref][i], idx[v][i], idx[v][i] - idx[ref][i]);
            first = 0;
        }
        printf("]}\n");
    }
    for (int v = 1; v < nv; v++) {
        int changed = 0, gained = 0, lost = 0;
        for (int i = 0; i < MAXTILES; i++) {
            if (idx[v][i] >= 0 && idx[v-1][i] >= 0 &&
                idx[v][i] != idx[v-1][i]) changed++;
            if (idx[v][i] >= 0 && idx[v-1][i] < 0) gained++;
            if (idx[v][i] < 0 && idx[v-1][i] >= 0) lost++;
        }
        printf("{\"step\":\"%s->%s\",\"index_changed\":%d,"
               "\"gained\":%d,\"lost\":%d}\n",
               versions[v-1], versions[v], changed, gained, lost);
    }
    return 0;
}
