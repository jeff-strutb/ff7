/* The same code as main/sound_commands.c, with the addresses of m_wep3 (tools/clone.py). */
#include "ff7.h"
void StartEmeraldBeamTasks(void);
void StartEmeraldBeamEffect(void);

/*
 * @routine m_wep3 801B0054 StartEmeraldBeamEffect
 * WHAT IT DOES: Calls StartEmeraldBeamTasks, which starts the attack Emerald Beam.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartEmeraldBeamEffect(void)
{
    StartEmeraldBeamTasks();
}
