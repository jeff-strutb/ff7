/* The same code as main/sound_commands.c, with the addresses of m_queir (tools/clone.py). */
#include "ff7.h"
void StartQuake2Tasks(void);
void StartQuake2Effect(void);

/*
 * @routine m_queir 801B0074 StartQuake2Effect
 * WHAT IT DOES: Calls StartQuake2Tasks, which starts the spell.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartQuake2Effect(void)
{
    StartQuake2Tasks();
}
