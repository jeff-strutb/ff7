/* The same code as main/sound_commands.c, with the addresses of m_southern (tools/clone.py). */
#include "ff7.h"
void StartSouthernCrossTask(void);
void StartSouthernCrossEffect(void);

/*
 * @routine m_southern 801B0000 StartSouthernCrossEffect
 * WHAT IT DOES: Calls StartSouthernCrossTask, which starts Southern Cross.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartSouthernCrossEffect(void)
{
    StartSouthernCrossTask();
}
