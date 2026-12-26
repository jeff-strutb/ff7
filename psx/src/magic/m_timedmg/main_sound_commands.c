/* The same code as main/sound_commands.c, with the addresses of m_timedmg (tools/clone.py). */
#include "ff7.h"
void StartTimeDamageOnTarget(void);
void StartTimeDamageEffect(void);

/*
 * @routine m_timedmg 801B0000 StartTimeDamageEffect
 * WHAT IT DOES: Calls StartTimeDamageOnTarget, which starts the attack on the first of its targets.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartTimeDamageEffect(void)
{
    StartTimeDamageOnTarget();
}
