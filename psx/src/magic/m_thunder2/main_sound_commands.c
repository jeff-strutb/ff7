/* The same code as main/sound_commands.c, with the addresses of m_thunder2 (tools/clone.py). */
#include "ff7.h"
void StartGroundLightningOnTargets(void);
void StartGroundLightningEffect(void);

/*
 * @routine m_thunder2 801B0000 StartGroundLightningEffect
 * WHAT IT DOES: Calls StartGroundLightningOnTargets, which starts the attack Ground Lightning.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartGroundLightningEffect(void)
{
    StartGroundLightningOnTargets();
}
