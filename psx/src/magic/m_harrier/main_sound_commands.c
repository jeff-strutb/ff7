/* The same code as main/sound_commands.c, with the addresses of m_harrier (tools/clone.py). */
#include "ff7.h"
void StartHarrierShot(void);
void PlayHarrierShot(void);

/*
 * @routine m_harrier 801B0000 PlayHarrierShot
 * WHAT IT DOES: Calls StartHarrierShot, which loads the textures of the harrier shots, starts them for every target and plays the sound.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void PlayHarrierShot(void)
{
    StartHarrierShot();
}
