/* The same code as main/sound_commands.c, with the addresses of m_to_seki (tools/clone.py). */
#include "ff7.h"
void StartRockTossOnTargets(void);
void StartRockTossEffect(void);

/*
 * @routine m_to_seki 801B0000 StartRockTossEffect
 * WHAT IT DOES: Calls StartRockTossOnTargets, which starts Rock Toss at all targets.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartRockTossEffect(void)
{
    StartRockTossOnTargets();
}
