/* The same code as main/sound_commands.c, with the addresses of m_wall (tools/clone.py). */
#include "ff7.h"
void StartWallTasks(void);
void StartWallEffect(void);

/*
 * @routine m_wall 801B0000 StartWallEffect
 * WHAT IT DOES: Calls StartWallTasks, which starts the spell Wall: a barrier of one and a half times the model's size and half dark, on the
 *      targets.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartWallEffect(void)
{
    StartWallTasks();
}
