/* mdec.c: a picture, from the disc's codes to colours, as the console made it.
 *
 * On the console the processor unpacked the codes and the picture chip did the rest. A picture is made
 * of blocks of 16 x 16 points, from the top down and then to the right. Each has six squares of 8 x 8:
 * two of colour, at half the size, and four of light. A square is a first number and then pairs, how
 * many zeros and what follows them, in the variable-length codes of MPEG-1.
 *
 * All sums are whole numbers with the chip's own widths and roundings, so the result is the chip's
 * picture at 24 bits. One colour covers its 2 x 2 points, as there. */
#include <string.h>

#include "film.h"

/* ---- the codes ------------------------------------------------------------------ */
/* {code, bits without the sign} of each pair, level after level for 0 zeros, then for 1 and so on */
static const uint8_t many[32] = { 40, 18, 5, 4, 3, 3, 3, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
                                  1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const uint8_t codes[111][2] = {
    { 0x03, 2 }, { 0x04, 4 }, { 0x05, 5 }, { 0x06, 7 }, { 0x26, 8 }, { 0x21, 8 }, { 0x0a, 10 }, { 0x1d, 12 },
    { 0x18, 12 }, { 0x13, 12 }, { 0x10, 12 }, { 0x1a, 13 }, { 0x19, 13 }, { 0x18, 13 }, { 0x17, 13 }, { 0x1f, 14 },
    { 0x1e, 14 }, { 0x1d, 14 }, { 0x1c, 14 }, { 0x1b, 14 }, { 0x1a, 14 }, { 0x19, 14 }, { 0x18, 14 }, { 0x17, 14 },
    { 0x16, 14 }, { 0x15, 14 }, { 0x14, 14 }, { 0x13, 14 }, { 0x12, 14 }, { 0x11, 14 }, { 0x10, 14 }, { 0x18, 15 },
    { 0x17, 15 }, { 0x16, 15 }, { 0x15, 15 }, { 0x14, 15 }, { 0x13, 15 }, { 0x12, 15 }, { 0x11, 15 }, { 0x10, 15 },
    { 0x03, 3 }, { 0x06, 6 }, { 0x25, 8 }, { 0x0c, 10 }, { 0x1b, 12 }, { 0x16, 13 }, { 0x15, 13 }, { 0x1f, 15 },
    { 0x1e, 15 }, { 0x1d, 15 }, { 0x1c, 15 }, { 0x1b, 15 }, { 0x1a, 15 }, { 0x19, 15 }, { 0x13, 16 }, { 0x12, 16 },
    { 0x11, 16 }, { 0x10, 16 },
    { 0x05, 4 }, { 0x04, 7 }, { 0x0b, 10 }, { 0x14, 12 }, { 0x14, 13 },
    { 0x07, 5 }, { 0x24, 8 }, { 0x1c, 12 }, { 0x13, 13 },
    { 0x06, 5 }, { 0x0f, 10 }, { 0x12, 12 },
    { 0x07, 6 }, { 0x09, 10 }, { 0x12, 13 },
    { 0x05, 6 }, { 0x1e, 12 }, { 0x14, 16 },
    { 0x04, 6 }, { 0x15, 12 }, { 0x07, 7 }, { 0x11, 12 }, { 0x05, 7 }, { 0x11, 13 }, { 0x27, 8 }, { 0x10, 13 },
    { 0x23, 8 }, { 0x1a, 16 }, { 0x22, 8 }, { 0x19, 16 }, { 0x20, 8 }, { 0x18, 16 }, { 0x0e, 10 }, { 0x17, 16 },
    { 0x0d, 10 }, { 0x16, 16 }, { 0x08, 10 }, { 0x15, 16 },
    { 0x1f, 12 }, { 0x1a, 12 }, { 0x19, 12 }, { 0x17, 12 }, { 0x16, 12 }, { 0x1f, 13 }, { 0x1e, 13 }, { 0x1d, 13 },
    { 0x1c, 13 }, { 0x1b, 13 }, { 0x1f, 16 }, { 0x1e, 16 }, { 0x1d, 16 }, { 0x1c, 16 }, { 0x1b, 16 }
};

/* A code of up to 9 bits with its sign is found by the next 9 bits. The longer ones all begin with
 * six zeros: they are found by the 11 bits behind those. bits 0: no such code */
typedef struct code { uint8_t bits, zeros; int8_t level; uint8_t what; } code;
enum { PAIR, END, PLAIN };                       /* PLAIN: six bits of zeros and ten of level follow */
static code quick[512], slow[2048];

static const uint8_t order[64] = {               /* where in the square a code's number goes */
     0,  1,  8, 16,  9,  2,  3, 10, 17, 24, 32, 25, 18, 11,  4,  5,
    12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13,  6,  7, 14, 21, 28,
    35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51,
    58, 59, 52, 45, 38, 31, 39, 46, 53, 60, 61, 54, 47, 55, 62, 63
};
/* how coarse each number is, in the codes' order: MPEG-1's table, with 2 for the first. The console's
 * library gives the chip this one for light and colour alike. */
static const uint8_t coarse[64] = {
     2, 16, 16, 19, 16, 19, 22, 22, 22, 22, 22, 22, 26, 24, 26, 27,
    27, 27, 26, 26, 26, 26, 27, 27, 27, 29, 29, 29, 34, 34, 34, 29,
    29, 29, 27, 27, 29, 29, 32, 32, 34, 34, 37, 38, 37, 35, 35, 34,
    35, 38, 38, 40, 40, 40, 48, 48, 46, 46, 56, 56, 58, 69, 69, 83
};
static int16_t wave[8][8];                       /* [which wave][place], as the chip keeps it: 13 bits */

static void put(code *table, int size_bits, int skip, unsigned bits, int n, code c)
{
    int free_bits = size_bits + skip - n;
    unsigned at = (bits << free_bits) & ((1u << size_bits) - 1), i;
    for (i = 0; i < 1u << free_bits; i++)
        table[at + i] = c;
}

void mdec_init(void)
{
    /* half a wave at 16 places, in 1/32768: the library's table for the chip */
    static const int16_t part[8] = { 0x5A82, 0x7D8A, 0x7641, 0x6A6D, 0x5A82, 0x471C, 0x30FB, 0x18F8 };
    static int ready;
    int zeros, level, k = 0, u, x;
    if (ready)
        return;
    ready = 1;
    for (zeros = 0; zeros < 32; zeros++)
        for (level = 1; level <= many[zeros]; level++, k++) {
            int sign, n = codes[k][1] + 1;
            for (sign = 0; sign < 2; sign++) {
                code c;
                c.bits = (uint8_t)n;
                c.zeros = (uint8_t)zeros;
                c.level = (int8_t)(sign ? -level : level);
                c.what = PAIR;
                if (n <= 9)
                    put(quick, 9, 0, (unsigned)codes[k][0] << 1 | (unsigned)sign, n, c);
                else
                    put(slow, 11, 6, (unsigned)codes[k][0] << 1 | (unsigned)sign, n, c);
            }
        }
    {
        code end = { 2, 0, 0, END }, plain = { 6, 0, 0, PLAIN };
        put(quick, 9, 0, 2, 2, end);
        put(quick, 9, 0, 1, 6, plain);
    }
    for (u = 0; u < 8; u++)
        for (x = 0; x < 8; x++) {
            /* cos((2x + 1) u * 1/16 of half a turn), by its place in the first quarter */
            int a = (2 * x + 1) * u % 32, v;
            if (a > 16)
                a = 32 - a;
            v = a == 8 ? 0 : a < 8 ? part[a] : -part[16 - a];
            if (u == 0)
                v = part[0];
            /* the chip drops the lowest three bits */
            wave[u][x] = (int16_t)(v >> 3);
        }
}

/* ---- the bits: 16-bit words, low byte first, each from its highest bit down ------------- */
typedef struct bits {
    const uint8_t *p, *end;
    uint64_t now;                                /* the next bits, from the top */
    int n;                                       /* how many of them are real */
} bits;

static void fill(bits *b)
{
    while (b->n <= 48) {
        uint64_t w = 0;
        if (b->end - b->p >= 2)
            w = (uint64_t)(b->p[0] | b->p[1] << 8);
        b->p += 2;                               /* past the end come zeros, and picture says so */
        b->now |= w << (48 - b->n);
        b->n += 16;
    }
}
static unsigned peek(const bits *b, int n) { return (unsigned)(b->now >> (64 - n)); }
static void drop(bits *b, int n) { b->now <<= n; b->n -= n; }
static int signed10(unsigned v) { return (int)(v ^ 0x200) - 0x200; }

/* ---- a square ------------------------------------------------------------------------- */
/* what the chip makes of a code's number: 1/16ths, a little nearer to 0 than it says */
static int16_t weigh(int v, int by, int shift)
{
    int r = ((v * by) >> shift) * 16 + (v ? v < 0 ? 8 : -8 : 0);
    return (int16_t)(r < -0x4000 ? -0x4000 : r > 0x3FFF ? 0x3FFF : r);
}

/* A square's numbers into s, by row; the columns that hold one are marked in the result. -1: damaged */
static int unpack(bits *b, int scale, int16_t s[64])
{
    int at = 0, columns = 0, v;
    memset(s, 0, 64 * sizeof s[0]);
    fill(b);
    v = signed10(peek(b, 10));
    drop(b, 10);
    if (v) {
        s[0] = weigh(v, coarse[0], 0);
        columns = 1;
    }
    for (;;) {
        const code *c;
        int zeros, level, place;
        fill(b);
        c = b->now >> 58 ? &quick[peek(b, 9)] : &slow[peek(b, 17)];
        if (!c->bits)
            return -1;
        drop(b, c->bits);
        if (c->what == END)
            return columns;
        zeros = c->zeros;
        level = c->level;
        if (c->what == PLAIN) {
            zeros = (int)peek(b, 6);
            drop(b, 6);
            level = signed10(peek(b, 10));
            drop(b, 10);
        }
        at += zeros + 1;
        if (at > 63)
            return -1;
        place = order[at];
        s[place] = weigh(level, coarse[at] * scale, 3);
        columns |= 1 << (place & 7);
    }
}

/* a sum of the chip's: nine bits of it are kept, then it is held to eight */
static int narrow(int v)
{
    v = ((v & 0x1FF) ^ 0x100) - 0x100;
    return v < -128 ? -128 : v > 127 ? 127 : v;
}

/* waves to points: down the columns, then along the rows */
static void points(const int16_t s[64], int columns, int8_t *out)
{
    int32_t mid[8][8];                           /* [row][column] */
    int u, v, x, y;
    for (u = 0; u < 8; u++) {
        if (!(columns >> u & 1))
            continue;
        for (y = 0; y < 8; y++) {
            int32_t sum = 0x4000;
            for (v = 0; v < 8; v++)
                sum += s[v * 8 + u] * wave[v][y];
            mid[y][u] = sum >> 15;
        }
    }
    for (y = 0; y < 8; y++) {
        int32_t sum[8];
        for (x = 0; x < 8; x++)
            sum[x] = 0x4000;
        for (u = 0; u < 8; u++) {
            int32_t m;
            if (!(columns >> u & 1))
                continue;
            m = mid[y][u];
            for (x = 0; x < 8; x++)
                sum[x] += m * wave[u][x];
        }
        for (x = 0; x < 8; x++)
            out[y * 8 + x] = (int8_t)narrow(sum[x] >> 15);
    }
}

/* ---- a picture ------------------------------------------------------------------------- */
/* six squares to 16 x 16 points of colour */
static void colours(int8_t sq[6][64], uint8_t *out, int stride)
{
    int cx, cy, i;
    for (cy = 0; cy < 8; cy++)
        for (cx = 0; cx < 8; cx++) {
            int cr = sq[0][cy * 8 + cx], cb = sq[1][cy * 8 + cx];
            int r = (359 * cr + 128) >> 8;
            /* the chip adds up green from two parts it has already cut short */
            int g = (((-88 * cb) & ~31) + ((-183 * cr) & ~7) + 128) >> 8;
            int b = (454 * cb + 128) >> 8;
            const int8_t *light = sq[2 + (cy >> 2) * 2 + (cx >> 2)] + (cy & 3) * 16 + (cx & 3) * 2;
            for (i = 0; i < 4; i++) {
                int l = light[(i >> 1) * 8 + (i & 1)];
                uint8_t *to = out + (cy * 2 + (i >> 1)) * stride + (cx * 2 + (i & 1)) * 4;
                to[0] = (uint8_t)(narrow(l + r) + 128);
                to[1] = (uint8_t)(narrow(l + g) + 128);
                to[2] = (uint8_t)(narrow(l + b) + 128);
                to[3] = 255;
            }
        }
}

int mdec_picture(const uint8_t *data, size_t size, int w, int h, uint8_t *rgba)
{
    bits b;
    int scale, version, x, y, k;
    if (size < 8 || w <= 0 || h <= 0 || (w | h) & 15 || data[2] != 0 || data[3] != 0x38)
        return 0;
    scale = data[4] | data[5] << 8;
    version = data[6] | data[7] << 8;
    /* version 3 packs a square's first number in another way; no film of the game is one */
    if (version < 1 || version > 2 || scale < 1 || scale > 63)
        return 0;
    b.p = data + 8;
    b.end = data + size;
    b.now = 0;
    b.n = 0;
    for (x = 0; x < w; x += 16)
        for (y = 0; y < h; y += 16) {
            int8_t sq[6][64];
            for (k = 0; k < 6; k++) {
                int16_t s[64];
                int columns = unpack(&b, scale, s);
                if (columns < 0)
                    return 0;
                points(s, columns, sq[k]);
            }
            colours(sq, rgba + ((size_t)y * (size_t)w + (size_t)x) * 4, w * 4);
        }
    /* the end's own mark, and nothing taken from behind the data */
    fill(&b);
    return b.p - b.n / 8 <= b.end && peek(&b, 10) == 0x1FF;
}
