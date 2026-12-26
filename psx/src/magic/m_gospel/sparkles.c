/* The sparkles round each target at the end of Great Gospel. */
#include "gospel.h"

extern u8 gospel_sparkle_frames[];         /* the first byte is how many pictures the sprite has */
extern TintedSpriteRequest gospel_sparkle_request;
extern CVECTOR gospel_sparkle_first_colour;
extern CVECTOR gospel_sparkle_last_colours[3];

/*
 * @routine m_gospel 801B3034 DrawGreatGospelSparkle
 * WHAT IT DOES: Draws one sparkle.
 * HOW: A sprite that shows its pictures once, rising by 20 in every frame. Its colour goes from the first one to one of three others.
 * Entry: nothing; the running task has the place, the size in valueC and in state which colour it goes to. Exit: the packet pointer moves on.
 */
void DrawGreatGospelSparkle(void)
{
    MovingEffectTask *task;
    u16 frame;
    s32 part;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    part = (frame << 12) / gospel_sparkle_frames[0];
    gospel_sparkle_request.frame = frame;
    SetFarColor(gospel_sparkle_last_colours[task->state].r, gospel_sparkle_last_colours[task->state].g, gospel_sparkle_last_colours[task->state].b);
    DpqColor(&gospel_sparkle_first_colour, part, &gospel_sparkle_request.colour);
    gospel_sparkle_request.colour.cd = 0x2E;
    PlaceScaledBillboard(&task->place, task->valueC, -500);
    gospel_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&gospel_sparkle_request, battle_frame->depths, 12, gospel_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= gospel_sparkle_frames[0]) {
            task->state = -1;
        } else {
            task->place.vy -= 20;
        }
    }
}

/*
 * @routine m_gospel 801B31BC RunGreatGospelSparkles
 * WHAT IT DOES: Starts the sparkles round one target.
 * HOW: One in each of 15 frames, at most 800 away along each axis. Then it tells the battle of the hit.
 * Entry: nothing; the running task has the target in state and its middle. Exit: nothing.
 */
void RunGreatGospelSparkles(void)
{
    MovingEffectTask *task;
    MovingEffectTask *started;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        for (i = 0; i < 1; i++) {
            started = &effect_tasks[StartEffectTask(DrawGreatGospelSparkle)];
            started->state = rand() % 3;
            started->place.vx = task->place.vx + (rand() % 1600 - 800);
            started->place.vy = task->place.vy + (rand() % 1600 - 800);
            started->place.vz = task->place.vz + (rand() % 1600 - 800);
            started->valueC = rand() % 0x800 + 0x1800;
        }
        task->frame++;
        if (task->frame >= 15) {
            ShowTargetHit(task->state);
            task->state = -1;
        }
    }
}
