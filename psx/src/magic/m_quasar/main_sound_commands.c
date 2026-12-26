/* The same code as main/sound_commands.c, with the addresses of m_quasar (tools/clone.py). */
#include "ff7.h"
void StartKueisaTask(void);
void StartKueisaEffect(void);

/*
 * @routine m_quasar 801B0000 StartKueisaEffect
 * WHAT IT DOES: Calls StartKueisaTask, which starts the effect Quasar.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartKueisaEffect(void)
{
    StartKueisaTask();
}
