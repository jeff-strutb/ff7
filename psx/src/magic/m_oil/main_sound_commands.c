/* The same code as main/sound_commands.c, with the addresses of m_oil (tools/clone.py). */
#include "ff7.h"
void StartOilOnTargets(void);
void StartOilEffect(void);

/*
 * @routine m_oil 801B0000 StartOilEffect
 * WHAT IT DOES: Calls StartOilOnTargets, which starts the attack Oil on all its targets.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartOilEffect(void)
{
    StartOilOnTargets();
}
