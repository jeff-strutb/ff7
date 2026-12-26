/* The same code as main/sound_commands.c, with the addresses of m_thunder (tools/clone.py). */
#include "ff7.h"
void StartBolt1Targets(void);
void StartBolt1Effect(void);

/*
 * @routine m_thunder 801B0000 StartBolt1Effect
 * WHAT IT DOES: Calls StartBolt1Targets, which starts the spell Bolt.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartBolt1Effect(void)
{
    StartBolt1Targets();
}
