/* The same code as main/sound_commands.c, with the addresses of m_hikari2 (tools/clone.py). */
#include "ff7.h"
void StartBlueHikariTasks(void);
void StartBlueHikariEffect(void);

/*
 * @routine m_hikari2 801B0000 StartBlueHikariEffect
 * WHAT IT DOES: Calls StartBlueHikariTasks, which loads the textures and starts the attack on every target.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartBlueHikariEffect(void)
{
    StartBlueHikariTasks();
}
