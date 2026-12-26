/* The same code as main/sound_commands.c, with the addresses of m_pink (tools/clone.py). */
#include "ff7.h"
void StartPinkHeartsTask(void);
void StartPinkHeartsEffect(void);

/*
 * @routine m_pink 801B0000 StartPinkHeartsEffect
 * WHAT IT DOES: Calls StartPinkHeartsTask, which starts the effect with the pink hearts.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartPinkHeartsEffect(void)
{
    StartPinkHeartsTask();
}
