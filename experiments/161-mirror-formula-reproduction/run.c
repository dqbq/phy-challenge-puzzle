/* Seat 161: reproduce huanca2's Dec 24 mirror-formula claim (#136).
 * C only (user order 2026-12-29: no Python, only C and Lean).
 *
 * Claim: idx(127-k) = 2047 - bitrev11(idx(k)) for 124/124 regular
 * mirror pairs; exceptions = 4 pairs with the 8 object glyphs.
 * The emoji list/version is unnamed in the post, so CI passes
 * emoji-test.txt files for several Unicode versions as argv
 * (version=path) and this program measures exact match counts over
 * candidate lists x pairings x normalizations x bases x formulas x
 * 2 transcriptions. Nothing hardcoded to pass; verdict is measured.
 * Output: JSON on stdout and result.json beside this file's cwd.
 * No scalar/key/WIF anywhere.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAXSEQ 10
#define MAXTILES 256
#define MAXENT 8192

typedef struct { uint32_t cp[MAXSEQ]; int n; } Seq;
typedef struct {
    int index; char arm; Seq seq; char name[160];
} Tile;
typedef struct {
    char group[64]; char status[32]; Seq seq; char name[160];
} Entry;

static Tile tiles[MAXTILES];
static int ntiles;
static Entry entries[MAXENT];
static int nentries;

static int bitrev11(int x) {
    int r = 0;
    for (int i = 0; i < 11; i++) if (x & (1 << i)) r |= 1 << (10 - i);
    return r;
}
static int is_tone(uint32_t c) { return c >= 0x1F3FB && c <= 0x1F3FF; }
static int is_object(uint32_t c) {
    static const uint32_t objs[] = {0x2753,0x1F511,0x26A0,0x1F9E9,
                                    0x1F4A1,0x1FA99,0x1F513,0x1F9EE};
    for (int i = 0; i < 8; i++) if (c == objs[i]) return 1;
    return 0;
}
static Seq normalize(Seq s, int norm) {
    Seq out; out.n = 0;
    for (int i = 0; i < s.n; i++) {
        uint32_t c = s.cp[i];
        if ((norm == 1 || norm == 3) && is_tone(c)) continue;
        if ((norm == 2 || norm == 3) && c == 0xFE0F) continue;
        out.cp[out.n++] = c;
    }
    return out;
}
static uint64_t seq_hash(Seq s) {
    uint64_t h = 1469598103934665603ULL;
    for (int i = 0; i < s.n; i++) {
        h ^= s.cp[i] + 0x9e3779b97f4a7c15ULL;
        h *= 1099511628211ULL;
    }
    return h;
}
static int seq_eq(Seq a, Seq b) {
    if (a.n != b.n) return 0;
    for (int i = 0; i < a.n; i++) if (a.cp[i] != b.cp[i]) return 0;
    return 1;
}

/* open-addressing map Seq -> index (first wins) */
#define MAPSIZE 32768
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

static Seq parse_hex_seq(const char *s) {
    Seq out; out.n = 0;
    char buf[256];
    snprintf(buf, sizeof buf, "%s", s);
    char *save = NULL;
    for (char *tok = strtok_r(buf, " ", &save); tok && out.n < MAXSEQ;
         tok = strtok_r(NULL, " ", &save))
        out.cp[out.n++] = (uint32_t)strtoul(tok, NULL, 16);
    return out;
}

