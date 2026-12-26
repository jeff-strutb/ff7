/* The same code as main/sound_commands.c, with the addresses of m_jammer (tools/clone.py). */
#include "ff7.h"
void StartJammerTargets(void);
void StartJammerEffect(void);

/*
 * @routine m_jammer 801B0000 StartJammerEffect
 * WHAT IT DOES: Calls StartJammerTargets, which starts the effect on the targets.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartJammerEffect(void)
{
    StartJammerTargets();
}
