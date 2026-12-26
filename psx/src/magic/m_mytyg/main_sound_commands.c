/* The same code as main/sound_commands.c, with the addresses of m_mytyg (tools/clone.py). */
#include "ff7.h"
void BeginBigGuard(void);
void StartBigGuardEffect(void);

/*
 * @routine m_mytyg 801B0054 StartBigGuardEffect
 * WHAT IT DOES: Calls BeginBigGuard, which starts Big Guard.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartBigGuardEffect(void)
{
    BeginBigGuard();
}
