/* The same code as main/sound_commands.c, with the addresses of m_mabaria (tools/clone.py). */
#include "ff7.h"
void StartMBarrierOnTargets(void);
void StartMBarrierEffect(void);

/*
 * @routine m_mabaria 801B0000 StartMBarrierEffect
 * WHAT IT DOES: Calls StartMBarrierOnTargets, which begins MBarrier.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartMBarrierEffect(void)
{
    StartMBarrierOnTargets();
}
