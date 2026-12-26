/* The same code as main/sound_commands.c, with the addresses of m_tbreath (tools/clone.py). */
#include "ff7.h"
void StartElectricBlastTask(void);
void StartElectricBlastEffect(void);

/*
 * @routine m_tbreath 801B0000 StartElectricBlastEffect
 * WHAT IT DOES: Calls StartElectricBlastTask, which starts Electric Blast.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartElectricBlastEffect(void)
{
    StartElectricBlastTask();
}
