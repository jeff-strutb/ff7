/* The same code as battle/view_matrices.c, with the addresses of shopmenu (tools/clone.py). */
#include "ff7.h"

/*
 * @routine shopmenu 801D01C0 GetAbsoluteValue
 * WHAT IT DOES: Gives the size of a number without its sign. The list of what a materia changes uses it.
 * HOW: Turns a number below 0 round.
 * Entry: the number. Exit: its size.
 */
s32 GetAbsoluteValue(s32 value)
{
    s32 size;

    size = value;
    if (size < 0) {
        size = -size;
    }
    return size;
}
