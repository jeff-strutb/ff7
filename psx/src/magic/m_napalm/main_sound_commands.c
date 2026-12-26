/* The same code as main/sound_commands.c, with the addresses of m_napalm (tools/clone.py). */
#include "ff7.h"
void StartNapalmOnTargets(void);
void StartNapalmEffect(void);

/*
 * @routine m_napalm 801B0000 StartNapalmEffect
 * WHAT IT DOES: Calls StartNapalmOnTargets, which starts Napalm.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartNapalmEffect(void)
{
    StartNapalmOnTargets();
}
