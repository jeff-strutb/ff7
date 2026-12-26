/* The same code as battle/view_matrices.c, with the addresses of battle (tools/clone.py). */
#include "ff7.h"

/*
 * @routine battle 800E5960 GetArenaReelRow
 * WHAT IT DOES: Gives the row of an arena reel from a remainder that may be below 0: its size without the sign.
 * HOW: Turns a number below 0 round.
 * Entry: the number. Exit: its size.
 */
s32 GetArenaReelRow(s32 value)
{
    s32 size;

    size = value;
    if (size < 0) {
        size = -size;
    }
    return size;
}
