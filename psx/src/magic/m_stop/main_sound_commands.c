/* The same code as main/sound_commands.c, with the addresses of m_stop (tools/clone.py). */
#include "ff7.h"
void StartStopTasks(void);
void StartStopEffect(void);

/*
 * @routine m_stop 801B0054 StartStopEffect
 * WHAT IT DOES: Calls StartStopTasks, which starts the magic Stop.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartStopEffect(void)
{
    StartStopTasks();
}
