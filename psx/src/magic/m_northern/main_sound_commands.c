/* The same code as main/sound_commands.c, with the addresses of m_northern (tools/clone.py). */
#include "ff7.h"
void StartNorthernCrossTask(void);
void StartNorthernCrossEffect(void);

/*
 * @routine m_northern 801B0000 StartNorthernCrossEffect
 * WHAT IT DOES: Calls StartNorthernCrossTask, which starts Northern Cross.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartNorthernCrossEffect(void)
{
    StartNorthernCrossTask();
}
