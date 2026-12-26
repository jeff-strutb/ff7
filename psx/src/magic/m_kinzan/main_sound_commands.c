/* The same code as main/sound_commands.c, with the addresses of m_kinzan (tools/clone.py). */
#include "ff7.h"
void StartKinzanTargets(void);
void StartKinzanEffect(void);

/*
 * @routine m_kinzan 801B0000 StartKinzanEffect
 * WHAT IT DOES: Calls StartKinzanTargets, which starts the attack.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartKinzanEffect(void)
{
    StartKinzanTargets();
}
