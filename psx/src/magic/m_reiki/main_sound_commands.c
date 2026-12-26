/* The same code as main/sound_commands.c, with the addresses of m_reiki (tools/clone.py). */
#include "ff7.h"
void StartColdWaveTask(void);
void StartColdWaveEffect(void);

/*
 * @routine m_reiki 801B0000 StartColdWaveEffect
 * WHAT IT DOES: Calls StartColdWaveTask, which starts Cold Wave.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartColdWaveEffect(void)
{
    StartColdWaveTask();
}
