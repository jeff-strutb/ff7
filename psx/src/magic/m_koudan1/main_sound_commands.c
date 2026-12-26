/* The same code as main/sound_commands.c, with the addresses of m_koudan1 (tools/clone.py). */
#include "ff7.h"
void StartKoudan1Targets(void);
void StartKoudan1Effect(void);

/*
 * @routine m_koudan1 801B0030 StartKoudan1Effect
 * WHAT IT DOES: Calls StartKoudan1Targets, which starts the attack with the ball of light.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartKoudan1Effect(void)
{
    StartKoudan1Targets();
}
