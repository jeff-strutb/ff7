/* rs.c: see rs.h. */
#include "rs.h"
#include <math.h>
#include <string.h>

#define PHASES 256
#define BANKS 14
#define STEP_MAX 24                     /* four and a half octaves up, at the output's rate */
#define HALF (RS_TAPS / 2 - 1)          /* taps before the frame a position lies in */

typedef float f4 __attribute__((vector_size(16)));

static float s_tab[BANKS][PHASES + 1][RS_TAPS];
static int s_ready;

static double bessel0(double x)
{
    double s = 1, t = 1;
    int k;
    for (k = 1; k < 40; k++) {
        t *= (x / (2 * k)) * (x / (2 * k));
        s += t;
    }
    return s;
}

/* bank b passes 0.95 of the band that is left at a step of 2^(b/3) */
void rs_init(void)
{
    int b, p, i;
    if (s_ready)
        return;
    for (b = 0; b < BANKS; b++) {
        double cut = (b ? 0.95 : 0.97) * pow(2, -b / 3.0), beta = 8.0, i0 = bessel0(beta);
        for (p = 0; p <= PHASES; p++) {
            double sum = 0, h[RS_TAPS];
            for (i = 0; i < RS_TAPS; i++) {
                double t = i - HALF - (double)p / PHASES, w = t / (RS_TAPS / 2.0), a = M_PI * cut * t;
                double s = fabs(a) < 1e-9 ? 1 : sin(a) / a;
                h[i] = fabs(w) < 1 ? s * bessel0(beta * sqrt(1 - w * w)) / i0 : 0;
                sum += h[i];
            }
            for (i = 0; i < RS_TAPS; i++)
                s_tab[b][p][i] = (float)(h[i] / sum);
        }
    }
    s_ready = 1;
}

uint64_t rs_step(double ratio)
{
    if (!(ratio > 1e-4))
        ratio = 1e-4;
    if (ratio > STEP_MAX)
        ratio = STEP_MAX;
    return (uint64_t)(ratio * 4294967296.0 + 0.5);
}

static int bank(uint64_t step)
{
    double r = (double)step / 4294967296.0;
    int b;
    if (r <= 1.0001)
        return 0;
    b = (int)ceil(3 * log2(r) - 0.01);
    return b >= BANKS ? BANKS - 1 : b;
}

void rs_run(const float *x, uint32_t frac, uint64_t step, int n, float *out)
{
    const float (*tab)[RS_TAPS] = (const float (*)[RS_TAPS])s_tab[bank(step)];
    uint64_t pos = frac;
    int i, k;
    if (step == RS_ONE && !frac) {      /* the sound's own rate is the output's: as it is */
        memcpy(out, x + HALF, (size_t)n * sizeof *out);
        return;
    }
    for (i = 0; i < n; i++, pos += step) {
        const float *s = x + (pos >> 32);
        uint32_t f = (uint32_t)pos;
        const float *a = tab[f >> 24], *b = tab[(f >> 24) + 1];
        float w = (float)(f & 0xffffff) * (1.0f / 16777216.0f);
        f4 sa = { 0, 0, 0, 0 }, sb = sa;
        for (k = 0; k < RS_TAPS; k += 4) {
            f4 v, ca, cb;
            memcpy(&v, s + k, 16);
            memcpy(&ca, a + k, 16);
            memcpy(&cb, b + k, 16);
            sa += v * ca;
            sb += v * cb;
        }
        sa += (sb - sa) * (f4){ w, w, w, w };
        out[i] = sa[0] + sa[1] + sa[2] + sa[3];
    }
}
