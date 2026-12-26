/* The same code as main/sound_commands.c, with the addresses of m_reito (tools/clone.py). */
#include "ff7.h"
void StartFreezeRayOnTargets(void);
void StartFreezeRayEffect(void);

/*
 * @routine m_reito 801B0000 StartFreezeRayEffect
 * WHAT IT DOES: Calls StartFreezeRayOnTargets, which starts Freeze Ray at all targets.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartFreezeRayEffect(void)
{
    StartFreezeRayOnTargets();
}
