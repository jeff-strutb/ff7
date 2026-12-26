/* The summon Typhon: the wind that rises before he appears, made of streaks and of rings. */
#include "typhon.h"

#define WIND_END 90                     /* the frame of the whole wind at which all of it widens and goes */

extern ModelDrawRequest typhon_wind_request;
extern ModelWork *typhon_wind_work;
extern ModelDrawRequest typhon_wind_ring_request;
extern ScaledModelWork *typhon_wind_ring_work;

/*
 * @routine m_tupon 801B2460 DrawTyphonWind
 * WHAT IT DOES: Draws one streak of the wind and moves it on.
 * HOW: It comes out of the dark in five frames, stays for five and goes again in five, while it shrinks to half its size. When the whole wind is at
 *      its end, which the streak's state tells, it widens to twice its size and fades in ten frames instead.
 * Entry: nothing; the running task has the streak. Exit: the packet pointer moves on.
 */
void DrawTyphonWind(void)
{
    s32 part;
    s32 i;
    TyphonPiece *task;
    s32 frame;

    task = (TyphonPiece *)&effect_tasks[current_effect_task];
    if (task->frame + task->state >= WIND_END) {
        frame = task->frame + task->state - WIND_END;
        if (frame >= 10) {
            task->state = -1;
            return;
        }
        part = (frame << 12) / 10;
        typhon_wind_request.fade = part;
        for (i = 0; i < 3; i++) {
            part = rsin(part / 4);
        }
        typhon_wind_work->scale.vx = typhon_wind_work->scale.vz = PART_OF(task->size, PART_OF(part, 0x1000) + 0x1000);
        typhon_wind_work->scale.vy = task->size;
    } else {
        frame = task->frame;
        if (frame < 5) {
            part = (frame << 12) / 5;
            typhon_wind_request.fade = 0x1000 - part;
        } else {
            frame -= 5;
            if (frame < 5) {
                typhon_wind_request.fade = 0;
            } else {
                frame -= 5;
                if (frame >= 5) {
                    task->state = -1;
                    return;
                }
                part = (frame << 12) / 5;
                typhon_wind_request.fade = part;
            }
        }
        part = (task->frame << 12) / 15;
        typhon_wind_work->scale.vx = typhon_wind_work->scale.vy = typhon_wind_work->scale.vz = PART_OF(task->size, PART_OF(part, -0x800) + 0x1000);
    }
    typhon_wind_work->turn.vx = task->turn.angle.x * 16;
    typhon_wind_work->turn.vy = task->turn.angle.y * 16;
    typhon_wind_work->turn.vz = task->turn.angle.z * 16;
    RotMatrixYXZ(&typhon_wind_work->turn, &typhon_wind_work->matrix);
    ScaleMatrix(&typhon_wind_work->matrix, &typhon_wind_work->scale);
    typhon_wind_work->matrix.t[0] = task->place.vx;
    typhon_wind_work->matrix.t[1] = task->place.vy;
    typhon_wind_work->matrix.t[2] = task->place.vz;
    CompMatrix(&typhon_scene_view_matrix, &typhon_wind_work->matrix, &typhon_wind_work->matrix);
    SetRotMatrix(&typhon_wind_work->matrix);
    SetTransMatrix(&typhon_wind_work->matrix);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&typhon_wind_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        task->place.vy += task->step.vy;
        task->turn.angle.y += 16;
    }
}

/*
 * @routine m_tupon 801B2760 StartTyphonWind
 * WHAT IT DOES: Sends out the streaks of the wind.
 * HOW: For 60 frames they become more, higher and larger; 25 frames more it goes on at full strength. How many there are is counted in 256ths of a
 *      streak. They start in a circle around the middle, high up, and sink.
 * Entry: nothing; the running task counts the frames. Exit: the streaks run as tasks.
 */
void StartTyphonWind(void)
{
    TyphonPiece *streak;
    s32 amount;
    s32 height;
    s32 part;
    s32 growth;
    MovingEffectTask *task;
    s32 distance;
    s32 frame;
    s32 angle;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        frame = task->frame;
        if (frame < 60) {
            part = (frame << 12) / 60;
            amount = PART_OF(part, 128) + 128;
            height = part;
            growth = PART_OF(part, 0xC00) + 0x400;
        } else {
            frame -= 60;
            if (frame >= 25) {
                task->state = -1;
                return;
            }
            amount = 256;
            height = 0x1000;
            growth = 0x1000;
        }
        amount += amount * task->frame & 0xFF;
        while (amount >= 256) {
            streak = (TyphonPiece *)&effect_tasks[StartEffectTask(DrawTyphonWind)];
            streak->state = task->frame;
            angle = rand() & 0xFFF;
            distance = rand() % 300;
            streak->place.vx = PART_OF(distance, rsin(angle));
            streak->place.vy = PART_OF(rand() % 4000 - 8000, height);
            streak->place.vz = PART_OF(distance, rcos(angle));
            streak->step.vy = PART_OF(rand() % 20 + 30, height);
            streak->turn.angle.x = rand() % 64 - 32 >> 4;
            streak->turn.angle.y = rand();
            streak->turn.angle.z = rand() % 64 - 32 >> 4;
            streak->size = PART_OF(rand() % 512 + 0x700, growth);
            amount -= 256;
        }
        task->frame++;
    }
}

