/* The same code as main/sound_commands.c, with the addresses of main (tools/clone.py). */
#include "ff7.h"
void OrderEnd(void);
void OrderUnused(void);
void DiscReadNumber(void);
void GetDiscNumber(void);

/*
 * @routine main 80033A70 OrderUnused
 * WHAT IT DOES: The sound orders E0 to E7, FA to FC and FF, which have no meaning: ends the track.
 * HOW: Calls OrderEnd, the routine of order A0.
 * Entry and exit: those of what it calls.
 */
void OrderUnused(void)
{
    OrderEnd();
}

/*
 * @routine main 800343F0 GetDiscNumber
 * WHAT IT DOES: Calls DiscReadNumber, which reads the number of the disc.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void GetDiscNumber(void)
{
    DiscReadNumber();
}
