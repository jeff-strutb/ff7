/* The same code as main/sound_commands.c, with the addresses of m_kaen (tools/clone.py). */
#include "ff7.h"
void StartKaenTargets(void);
void StartKaenEffect(void);

/*
 * @routine m_kaen 801B0010 StartKaenEffect
 * WHAT IT DOES: Calls StartKaenTargets, which starts the attack.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartKaenEffect(void)
{
    StartKaenTargets();
}
