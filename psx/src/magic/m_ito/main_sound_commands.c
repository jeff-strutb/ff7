/* The same code as main/sound_commands.c, with the addresses of m_ito (tools/clone.py). */
#include "ff7.h"
void StartItoTargets(void);
void StartItoEffect(void);

/*
 * @routine m_ito 801B0000 StartItoEffect
 * WHAT IT DOES: Calls StartItoTargets, which starts the effect: its packets, its textures, its sound, and one task for each target, four
 *      frames apart.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartItoEffect(void)
{
    StartItoTargets();
}
