/* The same code as main/sound_commands.c, with the addresses of m_thundg2 (tools/clone.py). */
#include "ff7.h"
void StartBolt3AllTasks(void);
void StartBolt3AllEffect(void);

/*
 * @routine m_thundg2 801B000C StartBolt3AllEffect
 * WHAT IT DOES: Calls StartBolt3AllTasks, which starts the spell Bolt 3 on all targets.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartBolt3AllEffect(void)
{
    StartBolt3AllTasks();
}
