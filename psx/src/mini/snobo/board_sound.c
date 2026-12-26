/* The sound of the snowboard on the ground. */
#include "ff7.h"
/* snobo.h promises a number from this routine, which gives none. */
#define UpdateBoardSound func_800A8CB4_in_snobo_h
#include "snobo.h"
#undef UpdateBoardSound

extern s16 step_board_sounds[32];

/*
 * @routine snobo 800A8CB4 UpdateBoardSound
 * WHAT IT DOES: Lets the snowboard sound as the rider's step and the ground ask for.
 * HOW: step_board_sounds gives the sound of each step. In the air there is none, and the common one is another on ground with
 *      bit 4. Command 40 starts a sound, 164 stops it, 160 sets how loud it is: an eighth of the speed, 127 at most.
 *      A command is only given when something changes.
 * Entry: the rider. Exit: nothing.
 */
void UpdateBoardSound(Rider *rider)
{
    s16 sound;
    s16 volume;

    sound = 0;
    if (rider->airFrames < 9) {
        sound = step_board_sounds[(u8)rider->step];
        if (step_board_sounds[(u8)rider->step] == 237 && ground_kind & 4) {
            sound = 261;
        }
    }
    if (sound != board_sound) {
        board_sound = sound;
        if (sound == 0) {
            board_sound_volume = 0;
            sound_command.command = 164;
            sound_command.values[0] = 1;
            sound_command.values[1] = 0;
        } else {
            sound_command.command = 40;
            sound_command.values[0] = 64;
            sound_command.values[1] = sound;
        }
        RunSoundCommand();
    }
    if (sound != 0) {
        volume = rider->speed >> 3;
        if (volume > 127) {
            volume = 127;
        }
        if (volume != board_sound_volume) {
            board_sound_volume = volume;
            sound_command.command = 160;
            sound_command.values[0] = volume;
            RunSoundCommand();
        }
    }
}
