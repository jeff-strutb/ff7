/* The same code as main/sound_commands.c, with the addresses of m_magikal (tools/clone.py). */
#include "ff7.h"
void BeginMagicBreath(void);
void StartMagicBreathEffect(void);

/*
 * @routine m_magikal 801B0054 StartMagicBreathEffect
 * WHAT IT DOES: Calls BeginMagicBreath, which begins the enemy skill Magic Breath.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartMagicBreathEffect(void)
{
    BeginMagicBreath();
}
