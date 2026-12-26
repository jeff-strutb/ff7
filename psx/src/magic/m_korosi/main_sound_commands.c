/* The same code as main/sound_commands.c, with the addresses of m_korosi (tools/clone.py). */
#include "ff7.h"
void StartKorosiTasks(void);
void StartKorosiEffect(void);

/*
 * @routine m_korosi 801B0054 StartKorosiEffect
 * WHAT IT DOES: Calls StartKorosiTasks, which starts the attack.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartKorosiEffect(void)
{
    StartKorosiTasks();
}
