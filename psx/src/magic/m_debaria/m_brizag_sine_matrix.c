/* The same code as magic/m_brizag/sine_matrix.c, with the addresses of m_debaria (tools/clone.py). */
#include "ff7.h"
extern s16 debarrier_sine_table[];
extern s16 debarrier_sine_less_half[];
extern s32 DeBarrierSine(s32 angle);
extern s16 debarrier_sine_less_quarter[];
extern s16 debarrier_sine_less_three_quarters[];
extern s32 DeBarrierCosine(s32 angle);

/*
 * @routine m_debaria 801B0A18 DeBarrierSine
 * WHAT IT DOES: The sine of an angle.
 * HOW: The table holds the first quarter. The other three are read backwards, below 0, or both.
 * Entry: the angle. Exit: the sine.
 */
s32 DeBarrierSine(s32 angle)
{
    s32 sine;

    angle &= 0xFFF;
    if (angle < 0x800) {
        if (angle < 0x400) {
            return debarrier_sine_table[angle];
        }
        return debarrier_sine_table[0x800 - angle];
    }
    if (angle < 0xC00) {
        sine = debarrier_sine_less_half[angle];
    } else {
        sine = debarrier_sine_table[0x1000 - angle];
    }
    return -sine;
}

/*
 * @routine m_debaria 801B0ABC DeBarrierCosine
 * WHAT IT DOES: The cosine of an angle.
 * HOW: The same table a quarter of a turn on.
 * Entry: the angle. Exit: the cosine.
 */
s32 DeBarrierCosine(s32 angle)
{
    angle &= 0xFFF;
    if (angle < 0x800) {
        if (angle < 0x400) {
            return debarrier_sine_table[0x400 - angle];
        }
        return -debarrier_sine_less_quarter[angle];
    }
    if (angle >= 0xC00) {
        return debarrier_sine_less_three_quarters[angle];
    }
    return -debarrier_sine_table[0xC00 - angle];
}
