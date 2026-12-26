/* The same code as main/sound_commands.c, with the addresses of m_fire (tools/clone.py). */
#include "ff7.h"
void MagicNothing(void);
void CallNothingForFire(void);

/*
 * @routine m_fire 801B037C CallNothingForFire
 * WHAT IT DOES: Calls MagicNothing, which does nothing.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void CallNothingForFire(void)
{
    MagicNothing();
}
