/* The same code as main/sound_commands.c, with the addresses of m_re_do (tools/clone.py). */
#include "ff7.h"
void StartBlueEnergyBallTask(void);
void StartBlueEnergyBallEffect(void);

/*
 * @routine m_re_do 801B0000 StartBlueEnergyBallEffect
 * WHAT IT DOES: Calls StartBlueEnergyBallTask, which starts the ball of blue energy.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartBlueEnergyBallEffect(void)
{
    StartBlueEnergyBallTask();
}
