/* The same code as main/sound_commands.c, with the addresses of m_mizu (tools/clone.py). */
#include "ff7.h"
void StartMizuTargets(void);
void StartMizuEffect(void);

/*
 * @routine m_mizu 801B0000 StartMizuEffect
 * WHAT IT DOES: Calls StartMizuTargets, which starts the attack.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartMizuEffect(void)
{
    StartMizuTargets();
}
