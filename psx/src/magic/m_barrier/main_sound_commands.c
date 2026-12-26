/* The same code as main/sound_commands.c, with the addresses of m_barrier (tools/clone.py). */
#include "ff7.h"
void StartBarrierSpellOnTargets(void);
void StartBarrierSpell(void);

/*
 * @routine m_barrier 801B0000 StartBarrierSpell
 * WHAT IT DOES: Calls StartBarrierSpellOnTargets, which starts Barrier.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartBarrierSpell(void)
{
    StartBarrierSpellOnTargets();
}
