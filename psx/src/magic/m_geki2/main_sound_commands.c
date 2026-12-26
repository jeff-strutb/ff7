/* The same code as main/sound_commands.c, with the addresses of m_geki2 (tools/clone.py). */
#include "ff7.h"
void StartGreatGroundShock(void);
void StartGreatGroundShockEffect(void);

/*
 * @routine m_geki2 801B0000 StartGreatGroundShockEffect
 * WHAT IT DOES: Calls StartGreatGroundShock, which starts the attack Great Ground Shock.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartGreatGroundShockEffect(void)
{
    StartGreatGroundShock();
}
