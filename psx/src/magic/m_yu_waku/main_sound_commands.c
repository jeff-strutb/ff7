/* The same code as main/sound_commands.c, with the addresses of m_yu_waku (tools/clone.py). */
#include "ff7.h"
void StartFascinationOnTargets(void);
void StartFascinationEffect(void);

/*
 * @routine m_yu_waku 801B0000 StartFascinationEffect
 * WHAT IT DOES: Calls StartFascinationOnTargets, which starts a heart for each target, with the sound, and makes the stage violet.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartFascinationEffect(void)
{
    StartFascinationOnTargets();
}
