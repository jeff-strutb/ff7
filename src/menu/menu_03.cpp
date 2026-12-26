#include "game.h"

/* WHAT IT DOES: Does nothing. It is the start routine of the eleventh menu screen, Quit, which
 *      is never opened: the choice ends the game at once.
 * HOW: It is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006F4CC0 ff7 OpenQuitScreen */
void OpenQuitScreen(void)
{
    int unused[8];
}

/* WHAT IT DOES: Does nothing. It stands between the two routines of the quit screen; purpose
 *      not known.
 * HOW: It is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006F4CCA ff7 IdleQuitScreen */
void IdleQuitScreen(void)
{
}

/* WHAT IT DOES: Does nothing. It is the frame routine of the eleventh menu screen, Quit, which
 *      is never opened.
 * HOW: It is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006F4CCF ff7 RunQuitScreen */
void RunQuitScreen(void)
{
    int unused[11];
}
