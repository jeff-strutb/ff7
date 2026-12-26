/* The same code as main/sound_commands.c, with the addresses of m_dethfo (tools/clone.py). */
#include "ff7.h"
void BeginDeathForce(void);
void StartDeathForceEffect(void);

/*
 * @routine m_dethfo 801B0054 StartDeathForceEffect
 * WHAT IT DOES: Calls BeginDeathForce, which starts the enemy skill Death Force.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartDeathForceEffect(void)
{
    BeginDeathForce();
}
