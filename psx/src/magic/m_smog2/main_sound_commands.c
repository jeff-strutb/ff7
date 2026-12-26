/* The same code as main/sound_commands.c, with the addresses of m_smog2 (tools/clone.py). */
#include "ff7.h"
void StartSmogOnTargets(void);
void StartSmogEffect(void);

/*
 * @routine m_smog2 801B0000 StartSmogEffect
 * WHAT IT DOES: Calls StartSmogOnTargets, which starts Smog on all its targets.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartSmogEffect(void)
{
    StartSmogOnTargets();
}
