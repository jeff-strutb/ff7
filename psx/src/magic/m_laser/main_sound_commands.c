/* The same code as main/sound_commands.c, with the addresses of m_laser (tools/clone.py). */
#include "ff7.h"
void StartShortLaser(void);
void StartShortLaserEffect(void);

/*
 * @routine m_laser 801B0000 StartShortLaserEffect
 * WHAT IT DOES: Calls StartShortLaser, which starts the effect: its textures, its packets, and one task for each target.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartShortLaserEffect(void)
{
    StartShortLaser();
}
