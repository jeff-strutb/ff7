/* The same code as main/sound_commands.c, with the addresses of m_rocket (tools/clone.py). */
#include "ff7.h"
void StartRocketOnTargets(void);
void StartRocketEffect(void);

/*
 * @routine m_rocket 801B0000 StartRocketEffect
 * WHAT IT DOES: Calls StartRocketOnTargets, which starts the attack.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartRocketEffect(void)
{
    StartRocketOnTargets();
}
