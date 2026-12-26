/* rs.h: reads sound at another speed, for a device that does not run at 44,100 and a film that was not
 * made for it. A 32-tap windowed sinc, its cutoff lowered when the sound is played faster than the output
 * runs, so that nothing folds back. */
#ifndef FF7_RS_H
#define FF7_RS_H
#include <stdint.h>

#define RS_TAPS 32
#define RS_ONE ((uint64_t)1 << 32)      /* positions and steps are 32.32 frames */

void rs_init(void);                     /* the filter's tables; call before any other */
/* n frames, step apart, of the frames laid out in x: x[0] is the one RS_TAPS/2-1 before the position */
void rs_run(const float *x, uint32_t frac, uint64_t step, int n, float *out);
/* a frequency ratio as a step, held to what the tables serve */
uint64_t rs_step(double ratio);

#endif
