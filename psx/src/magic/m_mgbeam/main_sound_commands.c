/* The same code as main/sound_commands.c, with the addresses of m_mgbeam (tools/clone.py). */
#include "ff7.h"
void StartMgbeamTargets(void);
void StartMgbeamEffect(void);

/*
 * @routine m_mgbeam 801B0000 StartMgbeamEffect
 * WHAT IT DOES: Calls StartMgbeamTargets, which starts the attack.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartMgbeamEffect(void)
{
    StartMgbeamTargets();
}
