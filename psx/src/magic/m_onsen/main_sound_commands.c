/* The same code as main/sound_commands.c, with the addresses of m_onsen (tools/clone.py). */
#include "ff7.h"
void StartHotSpringOnTargets(void);
void StartHotSpringEffect(void);

/*
 * @routine m_onsen 801B0000 StartHotSpringEffect
 * WHAT IT DOES: Calls StartHotSpringOnTargets, which starts the attack with hot water from the ground.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartHotSpringEffect(void)
{
    StartHotSpringOnTargets();
}
