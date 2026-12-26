/* The same code as main/sound_commands.c, with the addresses of m_threat (tools/clone.py). */
#include "ff7.h"
void StartKemu1Effect(void);
void StartSmokeShotEffect(void);

/*
 * @routine m_threat 801B0000 StartSmokeShotEffect
 * WHAT IT DOES: Calls StartKemu1Effect, which starts the attack.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartSmokeShotEffect(void)
{
    StartKemu1Effect();
}
