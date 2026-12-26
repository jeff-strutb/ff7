/* The same code as main/sound_commands.c, with the addresses of m_flea (tools/clone.py). */
#include "ff7.h"
void StartFlareOnTarget(void);
void StartFlareEffect(void);

/*
 * @routine m_flea 801B0054 StartFlareEffect
 * WHAT IT DOES: Calls StartFlareOnTarget, which starts the spell Flare on the first of the targets.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartFlareEffect(void)
{
    StartFlareOnTarget();
}
