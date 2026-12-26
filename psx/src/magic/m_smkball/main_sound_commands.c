/* The same code as main/sound_commands.c, with the addresses of m_smkball (tools/clone.py). */
#include "ff7.h"
void StartSmokeBombTask(void);
void StartSmokeBombEffect(void);

/*
 * @routine m_smkball 801B0000 StartSmokeBombEffect
 * WHAT IT DOES: Calls StartSmokeBombTask, which starts the smoke bomb.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartSmokeBombEffect(void)
{
    StartSmokeBombTask();
}
