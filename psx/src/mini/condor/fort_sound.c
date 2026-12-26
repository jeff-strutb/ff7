/* The sounds of the battle. */
#include "condor.h"

/*
 * @routine condor 800A5210 PlayFortSound
 * WHAT IT DOES: Plays a sound of the battle, from the middle.
 * HOW: Channel 0 of the battle is command 39 of the sound driver. Sound 0 ends the one that plays there.
 * Entry: the sound, the channel. Exit: nothing.
 */
void PlayFortSound(s16 id, s16 channel)
{
    sound_command = channel + 39;
    sound_first_value = 64;
    sound_second_value = id;
    RunSoundCommand();
}
