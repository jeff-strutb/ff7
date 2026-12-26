/* The third knight: it holds up its staff, and clouds and rings of light burst out among the targets. */
#include "knights.h"

#define STAFF_BONE 30
#define RING_SPRITES 16
#define EXPLOSIONS 4

typedef struct {
    SVECTOR place;              /* 00: the end of the staff */
    SVECTOR step;               /* 08: a sixteenth of the way to the camera */
    SVECTOR turn;               /* 10 */
    MATRIX matrix;              /* 18 */
} CloudWork;

/* A task that shows something at a place, turned. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR turn;               /* 0C */
    u8 unk14[12];
} TurnedEffectTask;

extern SpriteAnimation staff_cloud_animation;
extern SpriteFrameRequest staff_cloud_request;
extern ModelDrawRequest knight3_burst_request;
extern EffectWork *burst_work;
extern SpriteFrameRequest cloud_ring_request;
extern EffectWork *cloud_ring_work;
extern SVECTOR burst_places[EXPLOSIONS];
extern CloudWork *staff_cloud_work;
extern WeaponTrail knight3_trail_a;
extern WeaponTrail knight3_trail_b;
extern PlaceWork *knight3_work;
extern s32 knight3_distance;
extern s32 knight3_angle;

/*
 * @routine m_knights 801B6F9C RunKnight3Cloud
 * WHAT IT DOES: Runs a small cloud that flies from the staff.
 * HOW: Plays its pictures once while it moves on by the same step in each frame.
 * Entry: nothing; the running task holds the cloud. Exit: the packet pointer moves on.
 */
void RunKnight3Cloud(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    SetKnightsSpriteMatrix(&task->place, 0x1000, 0);
    staff_cloud_request.frame = task->frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&staff_cloud_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= staff_cloud_animation.frames) {
            task->state = -1;
        } else {
            task->place.vx += task->step.vx;
            task->place.vy += task->step.vy;
            task->place.vz += task->step.vz;
        }
    }
}

/*
 * @routine m_knights 801B7090 RunKnight3Explosion
 * WHAT IT DOES: Runs a burst: a model that grows and turns.
 * HOW: Grows to twice its size within twenty frames and turns about its own axis. In the last ten frames it is half clear and fades
 *      to black.
 * Entry: nothing; the running task holds the place and the turn. Exit: the packet pointer moves on.
 */
void RunKnight3Explosion(void)
{
    TurnedEffectTask *task;
    s32 frame;

    task = (TurnedEffectTask *)&effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 10) {
        knight3_burst_request.flags = DRAW_OWN_SHADE;
        knight3_burst_request.fade = 0;
    } else {
        frame -= 10;
        if (frame < 10) {
            knight3_burst_request.flags |= DRAW_HALF_CLEAR;
            knight3_burst_request.fade = (frame << 12) / 10;
        } else {
            task->state = -1;
            return;
        }
    }
    burst_work->scale.vx = burst_work->scale.vy = burst_work->scale.vz = EaseKnightsShare((task->frame << 12) / 20, 0x3FF) * 0x2000 >> 12;
    RotMatrixYXZ(&task->turn, &burst_work->matrix);
    burst_work->turn.vx = 0;
    burst_work->turn.vy = task->frame * 0x20;
    burst_work->turn.vz = 0;
    RotMatrixYXZ(&burst_work->turn, &burst_work->second);
    MulMatrix0(&burst_work->matrix, &burst_work->second, &burst_work->second);
    burst_work->second.t[0] = task->place.vx;
    burst_work->second.t[1] = task->place.vy;
    burst_work->second.t[2] = task->place.vz;
    CompMatrix(&knights_view, &burst_work->second, &burst_work->second);
    ScaleMatrix(&burst_work->second, &burst_work->scale);
    SetRotMatrix(&burst_work->second);
    SetTransMatrix(&burst_work->second);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&knight3_burst_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_knights 801B72AC RunKnight3CloudRing
 * WHAT IT DOES: Runs a ring of sixteen sprites that widens round the middle of the summon.
 * HOW: The ring gets 5000 wide on each side. Each sprite is put four times as far from the ring's middle along the camera's own z
 *      as it is, and is left out when that is not in front of the camera.
 * Entry: nothing; the running task holds the ring's turn. Exit: the packet pointer moves on.
 */
