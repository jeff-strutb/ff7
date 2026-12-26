/* The same code as main/sound_commands.c, with the addresses of m_elevator (tools/clone.py). */
#include "ff7.h"
void StartWallShots(void);
void StartWallShotsEffect(void);

/*
 * @routine m_elevator 801B0000 StartWallShotsEffect
 * WHAT IT DOES: Calls StartWallShots, which starts the shots on the wall of the lift.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartWallShotsEffect(void)
{
    StartWallShots();
}
