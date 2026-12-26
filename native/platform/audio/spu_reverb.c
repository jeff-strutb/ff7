/* spu_reverb.c: the chip's reverb: two reflections a side, four echoes and two all-pass filters, all in
 * a ring at the end of the sound memory. It runs at half the chip's rate, behind a filter each way. */
#include "spu.h"
#include <string.h>

/* The registers, in their order. Those that begin with v are volumes, d distances, m places. */
enum { dAPF1, dAPF2, vIIR, vCOMB1, vCOMB2, vCOMB3, vCOMB4, vWALL, vAPF1, vAPF2, mLSAME, mRSAME, mLCOMB1,
       mRCOMB1, mLCOMB2, mRCOMB2, dLSAME, dRSAME, mLDIFF, mRDIFF, mLCOMB3, mRCOMB3, mLCOMB4, mRCOMB4,
       dLDIFF, dRDIFF, mLAPF1, mRAPF1, mLAPF2, mRAPF2, vLIN, vRIN };
#define R(n) spu.reverb_register[n]
#define PLACE(n) ((uint32_t)(uint16_t)R(n) << 2)            /* units of 8 bytes, in halfwords */

/* The filter's values but for the middle one (0x4000); every other one is 0 and is left out. */
static const int16_t s_filter[20] = { -1, 2, -10, 35, -103, 266, -616, 1332, -2960, 10246,
                                      10246, -2960, 1332, -616, 266, -103, 35, -10, 2, -1 };

void spu_reverb_area(uint32_t byte)
{
    spu.work_start = spu.work_now = byte / 2;
}

static uint32_t place(uint32_t at)
{
    uint32_t size = SPU_MEMORY / 2 - spu.work_start;
    return spu.work_start + (spu.work_now - spu.work_start + at % size) % size;
}

static int32_t get(uint32_t at)
{
    const uint8_t *p = spu.memory + 2 * place(at);
    return (int16_t)(p[0] | p[1] << 8);
}

static void put(uint32_t at, int32_t v)
{
    uint8_t *p = spu.memory + 2 * place(at);
    if (!(spu.control & SPU_REVERB_ON))
        return;
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
}

/* old + (new - old) * vIIR, with the chip's way for a volume of -1 */
static int32_t reflect(int32_t in, uint32_t at)
{
    uint32_t size = SPU_MEMORY / 2 - spu.work_start;
    int32_t volume = R(vIIR), old = get(at + size - 1), keep;
    keep = volume == -32768 ? (old == -32768 ? 0 : old * -65536) : old * (32768 - volume);
    return spu_clamp(((in * volume >> 14) + (keep >> 14)) >> 1);
}

static int32_t minus(int32_t v) { return v == -32768 ? 0x7FFF : -v; }

static int32_t side(int lr, int32_t in)
{
    uint32_t apf1 = PLACE(mLAPF1 + lr), apf2 = PLACE(mLAPF2 + lr);
    uint32_t size = SPU_MEMORY / 2 - spu.work_start;
    int32_t wet = in * R(vLIN + lr) >> 14, a, b, echo, one, two, back1, back2;
    a = spu_clamp(((get(PLACE(dLSAME + lr)) * R(vWALL) >> 14) + wet) >> 1);
    b = spu_clamp(((get(PLACE(dLDIFF + (lr ^ 1))) * R(vWALL) >> 14) + wet) >> 1);
    a = reflect(a, PLACE(mLSAME + lr));
    b = reflect(b, PLACE(mLDIFF + lr));
    put(PLACE(mLSAME + lr), a);
    put(PLACE(mLDIFF + lr), b);
    echo = (get(PLACE(mLCOMB1 + lr)) * R(vCOMB1) >> 14) + (get(PLACE(mLCOMB2 + lr)) * R(vCOMB2) >> 14)
         + (get(PLACE(mLCOMB3 + lr)) * R(vCOMB3) >> 14) + (get(PLACE(mLCOMB4 + lr)) * R(vCOMB4) >> 14);
    back1 = get(apf1 + size - PLACE(dAPF1) % size);
    back2 = get(apf2 + size - PLACE(dAPF2) % size);
    one = spu_clamp((echo + (back1 * minus(R(vAPF1)) >> 14)) >> 1);
    two = spu_clamp(back1 + (((one * R(vAPF1) >> 14) + (back2 * minus(R(vAPF2)) >> 14)) >> 1));
    put(apf1, one);
    put(apf2, two);
    return spu_clamp(back2 + (two * R(vAPF2) >> 15));
}

void spu_reverb(const int32_t in[2], int32_t out[2])
{
    uint32_t t = spu.reverb_time++;
    int lr, i;
    for (lr = 0; lr < 2; lr++)
        spu.down[lr][t & 63] = (int16_t)spu_clamp(in[lr]);
    if (t & 1) {
        int32_t half[2];
        for (lr = 0; lr < 2; lr++) {
            int32_t s = 0x4000 * spu.down[lr][(t - 19) & 63];
            for (i = 0; i < 20; i++)
                s += s_filter[i] * spu.down[lr][(t - 38 + 2 * (uint32_t)i) & 63];
            half[lr] = spu_clamp(s >> 15);
        }
        for (lr = 0; lr < 2; lr++)
            spu.up[lr][t >> 1 & 31] = (int16_t)side(lr, half[lr]);
        if (++spu.work_now >= SPU_MEMORY / 2)
            spu.work_now = spu.work_start;
    }
    for (lr = 0; lr < 2; lr++) {
        uint32_t newest = (t - 1) >> 1;             /* the last of the slow samples */
        int32_t s = 0;
        if (t & 1) {                                /* on a slow sample's own time: the filter's middle */
            for (i = 0; i < 20; i++)
                s += s_filter[i] * spu.up[lr][(newest - 19 + (uint32_t)i) & 31];
            s = spu_clamp(s >> 14);
        } else {
            s = spu.up[lr][(newest - 9) & 31];
        }
        out[lr] = s * (lr ? spu.reverb_r : spu.reverb_l) >> 15;
    }
}
