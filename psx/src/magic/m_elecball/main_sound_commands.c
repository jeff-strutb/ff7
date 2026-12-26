/* The same code as main/sound_commands.c, with the addresses of m_elecball (tools/clone.py). */
#include "ff7.h"
void StartElectricShock(void);
void StartElectricShockEffect(void);

/*
 * @routine m_elecball 801B0000 StartElectricShockEffect
 * WHAT IT DOES: Calls StartElectricShock, which starts the attack Electric Shock.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartElectricShockEffect(void)
{
    StartElectricShock();
}
