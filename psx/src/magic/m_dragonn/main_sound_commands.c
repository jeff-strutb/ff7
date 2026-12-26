/* The same code as main/sound_commands.c, with the addresses of m_dragonn (tools/clone.py). */
#include "ff7.h"
void BeginDragonForce(void);
void StartDragonForceEffect(void);

/*
 * @routine m_dragonn 801B0054 StartDragonForceEffect
 * WHAT IT DOES: Calls BeginDragonForce, which starts Dragon Force.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartDragonForceEffect(void)
{
    BeginDragonForce();
}
