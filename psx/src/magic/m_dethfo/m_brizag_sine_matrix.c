/* The same code as magic/m_brizag/sine_matrix.c, with the addresses of m_dethfo (tools/clone.py). */
#include "ff7.h"
extern s16 death_force_quarter_sine[];
extern s16 death_force_sine_less_half[];
extern s32 DeathForceSine(s32 angle);

/*
 * @routine m_dethfo 801B04CC DeathForceSine
 * WHAT IT DOES: The sine of an angle.
 * HOW: The table holds the first quarter. The other three are read backwards, below 0, or both.
 * Entry: the angle. Exit: the sine.
 */
s32 DeathForceSine(s32 angle)
{
    s32 sine;

    angle &= 0xFFF;
    if (angle < 0x800) {
        if (angle < 0x400) {
            return death_force_quarter_sine[angle];
        }
        return death_force_quarter_sine[0x800 - angle];
    }
    if (angle < 0xC00) {
        sine = death_force_sine_less_half[angle];
    } else {
        sine = death_force_quarter_sine[0x1000 - angle];
    }
    return -sine;
}
