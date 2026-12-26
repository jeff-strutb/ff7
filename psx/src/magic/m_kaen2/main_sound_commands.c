/* The same code as main/sound_commands.c, with the addresses of m_kaen2 (tools/clone.py). */
#include "ff7.h"
void StartKaen2Targets(void);
void StartKaen2Effect(void);

/*
 * @routine m_kaen2 801B0000 StartKaen2Effect
 * WHAT IT DOES: Calls StartKaen2Targets, which starts the attack on the targets.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartKaen2Effect(void)
{
    StartKaen2Targets();
}
