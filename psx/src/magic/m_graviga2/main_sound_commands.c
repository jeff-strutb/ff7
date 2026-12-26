/* The same code as main/sound_commands.c, with the addresses of m_graviga2 (tools/clone.py). */
#include "ff7.h"
void StartDemi3OnAllTargets(void);
void StartDemi3AllEffect(void);

/*
 * @routine m_graviga2 801B0000 StartDemi3AllEffect
 * WHAT IT DOES: Calls StartDemi3OnAllTargets, which starts the spell Demi3 when it goes at all enemies.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartDemi3AllEffect(void)
{
    StartDemi3OnAllTargets();
}
