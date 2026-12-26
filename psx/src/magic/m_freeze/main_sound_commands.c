/* The same code as main/sound_commands.c, with the addresses of m_freeze (tools/clone.py). */
#include "ff7.h"
void StartFreeze(void);
void StartFreezeEffect(void);

/*
 * @routine m_freeze 801B0000 StartFreezeEffect
 * WHAT IT DOES: Calls StartFreeze, which starts the spell Freeze.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartFreezeEffect(void)
{
    StartFreeze();
}
