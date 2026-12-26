/* The files of figures that are made of cels, and an empty routine that lies far behind them. */
#include "ff7.h"

typedef struct {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 time;
    /* 0x02 */ s16 parts;               /* the number of the list of its parts */
    /* 0x04 */ s16 y;
    /* 0x06 */ s16 x;
} Cel;                                              /* 8 bytes */

extern Cel *found_cel;
extern u32 *found_cel_parts;

/*
 * @routine main 80036244 CelFind
 * WHAT IT DOES: Finds a cel of a figure and its first part.
 * HOW: The rows of the cels stand behind the table of the parts' places. The first word at such a place is
 *      the count of the parts. The original is from an assembly file: its two globals lie in the code, right
 *      in front of it.
 * Entry: the figure's file, the number of the cel. Exit: the count; the cel in found_cel, its first part
 *      in found_cel_parts.
 */
u32 CelFind(u16 *file, s32 cel)
{
    Cel *found;
    u32 *parts;
    u32 count;
    s32 place;

    found = (Cel *)(cel * 8 + ((s16 *)file)[1] * 4 + (s32)file + 4);
    place = *(s32 *)(found->parts * 4 + (s32)file + 4);
    parts = (u32 *)(place + (s32)file);
    count = *parts++;
    found_cel = found;
    found_cel_parts = parts;
    return count;
}

/*
 * @routine main 80062518 EmptyRoutine
 * WHAT IT DOES: Does nothing.
 * HOW: It stands among the library's routines; the original is two returns in a row. Nothing is known to
 *      reach it.
 * Entry: nothing. Exit: nothing.
 */
void EmptyRoutine(void)
{
}
