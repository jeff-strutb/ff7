/* xa.c: a sector of sound, as the console's drive made it.
 *
 * 18 groups of 128 bytes: 16 of heads, then 28 rows of 4 bytes, a row with a 4-bit step for each of
 * eight parts, left and right by turns. The drive makes 37,800 frames a second of them, seven out of
 * every six for the 44,100 it puts out, and then sets the volume of each side.
 *
 * Some films' sound was recorded with emphasis: its treble was raised, and is lowered here again. */
#include <string.h>

#include "film.h"

/* The drive's filter: seven places between two frames, 29 frames wide. The first column belongs to
 * the newest frame. */
static const int16_t between[7][29] = {
    { 0, 0, 0, 0, 0, -0x2, 0xA, -0x22, 0x41, -0x54, 0x34, 0x9, -0x10A, 0x400, -0xA78, 0x234C, 0x6794,
      -0x1780, 0xBCD, -0x623, 0x350, -0x16D, 0x6B, 0xA, -0x10, 0x11, -0x8, 0x3, -0x1 },
    { 0, 0, 0, -0x2, 0, 0x3, -0x13, 0x3C, -0x4B, 0xA2, -0xE3, 0x132, -0x43, -0x267, 0xC9D, 0x74BB, -0x11B4,
      0x9B8, -0x5BF, 0x372, -0x1A8, 0xA6, -0x1B, 0x5, 0x6, -0x8, 0x3, -0x1, 0 },
    { 0, 0, -0x1, 0x3, -0x2, -0x5, 0x1F, -0x4A, 0xB3, -0x192, 0x2B1, -0x39E, 0x4F8, -0x5A6, 0x7939, -0x5A6, 0x4F8,
      -0x39E, 0x2B1, -0x192, 0xB3, -0x4A, 0x1F, -0x5, -0x2, 0x3, -0x1, 0, 0 },
    { 0, -0x1, 0x3, -0x8, 0x6, 0x5, -0x1B, 0xA6, -0x1A8, 0x372, -0x5BF, 0x9B8, -0x11B4, 0x74BB, 0xC9D, -0x267, -0x43,
      0x132, -0xE3, 0xA2, -0x4B, 0x3C, -0x13, 0x3, 0, -0x2, 0, 0, 0 },
    { -0x1, 0x3, -0x8, 0x11, -0x10, 0xA, 0x6B, -0x16D, 0x350, -0x623, 0xBCD, -0x1780, 0x6794, 0x234C, -0xA78, 0x400, -0x10A,
      0x9, 0x34, -0x54, 0x41, -0x22, 0xA, -0x2, 0, 0, 0, 0, 0 },
    { 0x2, -0x8, 0x10, -0x23, 0x2B, 0x1A, -0xEB, 0x27B, -0x548, 0xAFA, -0x16FA, 0x53E0, 0x3C07, -0x1249, 0x80E, -0x347, 0x15B,
      -0x44, -0x17, 0x46, -0x23, 0x11, -0x5, 0, 0, 0, 0, 0, 0 },
    { -0x5, 0x11, -0x23, 0x46, -0x17, -0x44, 0x15B, -0x347, 0x80E, -0x1249, 0x3C07, 0x53E0, -0x16FA, 0xAFA, -0x548, 0x27B, -0xEB,
      0x1A, 0x2B, -0x23, 0x10, -0x8, 0x2, 0, 0, 0, 0, 0, 0 }
};

static int hold(int v) { return v < -32768 ? -32768 : v > 32767 ? 32767 : v; }

void xa_init(xa *x, int left, int right)
{
    memset(x, 0, sizeof *x);
    x->left = left;
    x->right = right;
}

/* The treble down again: 50 and 15 microseconds, within 0.12 dB up to 18,000 Hz */
static int soften(xa *x, int side, int in)
{
    double out = 0.4854566360534298 * in - 0.06009376501398023 * x->soft[side][0] + 0.5746371289605502 * x->soft[side][1];
    x->soft[side][0] = in;
    x->soft[side][1] = out;
    return hold((int)(out < 0 ? out - 0.5 : out + 0.5));
}

int xa_sector(xa *x, const uint8_t *sector, int16_t *out)
{
    static const int f0[4] = { 0, 60, 115, 98 }, f1[4] = { 0, 0, -52, -55 };
    int kind = sector[19], group, part, row, n = 0;
    if ((kind & ~0x40) != 1)
        return 0;
    for (group = 0; group < 18; group++) {
        const uint8_t *g = sector + 24 + group * 128;
        for (part = 0; part < 8; part += 2) {
            int16_t pcm[2][28];
            int side;
            for (side = 0; side < 2; side++) {
                int head = g[4 + part + side], shift = head & 15, f = head >> 4 & 3;
                int *old = x->old[side];
                if (shift > 12)
                    shift = 9;
                for (row = 0; row < 28; row++) {
                    int step = g[16 + row * 4 + part / 2] >> (side * 4) & 15;
                    int v = ((step ^ 8) - 8) * 4096;
                    v = hold((v >> shift) + ((old[0] * f0[f] + old[1] * f1[f] + 32) >> 6));
                    old[1] = old[0];
                    old[0] = v;
                    pcm[side][row] = (int16_t)v;
                }
            }
            for (row = 0; row < 28; row++) {
                for (side = 0; side < 2; side++)
                    x->ring[side][x->put & 31] = (int16_t)(kind & 0x40 ? soften(x, side, pcm[side][row]) : pcm[side][row]);
                x->put++;
                if (++x->six == 6) {
                    int p, i;
                    x->six = 0;
                    for (p = 0; p < 7; p++)
                        for (side = 0; side < 2; side++) {
                            int64_t sum = 0;
                            for (i = 0; i < 29; i++)
                                sum += x->ring[side][(x->put - 1 - (unsigned)i) & 31] * between[p][i];
                            out[n++] = (int16_t)hold(hold((int)(sum >> 15)) * (side ? x->right : x->left) >> 7);
                        }
                }
            }
        }
    }
    return n / 2;
}
