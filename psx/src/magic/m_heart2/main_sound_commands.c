/* The same code as main/sound_commands.c, with the addresses of m_heart2 (tools/clone.py). */
#include "ff7.h"
void StartHeartVortex(void);
void StartHeartVortexEffect(void);

/*
 * @routine m_heart2 801B0054 StartHeartVortexEffect
 * WHAT IT DOES: Calls StartHeartVortex, which gets the attack with a card ready.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartHeartVortexEffect(void)
{
    StartHeartVortex();
}