void RunKnight3CloudRing(void)
{
    TurnedEffectTask *task;
    MATRIX *matrix;
    s32 radius;
    s32 i;

    task = (TurnedEffectTask *)&effect_tasks[current_effect_task];
    radius = EaseKnightsShare((task->frame << 12) / 15, 0x3FF) * 5000 >> 12;
    cloud_ring_request.frame = task->frame;
    RotMatrixYXZ(&task->turn, &cloud_ring_work->matrix);
    for (i = 0; i < RING_SPRITES; i++) {
        cloud_ring_work->turn.vx = radius * rsin(i * 0x100) >> 12;
        cloud_ring_work->turn.vy = 0;
        cloud_ring_work->turn.vz = radius * rcos(i * 0x100) >> 12;
        ApplyMatrixSV(&cloud_ring_work->matrix, &cloud_ring_work->turn, &cloud_ring_work->turn);
        matrix = SetKnightsSpriteMatrix(&cloud_ring_work->turn, 0x2000, 0);
        /* Both ways are the same, in the original too. */
        if (matrix->t[2] < knights_view.t[2]) {
            matrix->t[2] = BETWEEN(knights_view.t[2], matrix->t[2], 0x4000);
        } else {
            matrix->t[2] = BETWEEN(knights_view.t[2], matrix->t[2], 0x4000);
        }
        if (matrix->t[2] > 0 && matrix->t[2] < 0x8000) {
            SetTransMatrix(matrix);
            battle_packet_pointer = DrawEffectSpriteFrame(&cloud_ring_request, battle_frame->depths, 12, battle_packet_pointer);
        }
    }
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 16) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_knights 801B7498 RunKnight3Attack
 * WHAT IT DOES: Runs the third knight's magic.
 * HOW: In its first five frames it sends five clouds each from the end of the staff towards the camera, on ways that differ a
 *      little. From frame 15 on a burst starts every third frame, four in all, at places from a list, and a ring starts in frames
 *      15, 20 and 25. The hit is told in frame 20.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void RunKnight3Attack(void)
{
    MovingEffectTask *task;
    TurnedEffectTask *made;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame >= 0 && task->frame < 5) {
            MakeMatrixRelative(&knights_view, &knights[0].bones[STAFF_BONE].matrix, &staff_cloud_work->matrix);
            staff_cloud_work->place.vx = staff_cloud_work->place.vy = 0;
            staff_cloud_work->place.vz = knights[0].lengths[STAFF_BONE];
            ApplyMatrixSV(&staff_cloud_work->matrix, &staff_cloud_work->place, &staff_cloud_work->place);
            staff_cloud_work->place.vx += staff_cloud_work->matrix.t[0];
            staff_cloud_work->place.vy += staff_cloud_work->matrix.t[1];
            staff_cloud_work->place.vz += staff_cloud_work->matrix.t[2];
            staff_cloud_work->step.vx = -staff_cloud_work->place.vx / 16;
            staff_cloud_work->step.vy = -staff_cloud_work->place.vy / 16;
            staff_cloud_work->step.vz = -staff_cloud_work->place.vz / 16;
            for (i = 0; i < 5; i++) {
                made = (TurnedEffectTask *)&effect_tasks[StartEffectTask(RunKnight3Cloud)];
                made->place = staff_cloud_work->place;
                staff_cloud_work->turn.vx = rand() % 0x40 - 0x20;
                staff_cloud_work->turn.vy = rand() % 0x40 - 0x20;
                staff_cloud_work->turn.vz = rand() % 0x40 - 0x20;
                RotMatrixYXZ(&staff_cloud_work->turn, &staff_cloud_work->matrix);
                ApplyMatrixSV(&staff_cloud_work->matrix, &staff_cloud_work->step, &((MovingEffectTask *)made)->step);
            }
        }
        if (task->frame >= 15 && task->frame < 27) {
            if ((task->frame - 15) % 3 == 0) {
                i = (task->frame - 15) / 3;
                made = (TurnedEffectTask *)&effect_tasks[StartEffectTask(RunKnight3Explosion)];
                made->place.vx = burst_places[i].vx;
                made->place.vy = burst_places[i].vy;
                made->place.vz = burst_places[i].vz;
                made->turn.vx = rand() & 0xFFF;
                made->turn.vy = rand() & 0xFFF;
                made->turn.vz = rand() & 0xFFF;
            }
        }
        if (task->frame == 15 || task->frame == 20 || task->frame == 25) {
            made = (TurnedEffectTask *)&effect_tasks[StartEffectTask(RunKnight3CloudRing)];
            made->turn.vx = 0x200;
            made->turn.vy = 0x400;
            made->turn.vz = rand() % 0x200 - 0x100;
        }
        if (task->frame == 20) {
            ShowKnightDamage();
        }
        if (task->frame == 25) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_knights 801B786C RunKnight3
 * WHAT IT DOES: Moves the third knight: it comes near, casts its magic, and goes off along a circle.
 * HOW: It is placed in front of the camera, not in the summon's space. For 15 frames it grows and gets its colours, for 28 it
 *      stands, and for 25 it leaves and fades. The magic starts in frame 26.
 * Entry: nothing; the running task holds the knight. Exit: the knight's place, turn, size and bones.
 */
