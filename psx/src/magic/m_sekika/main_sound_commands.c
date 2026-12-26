/* The same code as main/sound_commands.c, with the addresses of m_sekika (tools/clone.py). */
#include "ff7.h"
void StartPetrifyRayOnTargets(void);
void StartPetrifyRayEffect(void);

/*
 * @routine m_sekika 801B0008 StartPetrifyRayEffect
 * WHAT IT DOES: Calls StartPetrifyRayOnTargets, which starts the whole effect.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartPetrifyRayEffect(void)
{
    StartPetrifyRayOnTargets();
}
