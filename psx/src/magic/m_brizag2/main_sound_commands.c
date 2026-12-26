/* The same code as main/sound_commands.c, with the addresses of m_brizag2 (tools/clone.py). */
#include "ff7.h"
void StartIce3AllTasks(void);
void StartIce3AllEffect(void);

/*
 * @routine m_brizag2 801B0054 StartIce3AllEffect
 * WHAT IT DOES: Calls StartIce3AllTasks, which starts the spell.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartIce3AllEffect(void)
{
    StartIce3AllTasks();
}
