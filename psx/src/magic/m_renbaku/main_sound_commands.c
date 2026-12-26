/* The same code as main/sound_commands.c, with the addresses of m_renbaku (tools/clone.py). */
#include "ff7.h"
void StartChainExplosionTasks(void);
void StartChainExplosionEffect(void);

/*
 * @routine m_renbaku 801B0054 StartChainExplosionEffect
 * WHAT IT DOES: Calls StartChainExplosionTasks, which starts Chain Explosion.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartChainExplosionEffect(void)
{
    StartChainExplosionTasks();
}
