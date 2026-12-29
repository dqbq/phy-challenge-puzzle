/* Seat 163: pos189 blind gate — grey-level measurement (C only).
 * Decodes assets/puzzle.png (zlib inflate + PNG unfilter), measures
 * median grey in a disc around each known heart tile centre
 * (centres from visual grounding, 2026-12-29). Pink heart renders
 * light grey, red heart medium-dark, black heart near-black in a
 * grayscale rendering; the measurement is reported, identity is
 * decided by blind reviewers + this evidence together.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <zlib.h>

static uint8_t *img;
static int W, H, channels;

static uint32_t be32(const uint8_t *p) {
    return (p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3];
}
static int paeth(int a, int b, int c) {
    int p = a + b - c, pa = abs(p - a), pb = abs(p - b), pc = abs(p - c);
    return pa <= pb && pa <= pc ? a : pb <= pc ? b : c;
}
static int load_png(const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f) return 0;
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    uint8_t *data = malloc(size);
    if (fread(data, 1, size, f) != (size_t)size) return 0;
    fclose(f);
    if (memcmp(data, "\x89PNG\r\n\x1a\n", 8)) return 0;
    uint8_t *idat = malloc(size);
    size_t idat_len = 0;
    int bitdepth = 0, colortype = 0;
    for (long off = 8; off + 12 <= size;) {
        uint32_t len = be32(data + off);
        const uint8_t *type = data + off + 4;
        const uint8_t *chunk = data + off + 8;
        if (!memcmp(type, "IHDR", 4)) {
            W = be32(chunk); H = be32(chunk + 4);
            bitdepth = chunk[8]; colortype = chunk[9];
        } else if (!memcmp(type, "IDAT", 4)) {
            memcpy(idat + idat_len, chunk, len);
            idat_len += len;
        } else if (!memcmp(type, "IEND", 4)) break;
        off += 12 + len;
    }
    if (bitdepth != 8) return 0;
    channels = colortype == 6 ? 4 : colortype == 2 ? 3 :
               colortype == 0 ? 1 : 0;
    if (!channels) return 0;
    size_t stride = (size_t)W * channels;
    uint8_t *raw = malloc((stride + 1) * H);
    uLongf raw_len = (stride + 1) * H;
    if (uncompress(raw, &raw_len, idat, idat_len) != Z_OK) return 0;
    img = malloc(stride * H);
    for (int y = 0; y < H; y++) {
        uint8_t *row = raw + y * (stride + 1);
        int filter = row[0];
        uint8_t *out = img + y * stride;
        uint8_t *prev = y ? img + (y - 1) * stride : NULL;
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
            out[i] = v & 0xff;
        }
    }
    return 1;
}
static int cmp_int(const void *a, const void *b) {
    return *(const int *)a - *(const int *)b;
}
static void measure(const char *name, int cx, int cy) {
    int vals[8192], n = 0;
    long sum = 0;
    for (int y = cy - 24; y <= cy + 24; y++)
        for (int x = cx - 24; x <= cx + 24; x++) {
            int dx = x - cx, dy = y - cy;
            if (dx * dx + dy * dy > 24 * 24) continue;
            if (x < 0 || y < 0 || x >= W || y >= H) continue;
            int g = img[(y * W + x) * channels];
            if (g > 245) continue; /* background */
            if (n < 8192) vals[n++] = g;
            sum += g;
        }
    qsort(vals, n, sizeof(int), cmp_int);
    printf("    {\"tile\":\"%s\",\"centre\":[%d,%d],\"pixels\":%d,"
           "\"median_grey\":%d,\"mean_grey\":%.1f,\"p25\":%d,\"p75\":%d}",
           name, cx, cy, n, n ? vals[n / 2] : -1,
           n ? (double)sum / n : -1, n ? vals[n / 4] : -1,
           n ? vals[3 * n / 4] : -1);
}
int main(int argc, char **argv) {
    const char *path = argc > 1 ? argv[1] : "assets/puzzle.png";
    /* CI passes transcription first; image path is fixed in repo */
    if (strstr(path, ".csv")) path = "assets/puzzle.png";
    if (!load_png(path)) { fprintf(stderr, "png load fail\n"); return 1; }
    printf("{\n  \"seat\": 163,\n  \"image\": [%d,%d],\n  \"hearts\": [\n", W, H);
    measure("pos189_plain_heart", 1085, 233); printf(",\n");
    measure("pos226_black_heart_ref", 1157, 176); printf(",\n");
    measure("pos95_mending_heart_ref", 1001, 1587); printf(",\n");
    measure("pos250_ribbon_heart_ref", 1683, 1616); printf(",\n");
    measure("pos194_growing_heart_ref", 1812, 946); printf("\n");
    printf("  ]\n}\n");
    fprintf(stderr, "SEAT163 grey measurement done %dx%d\n", W, H);
    return 0;
}
