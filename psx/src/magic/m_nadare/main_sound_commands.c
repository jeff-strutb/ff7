/* The same code as main/sound_commands.c, with the addresses of m_nadare (tools/clone.py). */
#include "ff7.h"
void StartNadareTask(void);
void StartNadareEffect(void);

/*
 * @routine m_nadare 801B0000 StartNadareEffect
 * WHAT IT DOES: Calls StartNadareTask, which starts the avalanche.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartNadareEffect(void)
{
    StartNadareTask();
}
