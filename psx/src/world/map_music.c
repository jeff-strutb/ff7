/* Music and sound of the world map, by commands to the sound driver. */
#include "map_records.h"

extern u32 world_music_data[];
extern u32 *world_music_pieces[];
extern s32 world_music_may_change;
extern s32 world_music;
extern s32 previous_world_music;
extern s32 world_vehicle_sound;

void RunSoundCommand(void);

/*
 * @routine world 800B6348 ResetWorldMusic
 * WHAT IT DOES: Keeps the pieces of music that came with the map's first file.
 * HOW: Copies 32 KB from the place its word 5 names, and works out where each of the seven pieces starts. No piece
 *      plays yet and the music is held.
 * Entry: the file. Exit: nothing.
 */
void ResetWorldMusic(u32 *file)
{
    u32 *from;
    s32 i;

    from = file + (file[5] >> 2);
    for (i = 0; i < 0x2000; i++) {
        world_music_data[i] = from[i];
    }
    for (i = 0; i < 7; i++) {
        world_music_pieces[i] = &world_music_data[(file[i + 5] - file[5]) >> 2];
    }
    world_music_may_change = 0;
    world_music = 0;
}

/*
 * @routine world 800B63E0 SetWorldMusicChangeOn
 * WHAT IT DOES: Lets the music change with the place, or holds it.
 * HOW: Keeps the switch.
 * Entry: 1 or 0. Exit: nothing.
 */
void SetWorldMusicChangeOn(s32 on)
{
    world_music_may_change = on;
}

/*
 * @routine world 800B63F0 PlayWorldMusic
 * WHAT IT DOES: Starts a piece of music of the world map.
 * HOW: Unless the music is held, sends command 24 for piece 1, 20 for another piece after piece 1, and 16
 *      otherwise. The number is kept in any case, and the one before it too.
 * Entry: the piece, 1 to 7. Exit: nothing.
 */
void PlayWorldMusic(s32 piece)
{
    if (world_music_may_change) {
        sound_command.op = piece != 1 ? (world_music == 1 ? 20 : 16) : 24;
        sound_first_value = (s32)world_music_pieces[piece - 1];
        sound_second_value = 4;
        RunSoundCommand();
    }
    previous_world_music = world_music;
    world_music = piece;
}

/*
 * @routine world 800B64A0 RestartWorldMusic
 * WHAT IT DOES: Starts the present piece of music again.
 * HOW: Hands its number to PlayWorldMusic.
 * Entry: nothing. Exit: nothing.
 */
void RestartWorldMusic(void)
{
    PlayWorldMusic(world_music);
}

/*
 * @routine world 800B64C8 GetWorldMusic
 * WHAT IT DOES: Gives the piece of music that plays.
 * HOW: Reads world_music.
 * Entry: nothing. Exit: the piece's number.
 */
s32 GetWorldMusic(void)
{
    return world_music;
}

/*
 * @routine world 800B64D8 PlayWorldSound
 * WHAT IT DOES: Plays a sound effect.
 * HOW: Sound command 48.
 * Entry: the sound's number. Exit: nothing.
 */
void PlayWorldSound(s32 sound)
{
    sound_command.op = 48;
    sound_first_value = sound;
    RunSoundCommand();
}

/*
 * @routine world 800B650C EndWorldSounds
 * WHAT IT DOES: Ends the sounds of the world map.
 * HOW: Sound commands 241, 228 and 188, the last two with 0.
 * Entry: nothing. Exit: nothing.
 */
void EndWorldSounds(void)
{
    sound_command.op = 241;
    RunSoundCommand();
    sound_command.op = 228;
    sound_first_value = 0;
    RunSoundCommand();
    sound_command.op = 188;
    sound_first_value = 0;
    RunSoundCommand();
}

/*
 * @routine world 800B6570 SetWorldMusicVolume
 * WHAT IT DOES: Sets the volume of the music.
 * HOW: Sound command 192.
 * Entry: the volume. Exit: nothing.
 */
void SetWorldMusicVolume(s32 volume)
{
    sound_command.op = 192;
    sound_first_value = volume;
    RunSoundCommand();
}

/*
 * @routine world 800B65A4 SlideWorldVehiclePitch
 * WHAT IT DOES: Sends sound command 189 with two numbers.
 * HOW: Fills the command and calls the driver.
 * Entry: the two numbers. Exit: nothing.
 */
void SlideWorldVehiclePitch(s32 first, s32 second)
{
    sound_command.op = 189;
    sound_first_value = first;
    sound_second_value = second;
    RunSoundCommand();
}

/*
 * @routine world 800B65E0 SetWorldVehicleSound
 * WHAT IT DOES: Plays the lasting sound of a vehicle, or stops it.
 * HOW: A sound starts only when its number is above that of the one that plays. The negative of the one that plays
 *      stops it, with commands 241 and 188.
 * Entry: the sound's number, or its negative. Exit: nothing.
 */
void SetWorldVehicleSound(s32 sound)
{
    if (sound > world_vehicle_sound) {
        world_vehicle_sound = sound;
        sound_command.op = 32;
        sound_first_value = 64;
        sound_second_value = sound;
        RunSoundCommand();
    } else if (sound == -world_vehicle_sound) {
        world_vehicle_sound = 0;
        sound_command.op = 241;
        RunSoundCommand();
        sound_command.op = 188;
        sound_first_value = 0;
        RunSoundCommand();
    }
}
