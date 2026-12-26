/* The two shakes of the camera in the summon Alexander. */
#include "alexander.h"

extern s32 ground_shake_height;
extern s32 ground_shake_depth;

/*
 * @routine m_alex 801B2D94 ShakeAlexanderCamera
 * WHAT IT DOES: Shakes the camera while the ground breaks open.
 * HOW: Eye and target go one way in odd frames and the other way in even ones: 40 frames up and down by 50, 30 frames along z by 50, then
 *      up and down again, dying out in 10 frames.
 * Entry: nothing; the running task counts the frames. Exit: the camera's two places.
 */
void ShakeAlexanderCamera(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 done;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        ground_shake_height = ground_shake_depth = 0;
        frame = task->frame;
        if (frame < 40) {
            ground_shake_height = 50;
        } else {
            frame -= 40;
            if (frame < 30) {
                ground_shake_depth = 50;
            } else {
                frame -= 30;
                if (frame >= 10) {
                    task->state = -1;
                    return;
                }
                done = (frame << 12) / 10;
                ground_shake_height = (0x1000 - done) * 50 >> 12;
            }
        }
        if (task->frame & 1) {
            camera_eye.vy += ground_shake_height;
            camera_target.vy += ground_shake_height;
            camera_eye.vz += ground_shake_depth;
            camera_target.vz += ground_shake_depth;
        } else {
            camera_eye.vy -= ground_shake_height;
            camera_target.vy -= ground_shake_height;
            camera_eye.vz -= ground_shake_depth;
            camera_target.vz -= ground_shake_depth;
        }
        task->frame++;
    }
}

/*
 * @routine m_alex 801B402C ShakeAlexanderCameraStep
 * WHAT IT DOES: Shakes the camera up and down for ten frames.
 * HOW: Starts at 40 and gets weaker in each frame; odd frames add it and even frames take it away.
 * Entry: nothing; the running task counts the frames. Exit: the camera's two places.
 */
void ShakeAlexanderCameraStep(void)
{
    MovingEffectTask *task;
    s32 way;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        way = (task->frame << 12) / 10;
        way = (0x1000 - way) * 40 >> 12;
        if (task->frame & 1) {
            camera_eye.vy += way;
            camera_target.vy += way;
        } else {
            camera_eye.vy -= way;
            camera_target.vy -= way;
        }
        task->frame++;
        if (task->frame >= 10) {
            task->state = -1;
        }
    }
}
