/* The same code as main/sound_commands.c, with the addresses of m_refrec (tools/clone.py). */
#include "ff7.h"
void StartReflectTasks(void);
void StartReflectEffect(void);

/*
 * @routine m_refrec 801B0000 StartReflectEffect
 * WHAT IT DOES: Calls StartReflectTasks, which starts Reflect at all targets.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartReflectEffect(void)
{
    StartReflectTasks();
}