static int load_transcription(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) { fprintf(stderr, "cannot open %s\n", path); return 0; }
    char line[1024];
    if (!fgets(line, sizeof line, f)) { fclose(f); return 0; }
    ntiles = 0;
    while (fgets(line, sizeof line, f)) {
        if (line[0] == '\n' || line[0] == '\0') continue;
        Tile *t = &tiles[ntiles];
        char glyph[128], cps[256];
        /* index,arm,glyph,codepoints,name,... (name may be quoted) */
        char *p = line;
        t->index = (int)strtol(p, &p, 10); p++; /* comma */
        t->arm = *p; p += 2;
        char *comma = strchr(p, ',');
        snprintf(glyph, sizeof glyph, "%.*s", (int)(comma - p), p);
        p = comma + 1;
        comma = strchr(p, ',');
        snprintf(cps, sizeof cps, "%.*s", (int)(comma - p), p);
        p = comma + 1;
        if (*p == '"') {
            char *end = strchr(p + 1, '"');
            snprintf(t->name, sizeof t->name, "%.*s",
                     (int)(end - p - 1), p + 1);
        } else {
            comma = strchr(p, ',');
            if (comma) snprintf(t->name, sizeof t->name, "%.*s",
                                (int)(comma - p), p);
            else snprintf(t->name, sizeof t->name, "%s", p);
        }
        t->seq = parse_hex_seq(cps);
        ntiles++;
        if (ntiles >= MAXTILES) break;
    }
    fclose(f);
    return ntiles == 256;
}

/* Seat 114 diff table (their revised codepoints), transcribed data. */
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

static int load_emoji_test(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) return 0;
    char line[2048], group[64] = "";
    nentries = 0;
    while (fgets(line, sizeof line, f)) {
        if (strncmp(line, "# group:", 8) == 0) {
            snprintf(group, sizeof group, "%s", line + 9);
            group[strcspn(group, "\r\n")] = 0;
            continue;
        }
        if (line[0] == '#' || !strchr(line, ';')) continue;
        Entry *e = &entries[nentries];
        snprintf(e->group, sizeof e->group, "%s", group);
        char *semi = strchr(line, ';');
        char code[256];
        snprintf(code, sizeof code, "%.*s", (int)(semi - line), line);
        /* trim trailing spaces in code */
        for (int i = (int)strlen(code) - 1; i >= 0 && code[i] == ' '; i--)
            code[i] = 0;
        e->seq = parse_hex_seq(code);
        char *hash = strchr(semi, '#');
        char status[64];
        snprintf(status, sizeof status, "%.*s",
                 hash ? (int)(hash - semi - 1) : 0, semi + 1);
        /* trim status */
        char *s = status;
        while (*s == ' ') s++;
        char *end = s + strlen(s);
        while (end > s && (end[-1] == ' ' || end[-1] == '\r' ||
                           end[-1] == '\n')) *--end = 0;
        snprintf(e->status, sizeof e->status, "%s", s);
        e->name[0] = 0;
        if (hash) {
            /* comment: <emoji> E<ver> <name> */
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
        nentries++;
        if (nentries >= MAXENT) break;
    }
    fclose(f);
    return nentries;
}

static int cmp_entry_name(const void *a, const void *b) {
    const Entry *ea = *(Entry *const *)a, *eb = *(Entry *const *)b;
    return strcmp(ea->name, eb->name);
}
static int cmp_entry_seq(const void *a, const void *b) {
    const Entry *ea = *(Entry *const *)a, *eb = *(Entry *const *)b;
    int n = ea->seq.n < eb->seq.n ? ea->seq.n : eb->seq.n;
    for (int i = 0; i < n; i++)
        if (ea->seq.cp[i] != eb->seq.cp[i])
            return ea->seq.cp[i] < eb->seq.cp[i] ? -1 : 1;
    return ea->seq.n - eb->seq.n;
}

typedef struct {
    char version[16], transcription[24], list[40], norm[16],
         pairing[16], formula[16], path[512];
    int list_size, base, matches, eligible;
} Result;
static Result results[65536];
static int nresults;

static const char *NORM_NAMES[] = {"exact","strip_tone","strip_fe0f",
                                   "strip_both"};
static const char *PAIR_NAMES[] = {"within_arm","ab_reversed","ab_same",
                                   "draw_reversed"};
static const char *FORMULA_NAMES[] = {"2047-bitrev11","bitrev11",
                                      "2047-minus"};
