/* The same code as main/sound_commands.c, with the addresses of m_kusai (tools/clone.py). */
#include "ff7.h"
void BeginBadBreath(void);
void StartBadBreathEffect(void);

/*
 * @routine m_kusai 801B0054 StartBadBreathEffect
 * WHAT IT DOES: Calls BeginBadBreath, which starts the enemy skill Bad Breath.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartBadBreathEffect(void)
{
    BeginBadBreath();
}
