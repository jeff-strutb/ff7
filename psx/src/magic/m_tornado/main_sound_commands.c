/* The same code as main/sound_commands.c, with the addresses of m_tornado (tools/clone.py). */
#include "ff7.h"
void StartTornadoTasks(void);
void StartTornadoEffect(void);

/*
 * @routine m_tornado 801B0000 StartTornadoEffect
 * WHAT IT DOES: Calls StartTornadoTasks, which starts the spell.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartTornadoEffect(void)
{
    StartTornadoTasks();
}
