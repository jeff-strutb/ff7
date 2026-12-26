/* The same code as main/sound_commands.c, with the addresses of m_yami (tools/clone.py). */
#include "ff7.h"
void StartConfuMissileOnTargets(void);
void StartConfuMissileEffect(void);

/*
 * @routine m_yami 801B0000 StartConfuMissileEffect
 * WHAT IT DOES: Calls StartConfuMissileOnTargets, which starts the attack.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartConfuMissileEffect(void)
{
    StartConfuMissileOnTargets();
}
