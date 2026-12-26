/* The same code as main/sound_commands.c, with the addresses of m_wlaser (tools/clone.py). */
#include "ff7.h"
void StartTwinLaserOnTargets(void);
void StartTwinLaserEffect(void);

/*
 * @routine m_wlaser 801B0000 StartTwinLaserEffect
 * WHAT IT DOES: Calls StartTwinLaserOnTargets, which starts the task for the packet buffer, loads the textures and fires at each target
 *      with the sound.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartTwinLaserEffect(void)
{
    StartTwinLaserOnTargets();
}
