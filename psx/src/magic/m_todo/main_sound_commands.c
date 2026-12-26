/* The same code as main/sound_commands.c, with the addresses of m_todo (tools/clone.py). */
#include "ff7.h"
void StartToadTasks(void);
void StartToadEffect(void);

/*
 * @routine m_todo 801B0054 StartToadEffect
 * WHAT IT DOES: Calls StartToadTasks, which begins Toad.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartToadEffect(void)
{
    StartToadTasks();
}
