/* The same code as main/sound_commands.c, with the addresses of m_chikasui (tools/clone.py). */
#include "ff7.h"
void StartGroundWater(void);
void PlayGroundWater(void);

/*
 * @routine m_chikasui 801B0000 PlayGroundWater
 * WHAT IT DOES: Calls StartGroundWater, which starts Ground Water.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void PlayGroundWater(void)
{
    StartGroundWater();
}
