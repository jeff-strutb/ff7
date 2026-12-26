/* The same code as main/sound_commands.c, with the addresses of m_magma (tools/clone.py). */
#include "ff7.h"
void StartMagmaTargets(void);
void StartMagmaEffect(void);

/*
 * @routine m_magma 801B0000 StartMagmaEffect
 * WHAT IT DOES: Calls StartMagmaTargets, which starts Magma.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartMagmaEffect(void)
{
    StartMagmaTargets();
}
