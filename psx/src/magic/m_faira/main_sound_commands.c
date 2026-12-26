/* The same code as main/sound_commands.c, with the addresses of m_faira (tools/clone.py). */
#include "ff7.h"
void StartFire2OnTargets(void);
void StartFire2Effect(void);

/*
 * @routine m_faira 801B0000 StartFire2Effect
 * WHAT IT DOES: Calls StartFire2OnTargets, which starts the spell Fire 2 on all its targets at once.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartFire2Effect(void)
{
    StartFire2OnTargets();
}
