/* The same code as main/sound_commands.c, with the addresses of m_slipl (tools/clone.py). */
#include "ff7.h"
void StartSleepelTasks(void);
void StartSleepelEffect(void);

/*
 * @routine m_slipl 801B0054 StartSleepelEffect
 * WHAT IT DOES: Calls StartSleepelTasks, which starts Sleepel on all its targets.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartSleepelEffect(void)
{
    StartSleepelTasks();
}
