#include "game.h"

/* WHAT IT DOES: Points the sound command of the field at its record.
 * HOW: Stores the address.
 * Entry: nothing.
 * Exit: nothing; soundCommand is set. */
/* @implements 0x00645FC0 ff7 SetSoundCommandBuffer */
void SetSoundCommandBuffer(void)
{
    soundCommand = (FieldSoundCommand *)soundCommandBuffer;
}

/* WHAT IT DOES: Points the sound state of the field at its record.
 * HOW: Stores the address.
 * Entry: nothing.
 * Exit: nothing; soundState is set. */
/* @implements 0x00645FCF ff7 SetSoundStateBuffer */
void SetSoundStateBuffer(void)
{
    soundState = (FieldSoundState *)soundStateBuffer;
}

/* WHAT IT DOES: Does nothing.
 * HOW: Empty function.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00645FDE ff7 FieldSoundStubFirst */
void FieldSoundStubFirst(void)
{
}

/* WHAT IT DOES: Does nothing.
 * HOW: Empty function.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00645FE3 ff7 FieldSoundStubSecond */
void FieldSoundStubSecond(void)
{
}

/* WHAT IT DOES: Stops the music of the field.
 * HOW: Sends sound command 240, but only when a field was loaded and the music is not to be
 *      kept.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00645FE8 ff7 StopFieldMusic */
void StopFieldMusic(void)
{
    if (fieldFileLoaded && !fieldMusicKept) {
        soundCommand->command = 240;
        RunSoundCommand(soundCommand->command, 0, 0, 0, 0, 0, 0, 0, 0);
    }
}

/* WHAT IT DOES: Plays a sound effect in the middle.
 * HOW: Sends sound command 32 with 64 as the place between left and right. Does nothing before
 *      a field was loaded.
 * Entry: number of the sound effect.
 * Exit: nothing. */
/* @implements 0x0064602B ff7 PlayFieldSound */
void PlayFieldSound(u16 sound)
{
    if (fieldFileLoaded) {
        soundCommand->command = 32;
        soundCommand->firstParam = 64;
        soundCommand->secondParam = sound;
        RunSoundCommand(soundCommand->command, soundCommand->firstParam, soundCommand->secondParam, 0, 0, 0, 0, 0, 0);
    }
}
