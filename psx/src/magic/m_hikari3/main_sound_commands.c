/* The same code as main/sound_commands.c, with the addresses of m_hikari3 (tools/clone.py). */
#include "ff7.h"
void StartRedHikariTasks(void);
void StartRedHikariEffect(void);

/*
 * @routine m_hikari3 801B0000 StartRedHikariEffect
 * WHAT IT DOES: Calls StartRedHikariTasks, which loads the textures and starts the attack on every target.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartRedHikariEffect(void)
{
    StartRedHikariTasks();
}
