/* The light that falls from the sky before Phoenix comes, and the sparks it leaves behind. */
#include "phoenix.h"

#define FALL_FRAMES 20

extern SpriteAnimation phoenix_trail_spark_animation;
extern SpriteFrameRequest phoenix_trail_spark_request;
extern SpriteFrameRequest phoenix_falling_light_request;

/*
 * @routine m_phoenix 801B18B8 RunPhoenixTrailSpark
 * WHAT IT DOES: Draws one spark of the light's trail.
 * HOW: Shows one picture of the sprite after the other and ends with the last.
 * Entry: nothing; the running task has the place and the size. Exit: the packet pointer moves on.
 */
void RunPhoenixTrailSpark(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    SetPhoenixSpriteMatrix(&task->place, task->valueC, 0);
    phoenix_trail_spark_request.frame = task->frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&phoenix_trail_spark_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= phoenix_trail_spark_animation.frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_phoenix 801B1978 RunPhoenixFallingLight
 * WHAT IT DOES: Draws the falling light for 20 frames and leaves a trail of sparks behind it.
 * HOW: Three sparks start in every four frames, each up to 200 away from the light on every axis.
 * Entry: nothing; the running task has the place and the step. Exit: the packet pointer moves on.
 */
void RunPhoenixFallingLight(void)
{
    MovingEffectTask *task;
    MovingEffectTask *spark;
    s32 share;                  /* 0x100 is one spark */

    task = &effect_tasks[current_effect_task];
    SetPhoenixSpriteMatrix(&task->place, 0x400, 0);
    battle_packet_pointer = DrawEffectSpriteFrame(&phoenix_falling_light_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        share = (u8)(task->frame * 192) + 192;
        while (share >= 0x100) {
            spark = &effect_tasks[StartEffectTask(RunPhoenixTrailSpark)];
            spark->place.vx = task->place.vx + rand() % 400 - 200;
            spark->place.vy = task->place.vy + rand() % 400 - 200;
            spark->place.vz = task->place.vz + rand() % 400 - 200;
            spark->valueC = 0x1000;
            share -= 0x100;
        }
        task->frame++;
        if (task->frame >= FALL_FRAMES) {
            task->state = -1;
        } else {
            task->place.vy += task->step.vy;
        }
    }
}
