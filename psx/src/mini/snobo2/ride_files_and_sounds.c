/* The sounds and the files of the snowboard game of the Gold Saucer. */
#include "ff7.h"
#include "saucer_board.h"

#define PICTURE_FILE 0x80120000
#define EFFECT_FILE 0x80178000
#define SOUND_FILE 0x801F8000

#ifdef JAPAN
#define SAUCER_PICTURES 17
#else
#define SAUCER_PICTURES 18
#endif

/*
 * @routine snobo2 800A1CC4 ResetSnowboardSound
 * WHAT IT DOES: Sets the sound driver back, before a race and at the end of the game.
 * HOW: Hands the first piece of the sound file over, then sets the volumes, the pitch and the four effect channels
 *      back.
 * Entry: nothing. Exit: nothing.
 */
void ResetSnowboardSound(void)
{
    sound_command.command = 16;
    sound_command.values[0] = saucer_quiet_sound_offset + SOUND_FILE;
    RunSoundCommand();
    sound_command.command = 192;
    sound_command.values[0] = 127;
    RunSoundCommand();
    sound_command.command = 216;
    sound_command.values[0] = 0;
    RunSoundCommand();
    sound_command.command = 35;
    sound_command.values[0] = 0x40;
    sound_command.values[1] = 0;
    sound_command.values[2] = 0;
    sound_command.values[3] = 0;
    sound_command.values[4] = 0;
    RunSoundCommand();
    sound_command.command = 184;
    sound_command.values[0] = 127;
    RunSoundCommand();
    sound_command.command = 188;
    sound_command.values[0] = 0;
    RunSoundCommand();
}

/*
 * @routine snobo2 800A1DBC FadeSnowboardSounds
 * WHAT IT DOES: Lets the sound effects and the music fade out in 30 frames.
 * HOW: Two commands for the sound driver, 185 for the effects and 193 for the music, each with 30 frames and the
 *      volume 0.
 * Entry: nothing. Exit: nothing.
 */
void FadeSnowboardSounds(void)
{
    sound_command.command = 185;
    sound_command.values[0] = 30;
    sound_command.values[1] = 0;
    RunSoundCommand();
    sound_command.command = 193;
    sound_command.values[0] = 30;
    sound_command.values[1] = 0;
    RunSoundCommand();
}

/*
 * @routine snobo2 800A1E30 PlaySnowboardSong
 * WHAT IT DOES: Starts the race's music, which gets loud in 300 frames.
 * HOW: Command 16 plays the second of the three pieces of the sound file; command 194 brings its volume from 0 to
 *      127.
 * Entry: nothing. Exit: nothing.
 */
void PlaySnowboardSong(void)
{
    sound_command.command = 16;
    sound_command.values[0] = saucer_race_music_offset + SOUND_FILE;
    RunSoundCommand();
    sound_command.command = 194;
    sound_command.values[0] = 300;
    sound_command.values[1] = 0;
    sound_command.values[2] = 127;
    RunSoundCommand();
}

/*
 * @routine snobo2 800A1F58 LoadSaucerSounds
 * WHAT IT DOES: Loads the file with the sounds and waits for it.
 * HOW: Starts the reading with no routine to call at its end, then asks the disc driver again and again until it is
 *      done.
 * Entry: nothing. Exit: the file is at 801F8000.
 */
void LoadSaucerSounds(void)
{
    DiscReadPacked(saucer_sound_file.sector, saucer_sound_file.size, SOUND_FILE, 0);
    while (DiscStep() != 0) {
    }
}

/*
 * @routine snobo2 800A1FA0 LoadSaucerPictures
 * WHAT IT DOES: Loads the file with the pictures and puts all of them (18, or 17 in the Japanese release) with their palettes into the video memory.
 * HOW: A table gives where each picture begins.
 * Entry: nothing. Exit: nothing.
 */
void LoadSaucerPictures(void)
{
    PictureFile picture;
    s32 i;

    DiscReadPacked(saucer_picture_file.sector, saucer_picture_file.size, PICTURE_FILE, 0);
    while (DiscStep() != 0) {
    }
    for (i = 0; i < SAUCER_PICTURES; i++) {
        OpenTIM((u32 *)(saucer_picture_offsets[i] + PICTURE_FILE));
        ReadTIM(&picture);
        LoadImage(picture.pictureRect, picture.picture);
        LoadImage(picture.paletteRect, picture.palette);
    }
    DrawSync(0);
}

/*
 * @routine snobo2 800A2050 LoadSaucerEffects
 * WHAT IT DOES: Loads the file with the effects, waits for it and hands it to their setup.
 * HOW: Starts the reading with no routine to call at its end, then asks the disc driver again and again until it is
 *      done. The setup turns the offsets in the file into addresses.
 * Entry: nothing. Exit: the file is at 80178000.
 */
void LoadSaucerEffects(void)
{
    DiscReadPacked(saucer_effect_file.sector, saucer_effect_file.size, EFFECT_FILE, 0);
    while (DiscStep() != 0) {
    }
    PrepareSnowboardModels(EFFECT_FILE);
}
