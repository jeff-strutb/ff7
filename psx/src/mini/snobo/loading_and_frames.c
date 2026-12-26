/* The snowboard game's sounds, buttons, files and frames. */
#include "ff7.h"
#include "snobo.h"

#define SOUND_FILE 0x801FC000
#define PICTURE_FILE 0x80120000
#define EFFECT_FILE 0x80180000

/*
 * @routine snobo 800A1300 PlaySnowboardSound
 * WHAT IT DOES: Plays a sound effect on one of four channels.
 * HOW: Sets the channel's volume first when one is given (commands 159 and up), then plays the sound in the middle
 *      (commands 39 and up).
 * Entry: the channel, the sound, the volume or 0. Exit: nothing.
 */
void PlaySnowboardSound(s32 channel, s32 sound, s32 volume)
{
    if (volume != 0) {
        sound_command.command = channel + 159;
        sound_command.values[0] = volume;
        RunSoundCommand();
    }
    sound_command.command = channel + 39;
    sound_command.values[0] = 0x40;
    sound_command.values[1] = sound;
    RunSoundCommand();
}

/*
 * @routine snobo 800A1378 ResetSnowboardSound
 * WHAT IT DOES: Sets the sound driver back when the game ends.
 * HOW: Hands the first piece of the sound file over again, then sets the volumes, the pitch and the four effect
 *      channels back.
 * Entry: nothing. Exit: nothing.
 */
void ResetSnowboardSound(void)
{
    sound_command.command = 16;
    sound_command.values[0] = first_sound_offset + SOUND_FILE;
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
 * @routine snobo 800A1470 ReadSnowboardButtons
 * WHAT IT DOES: Reads the buttons.
 * HOW: Beside the held ones it keeps those that are new in this frame, and those that repeat: a new button counts at
 *      once, then not for 15 frames, then in every frame.
 * Entry: nothing. Exit: snowboard_buttons_held held, snowboard_buttons_before those before, snowboard_buttons_pressed new, snowboard_buttons_repeated
 *      repeated, button_repeat_time for how many frames nothing changed.
 */
void ReadSnowboardButtons(void)
{
    s32 repeated;

    snowboard_buttons_before = snowboard_buttons_held;
    snowboard_buttons_held = PadReadBoth(0);
    snowboard_buttons_pressed = (snowboard_buttons_before ^ snowboard_buttons_held) & snowboard_buttons_held;
    if (snowboard_buttons_before != snowboard_buttons_held) {
        button_repeat_time = 0;
    }
    repeated = snowboard_buttons_held;
    if (button_repeat_time != 0 && button_repeat_time < 16) {
        repeated = 0;
    }
    snowboard_buttons_repeated = repeated;
    button_repeat_time++;
}

/*
 * @routine snobo 800A1514 LoadSnowboardSounds
 * WHAT IT DOES: Loads the file with the sounds and waits for it.
 * HOW: A table has the file's sector and size. The reading is started, and then the routine asks again and again
 *      whether it is over; nothing else is done meanwhile.
 * Entry: nothing. Exit: the file is at 801FC000.
 */
void LoadSnowboardSounds(void)
{
    DiscReadPacked(snowboard_sound_file.sector, snowboard_sound_file.size, SOUND_FILE, 0);
    while (DiscStep() != 0) {
    }
}

/*
 * @routine snobo 800A155C LoadSnowboardPictures
 * WHAT IT DOES: Loads the file with the pictures and puts all seven into the video memory.
 * HOW: A table gives where each picture begins. One with a palette sends that too.
 * Entry: nothing. Exit: nothing.
 */
void LoadSnowboardPictures(void)
{
    PictureFile picture;
    s32 i;

    DiscReadPacked(snowboard_picture_file.sector, snowboard_picture_file.size, PICTURE_FILE, 0);
    while (DiscStep() != 0) {
    }
    for (i = 0; i < 7; i++) {
        OpenTIM((u32 *)(snowboard_picture_offsets[i] + PICTURE_FILE));
        ReadTIM(&picture);
        LoadImage(picture.pictureRect, picture.picture);
        if (picture.paletteRect != NULL) {
            LoadImage(picture.paletteRect, picture.palette);
        }
    }
    DrawSync(0);
    DrawSync(0);
}

/*
 * @routine snobo 800A1624 LoadSnowboardEffects
 * WHAT IT DOES: Loads the file with the models, waits for it and hands it to their setup.
 * HOW: A table has the file's sector and size, and the routine asks until the reading is over. The file holds models,
 *      whose addresses the setup turns into real ones.
 * Entry: nothing. Exit: the file is at 80180000.
 */
void LoadSnowboardEffects(void)
{
    DiscReadPacked(snowboard_effect_file.sector, snowboard_effect_file.size, EFFECT_FILE, 0);
    while (DiscStep() != 0) {
    }
    PrepareSnowboardModels(EFFECT_FILE);
}

/*
 * @routine snobo 800A1670 OpenSnowboardFrame
 * WHAT IT DOES: Opens a new frame: changes over to the other ordering table and the other packets.
 * HOW: The frame's number changes between 0 and 1. It chooses one of two ordering tables with 4096 entries, which is
 *      emptied, and one of two stores for packets, which is filled from its start again.
 * Entry: nothing. Exit: snowboard_order_table and snowboard_packet.
 */
void OpenSnowboardFrame(void)
{
    snowboard_buffer ^= 1;
    snowboard_order_table = snowboard_order_tables[snowboard_buffer];
    ClearOTagR(snowboard_order_table, 0x1000);
    snowboard_packet = (u32 *)snowboard_packets[snowboard_buffer];
}

/*
 * @routine snobo 800A16F0 CloseSnowboardFrame
 * WHAT IT DOES: Closes the frame: waits for the drawing and the screen, shows the frame before and draws this one.
 * HOW: In the pause it waits for two screens. The table is drawn from its last entry, the deepest one.
 * Entry: nothing. Exit: nothing.
 */
void CloseSnowboardFrame(void)
{
    DrawSync(0);
    VSync((is_race_paused != 0) * 2);
    PutDrawEnv(&snowboard_draw_environments[snowboard_buffer]);
    PutDispEnv(&snowboard_display_environments[snowboard_buffer]);
    DrawOTag(snowboard_order_table_ends[snowboard_buffer]);
    snowboard_frame_unread = 0;
}
