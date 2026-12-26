/* The same code as main/sound_commands.c, with the addresses of m_saikyo (tools/clone.py). */
#include "ff7.h"
void StartSonicBlastTask(void);
void StartSonicBlastEffect(void);

/*
 * @routine m_saikyo 801B0000 StartSonicBlastEffect
 * WHAT IT DOES: Calls StartSonicBlastTask, which starts Sonic Blast.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartSonicBlastEffect(void)
{
    StartSonicBlastTask();
}
