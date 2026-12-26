/* The stones that crumble from the piece of ground while the summon Neo Bahamut lifts it. */
#include "neo_bahamut.h"

#define BLOCK_RADIUS 4000               /* the size of the piece of ground */

extern ModelDrawRequest crumbling_stone_request;
extern ModelWork *crumbling_stone_work;
extern SVECTOR *crumbling_stone_place;

/*
 * @routine m_vahamut2 801B3904 RunNeoBahamutCrumblingStone
 * WHAT IT DOES: Draws one stone that falls from the piece of ground.
 * HOW: It tumbles and falls faster and faster for 20 frames and fades out in five more. When it reaches the ground it is gone. A stone that comes
 *      from high up is darker from the beginning.
 * Entry: nothing; the running task holds place, step, turn, size and shade. Exit: the packet pointer moves on.
 */
void RunNeoBahamutCrumblingStone(void)
{
    TumblingStone *stone;
    s32 frame;
    s32 done;

    stone = (TumblingStone *)&effect_tasks[current_effect_task];
    frame = stone->frame;
    if (frame < 20) {
        crumbling_stone_request.flags = DRAW_OWN_SHADE;
        crumbling_stone_request.fade = 0;
    } else {
        frame -= 20;
        if (frame < 5) {
            done = (frame << 12) / 5;
            crumbling_stone_request.flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
            crumbling_stone_request.fade = done;
        } else {
            stone->kind = -1;
            return;
        }
    }
    if (stone->fade) {
        done = 0x1000 - crumbling_stone_request.fade;
        crumbling_stone_request.fade = 0x1000 - (done * (0x1000 - stone->fade) >> 12);
    }
    crumbling_stone_work->turn.vx = stone->turn.part.x;
    crumbling_stone_work->turn.vy = stone->turn.part.y;
    crumbling_stone_work->turn.vz = stone->turn.part.z;
    RotMatrixYXZ(&crumbling_stone_work->turn, &crumbling_stone_work->matrix);
    crumbling_stone_work->matrix.t[0] = stone->place.vx;
    crumbling_stone_work->matrix.t[1] = stone->place.vy;
    crumbling_stone_work->matrix.t[2] = stone->place.vz;
    crumbling_stone_work->scale.vx = crumbling_stone_work->scale.vy = crumbling_stone_work->scale.vz = stone->size;
    ScaleMatrix(&crumbling_stone_work->matrix, &crumbling_stone_work->scale);
    CompMatrix(&neo_bahamut_view, &crumbling_stone_work->matrix, &crumbling_stone_work->matrix);
    SetRotMatrix(&crumbling_stone_work->matrix);
    SetTransMatrix(&crumbling_stone_work->matrix);
    SetFarColor(0, 0, 0);
    crumbling_stone_request.model = stone_models[stone->kind];
    battle_packet_pointer = DrawEffectModel(&crumbling_stone_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        stone->frame++;
        stone->place.vx += stone->step.vx;
        stone->place.vy += stone->step.vy;
        if (stone->place.vy > 0) {
            stone->kind = -1;
        } else {
            stone->place.vz += stone->step.vz;
            stone->step.vy += 50;
            stone->turn.part.x += 8;
            stone->turn.part.y += 32;
            stone->turn.part.z += 48;
        }
    }
}

/*
 * @routine m_vahamut2 801B3B84 StartNeoBahamutCrumblingStones
 * WHAT IT DOES: Lets stones crumble from the piece of ground while it rises.
 * HOW: Five in each frame for the first 25 frames, none for 20, then one in each frame for 75 while it climbs. They start on a cone that goes
 *      up from the middle to the rim, at the height the piece of ground has reached.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void StartNeoBahamutCrumblingStones(void)
{
    MovingEffectTask *task;
    TumblingStone *stone;
    s32 frame;
    s32 height;
    s32 count;
    s32 fade;
    s32 n;                      /* an angle, then a part of the way to the rim */
    s32 speed;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        frame = task->frame;
        if (frame < 25) {
            height = frame * -111;
            count = 5;
            fade = 0;
        } else {
            frame -= 25;
            if (frame < 20) {
                task->frame++;
                return;
            }
            frame -= 20;
            if (frame < 75) {
                height = frame * -200;
                count = 1;
                fade = 0x200;
            } else {
                task->state = -1;
                return;
            }
        }
        for (i = 0; i < count; i++) {
            stone = (TumblingStone *)&effect_tasks[StartEffectTask(RunNeoBahamutCrumblingStone)];
            stone->kind = rand() % 3;
            n = rand() & 0xFFF;
            crumbling_stone_place->vx = rsin(n) * BLOCK_RADIUS >> 12;
            crumbling_stone_place->vz = rcos(n) * BLOCK_RADIUS >> 12;
            n = rand() & 0xFFF;
            stone->place.vx = crumbling_stone_place->vx * n >> 12;
            stone->place.vy = height + ((0x1000 - n) * BLOCK_RADIUS >> 12);
            stone->place.vz = crumbling_stone_place->vz * n >> 12;
            speed = rand() % 100;
            stone->step.vx = speed * rsin(n) >> 12;
            stone->step.vy = 0;
            stone->step.vz = speed * rcos(n) >> 12;
            stone->size = rand() % 256 + 256;
            stone->turn.all = rand() & 0xFFFFFF;
            stone->fade = fade;
        }
        task->frame++;
    }
}
