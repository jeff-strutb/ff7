/* The same code as main/sound_commands.c, with the addresses of m_shower (tools/clone.py). */
#include "ff7.h"
void StartPoisonShowerOnTargets(void);
void StartPoisonShowerEffect(void);

/*
 * @routine m_shower 801B0000 StartPoisonShowerEffect
 * WHAT IT DOES: Calls StartPoisonShowerOnTargets, which starts the poison shower.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartPoisonShowerEffect(void)
{
    StartPoisonShowerOnTargets();
}
