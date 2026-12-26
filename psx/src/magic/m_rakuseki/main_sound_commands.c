/* The same code as main/sound_commands.c, with the addresses of m_rakuseki (tools/clone.py). */
#include "ff7.h"
void StartFallingRockOnTargets(void);
void StartFallingModelEffect(void);

/*
 * @routine m_rakuseki 801B0020 StartFallingModelEffect
 * WHAT IT DOES: Calls StartFallingRockOnTargets, which starts Falling Rock at all targets.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartFallingModelEffect(void)
{
    StartFallingRockOnTargets();
}
