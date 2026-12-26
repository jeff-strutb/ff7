/* The same code as main/sound_commands.c, with the addresses of m_cometeo (tools/clone.py). */
#include "ff7.h"
void StartComet2OnTargets(void);
void StartComet2Effect(void);

/*
 * @routine m_cometeo 801B0000 StartComet2Effect
 * WHAT IT DOES: Calls StartComet2OnTargets, which starts Comet 2.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartComet2Effect(void)
{
    StartComet2OnTargets();
}
