/* The same code as main/sound_commands.c, with the addresses of m_queik (tools/clone.py). */
#include "ff7.h"
void StartQuake1Tasks(void);
void StartQuake1Effect(void);

/*
 * @routine m_queik 801B0054 StartQuake1Effect
 * WHAT IT DOES: Calls StartQuake1Tasks, which starts the spell Quake.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartQuake1Effect(void)
{
    StartQuake1Tasks();
}
