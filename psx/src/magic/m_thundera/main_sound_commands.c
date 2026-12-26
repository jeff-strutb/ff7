/* The same code as main/sound_commands.c, with the addresses of m_thundera (tools/clone.py). */
#include "ff7.h"
void StartBolt2Tasks(void);
void StartBolt2Effect(void);

/*
 * @routine m_thundera 801B0000 StartBolt2Effect
 * WHAT IT DOES: Calls StartBolt2Tasks, which starts the spell Bolt 2.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartBolt2Effect(void)
{
    StartBolt2Tasks();
}
