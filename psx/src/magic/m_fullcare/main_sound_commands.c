/* The same code as main/sound_commands.c, with the addresses of m_fullcare (tools/clone.py). */
#include "ff7.h"
void StartFullCureOnTargets(void);
void StartFullCureEffect(void);

/*
 * @routine m_fullcare 801B0000 StartFullCureEffect
 * WHAT IT DOES: Calls StartFullCureOnTargets, which starts the whole effect.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartFullCureEffect(void)
{
    StartFullCureOnTargets();
}
