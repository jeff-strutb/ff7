/* The summon Typhon: the light in his eyes and the breath he blows at the targets. */
#include "typhon.h"

#define BREATH_FRAMES 16

extern ModelDrawRequest typhon_eyes_request;
extern SpriteAnimation *typhon_breath_animations[BREATH_FRAMES];
extern SpriteFrameRequest typhon_breath_request;
extern SVECTOR *typhon_breath_place;
extern SVECTOR typhon_breath_start;

/*
 * @routine m_tupon 801B2F4C DrawTyphonEyes
 * WHAT IT DOES: Lets Typhon's two eyes light up.
 * HOW: Draws one model at two places. It grows to half its size in three frames, then shrinks and fades in twelve.
 * Entry: nothing; the running task has the two places in its place and its step. Exit: the packet pointer moves on.
 */
void DrawTyphonEyes(void)
{
    s32 part;
    MovingEffectTask *task;
    s32 frame;
    s32 size;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 3) {
        part = (frame << 12) / 3;
        size = PART_OF(part, 0x800);
        typhon_eyes_request.fade = 0;
    } else {
        frame -= 3;
        if (frame < 12) {
            part = (frame << 12) / 12;
            size = PART_OF(0x1000 - part, 0x800);
            typhon_eyes_request.fade = part;
        } else {
            task->state = -1;
            return;
        }
    }
    SetFarColor(0, 0, 0);
    PlaceTyphonBillboard(&task->place, size, 0);
    battle_packet_pointer = DrawEffectModel(&typhon_eyes_request, &battle_frame->behind, 0, battle_packet_pointer);
    PlaceTyphonBillboard(&task->step, size, 0);
    battle_packet_pointer = DrawEffectModel(&typhon_eyes_request, &battle_frame->behind, 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_tupon 801B30D8 DrawTyphonBreath
 * WHAT IT DOES: Draws one puff of Typhon's breath on its way.
 * HOW: It goes the whole way in 16 frames, on an arc that leaves the straight line and comes back to it, and has another
 *      picture in each frame.
 * Entry: nothing; the running task has the start, the way and the size. Exit: the packet pointer moves on.
 */
void DrawTyphonBreath(void)
{
    s32 picture;
    s32 part;
    MovingEffectTask *task;
    s32 frame;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < BREATH_FRAMES) {
        part = (frame << 12) / BREATH_FRAMES;
        typhon_breath_place->vx = task->place.vx + PART_OF(task->step.vx, part);
        typhon_breath_place->vy = task->place.vy + PART_OF(task->step.vy, part);
        typhon_breath_place->vz = task->place.vz + PART_OF(task->step.vz, part);
        typhon_breath_place->vy += PART_OF(PART_OF(task->step.vz, rsin(part / 2)), 640);
        typhon_breath_place->vz -= PART_OF(PART_OF(task->step.vy, rsin(part / 2)), 640);
        picture = PART_OF(part, BREATH_FRAMES);
    } else {
        task->state = -1;
        return;
    }
    PlaceTyphonBillboard(typhon_breath_place, task->valueD, 0);
    typhon_breath_request.animation = typhon_breath_animations[picture];
    battle_packet_pointer = DrawEffectSpriteFrame(&typhon_breath_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_tupon 801B32B8 StartTyphonBreath
 * WHAT IT DOES: Lets Typhon blow for 40 frames.
 * HOW: Two puffs go out from his mouth in each frame. Each has a point of its own on the ground, up to 2000 away from the middle of the targets.
 * Entry: nothing; the running task counts the frames. Exit: the puffs run as tasks.
 */
void StartTyphonBreath(void)
{
    MovingEffectTask *puff;
    s32 i;
    MovingEffectTask *task;
    s32 distance;
    s32 angle;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        for (i = 0; i < 2; i++) {
            puff = &effect_tasks[StartEffectTask(DrawTyphonBreath)];
            puff->place = typhon_breath_start;
            angle = rand() & 0xFFF;
            distance = rand() % 2000;
            puff->step.vx = PART_OF(distance, rsin(angle)) - typhon_breath_start.vx;
            puff->step.vy = -typhon_breath_start.vy;
            puff->step.vz = PART_OF(distance, rcos(angle)) + SCENE_DISTANCE - typhon_breath_start.vz;
            puff->valueD = rand() % 0x1000 + 0x2000;
        }
        task->frame++;
        if (task->frame >= 40) {
            task->state = -1;
        }
    }
}
