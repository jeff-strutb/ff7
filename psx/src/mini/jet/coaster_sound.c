/* The shooting coaster's sounds. */
#include "ff7.h"
#include "coaster.h"

/*
 * @routine jet 800A2860 StartCoasterSounds
 * WHAT IT DOES: Starts the ride's music, and the noise of the car without any volume.
 * HOW: Six commands to the sound driver: the loaded song, three settings of the music, then the volume of the channel of
 *      sound 375 before that sound is started on it.
 * Entry: nothing. Exit: nothing.
 */
void StartCoasterSounds(void)
{
    sound_command.command = 16;
    sound_command.values[0] = coaster_song;
    RunSoundCommand();
    sound_command.command = 192;
    sound_command.values[0] = 127;
    RunSoundCommand();
    sound_command.command = 184;
    sound_command.values[0] = 127;
    RunSoundCommand();
    sound_command.command = 188;
    sound_command.values[0] = 0;
    RunSoundCommand();
    sound_command.command = 162;
    sound_command.values[0] = 0;
    RunSoundCommand();
    sound_command.command = 42;
    sound_command.values[0] = 64;
    sound_command.values[1] = 375;
    RunSoundCommand();
}

/*
 * @routine jet 800A29AC PlayCoasterSound
 * WHAT IT DOES: Plays a sound of the ride.
 * HOW: Two channels take turns, so that a sound does not cut off the one before it.
 * Entry: the number of the sound. Exit: coaster_sound_channel is the channel that was used.
 */
void PlayCoasterSound(s16 sound)
{
    s32 channel;

    channel = (coaster_sound_channel + 1) & 1;
    coaster_sound_channel = channel;
    if (channel == 0) {
        sound_command.command = 176;
        sound_command.values[0] = 0;
        RunSoundCommand();
        sound_command.command = 40;
        sound_command.values[0] = 64;
        sound_command.values[1] = sound;
        RunSoundCommand();
    }
    if (coaster_sound_channel == 1) {
        sound_command.command = 177;
        sound_command.values[0] = 0;
        RunSoundCommand();
        sound_command.command = 41;
        sound_command.values[0] = 64;
        sound_command.values[1] = sound;
        RunSoundCommand();
    }
}

/*
 * @routine jet 800A2AA0 SetBeamSound
 * WHAT IT DOES: Makes the noise of the beams: it starts it, sets how loud it is, and stops it.
 * HOW: Sound 555 is started when there was no volume before. A volume of 0 plays sound 0 in its place, which ends it.
 * Entry: the volume, 0 when the beams are off. Exit: coaster_last_beam_volume is the volume for the next call.
 */
void SetBeamSound(u8 volume)
{
    if (coaster_last_beam_volume == 0 && volume > 0) {
        sound_command.command = 43;
        sound_command.values[0] = 64;
        sound_command.values[1] = 555;
        RunSoundCommand();
    }
    if (volume > 0) {
        coaster_beam_volume = volume;
        sound_command.command = 179;
        sound_command.values[0] = volume;
        RunSoundCommand();
        coaster_last_beam_volume = volume;
    } else {
        sound_command.command = 43;
        sound_command.values[0] = 64;
        sound_command.values[1] = 0;
        RunSoundCommand();
        coaster_last_beam_volume = 0;
    }
}

/*
 * @routine jet 800A2B78 SetCoasterVolumes
 * WHAT IT DOES: Sends the volumes of the car's noise and of the beams to the sound driver, once a frame.
 * HOW: Two commands, one for each channel.
 * Entry: nothing. Exit: nothing.
 */
void SetCoasterVolumes(void)
{
    sound_command.command = 162;
    sound_command.values[0] = coaster_car_volume;
    RunSoundCommand();
    sound_command.command = 163;
    sound_command.values[0] = coaster_beam_volume;
    RunSoundCommand();
}
