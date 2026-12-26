/* The same code as main/sound_commands.c, with the addresses of m_hado (tools/clone.py). */
#include "ff7.h"
void StartWaveShot(void);
void StartWaveShotEffect(void);

/*
 * @routine m_hado 801B0000 StartWaveShotEffect
 * WHAT IT DOES: Calls StartWaveShot, which starts the wave shot.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartWaveShotEffect(void)
{
    StartWaveShot();
}
