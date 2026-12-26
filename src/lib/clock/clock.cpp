#include "game.h"

/* WHAT IT DOES: Reads the running 64-bit clock counter.
 * HOW: Stores the processor's own cycle counter. The instruction for it, rdtsc, has no word in
 *      C++, and this compiler does not know its name either, so its two bytes are written out in
 *      a piece of assembly, as in the original.
 * Entry: address of the 64-bit result.
 * Exit: the counter is stored there, low word first. */
/* @implements 0x0065FE40 ff7 ReadClockCounter */
void ReadClockCounter(int result)
{
    __asm {
        mov ebx, result
        _emit 0x0f
        _emit 0x31
        mov [ebx], eax
        mov [ebx + 4], edx
    }
}

/* WHAT IT DOES: Adds one 64-bit clock time to another.
 * HOW: Hand-written assembly in the original: add for the low word, adc for the high word.
 * Entry: address of the time to add, address of the sum.
 * Exit: the second time is the sum of both. */
/* @behaves 0x0065FE55 ff7 AddClockTime */
void AddClockTime(int addend, int sum)
{
    *(__int64 *)sum += *(__int64 *)addend;
}

/* WHAT IT DOES: Takes one 64-bit clock time from another.
 * HOW: Hand-written assembly in the original: sub for the low word, sbb for the high word.
 * Entry: address of the first time, address of the one to take away, address of the result.
 * Exit: the result holds the first less the second. */
/* @behaves 0x0065FE70 ff7 SubtractClockTime */
void SubtractClockTime(int later, int earlier, int difference)
{
    *(__int64 *)difference = *(__int64 *)later - *(__int64 *)earlier;
}

/* WHAT IT DOES: Tells which of two clock times is the later one.
 * HOW: Compares the high words with their sign and, when these are the same, the low words
 *      without a sign.
 * Entry: the two times.
 * Exit: 1 if the first is later, 0 if they are the same, -1 if it is earlier. */
/* @implements 0x0065FE93 ff7 CompareClockTimes */
int CompareClockTimes(ClockTime *first, ClockTimeSecond *second)
{
    int order;

    if (first->highPart == second->highPart) {
        if (first->lowPart == second->lowPart) {
            order = 0;
        } else if (first->lowPart > second->lowPart) {
            order = 1;
        } else {
            order = -1;
        }
    } else if (first->highPart > second->highPart) {
        order = 1;
    } else {
        order = -1;
    }
    return order;
}

/* WHAT IT DOES: Turns a 64-bit clock time into a floating point number.
 * HOW: Multiplies the high word by 2 to the 32nd and adds the low word without a sign.
 * Entry: the time.
 * Exit: returns the number. */
/* @implements 0x0065FEFD ff7 ClockTimeToDouble */
double ClockTimeToDouble(ClockReading *clockTime)
{
    return (float)clockTime->highPart * 4294967296.0 + (double)(u32)clockTime->lowPart;
}

/* WHAT IT DOES: Turns a whole number held as a double into a 64-bit clock time.
 * HOW: The high word is the number over 2 to the 32nd, cut off; the low word is what that
 *      leaves.
 * Entry: the number, and the address of the result.
 * Exit: the two words are stored, low word first. */
/* @implements 0x0065FF27 ff7 DoubleToClockTime */
void DoubleToClockTime(double number, ClockTimeResult *result)
{
    result->highPart = (int)(number / 4294967296.0);
    result->lowPart = (int)(number - (float)result->highPart * 4294967296.0);
}

/* WHAT IT DOES: Finds out how many ticks the clock counter makes in one second.
 * HOW: Waits, if need be, until the system's millisecond timer is two seconds or more away from
 *      its overflow. Then it waits for the timer to step, reads the counter, waits until more
 *      than 1000 ms have gone by and reads the counter again. The time could be cut into parts,
 *      but the number of parts is fixed at one.
 * Entry: room for the difference of the two readings.
 * Exit: returns the ticks as a floating point number; the difference is stored too. */
/* @implements 0x0065FF59 ff7 MeasureClockRate */
double MeasureClockRate(ClockReading *ticks)
{
    int ownStartCount[2];
    u32 waitTime;
    u32 divisor;
    double rate;
    int endCount[2];
    int thisStartTime;

    waitTime = 1000;
    divisor = 1;
    if (divisor > 0) {
        waitTime /= divisor;
    }
    thisStartTime = timeGetTime();
    while (-1 - thisStartTime <= waitTime * 2) {
        thisStartTime = timeGetTime();
    }
    thisStartTime = timeGetTime();
    while (thisStartTime == timeGetTime()) {
    }
    thisStartTime = timeGetTime();
    ReadClockCounter((int)ownStartCount);
    while (timeGetTime() - thisStartTime <= waitTime) {
    }
    ReadClockCounter((int)endCount);
    SubtractClockTime((int)endCount, (int)ownStartCount, (int)ticks);
    rate = ClockTimeToDouble(ticks);
    return rate;
}
