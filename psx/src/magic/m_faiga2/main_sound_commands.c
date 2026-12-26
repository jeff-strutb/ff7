/* The same code as main/sound_commands.c, with the addresses of m_faiga2 (tools/clone.py). */
#include "ff7.h"
void StartFire3AllOnTargets(void);
void StartFire3AllEffect(void);

/*
 * @routine m_faiga2 801B0084 StartFire3AllEffect
 * WHAT IT DOES: Calls StartFire3AllOnTargets, which starts the spell Fire 3 on all targets.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartFire3AllEffect(void)
{
    StartFire3AllOnTargets();
}
