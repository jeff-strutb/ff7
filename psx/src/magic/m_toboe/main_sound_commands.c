/* The same code as main/sound_commands.c, with the addresses of m_toboe (tools/clone.py). */
#include "ff7.h"
void StartWarCryOnTargets(void);
void StartWarCryEffect(void);

/*
 * @routine m_toboe 801B0000 StartWarCryEffect
 * WHAT IT DOES: Calls StartWarCryOnTargets, which starts the attack.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartWarCryEffect(void)
{
    StartWarCryOnTargets();
}
