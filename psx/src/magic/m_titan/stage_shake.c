/* The shaking of the ground while Titan is at work: the camera and what it looks at go up and down together. */
#include "titan.h"

/*
 * @routine m_titan 801B2BE8 ShakeTitanCameraTask
 * WHAT IT DOES: Shakes the camera up and down.
 * HOW: Odd frames lower both the camera and the place it looks at by the task's strength, even ones raise them. The strength falls by the same
 *      amount in every frame, down to 0.
 * Entry: nothing; the running task holds the strength and its fall. Exit: the battle's camera.
 */
void ShakeTitanCameraTask(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    if (task->state != -1) {
        if (task->frame & 1) {
            camera_eye.vy += task->state;
            camera_target.vy += task->state;
        } else {
            camera_eye.vy -= task->state;
            camera_target.vy -= task->state;
        }
        if (!battle_paused) {
            task->state -= task->stepC;
            if (task->state < 0) {
                task->state = 0;
            }
            task->frame++;
        }
    }
}

/*
 * @routine m_titan 801B2CE0 ShakeTitanCamera
 * WHAT IT DOES: Starts, changes or ends the shaking.
 * HOW: One task serves for the whole show; it is taken with the first strength and given up with a strength of 0.
 * Entry: the strength, or 0; how much it falls in each frame. Exit: nothing.
 */
void ShakeTitanCamera(s32 strength, s32 fall)
{
    if (strength) {
        if (!titan_shake_task) {
            titan_shake_task = START_TASK(ShakeTitanCameraTask);
        }
        titan_shake_task->state = strength;
        titan_shake_task->stepC = fall;
    } else if (titan_shake_task) {
        titan_shake_task->state = -1;
        titan_shake_task = NULL;
    }
}
