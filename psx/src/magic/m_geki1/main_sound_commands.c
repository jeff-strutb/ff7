/* The same code as main/sound_commands.c, with the addresses of m_geki1 (tools/clone.py). */
#include "ff7.h"
void StartGroundShock(void);
void PlayGroundShock(void);

/*
 * @routine m_geki1 801B0000 PlayGroundShock
 * WHAT IT DOES: Calls StartGroundShock, which starts the attack Ground Shock.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void PlayGroundShock(void)
{
    StartGroundShock();
}
