/* The same code as magic/m_brizag/sine_matrix.c, with the addresses of m_queir (tools/clone.py). */
#include "ff7.h"
extern s16 quake2_quarter_sine[];
extern s16 quake2_sine_less_half[];
extern s32 GetQuake2Sine(s32 angle);
extern s16 quake2_sine_less_quarter[];
extern s16 quake2_sine_less_three_quarters[];
extern s32 GetQuake2Cosine(s32 angle);

/*
 * @routine m_queir 801B0D8C GetQuake2Sine
 * WHAT IT DOES: The sine of an angle.
 * HOW: The table holds the first quarter. The other three are read backwards, below 0, or both.
 * Entry: the angle. Exit: the sine.
 */
s32 GetQuake2Sine(s32 angle)
{
    s32 sine;

    angle &= 0xFFF;
    if (angle < 0x800) {
        if (angle < 0x400) {
            return quake2_quarter_sine[angle];
        }
        return quake2_quarter_sine[0x800 - angle];
    }
    if (angle < 0xC00) {
        sine = quake2_sine_less_half[angle];
    } else {
        sine = quake2_quarter_sine[0x1000 - angle];
    }
    return -sine;
}

/*
 * @routine m_queir 801B0E30 GetQuake2Cosine
 * WHAT IT DOES: The cosine of an angle.
 * HOW: The same table a quarter of a turn on.
 * Entry: the angle. Exit: the cosine.
 */
s32 GetQuake2Cosine(s32 angle)
{
    angle &= 0xFFF;
    if (angle < 0x800) {
        if (angle < 0x400) {
            return quake2_quarter_sine[0x400 - angle];
        }
        return -quake2_sine_less_quarter[angle];
    }
    if (angle >= 0xC00) {
        return quake2_sine_less_three_quarters[angle];
    }
    return -quake2_quarter_sine[0xC00 - angle];
}
