/* The end of the shooting coaster: its music and its sounds fade out. */
#include "ff7.h"
#include "coaster.h"

/*
 * @routine jet 800A2938 FadeCoasterSounds
 * WHAT IT DOES: Lets the music and the sounds fade out.
 * HOW: Commands 193 and 185 of the sound program, over 240 steps down to 0.
 * Entry: nothing. Exit: the sound program works on it.
 */
void FadeCoasterSounds(void)
{
    sound_command.command = 193;
    sound_command.values[0] = 240;
    sound_command.values[1] = 0;
    RunSoundCommand();
    sound_command.command = 185;
    sound_command.values[0] = 240;
    sound_command.values[1] = 0;
    RunSoundCommand();
}
