/* The same code as main/sound_commands.c, with the addresses of m_rmissile (tools/clone.py). */
#include "ff7.h"
void StartMissileVolleyOnTargets(void);
void StartMissileVolleyEffect(void);

/*
 * @routine m_rmissile 801B0000 StartMissileVolleyEffect
 * WHAT IT DOES: Calls StartMissileVolleyOnTargets, which starts the volley of missiles.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartMissileVolleyEffect(void)
{
    StartMissileVolleyOnTargets();
}
