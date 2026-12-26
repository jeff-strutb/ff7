/* The same code as main/sound_commands.c, with the addresses of m_otsunami (tools/clone.py). */
#include "ff7.h"
void StartBigWaveTask(void);
void StartBigWaveEffect(void);

/*
 * @routine m_otsunami 801B0000 StartBigWaveEffect
 * WHAT IT DOES: Calls StartBigWaveTask, which starts the attack with the great wave.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartBigWaveEffect(void)
{
    StartBigWaveTask();
}
