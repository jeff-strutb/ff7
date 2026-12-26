/* The same code as main/sound_commands.c, with the addresses of m_heatbu (tools/clone.py). */
#include "ff7.h"
void StartHeatbuTasks(void);
void StartHeatbuEffect(void);

/*
 * @routine m_heatbu 801B0054 StartHeatbuEffect
 * WHAT IT DOES: Calls StartHeatbuTasks, which loads the texture and starts the attack with its sound.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartHeatbuEffect(void)
{
    StartHeatbuTasks();
}
