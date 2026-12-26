/* The same code as main/sound_commands.c, with the addresses of m_minimam (tools/clone.py). */
#include "ff7.h"
void StartMiniOnTargets(void);
void StartMiniEffect(void);

/*
 * @routine m_minimam 801B0054 StartMiniEffect
 * WHAT IT DOES: Calls StartMiniOnTargets, which begins Mini.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartMiniEffect(void)
{
    StartMiniOnTargets();
}
