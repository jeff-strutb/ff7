/* The lights that rise from the ground round Phoenix. */
#include "phoenix.h"

extern TintedSpriteRequest phoenix_rising_light_request;

/*
 * @routine m_phoenix 801B1E40 RunPhoenixRisingLight
 * WHAT IT DOES: Draws one rising light for 15 frames.
 * HOW: It gets slower all the time, and darker in the last five frames.
 * Entry: nothing; the running task has the place, the step and the size. Exit: the packet pointer moves on.
 */
void RunPhoenixRisingLight(void)
{
    MovingEffectTask *task;
    s32 frame;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 10) {
        setSpriteColour(phoenix_rising_light_request, FULL_LIGHT);
    } else {
        frame -= 10;
        if (frame < 5) {
            phoenix_rising_light_request.colour.r = phoenix_rising_light_request.colour.g = phoenix_rising_light_request.colour.b = frame * -128 / 5 + 128;
        } else {
            task->state = -1;
            return;
        }
    }
    SetPhoenixSpriteMatrix(&task->place, task->valueC, 0);
    battle_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&phoenix_rising_light_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        task->place.vy += task->step.vy;
        task->step.vy = task->step.vy * 0xD00 >> 12;
    }
}

/*
 * @routine m_phoenix 801B1F80 StartPhoenixRisingLights
 * WHAT IT DOES: Starts three rising lights in each of 45 frames.
 * HOW: Each gets any size, and any place between 500 and 1500 away from the middle.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void StartPhoenixRisingLights(void)
{
    MovingEffectTask *task;
    MovingEffectTask *light;
    s32 distance;
    s32 angle;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        for (i = 0; i < 3; i++) {
            light = &effect_tasks[StartEffectTask(RunPhoenixRisingLight)];
            light->valueC = rand() % 0x600 + 0x200;
            distance = rand() % 1000 + 500;
            angle = rand() & 0xFFF;
            light->place.vx = rsin(angle) * distance >> 12;
            light->place.vy = -500;
            light->place.vz = rcos(angle) * distance >> 12;
            light->step.vy = -(rand() % 500 + 500);
        }
        task->frame++;
        if (task->frame >= 45) {
            task->state = -1;
        }
    }
}
