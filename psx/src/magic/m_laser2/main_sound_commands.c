/* The same code as main/sound_commands.c, with the addresses of m_laser2 (tools/clone.py). */
#include "ff7.h"
void StartBlueLaserOnTargets(void);
void StartBlueLaserEffect(void);

/*
 * @routine m_laser2 801B0010 StartBlueLaserEffect
 * WHAT IT DOES: Calls StartBlueLaserOnTargets, which starts the effect: its packets, its textures, its sound, and one task for each target,
 *      four frames apart.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartBlueLaserEffect(void)
{
    StartBlueLaserOnTargets();
}
