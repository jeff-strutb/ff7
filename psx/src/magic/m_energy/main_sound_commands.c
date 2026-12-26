/* The same code as main/sound_commands.c, with the addresses of m_energy (tools/clone.py). */
#include "ff7.h"
void StartEnergyShot(void);
void StartEnergyShotEffect(void);

/*
 * @routine m_energy 801B0000 StartEnergyShotEffect
 * WHAT IT DOES: Calls StartEnergyShot, which starts the energy shot.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartEnergyShotEffect(void)
{
    StartEnergyShot();
}
