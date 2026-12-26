/* clock.cpp: the game's 64-bit clock (src/lib/clock/clock.cpp), which read the processor's cycles.
 * It counts nanoseconds here, so its rate is known and need not be measured for a second. The game
 * takes a few hundred thousand cycles off some of its waits, for the time of a call on a 266 MHz
 * machine: at this rate that is a third of a millisecond. */
#include <string.h>

#include "game.h"
#include "os.h"

/* the clock now, into the 64 bits at arg0 */
void ReadClockCounter(int arg0)
{
    uint64_t now;
    ff7_tick();                           /* a loop that only waits on the clock keeps the timer going */
    now = ff7_game_ns();
    memcpy(AT(char *, arg0), &now, 8);
}

/* *arg1 += *arg0 */
void AddClockTime(int arg0, int arg1)
{
    uint64_t a, b;
    memcpy(&a, AT(char *, arg0), 8);
    memcpy(&b, AT(char *, arg1), 8);
    b += a;
    memcpy(AT(char *, arg1), &b, 8);
}

/* *arg2 = *arg0 - *arg1 */
void SubtractClockTime(int arg0, int arg1, int arg2)
{
    uint64_t a, b;
    memcpy(&a, AT(char *, arg0), 8);
    memcpy(&b, AT(char *, arg1), 8);
    a -= b;
    memcpy(AT(char *, arg2), &a, 8);
}

/* -1, 0 or 1: how arg0 compares with arg1 */
int CompareClockTimes(ClockTime *arg0, ClockTimeSecond *arg1)
{
    if (arg0->highPart != arg1->highPart)
        return arg0->highPart > arg1->highPart ? 1 : -1;
    if (arg0->lowPart != arg1->lowPart)
        return (u32)arg0->lowPart > (u32)arg1->lowPart ? 1 : -1;
    return 0;
}

/* 64 bits as a double */
double ClockTimeToDouble(ClockReading *arg0)
{
    return arg0->highPart * 4294967296.0 + (double)(u32)arg0->lowPart;
}

/* a double as 64 bits */
void DoubleToClockTime(double arg0, refarg<ClockTimeResult> arg1_in)
{
    ClockTimeResult *arg1 = arg1_in;
    int64_t v = (int64_t)arg0;
    arg1->highPart = (int)(v / 4294967296ll);  /* cut off towards nought, as the original's was */
    arg1->lowPart = (int)(uint32_t)(uint64_t)v;
}

/* the clock's rate, in counts a second */
double MeasureClockRate(ClockReading *arg0)
{
    arg0->lowPart = 1000000000;
    arg0->highPart = 0;
    return 1000000000.0;
}
