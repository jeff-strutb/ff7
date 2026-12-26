/* The same code as main/sound_commands.c, with the addresses of m_missile (tools/clone.py). */
#include "ff7.h"
void StartMisairuTargets(void);
void StartMisairuEffect(void);

/*
 * @routine m_missile 801B0000 StartMisairuEffect
 * WHAT IT DOES: Calls StartMisairuTargets, which starts the attack.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartMisairuEffect(void)
{
    StartMisairuTargets();
}
