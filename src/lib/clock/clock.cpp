#include "game.h"

extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64 *);

/* WHAT IT DOES: reads the running 64-bit clock counter.
 * HOW: hand-written assembly in the original, which stores the processor's own cycle counter
 * (rdtsc). C++ has no word for it, so the system's 64-bit counter stands in. func_0065FF59
 * measures the rate with this same function, so the two stay in step.
 * Entry: arg0 = address of the 64-bit result.
 * Exit: the counter is stored there, low word first. */
/* @draft 0x0065FE40 ff7 func_0065FE40 */
void func_0065FE40(int arg0)
{
    QueryPerformanceCounter((__int64 *)arg0);
}

/* WHAT IT DOES: adds one 64-bit number to another.
 * HOW: hand-written assembly in the original: add for the low word, adc for the high word.
 * Entry: arg0 = address of the number to add, arg1 = address of the sum.
 * Exit: the number at arg1 is the sum of both. */
/* @draft 0x0065FE55 ff7 func_0065FE55 */
void func_0065FE55(int arg0, int arg1)
{
    *(__int64 *)arg1 += *(__int64 *)arg0;
}

/* WHAT IT DOES: takes one 64-bit number from another.
 * HOW: hand-written assembly in the original: sub for the low word, sbb for the high word.
 * Entry: arg0 = address of the first number, arg1 = address of the one to take away, arg2 =
 * address of the result.
 * Exit: arg2 holds the first less the second. */
/* @draft 0x0065FE70 ff7 func_0065FE70 */
void func_0065FE70(int arg0, int arg1, int arg2)
{
    *(__int64 *)arg2 = *(__int64 *)arg0 - *(__int64 *)arg1;
}

/* @draft 0x0065FE93 ff7 func_0065FE93 */
int func_0065FE93(S_0065FE93_8 *arg0, S_0065FE93_C *arg1)
{
    int local_4i;

    if (arg0->f04 == arg1->f04) {
        if (arg0->f00 == arg1->f00) {
            local_4i = 0;
        } else if (arg0->f00 > arg1->f00) {
            local_4i = 1;
        } else {
            local_4i = -1;
        }
    } else if (arg0->f04 > arg1->f04) {
        local_4i = 1;
    } else {
        local_4i = -1;
    }
    return local_4i;
}

/* @draft 0x0065FEFD ff7 func_0065FEFD */
double func_0065FEFD(S_0065FEFD_8 *arg0)
{
    return (float)arg0->f04 * 4294967296.0 + (double)(u32)arg0->f00;
}

/* WHAT IT DOES: Turns a whole number held as a double into a 64-bit integer.
 * HOW: The high word is the number over 2 to the 32nd, cut off; the low word is what that
 * leaves.
 * Entry: the number, and the address of the result.
 * Exit: the two words are stored, low word first. */
/* @implements 0x0065FF27 ff7 func_0065FF27 */
void func_0065FF27(double arg0, S_0065FF27_10 *arg1)
{
    arg1->f04 = (int)(arg0 / 4294967296.0);
    arg1->f00 = (int)(arg0 - (float)arg1->f04 * 4294967296.0);
}

/* @draft 0x0065FF59 ff7 func_0065FF59 */
double func_0065FF59(S_0065FEFD_8 *arg0)
{
    int local_24[2];
    u32 local_1Cj;
    u32 local_18e;
    double local_14p;
    int local_Cj[2];
    int local_4i;

    local_1Cj = 1000;
    local_18e = 1;
    if (local_18e > 0) {
        local_1Cj /= local_18e;
    }
    local_4i = timeGetTime();
    while (-1 - local_4i <= local_1Cj * 2) {
        local_4i = timeGetTime();
    }
    local_4i = timeGetTime();
    while (local_4i == timeGetTime()) {
    }
    local_4i = timeGetTime();
    func_0065FE40((int)local_24);
    while (timeGetTime() - local_4i <= local_1Cj) {
    }
    func_0065FE40((int)local_Cj);
    func_0065FE70((int)local_Cj, (int)local_24, (int)arg0);
    local_14p = func_0065FEFD(arg0);
    return local_14p;
}
