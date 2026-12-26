/* The same code as main/sound_commands.c, with the addresses of m_osen (tools/clone.py). */
#include "ff7.h"
void StartPollutionTask(void);
void StartPollutionEffect(void);

/*
 * @routine m_osen 801B0000 StartPollutionEffect
 * WHAT IT DOES: Calls StartPollutionTask, which starts the attack on all its targets at once.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartPollutionEffect(void)
{
    StartPollutionTask();
}
