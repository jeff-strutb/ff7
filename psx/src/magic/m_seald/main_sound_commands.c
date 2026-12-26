/* The same code as main/sound_commands.c, with the addresses of m_seald (tools/clone.py). */
#include "ff7.h"
void StartShieldTasks(void);
void StartShieldEffect(void);

/*
 * @routine m_seald 801B0054 StartShieldEffect
 * WHAT IT DOES: Calls StartShieldTasks, which starts Shield.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartShieldEffect(void)
{
    StartShieldTasks();
}
