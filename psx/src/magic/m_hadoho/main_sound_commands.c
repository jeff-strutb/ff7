/* The same code as main/sound_commands.c, with the addresses of m_hadoho (tools/clone.py). */
#include "ff7.h"
void StartWaveCannon(void);
void StartWaveCannonEffect(void);

/*
 * @routine m_hadoho 801B0000 StartWaveCannonEffect
 * WHAT IT DOES: Calls StartWaveCannon, which starts the wave cannon.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartWaveCannonEffect(void)
{
    StartWaveCannon();
}
