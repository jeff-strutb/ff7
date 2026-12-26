/* The same code as main/sound_commands.c, with the addresses of m_onpa (tools/clone.py). */
#include "ff7.h"
void StartSoundWaveOnTargets(void);
void StartSoundWaveEffect(void);

/*
 * @routine m_onpa 801B0000 StartSoundWaveEffect
 * WHAT IT DOES: Calls StartSoundWaveOnTargets, which starts the attack Sound Wave on all its targets.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartSoundWaveEffect(void)
{
    StartSoundWaveOnTargets();
}
