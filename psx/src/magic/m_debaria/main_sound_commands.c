/* The same code as main/sound_commands.c, with the addresses of m_debaria (tools/clone.py). */
#include "ff7.h"
void StartDeBarrierOnTargets(void);
void StartDeBarrierEffect(void);

/*
 * @routine m_debaria 801B0D4C StartDeBarrierEffect
 * WHAT IT DOES: Calls StartDeBarrierOnTargets, which starts DeBarrier.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartDeBarrierEffect(void)
{
    StartDeBarrierOnTargets();
}
