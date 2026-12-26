/* Where the lance strikes: winds, a ring and a flash, and the smoke. */
#include "lance.h"

extern ModelDrawRequest odin_lance_wind_request;
extern ModelDrawRequest odin_lance_ring_request;
extern MATRIX odin_lance_ring_matrix;
extern ModelDrawRequest odin_lance_flash_request;
extern SpriteFrameRequest odin_lance_smoke_request;

/*
 * @routine m_odin1 801B41C4 DrawOdinLanceWind
 * WHAT IT DOES: Draws a wind that turns round the place of the impact, for ten frames.
 * HOW: The model grows by half its size, turns and rises. It comes out of the dark in five frames and goes back in five.
 * Entry: nothing; the running task has the place, the turn (step), the size (valueC) and the frame. Exit: the packet pointer moves on.
 */
void DrawOdinLanceWind(void)
{
    MovingEffectTask *task;
    MATRIX *matrix;
    VECTOR *scale;
    s32 frame;
    s32 size;

    task = &effect_tasks[current_effect_task];
    matrix = (MATRIX *)FAST_RAM;
    scale = (VECTOR *)(matrix + 1);
    frame = task->frame;
    if (frame < 5) {
        odin_lance_wind_request.fade = frame * -0x1000 / 5 + 0x1000;
    } else {
        frame -= 5;
        if (frame < 0) {
            odin_lance_wind_request.fade = 0;
        } else {
            if (frame < 5) {
                odin_lance_wind_request.fade = (frame << 12) / 5;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    size = task->frame * 0x800 / 10 + 0x1000;
    size = task->valueC * size >> 12;
    scale->vx = scale->vy = scale->vz = size;
    RotMatrix(&task->step, matrix);
    matrix->t[0] = task->place.vx;
    matrix->t[1] = task->place.vy;
    matrix->t[2] = task->place.vz;
    ScaleMatrix(matrix, scale);
    CompMatrix(&odin_lance_view_matrix, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&odin_lance_wind_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        task->step.vy += 0x80;
        task->place.vy += -50;
    }
}

/*
 * @routine m_odin1 801B43C4 DrawOdinLanceRing
 * WHAT IT DOES: Draws the ring that grows out of the place of the impact, for fifteen frames.
 * HOW: It grows to three times its size along a sine. After five frames it goes to the far colour.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawOdinLanceRing(void)
{
    MovingEffectTask *task;
    MATRIX *matrix;
    s32 frame;
    s32 size;

    task = &effect_tasks[current_effect_task];
    matrix = (MATRIX *)FAST_RAM;
    frame = task->frame;
    if (frame < 5) {
        odin_lance_ring_request.fade = 0;
    } else {
        frame -= 5;
        if (frame < 10) {
            odin_lance_ring_request.fade = (frame << 12) / 10;
        } else {
            task->state = -1;
            return;
        }
    }
    size = (task->frame << 12) / 15;
    size = rsin(size / 4);
    odin_lance_ring_matrix.m[0][0] = odin_lance_ring_matrix.m[1][1] = odin_lance_ring_matrix.m[2][2] = size * 0x3000 >> 12;
    CompMatrix(&odin_lance_view_matrix, &odin_lance_ring_matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    battle_packet_pointer = DrawEffectModel(&odin_lance_ring_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_odin1 801B4538 DrawOdinLanceFlash
 * WHAT IT DOES: Draws the flash of the impact, for ten frames.
 * HOW: A model that always faces the camera, behind everything. It grows to four times its size in five frames and then goes to the far colour.
 * Entry: nothing; the running task has the place and the frame. Exit: the packet pointer moves on.
 */
void DrawOdinLanceFlash(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 size;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 5) {
        odin_lance_flash_request.fade = 0;
        size = (frame << 14) / 5;
    } else {
        frame -= 5;
        if (frame < 5) {
            odin_lance_flash_request.fade = (frame << 12) / 5;
            size = 0x4000;
        } else {
            task->state = -1;
            return;
        }
    }
    PlaceScaledBillboard(&task->place, size, 0);
    battle_packet_pointer = DrawEffectModel(&odin_lance_flash_request, &battle_frame->behind, 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_odin1 801B4C8C DrawOdinLanceImpactSmoke
 * WHAT IT DOES: Draws one puff of smoke that flies away from the impact.
 * HOW: A sprite that always faces the camera, brought a little nearer by its size. One picture in each frame. It gets slower along the ground
 *      and rises faster.
 * Entry: nothing; the running task has the place, the step, the size (valueC) and the frame. Exit: the packet pointer moves on.
 */
void DrawOdinLanceImpactSmoke(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceOdinLanceBillboard(&task->place, task->valueC, task->valueC * -16 >> 9);
    odin_lance_smoke_request.frame = task->frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&odin_lance_smoke_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        if (++task->frame >= odin_lance_smoke_animation.frames) {
            task->state = -1;
        } else {
            task->place.vx += task->step.vx;
            task->place.vy += task->step.vy;
            task->place.vz += task->step.vz;
            task->step.vx = task->step.vx * 7 >> 3;
            task->step.vy += -15;
            task->step.vz = task->step.vz * 7 >> 3;
        }
    }
}
