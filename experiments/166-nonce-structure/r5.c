/* Seat 166 R5: pos189 red-vs-pink grey-distribution test (C only).
 * Frozen decision rule (report r5-pos189-adversarial.md, written
 * before this instrument runs in CI):
 *   Synthetic bands over red RGB R[200,255] G[0,80] B[30,90] and
 *   pink RGB R[240,255] G[130,190] B[160,210], under Rec601,
 *   Rec709, average and lightness conversions, separate with a
 *   gap approx [133,156]. Rule on disc median grey m:
 *     m < 135  -> RED
 *     m > 155  -> PINK
 *     else     -> INCONCLUSIVE
 *   (HSV-value conversion excluded: it predicts near-white for
 *   both, already excluded by any medium-grey observation.)
 * Also prints full percentile profile of pos189 and reference
 * hearts, and the synthetic band table, so the verdict is
 * auditable. No formula/transcription input is used.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <zlib.h>

static uint8_t *img;
static int W, H, channels;
static uint32_t be32(const uint8_t *p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8) | p[3];
}
static int paeth(int a, int b, int c) {
    int p = a + b - c, pa = abs(p - a), pb = abs(p - b), pc = abs(p - c);
    return pa <= pb && pa <= pc ? a : pb <= pc ? b : c;
}
static int load_png(const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f) return 0;
    fseek(f, 0, SEEK_END); long size = ftell(f); fseek(f, 0, SEEK_SET);
    if (size <= 0) { fclose(f); return 0; }
    uint8_t *data = malloc((size_t)size);
    if (!data || fread(data, 1, (size_t)size, f) != (size_t)size) return 0;
    fclose(f);
    if (memcmp(data, "\x89PNG\r\n\x1a\n", 8)) return 0;
    uint8_t *idat = malloc((size_t)size);
    if (!idat) return 0;
    size_t idat_len = 0; int bitdepth = 0, colortype = 0;
    for (long off = 8; off + 12 <= size;) {
        uint32_t len = be32(data + off);
        const uint8_t *type = data + off + 4, *chunk = data + off + 8;
        if (off + 12 + (long)len > size) return 0;
        if (!memcmp(type, "IHDR", 4)) {
            W = (int)be32(chunk); H = (int)be32(chunk + 4);
            bitdepth = chunk[8]; colortype = chunk[9];
        } else if (!memcmp(type, "IDAT", 4)) {
            memcpy(idat + idat_len, chunk, len); idat_len += len;
        } else if (!memcmp(type, "IEND", 4)) break;
        off += 12 + (long)len;
    }
    if (bitdepth != 8 || W <= 0 || H <= 0) return 0;
    channels = colortype == 6 ? 4 : colortype == 2 ? 3 :
               colortype == 0 ? 1 : 0;
    if (!channels) return 0;
    size_t stride = (size_t)W * (size_t)channels;
    uint8_t *raw = malloc((stride + 1) * (size_t)H);
    if (!raw) return 0;
    uLongf raw_len = (uLongf)((stride + 1) * (size_t)H);
    if (uncompress(raw, &raw_len, idat, idat_len) != Z_OK) return 0;
    img = malloc(stride * (size_t)H);
    if (!img) return 0;
    for (int y = 0; y < H; y++) {
        uint8_t *row = raw + (size_t)y * (stride + 1);
        int filter = row[0];
        uint8_t *out = img + (size_t)y * stride;
        uint8_t *prev = y ? img + (size_t)(y - 1) * stride : NULL;
        for (size_t i = 0; i < stride; i++) {
            int a = i >= (size_t)channels ? out[i - channels] : 0;
            int b = prev ? prev[i] : 0;
            int c = prev && i >= (size_t)channels ? prev[i - channels] : 0;
            int v = row[1 + i];
            switch (filter) {
                case 0: break;
                case 1: v += a; break;
                case 2: v += b; break;
                case 3: v += (a + b) / 2; break;
                case 4: v += paeth(a, b, c); break;
                default: return 0;
            }
            out[i] = (uint8_t)(v & 0xff);
        }
    }
    free(data); free(idat); free(raw);
    return 1;
}
static int cmp_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}
static int measure(const char *name, int cx, int cy, int radius) {
    static int vals[16384];
    int n = 0; long sum = 0;
    for (int y = cy - radius; y <= cy + radius; y++)
        for (int x = cx - radius; x <= cx + radius; x++) {
            int dx = x - cx, dy = y - cy;
            if (dx * dx + dy * dy > radius * radius) continue;
            if (x < 0 || y < 0 || x >= W || y >= H) continue;
            int g = img[((size_t)y * W + x) * channels];
            if (g > 245) continue; /* background */
            if (n < 16384) vals[n++] = g;
            sum += g;
        }
    qsort(vals, (size_t)n, sizeof(int), cmp_int);
    int med = n ? vals[n / 2] : -1;
    printf("    {\"tile\":\"%s\",\"centre\":[%d,%d],\"r\":%d,\"pixels\":%d,"
           "\"p10\":%d,\"p25\":%d,\"median\":%d,\"p75\":%d,\"p90\":%d,"
           "\"mean\":%.1f}",
           name, cx, cy, radius, n,
           n ? vals[n / 10] : -1, n ? vals[n / 4] : -1, med,
           n ? vals[3 * n / 4] : -1, n ? vals[9 * n / 10] : -1,
           n ? (double)sum / n : -1.0);
    return med;
}
/* synthetic grey bands */
static double conv(int kind, int r, int g, int b) {
    switch (kind) {
        case 0: return 0.299 * r + 0.587 * g + 0.114 * b;   /* Rec601 */
        case 1: return 0.2126 * r + 0.7152 * g + 0.0722 * b; /* Rec709 */
        case 2: return (r + g + b) / 3.0;                    /* average */
        default: { int mx = r > g ? (r > b ? r : b) : (g > b ? g : b);
                   int mn = r < g ? (r < b ? r : b) : (g < b ? g : b);
                   return (mx + mn) / 2.0; }                 /* lightness */
    }
}
static void band(const char *name, int r0, int r1, int g0, int g1,
                 int b0, int b1) {
    static const char *cn[4] = {"rec601", "rec709", "average", "lightness"};
    for (int k = 0; k < 4; k++) {
        double lo = 1e9, hi = -1e9;
        for (int r = r0; r <= r1; r += 5)
            for (int g = g0; g <= g1; g += 5)
                for (int b = b0; b <= b1; b += 5) {
                    double v = conv(k, r, g, b);
                    if (v < lo) lo = v;
                    if (v > hi) hi = v;
                }
        printf("    {\"synthetic\":\"%s\",\"conversion\":\"%s\","
               "\"grey_lo\":%.0f,\"grey_hi\":%.0f},\n", name, cn[k], lo, hi);
    }
}
int main(int argc, char **argv) {
    const char *path = "assets/puzzle.png";
    if (argc > 1 && strstr(argv[1], ".png")) path = argv[1];
    if (!load_png(path)) { fprintf(stderr, "png load fail\n"); return 1; }
    printf("{\n  \"seat\":166,\"track\":\"R5-pos189\",\"image\":[%d,%d],\n"
           "  \"synthetic_bands\":[\n", W, H);
    band("red_heart_rgb", 200, 255, 0, 80, 30, 90);
    band("pink_heart_rgb", 240, 255, 130, 190, 160, 210);
    printf("    {\"synthetic\":\"rule\",\"red_below\":135,"
           "\"pink_above\":155}\n  ],\n  \"tiles\":[\n");
    int med = measure("pos189_plain_heart", 1085, 233, 24); printf(",\n");
    measure("pos189_r16", 1085, 233, 16); printf(",\n");
    measure("pos189_r32", 1085, 233, 32); printf(",\n");
    measure("pos226_black_ref", 1157, 176, 24); printf(",\n");
    measure("pos95_mending_ref", 1001, 1587, 24); printf(",\n");
    measure("pos194_growing_ref", 1812, 946, 24); printf(",\n");
    measure("pos250_ribbon_ref", 1683, 1616, 24); printf("\n  ],\n");
    const char *verdict = med < 0 ? "ERROR" :
                          med < 135 ? "RED" :
                          med > 155 ? "PINK" : "INCONCLUSIVE";
    printf("  \"pos189_median\":%d,\"verdict\":\"%s\"\n}\n", med, verdict);
    fprintf(stderr, "R5 pos189 median=%d verdict=%s\n", med, verdict);
    return 0;
}
