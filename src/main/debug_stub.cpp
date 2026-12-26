#include "game.h"

/* WHAT IT DOES: Takes the debug messages of the game and does nothing with them.
 * HOW: It has the form of a routine that writes text with values in it, but only returns 0.
 * Entry: the text and its values.
 * Exit: returns 0. */
/* @implements 0x00414FE0 ff7 IgnoreDebugText */
int IgnoreDebugText(char *format, ...)
{
    return 0;
}

/* WHAT IT DOES: Does nothing. The start of the program calls it once the field module is set
 *      up.
 * HOW: It is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00414FE7 ff7 DebugStartStub */
void DebugStartStub(void)
{
}

/* WHAT IT DOES: Does nothing. The end of the program calls it after everything else is closed.
 * HOW: It is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00414FEC ff7 DebugEndStub */
void DebugEndStub(void)
{
}
