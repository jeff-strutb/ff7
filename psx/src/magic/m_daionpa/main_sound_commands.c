/* The same code as main/sound_commands.c, with the addresses of m_daionpa (tools/clone.py). */
#include "ff7.h"
void StartGreatSoundWave(void);
void PlayGreatSoundWave(void);

/*
 * @routine m_daionpa 801B0000 PlayGreatSoundWave
 * WHAT IT DOES: Calls StartGreatSoundWave, which starts Great Sound Wave: its packets, its textures, its first sound and the task that runs
 *      it, and lets the stage go dark and blue.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void PlayGreatSoundWave(void)
{
    StartGreatSoundWave();
}
