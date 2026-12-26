/* The timetable of the attack with hot water from the ground. */
#include "../effect_more.h"

extern s16 hot_spring_light;

extern void *AddScreenColour(s32 red, s32 green, s32 blue);

extern void RunHotSpringDrops(void);

/*
 * @routine m_onsen 801B05AC RunHotSpringEffect
 * WHAT IT DOES: Runs the attack on one target and lays a grey over the picture, for 70 frames.
 * HOW: The grey gets brighter in the first 16 frames and goes again in the last 15. The fountain starts at once, and the battle hears of the hit at
 *      frame 60.
 * Entry: nothing; the running task has the target in valueD and counts the frames. Exit: the packet pointer moves on.
 */
void RunHotSpringEffect(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    battle_packet_pointer = AddScreenColour(hot_spring_light, hot_spring_light, hot_spring_light);
    if (!battle_paused) {
        if (!task->frame) {
            StartEffectTask(RunHotSpringDrops);
        }
        if (task->frame < 16) {
            hot_spring_light += 4;
        }
        if (task->frame > 54) {
            hot_spring_light -= 4;
        }
        if (task->frame == 60) {
            ShowTargetHit(task->valueD);
        }
        task->frame++;
        if (task->frame == 70) {
            task->state = -1;
        }
    }
}
