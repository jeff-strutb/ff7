/* The same code as mini/snobo/loading_and_frames.c, with the addresses of snobo2 (tools/clone.py). */
#include "ff7.h"
typedef struct {
    s16 command;
    s32 values[8];
} SoundCommand;
extern SoundCommand sound_command;
extern s32 RunSoundCommand(void);
void PlaySnowboardSound(s32 channel, s32 sound, s32 volume);
extern s32 button_repeat_time;
extern s32 saucer_buttons_held;
extern s32 snowboard_buttons_before;
extern s32 snowboard_buttons_repeated;
extern s32 saucer_buttons_pressed;
extern s32 PadReadBoth(s32 pad);
void ReadSnowboardButtons(void);
extern s32 saucer_buffer;
extern u8 snowboard_packets[2][0xD000];
extern u32 snowboard_order_tables[2][0x1000];
extern u32 *saucer_order_table;
extern u32 *saucer_packet;
extern u32 *ClearOTagR(u32 *table, s32 count);
void OpenSnowboardFrame(void);
extern DRAWENV snowboard_draw_environments[2];
extern DISPENV snowboard_display_environments[2];
extern u32 snowboard_order_table_ends[][0x1000];
extern s16 snowboard_frame_unread;
extern s16 saucer_is_race_paused;
extern s32 VSync(s32 mode);
extern s32 DrawSync(s32 mode);
extern void DrawOTag(u32 *table);
extern DRAWENV *PutDrawEnv(DRAWENV *environment);
extern DISPENV *PutDispEnv(DISPENV *environment);
void CloseSnowboardFrame(void);

/*
 * @routine snobo2 800A1C4C PlaySnowboardSound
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
 * @routine snobo2 800A1EB4 ReadSnowboardButtons
 * WHAT IT DOES: Reads the buttons.
 * HOW: Beside the held ones it keeps those that are new in this frame, and those that repeat: a new button counts at
 *      once, then not for 15 frames, then in every frame.
 * Entry: nothing. Exit: saucer_buttons_held held, snowboard_buttons_before those before, saucer_buttons_pressed new, snowboard_buttons_repeated
 *      repeated, button_repeat_time for how many frames nothing changed.
 */
void ReadSnowboardButtons(void)
{
    s32 repeated;

    snowboard_buttons_before = saucer_buttons_held;
    saucer_buttons_held = PadReadBoth(0);
    saucer_buttons_pressed = (snowboard_buttons_before ^ saucer_buttons_held) & saucer_buttons_held;
    if (snowboard_buttons_before != saucer_buttons_held) {
        button_repeat_time = 0;
    }
    repeated = saucer_buttons_held;
    if (button_repeat_time != 0 && button_repeat_time < 16) {
        repeated = 0;
    }
    snowboard_buttons_repeated = repeated;
    button_repeat_time++;
}

/*
 * @routine snobo2 800A235C OpenSnowboardFrame
 * WHAT IT DOES: Opens a new frame: changes over to the other ordering table and the other packets.
 * HOW: The frame's number changes between 0 and 1. It chooses one of two ordering tables with 4096 entries, which is
 *      emptied, and one of two stores for packets, which is filled from its start again.
 * Entry: nothing. Exit: saucer_order_table and saucer_packet.
 */
void OpenSnowboardFrame(void)
{
    saucer_buffer ^= 1;
    saucer_order_table = snowboard_order_tables[saucer_buffer];
    ClearOTagR(saucer_order_table, 0x1000);
    saucer_packet = (u32 *)snowboard_packets[saucer_buffer];
}

/*
 * @routine snobo2 800A23DC CloseSnowboardFrame
 * WHAT IT DOES: Closes the frame: waits for the drawing and the screen, shows the frame before and draws this one.
 * HOW: In the pause it waits for two screens. The table is drawn from its last entry, the deepest one.
 * Entry: nothing. Exit: nothing.
 */
void CloseSnowboardFrame(void)
{
    DrawSync(0);
    VSync((saucer_is_race_paused != 0) * 2);
    PutDrawEnv(&snowboard_draw_environments[saucer_buffer]);
    PutDispEnv(&snowboard_display_environments[saucer_buffer]);
    DrawOTag(snowboard_order_table_ends[saucer_buffer]);
    snowboard_frame_unread = 0;
}