/*
 * @routine m_tupon 801B2A50 DrawTyphonWindRing
 * WHAT IT DOES: Draws one ring of the wind and turns it.
 * HOW: As a streak, but it stays in its place, each of its three times is ten frames long, and it does not shrink. Its height is always a
 *      quarter of the model's.
 * Entry: nothing; the running task has the ring. Exit: the packet pointer moves on.
 */
void DrawTyphonWindRing(void)
{
    s32 part;
    s32 i;
    MovingEffectTask *task;
    s32 frame;

    task = &effect_tasks[current_effect_task];
    if (task->frame + task->state >= WIND_END) {
        frame = task->frame + task->state - WIND_END;
        if (frame >= 10) {
            task->state = -1;
            return;
        }
        part = (frame << 12) / 10;
        typhon_wind_ring_request.fade = part;
        for (i = 0; i < 3; i++) {
            part = rsin(part / 4);
        }
        typhon_wind_ring_work->scale.vx = typhon_wind_ring_work->scale.vz = PART_OF(task->valueD, PART_OF(part, 0x1000) + 0x1000);
        typhon_wind_ring_work->scale.vy = 0x400;
    } else {
        frame = task->frame;
        if (frame < 10) {
            part = (frame << 12) / 10;
            typhon_wind_ring_request.fade = 0x1000 - part;
        } else {
            frame -= 10;
            if (frame < 10) {
                typhon_wind_ring_request.fade = 0;
            } else {
                frame -= 10;
                if (frame >= 10) {
                    task->state = -1;
                    return;
                }
                part = (frame << 12) / 10;
                typhon_wind_ring_request.fade = part;
            }
        }
        typhon_wind_ring_work->scale.vx = typhon_wind_ring_work->scale.vz = task->valueD;
        typhon_wind_ring_work->scale.vy = 0x400;
    }
    RotMatrixYXZ(&task->step, &typhon_wind_ring_work->matrix);
    typhon_wind_ring_work->matrix.t[0] = task->place.vx;
    typhon_wind_ring_work->matrix.t[1] = task->place.vy;
    typhon_wind_ring_work->matrix.t[2] = task->place.vz;
    ScaleMatrix(&typhon_wind_ring_work->matrix, &typhon_wind_ring_work->scale);
    CompMatrix(&typhon_scene_view_matrix, &typhon_wind_ring_work->matrix, &typhon_wind_ring_work->matrix);
    SetRotMatrix(&typhon_wind_ring_work->matrix);
    SetTransMatrix(&typhon_wind_ring_work->matrix);
    battle_packet_pointer = DrawEffectModel(&typhon_wind_ring_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        task->step.vy += 64;
    }
}

/*
 * @routine m_tupon 801B2CD0 StartTyphonWindRings
 * WHAT IT DOES: Sends out the rings of the wind.
 * HOW: As the streaks, with a quarter as many at the most. A ring has any angle about the upright axis and does not sink.
 * Entry: nothing; the running task counts the frames. Exit: the rings run as tasks.
 */
void StartTyphonWindRings(void)
{
    MovingEffectTask *ring;
    s32 amount;
    s32 height;
    s32 part;
    s32 growth;
    MovingEffectTask *task;
    s32 distance;
    s32 frame;
    s32 angle;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        frame = task->frame;
        if (frame < 60) {
            part = (frame << 12) / 60;
            amount = PART_OF(part, 48) + 16;
            height = part;
            growth = PART_OF(part, 0xC00) + 0x400;
        } else {
            frame -= 60;
            if (frame >= 25) {
                task->state = -1;
                return;
            }
            amount = 64;
            height = 0x1000;
            growth = 0x1000;
        }
        amount += amount * task->frame & 0xFF;
        while (amount >= 256) {
            ring = &effect_tasks[StartEffectTask(DrawTyphonWindRing)];
            ring->state = task->frame;
            angle = rand() & 0xFFF;
            distance = rand() % 200;
            ring->place.vx = PART_OF(distance, rsin(angle));
            ring->place.vy = PART_OF(rand() % 4000 - 8000, height);
            ring->place.vz = PART_OF(distance, rcos(angle));
            ring->step.vx = 0;
            ring->step.vy = rand() & 0xFFF;
            ring->step.vz = 0;
            ring->valueD = PART_OF(rand() % 592 + 0x600, growth);
            amount -= 256;
        }
        task->frame++;
    }
}
