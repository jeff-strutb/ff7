/* The same code as main/sound_commands.c, with the addresses of m_zenbaku (tools/clone.py). */
#include "ff7.h"
void StartFullBlastTasks(void);
void StartFullBlastEffect(void);

/*
 * @routine m_zenbaku 801B0054 StartFullBlastEffect
 * WHAT IT DOES: Calls StartFullBlastTasks, which starts Full Blast.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartFullBlastEffect(void)
{
    StartFullBlastTasks();
}
