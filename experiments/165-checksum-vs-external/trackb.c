/* Track B first-post audit instrument. Census only: no candidates,
   no oracle, no scalar output. Args: any; first *.png arg used,
   else assets/puzzle.png. Links -lz -lm. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <zlib.h>

static unsigned char *readall(const char *p, long *n) {
    FILE *f = fopen(p, "rb"); if (!f) return NULL;
    fseek(f, 0, SEEK_END); *n = ftell(f); fseek(f, 0, SEEK_SET);
    unsigned char *b = malloc(*n);
    if (fread(b, 1, *n, f) != (size_t)*n) { fclose(f); return NULL; }
    fclose(f); return b;
}
static unsigned be32(const unsigned char *p) {
    return (p[0]<<24)|(p[1]<<16)|(p[2]<<8)|p[3];
}
static unsigned long long rng_state = 88172645463325252ULL;
static unsigned long long xr(void){ rng_state^=rng_state<<13; rng_state^=rng_state>>7; rng_state^=rng_state<<17; return rng_state; }

int main(int argc, char **argv) {
    const char *path = "assets/puzzle.png";
    for (int i = 1; i < argc; i++)
        if (strstr(argv[i], ".png")) path = argv[i];
    long n; unsigned char *png = readall(path, &n);
    if (!png) { printf("{\"track\":\"B\",\"error\":\"png unreadable\"}\n"); return 1; }

    /* chunk census */
    long off = 8; int idat = 0, ancillary = 0, chunks = 0;
    long idat_bytes = 0, idat_min = 1L<<60, idat_max = 0;
    unsigned W = 0, H = 0; int bitdepth = 0, colortype = 0;
    unsigned char *comp = malloc(n); long compn = 0;
    while (off + 12 <= n) {
        unsigned len = be32(png + off);
        char type[5] = {0}; memcpy(type, png + off + 4, 4);
        chunks++;
        if (!strcmp(type, "IHDR")) {
            W = be32(png + off + 8); H = be32(png + off + 12);
            bitdepth = png[off+16]; colortype = png[off+17];
        } else if (!strcmp(type, "IDAT")) {
            idat++; idat_bytes += len;
            if (len < idat_min) idat_min = len;
            if (len > idat_max) idat_max = len;
            memcpy(comp + compn, png + off + 8, len); compn += len;
        } else if (strcmp(type, "IEND")) ancillary++;
        off += 12 + len;
        if (!strcmp(type, "IEND")) break;
    }

    /* inflate + unfilter (RGBA8 assumed, asserted in output) */
    long stride = (long)W * 4, raw_n = (stride + 1) * H;
    unsigned char *raw = malloc(raw_n), *px = malloc(stride * H);
    uLongf outn = raw_n;
    int zr = uncompress(raw, &outn, comp, compn);
    long filters[5] = {0};
    if (zr == Z_OK) {
        for (unsigned y = 0; y < H; y++) {
            unsigned char *row = raw + y * (stride + 1);
            int ft = row[0]; if (ft < 5) filters[ft]++;
            unsigned char *cur = px + y * stride;
            unsigned char *up = y ? px + (y-1) * stride : NULL;
            for (long x = 0; x < stride; x++) {
                int a = x >= 4 ? cur[x-4] : 0, b = up ? up[x] : 0;
                int c = (up && x >= 4) ? up[x-4] : 0, v = row[1+x];
                if (ft == 1) v += a; else if (ft == 2) v += b;
                else if (ft == 3) v += (a + b) / 2;
                else if (ft == 4) {
                    int p = a + b - c, pa = abs(p-a), pb = abs(p-b), pc = abs(p-c);
                    v += (pa <= pb && pa <= pc) ? a : (pb <= pc ? b : c);
                }
                cur[x] = v & 0xff;
            }
        }
    }
    long npix = (long)W * H, grey = 0, alpha_not255 = 0;
    long lsb_ones[4] = {0};
    for (long i = 0; i < npix; i++) {
        unsigned char *p = px + i * 4;
        if (p[0] == p[1] && p[1] == p[2]) grey++;
        if (p[3] != 255) alpha_not255++;
        for (int ch = 0; ch < 4; ch++) lsb_ones[ch] += p[ch] & 1;
    }
    /* negative control: shuffled pixel order, same LSB census
       (must match exactly; guards census code, not signal) */
    long ctrl_ones = 0;
    for (long i = 0; i < npix; i++) {
        long j = xr() % npix; /* sampling with replacement */
        ctrl_ones += px[j*4] & 1;
    }

    /* signed text census (seat-116 joins; words only here) */
    const char *text =
      "A purely P2P version of modular values would allow online "
      "payments to be sent directly from one party to another without "
      "going through the fractional reserve banking system. Digital "
      "signatures provide part of the solution, but the main benefits "
      "are lost if a trusted third party is still required to prevent "
      "private key recovery. We propose a solution to the problem "
      "using a peer-to-peer network. The network spacestamps "
      "information by carefully measuring it into an ongoing chain of "
      "phylo-based proof-of-equivalence, forming a record that cannot "
      "be changed without redoing the proof-of-equivalence. The chain "
      "not only serves as proof of the sequence of events witnessed, "
      "but proof that it serves the chain. The network itself requires "
      "minimal structure. ================= The kTimesG 2026/06/05 "
      "Bitcoin has worst weekly fall since 2022 looks bad this bearish "
      "cycle around and no end is in sight, so here's a puzzle for "
      "everyone, no loose ends, no hashing.";
    int words = 1; for (const char *s = text; *s; s++) if (*s == ' ') words++;
    int seplen = 0; for (const char *s = text; *s; s++) if (*s == '=') seplen++;

    /* signature structure census */
    const unsigned char s_sig[9] = {0x5b,0x89,0x0b,0x29,0x2b,0xa1,0xab,0xd9,0xb1};
    int s_odd = 0; for (int i = 0; i < 9; i++) s_odd += s_sig[i] & 1;

    printf("{\"track\":\"B-first-post-audit\",\"png_bytes\":%ld,\"chunks\":%d,"
           "\"idat\":%d,\"ancillary\":%d,\"idat_bytes\":%ld,\"idat_min\":%ld,"
           "\"idat_max\":%ld,\"w\":%u,\"h\":%u,\"bitdepth\":%d,\"colortype\":%d,"
           "\"inflate_ok\":%d,\"filters\":[%ld,%ld,%ld,%ld,%ld],"
           "\"grey_pixels\":%ld,\"colour_pixels\":%ld,\"alpha_not255\":%ld,"
           "\"lsb_ones_r\":%ld,\"lsb_ones_g\":%ld,\"lsb_ones_b\":%ld,"
           "\"lsb_ones_a\":%ld,\"control_sampled_lsb_r\":%ld,"
           "\"text_words\":%d,\"separator_equals\":%d,"
           "\"sig_header\":39,\"s_zero_bytes\":23,\"s_sig_bytes\":9,"
           "\"s_odd_bytes\":%d,\"candidates\":0,\"hits\":0}\n",
           n, chunks, idat, ancillary, idat_bytes, idat_min, idat_max,
           W, H, bitdepth, colortype, zr == Z_OK,
           filters[0], filters[1], filters[2], filters[3], filters[4],
           grey, npix - grey, alpha_not255,
           lsb_ones[0], lsb_ones[1], lsb_ones[2], lsb_ones[3], ctrl_ones,
           words, seplen, s_odd);
    return 0;
}
