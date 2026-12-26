/* The same code as main/sound_commands.c, with the addresses of m_heist (tools/clone.py). */
#include "ff7.h"
void StartHasteTasks(void);
void StartHasteEffect(void);

/*
 * @routine m_heist 801B0054 StartHasteEffect
 * WHAT IT DOES: Calls StartHasteTasks, which loads the texture and starts Haste with its sound.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartHasteEffect(void)
{
    StartHasteTasks();
}
