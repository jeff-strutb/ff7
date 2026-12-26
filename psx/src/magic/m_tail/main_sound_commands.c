/* The same code as main/sound_commands.c, with the addresses of m_tail (tools/clone.py). */
#include "ff7.h"
void AimTailLaser(void);
void StartTailLaserEffect(void);

/*
 * @routine m_tail 801B0000 StartTailLaserEffect
 * WHAT IT DOES: Calls AimTailLaser, which starts the attack Tail Laser.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartTailLaserEffect(void)
{
    AimTailLaser();
}
