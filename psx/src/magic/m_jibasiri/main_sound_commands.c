/* The same code as main/sound_commands.c, with the addresses of m_jibasiri (tools/clone.py). */
#include "ff7.h"
void StartJibasiriTargets(void);
void StartJibasiriEffect(void);

/*
 * @routine m_jibasiri 801B0000 StartJibasiriEffect
 * WHAT IT DOES: Calls StartJibasiriTargets, which starts the attack on the targets.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartJibasiriEffect(void)
{
    StartJibasiriTargets();
}
