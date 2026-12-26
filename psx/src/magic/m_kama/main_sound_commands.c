/* The same code as main/sound_commands.c, with the addresses of m_kama (tools/clone.py). */
#include "ff7.h"
void StartKamaTargets(void);
void StartKamaEffect(void);

/*
 * @routine m_kama 801B0010 StartKamaEffect
 * WHAT IT DOES: Calls StartKamaTargets, which starts the attack.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartKamaEffect(void)
{
    StartKamaTargets();
}
