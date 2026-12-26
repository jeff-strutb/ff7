/* The same code as main/sound_commands.c, with the addresses of m_magend (tools/clone.py). */
#include "ff7.h"
void StartMagendTargets(void);
void StartMagendEffect(void);

/*
 * @routine m_magend 801B0000 StartMagendEffect
 * WHAT IT DOES: Calls StartMagendTargets, which starts the effect on the targets.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartMagendEffect(void)
{
    StartMagendTargets();
}