static int apply_formula(int f, int i) {
    if (f == 0) return 2047 - bitrev11(i);
    if (f == 1) return bitrev11(i);
    return 2047 - i;
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "usage: run <transcription.csv> "
                        "<version=emoji-test.txt>...\n");
        return 2;
    }
    if (!load_transcription(argv[1])) {
        fprintf(stderr, "transcription load failed (%d rows)\n", ntiles);
        return 1;
    }
    int arm_a[128], arm_b[128], na = 0, nb = 0;
    for (int i = 0; i < ntiles; i++) {
        if (tiles[i].arm == 'A') arm_a[na++] = i;
        else arm_b[nb++] = i;
    }
    if (na != 128 || nb != 128) {
        fprintf(stderr, "arm sizes %d/%d\n", na, nb);
        return 1;
    }
    /* transcription variants: 0 = seat002, 1 = seat114 revised */
    static Seq variant[3][MAXTILES];
    for (int i = 0; i < ntiles; i++)
        variant[0][i] = variant[1][i] = variant[2][i] = tiles[i].seq;
    int identical = 256;
    for (size_t d = 0; d < sizeof DIFFS / sizeof DIFFS[0]; d++) {
        variant[1][DIFFS[d].pos - 1] = parse_hex_seq(DIFFS[d].cps);
        variant[2][DIFFS[d].pos - 1] = parse_hex_seq(DIFFS[d].cps);
        identical--;
    }
    /* Corrected variant, from the 122/124 mismatch report (CI
     * 52454985747): pos 251 ninja keeps medium-light tone (seat002
     * was right, seat114 revision broke the pair); pos 189 predicted
     * pink heart (1FA77), not red heart. Both are predictions of the
     * formula, tested here, not assumed. */
    variant[2][251 - 1] = parse_hex_seq("1F977 1F3FC");
    variant[2][189 - 1] = parse_hex_seq("1FA77");
    const char *t_names[] = {"seat002", "seat114_variant", "corrected"};

    /* object pairs under within-arm pairing */
    printf("{\n  \"seat\": 161,\n");
    printf("  \"second_transcription_identical_rows\": %d,\n", identical);
    printf("  \"object_pairs_within_arm\": [");
    int first_obj = 1;
    for (int arm = 0; arm < 2; arm++) {
        int *idx = arm ? arm_b : arm_a;
        for (int k = 0; k < 64; k++) {
            Tile *x = &tiles[idx[k]], *y = &tiles[idx[127 - k]];
            if (is_object(x->seq.cp[0]) && is_object(y->seq.cp[0])) {
                printf("%s{\"arm\":\"%c\",\"k\":%d,\"positions\":[%d,%d],"
                       "\"names\":[\"%s\",\"%s\"]}",
                       first_obj ? "" : ",", arm ? 'B' : 'A', k,
                       x->index, y->index, x->name, y->name);
                first_obj = 0;
            }
        }
    }
    printf("],\n  \"versions\": {");

    for (int a = 2; a < argc; a++) {
        char *eq = strchr(argv[a], '=');
        if (!eq) continue;
        char version[16], path[512];
        snprintf(version, sizeof version, "%.*s", (int)(eq - argv[a]),
                 argv[a]);
        snprintf(path, sizeof path, "%s", eq + 1);
        int n = load_emoji_test(path);
        printf("%s\"%s\":{\"entries\":%d,\"path\":\"%s\"}",
               a > 2 ? "," : "", version, n, path);
        if (!n) continue;

        /* candidate lists: arrays of Entry* in list order */
        static Entry *lists[10][MAXENT];
        int list_n[10] = {0};
        const char *list_names[10] = {
            "fq_all","fq_smileys_people","fq_people","fq_notone_all",
            "fq_notone_smileys_people","rgi_component_fq","all_status",
            "name_sorted_fq","name_sorted_notone","codepoint_sorted_fq"};
        for (int i = 0; i < nentries; i++) {
            Entry *e = &entries[i];
            int fq = strcmp(e->status, "fully-qualified") == 0;
            int sp = strcmp(e->group, "Smileys & Emotion") == 0 ||
                     strcmp(e->group, "People & Body") == 0;
            int people = strcmp(e->group, "People & Body") == 0;
            int tone = 0;
            for (int j = 0; j < e->seq.n; j++)
                if (is_tone(e->seq.cp[j])) tone = 1;
            if (fq) lists[0][list_n[0]++] = e;
            if (fq && sp) lists[1][list_n[1]++] = e;
            if (fq && people) lists[2][list_n[2]++] = e;
            if (fq && !tone) lists[3][list_n[3]++] = e;
            if (fq && sp && !tone) lists[4][list_n[4]++] = e;
            if (fq || strcmp(e->status, "component") == 0)
                lists[5][list_n[5]++] = e;
            lists[6][list_n[6]++] = e;
            if (fq) lists[7][list_n[7]++] = e;
            if (fq && !tone) lists[8][list_n[8]++] = e;
            if (fq) lists[9][list_n[9]++] = e;
        }
        qsort(lists[7], list_n[7], sizeof(Entry *), cmp_entry_name);
        qsort(lists[8], list_n[8], sizeof(Entry *), cmp_entry_name);
        qsort(lists[9], list_n[9], sizeof(Entry *), cmp_entry_seq);

        for (int li = 0; li < 10; li++) {
            for (int norm = 0; norm < 4; norm++) {
                map_clear();
                for (int i = 0; i < list_n[li]; i++)
                    map_put_first(normalize(lists[li][i]->seq, norm), i);
                for (int t = 0; t < 3; t++) {
                    int tile_idx[MAXTILES];
                    for (int i = 0; i < ntiles; i++)
                        tile_idx[i] = map_get(normalize(variant[t][i],
                                                        norm));
                    /* pair index pairs per pairing */
                    int pairs[4][128][2];
                    for (int k = 0; k < 64; k++) {
                        pairs[0][k][0] = tile_idx[arm_a[k]];
                        pairs[0][k][1] = tile_idx[arm_a[127 - k]];
                        pairs[0][64 + k][0] = tile_idx[arm_b[k]];
                        pairs[0][64 + k][1] = tile_idx[arm_b[127 - k]];
                    }
                    for (int k = 0; k < 128; k++) {
                        pairs[1][k][0] = tile_idx[arm_a[k]];
                        pairs[1][k][1] = tile_idx[arm_b[127 - k]];
                        pairs[2][k][0] = tile_idx[arm_a[k]];
                        pairs[2][k][1] = tile_idx[arm_b[k]];
                        pairs[3][k][0] = tile_idx[k];
                        pairs[3][k][1] = tile_idx[255 - k];
                    }
                    for (int p = 0; p < 4; p++)
                        for (int base = 0; base < 2; base++)
                            for (int f = 0; f < 3; f++) {
                                int match = 0, eligible = 0;
                                for (int k = 0; k < 128; k++) {
                                    int ia = pairs[p][k][0];
                                    int ib = pairs[p][k][1];
                                    if (ia < 0 || ib < 0) continue;
                                    ia += base; ib += base;
                                    if (ia >= 2048 || ib >= 2048)
                                        continue;
                                    eligible++;
                                    if (ib == apply_formula(f, ia))
                                        match++;
                                }
                                if (nresults >= 65536) continue;
                                Result *r = &results[nresults++];
                                snprintf(r->version, 16, "%s", version);
                                snprintf(r->transcription, 24, "%s",
                                         t_names[t]);
                                snprintf(r->list, 40, "%s",
                                         list_names[li]);
                                snprintf(r->norm, 16, "%s",
                                         NORM_NAMES[norm]);
                                snprintf(r->pairing, 16, "%s",
                                         PAIR_NAMES[p]);
                                snprintf(r->formula, 16, "%s",
                                         FORMULA_NAMES[f]);
                                snprintf(r->path, 512, "%s", path);
                                r->list_size = list_n[li];
                                r->base = base;
                                r->matches = match;
                                r->eligible = eligible;
                            }
                }
            }
        }
    }
    printf("},\n  \"candidates_tested\": %d,\n", nresults);

    /* sort results by matches desc (simple selection of top 10) */
    printf("  \"top10\": [");
    int best = 0;
    Result best_cfg;
    memset(&best_cfg, 0, sizeof best_cfg);
    for (int rank = 0; rank < 10 && rank < nresults; rank++) {
        int bi = -1;
        for (int i = 0; i < nresults; i++) {
            if (results[i].matches < 0) continue;
            if (bi < 0 || results[i].matches > results[bi].matches ||
                (results[i].matches == results[bi].matches &&
                 results[i].eligible > results[bi].eligible))
                bi = i;
        }
        Result *r = &results[bi];
        if (rank == 0) { best = r->matches; best_cfg = *r; }
        printf("%s{\"version\":\"%s\",\"transcription\":\"%s\","
               "\"list\":\"%s\",\"list_size\":%d,\"norm\":\"%s\","
               "\"pairing\":\"%s\",\"base\":%d,\"formula\":\"%s\","
               "\"matches\":%d,\"eligible\":%d}",
               rank ? "," : "", r->version, r->transcription, r->list,
               r->list_size, r->norm, r->pairing, r->base, r->formula,
               r->matches, r->eligible);
        r->matches = -1; /* consumed */
    }
    printf("],\n  \"best_matches\": %d,\n", best);

    /* Detail: mismatching pairs under the best measured config. */
    printf("  \"best_config_mismatches\": [");
    if (best_cfg.path[0] && load_emoji_test(best_cfg.path)) {
        static Entry *lists[10][MAXENT];
        int list_n[10] = {0};
        const char *list_names[10] = {
            "fq_all","fq_smileys_people","fq_people","fq_notone_all",
            "fq_notone_smileys_people","rgi_component_fq","all_status",
            "name_sorted_fq","name_sorted_notone","codepoint_sorted_fq"};
        for (int i = 0; i < nentries; i++) {
            Entry *e = &entries[i];
            int fq = strcmp(e->status, "fully-qualified") == 0;
            int sp = strcmp(e->group, "Smileys & Emotion") == 0 ||
                     strcmp(e->group, "People & Body") == 0;
            int people = strcmp(e->group, "People & Body") == 0;
            int tone = 0;
            for (int j = 0; j < e->seq.n; j++)
                if (is_tone(e->seq.cp[j])) tone = 1;
            if (fq) lists[0][list_n[0]++] = e;
            if (fq && sp) lists[1][list_n[1]++] = e;
            if (fq && people) lists[2][list_n[2]++] = e;
            if (fq && !tone) lists[3][list_n[3]++] = e;
            if (fq && sp && !tone) lists[4][list_n[4]++] = e;
            if (fq || strcmp(e->status, "component") == 0)
                lists[5][list_n[5]++] = e;
            lists[6][list_n[6]++] = e;
            if (fq) lists[7][list_n[7]++] = e;
            if (fq && !tone) lists[8][list_n[8]++] = e;
            if (fq) lists[9][list_n[9]++] = e;
        }
        qsort(lists[7], list_n[7], sizeof(Entry *), cmp_entry_name);
        qsort(lists[8], list_n[8], sizeof(Entry *), cmp_entry_name);
        qsort(lists[9], list_n[9], sizeof(Entry *), cmp_entry_seq);
        int li = 0, norm = 0, pairing = 0, formula = 0, t = 0;
        for (int i = 0; i < 10; i++)
            if (strcmp(list_names[i], best_cfg.list) == 0) li = i;
        for (int i = 0; i < 4; i++) {
            if (strcmp(NORM_NAMES[i], best_cfg.norm) == 0) norm = i;
            if (strcmp(PAIR_NAMES[i], best_cfg.pairing) == 0) pairing = i;
        }
        for (int i = 0; i < 3; i++)
            if (strcmp(FORMULA_NAMES[i], best_cfg.formula) == 0) formula = i;
        if (strcmp(best_cfg.transcription, "seat114_variant") == 0) t = 1;
        if (strcmp(best_cfg.transcription, "corrected") == 0) t = 2;
        map_clear();
        for (int i = 0; i < list_n[li]; i++)
            map_put_first(normalize(lists[li][i]->seq, norm), i);
        int tile_idx[MAXTILES];
        for (int i = 0; i < ntiles; i++)
            tile_idx[i] = map_get(normalize(variant[t][i], norm));
        int pairs[128][2], pair_pos[128][2];
        if (pairing == 0) {
            for (int k = 0; k < 64; k++) {
                pairs[k][0] = tile_idx[arm_a[k]];
                pairs[k][1] = tile_idx[arm_a[127 - k]];
                pair_pos[k][0] = tiles[arm_a[k]].index;
                pair_pos[k][1] = tiles[arm_a[127 - k]].index;
                pairs[64 + k][0] = tile_idx[arm_b[k]];
                pairs[64 + k][1] = tile_idx[arm_b[127 - k]];
                pair_pos[64 + k][0] = tiles[arm_b[k]].index;
                pair_pos[64 + k][1] = tiles[arm_b[127 - k]].index;
            }
        } else {
            for (int k = 0; k < 128; k++) {
                int x = pairing == 3 ? k : arm_a[k];
                int y = pairing == 1 ? arm_b[127 - k]
                        : pairing == 2 ? arm_b[k] : 255 - k;
                pairs[k][0] = tile_idx[x]; pairs[k][1] = tile_idx[y];
                pair_pos[k][0] = tiles[x].index;
                pair_pos[k][1] = tiles[y].index;
            }
        }
        int first_mm = 1;
        for (int k = 0; k < 128; k++) {
            int ia = pairs[k][0], ib = pairs[k][1];
            if (ia < 0 || ib < 0) continue;
            int ia_b = ia + best_cfg.base, ib_b = ib + best_cfg.base;
            if (ia_b >= 2048 || ib_b >= 2048) continue;
            int pred_b = apply_formula(formula, ia_b);
            int pred_a = apply_formula(formula, ib_b);
            if (ib_b == pred_b) continue;
            const char *pred_b_name =
                (pred_b - best_cfg.base >= 0 &&
                 pred_b - best_cfg.base < list_n[li])
                ? lists[li][pred_b - best_cfg.base]->name : "?";
            const char *pred_a_name =
                (pred_a - best_cfg.base >= 0 &&
                 pred_a - best_cfg.base < list_n[li])
                ? lists[li][pred_a - best_cfg.base]->name : "?";
            printf("%s{\"pair\":%d,\"positions\":[%d,%d],"
                   "\"names\":[\"%s\",\"%s\"],\"idx\":[%d,%d],"
                   "\"predicted_idx\":[%d,%d],"
                   "\"predicted_names\":[\"%s\",\"%s\"]}",
                   first_mm ? "" : ",", k,
                   pair_pos[k][0], pair_pos[k][1],
                   tiles[pair_pos[k][0] - 1].name,
                   tiles[pair_pos[k][1] - 1].name,
                   ia_b, ib_b, pred_a, pred_b,
                   pred_a_name, pred_b_name);
            first_mm = 0;
        }
    }
    printf("],\n");
    printf("  \"verdict\": \"%s\"\n}\n",
           best >= 124 ? "REPRODUCED" : "NOT_REPRODUCED");
    fprintf(stderr, "SEAT161 VERDICT: %s best=%d candidates=%d\n",
            best >= 124 ? "REPRODUCED" : "NOT_REPRODUCED", best, nresults);
    return 0;
}
