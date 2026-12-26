/* The same code as main/sound_commands.c, with the addresses of m_slow (tools/clone.py). */
#include "ff7.h"
void StartSlowTasks(void);
void StartSlowEffect(void);

/*
 * @routine m_slow 801B0000 StartSlowEffect
 * WHAT IT DOES: Calls StartSlowTasks, which starts Slow.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartSlowEffect(void)
{
    StartSlowTasks();
}
