/* The same code as main/sound_commands.c, with the addresses of m_comet (tools/clone.py). */
#include "ff7.h"
void StartCometOnTargets(void);
void PlayComet(void);

/*
 * @routine m_comet 801B0000 PlayComet
 * WHAT IT DOES: Calls StartCometOnTargets, which starts Comet.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void PlayComet(void)
{
    StartCometOnTargets();
}
