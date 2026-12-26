/* The same code as main/sound_commands.c, with the addresses of m_kona (tools/clone.py). */
#include "ff7.h"
void StartKonaTargets(void);
void StartKonaEffect(void);

/*
 * @routine m_kona 801B0000 StartKonaEffect
 * WHAT IT DOES: Calls StartKonaTargets, which starts the attack with the powder.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartKonaEffect(void)
{
    StartKonaTargets();
}