s32 RunKnight3(void)
{
    KnightTask *task;
    Knight *knight;
    s32 frame;
    s32 part;
    s32 amount;

    task = (KnightTask *)&effect_tasks[current_effect_task];
    knight = task->knight;
    if (task->frame) {
        DrawKnight(knight);
    } else {
        StartKnightTrail(knight, 68, &knight3_trail_a);
        StartKnightTrail(knight, 68, &knight3_trail_b);
        knight->flags |= IN_CAMERA_SPACE;
    }
    if (!battle_paused) {
        if (task->frame == 26) {
            StartEffectTask(RunKnight3Attack);
        }
        frame = task->frame;
        if (frame < 15) {
            if (!frame) {
                knight->turnMode = LOOK_FROM_CENTER;
                knight->turn.vx = 0;
                knight->turn.vy = -500;
                knight->turn.vz = 15000;
                knight->tilt.vy = -0x300;
            }
            part = EaseKnightsShare((frame << 12) / 15, 0x1FF);
            knight3_distance = BETWEEN(8000, 6000, part);
            knight3_angle = BETWEEN(0x300, 0x380, part);
            knight->size = part;
            knight->fade = 0x1000 - part;
        } else {
            frame -= 15;
            if (frame < 28) {
                if (!frame) {
                    knight->size = 0x1000;
                    knight->fade = 0;
                }
                knight3_angle = 0x380;
                knight3_distance = 6000;
            } else {
                frame -= 28;
                if (frame < 25) {
                    if (!frame) {
                        knight->turnMode = LOOK_ALONG;
                        knight->turn.vx = -knight->place.vx;
                        knight->turn.vy = -500 - knight->place.vy;
                        knight->turn.vz = 15000 - knight->place.vz;
                    }
                    part = (frame << 12) / 25;
                    amount = EaseKnightsShare(part, -0x3C0);
                    knight3_angle = BETWEEN(0x380, 0x600, amount);
                    knight3_distance = BETWEEN(6000, 10000, amount);
                    knight->tilt.vy = BETWEEN(-0x400, 0, amount);
                    amount = EaseKnightsShare(part, -0x4FF);
                    knight->size = BETWEEN(0x1000, 0, amount);
                    knight->fade = amount;
                } else {
                    task->state = -1;
                    return;
                }
            }
        }
        knight3_work->place.vx = -0x380;
        knight3_work->place.vy = 0x400;
        knight3_work->place.vz = -0x400;
        RotMatrixYXZ(&knight3_work->place, &knight3_work->matrix);
        knight3_work->place.vx = rcos(knight3_angle) * knight3_distance >> 12;
        knight3_work->place.vy = rsin(knight3_angle) * knight3_distance >> 12;
        knight3_work->place.vz = 0;
        ApplyMatrixSV(&knight3_work->matrix, &knight3_work->place, &knight3_work->place);
        knight->place.vx = knight3_work->place.vx;
        knight->place.vy = knight3_work->place.vy - 500;
        knight->place.vz = knight3_work->place.vz + 15000;
        AdvanceKnight(knight);
        task->frame++;
    }
}
