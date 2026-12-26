/* The same code as main/sound_commands.c, with the addresses of m_beata (tools/clone.py). */
#include "ff7.h"
void BeginBeta(void);
void StartBetaEffect(void);

/*
 * @routine m_beata 801B0054 StartBetaEffect
 * WHAT IT DOES: Calls BeginBeta, which starts Beta.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartBetaEffect(void)
{
    BeginBeta();
}
