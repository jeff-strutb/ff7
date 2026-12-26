/* The same code as main/sound_commands.c, with the addresses of m_night (tools/clone.py). */
#include "ff7.h"
void StartNightmareTasks(void);
void StartNightmare(void);

/*
 * @routine m_night 801B0054 StartNightmare
 * WHAT IT DOES: Calls StartNightmareTasks, which gets Nightmare ready.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartNightmare(void)
{
    StartNightmareTasks();
}
