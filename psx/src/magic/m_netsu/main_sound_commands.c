/* The same code as main/sound_commands.c, with the addresses of m_netsu (tools/clone.py). */
#include "ff7.h"
void StartHeatWaveEffect(void);
void PlayHeatWave(void);

/*
 * @routine m_netsu 801B0000 PlayHeatWave
 * WHAT IT DOES: Calls StartHeatWaveEffect, which starts Heat Wave.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void PlayHeatWave(void)
{
    StartHeatWaveEffect();
}
