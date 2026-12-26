/* The sound of the snowboard on the ground, in the Gold Saucer's game. */
#include "ff7.h"
#include "saucer_board.h"

/*
 * @routine snobo2 800AA2D4 UpdateBoardSound
 * WHAT IT DOES: Lets the snowboard sound as the rider's step and the ground ask for.
 * HOW: saucer_step_board_sounds gives the sound of each step. In the air there is none, and the common one is another on ground with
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
        sound = saucer_step_board_sounds[(u8)rider->step];
        if (saucer_step_board_sounds[(u8)rider->step] == 237 && saucer_ground_kind & 4) {
            sound = 261;
        }
    }
    if (sound != saucer_board_sound) {
        saucer_board_sound = sound;
        if (sound == 0) {
            saucer_board_volume = 0;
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
        if (volume != saucer_board_volume) {
            sound_command.command = 160;
            saucer_board_volume = volume;
            sound_command.values[0] = volume;
            RunSoundCommand();
        }
    }
}
