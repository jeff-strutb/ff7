/* The same code as main/sound_commands.c, with the addresses of m_sailess (tools/clone.py). */
#include "ff7.h"
void StartSilenceTasks(void);
void StartSilenceEffect(void);

/*
 * @routine m_sailess 801B0054 StartSilenceEffect
 * WHAT IT DOES: Calls StartSilenceTasks, which starts Silence.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartSilenceEffect(void)
{
    StartSilenceTasks();
}
