/* The same code as main/sound_commands.c, with the addresses of m_queig (tools/clone.py). */
#include "ff7.h"
void StartQuake3Tasks(void);
void StartQuake3Effect(void);

/*
 * @routine m_queig 801B0054 StartQuake3Effect
 * WHAT IT DOES: Calls StartQuake3Tasks, which starts the spell.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartQuake3Effect(void)
{
    StartQuake3Tasks();
}
