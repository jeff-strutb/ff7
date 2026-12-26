/* The same code as main/sound_commands.c, with the addresses of m_dokueki (tools/clone.py). */
#include "ff7.h"
void PlayPoisonFluid(void);
void StartPoisonFluidEffect(void);

/*
 * @routine m_dokueki 801B0000 StartPoisonFluidEffect
 * WHAT IT DOES: Calls PlayPoisonFluid, which starts the attack.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartPoisonFluidEffect(void)
{
    PlayPoisonFluid();
}
