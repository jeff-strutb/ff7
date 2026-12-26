/* The same code as main/sound_commands.c, with the addresses of m_almighty (tools/clone.py). */
#include "ff7.h"
void StartRemedyTargets(void);
void StartRemedyEffect(void);

/*
 * @routine m_almighty 801B0000 StartRemedyEffect
 * WHAT IT DOES: Calls StartRemedyTargets, which starts the whole effect.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartRemedyEffect(void)
{
    StartRemedyTargets();
}
