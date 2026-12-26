/* The same code as main/sound_commands.c, with the addresses of m_thundg1 (tools/clone.py). */
#include "ff7.h"
void StartBolt3OneTasks(void);
void StartBolt3OneEffect(void);

/*
 * @routine m_thundg1 801B000C StartBolt3OneEffect
 * WHAT IT DOES: Calls StartBolt3OneTasks, which starts the spell Bolt 3 on one target.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartBolt3OneEffect(void)
{
    StartBolt3OneTasks();
}
