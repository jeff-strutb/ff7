/* The same code as main/sound_commands.c, with the addresses of m_hanmmer (tools/clone.py). */
#include "ff7.h"
void BeginMagicHammer(void);
void StartMagicHammerEffect(void);

/*
 * @routine m_hanmmer 801B0054 StartMagicHammerEffect
 * WHAT IT DOES: Calls BeginMagicHammer, which starts a hammer for each target of Magic Hammer.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartMagicHammerEffect(void)
{
    BeginMagicHammer();
}
