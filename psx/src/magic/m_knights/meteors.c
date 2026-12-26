/* The ninth knight: meteors fall on the targets from the end of its staff. */
#include "knights.h"

#define STAFF_BONE 30

/* A meteor on its way. Its turn is kept in steps of 16. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04: where it began */
    SVECTOR way;                /* 0C */
    u8 turnX, turnY, turnZ;     /* 14 */
    u8 unk17;
    u8 stepX, stepY, stepZ;     /* 18: how much it turns in each frame */
    u8 unk1B;
    s16 size;                   /* 1C */
    u8 unk1E[2];
} MeteorTask;

typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    u8 unk14[8];
    s16 size;                   /* 1C */
    u8 unk1E[2];
} ImpactTask;

extern ModelDrawRequest meteor_request;
extern EffectWork *meteor_work;
extern SVECTOR meteor_start;
extern SVECTOR meteor_aim;
extern SVECTOR *meteor_way;
extern ModelDrawRequest meteor_flash_request;
extern SVECTOR knight9_circle_turn;
extern WeaponTrail knight9_trail_a;
extern WeaponTrail knight9_trail_b;
extern EffectWork *knight9_work;

/*
 * @routine m_knights 801B91C8 RunKnight9Meteor
 * WHAT IT DOES: Runs a meteor.
 * HOW: It goes along its way in thirty frames, faster at first, and shrinks to nothing meanwhile. It turns by the same small angles
 *      in each frame.
 * Entry: nothing; the running task holds the meteor. Exit: the packet pointer moves on.
 */
void RunKnight9Meteor(void)
{
    MeteorTask *task;
    s32 part;
    s32 amount;

    task = (MeteorTask *)&effect_tasks[current_effect_task];
    part = (task->frame << 12) / 30;
    amount = EaseKnightsShare(part, 0x1E0);
    meteor_work->turn.vx = task->turnX * 16;
    meteor_work->turn.vy = task->turnY * 16;
    meteor_work->turn.vz = task->turnZ * 16;
    RotMatrixYXZ(&meteor_work->turn, &meteor_work->matrix);
    meteor_work->matrix.t[0] = task->place.vx + (task->way.vx * amount >> 12);
    meteor_work->matrix.t[1] = task->place.vy + (task->way.vy * amount >> 12);
    meteor_work->matrix.t[2] = task->place.vz + (task->way.vz * amount >> 12);
    amount = EaseKnightsShare(part, -0x1E0);
    meteor_work->scale.vx = meteor_work->scale.vy = meteor_work->scale.vz = task->size * (BETWEEN(0x1000, 0, amount)) >> 12;
    ScaleMatrix(&meteor_work->matrix, &meteor_work->scale);
    CompMatrix(&knights_view, &meteor_work->matrix, &meteor_work->matrix);
    SetRotMatrix(&meteor_work->matrix);
    SetTransMatrix(&meteor_work->matrix);
    battle_packet_pointer = DrawEffectModel(&meteor_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 30) {
            task->state = -1;
        } else {
            task->turnX += task->stepX;
            task->turnY += task->stepY;
            task->turnZ += task->stepZ;
        }
    }
}

/*
 * @routine m_knights 801B9408 SendKnight9Meteors
 * WHAT IT DOES: Sends off ten meteors, one in each frame.
 * HOW: All follow the same way, but start at random places up to 4000 to each side. The speed, the size and the turn are random
 *      too. The place and the step this task was given are not read.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void SendKnight9Meteors(void)
{
    MovingEffectTask *task;
    MeteorTask *meteor;
    s32 due;
    s32 length;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        due = (task->frame * 0x100 & 0xFF) + 0x100;
        while (due >= 0x100) {
            meteor = (MeteorTask *)&effect_tasks[StartEffectTask(RunKnight9Meteor)];
            meteor_way->vx = rand() % 8000 - 4000;
            meteor_way->vy = 0;
            meteor_way->vz = rand() % 8000 - 4000;
            meteor->place.vx = meteor_start.vx + meteor_way->vx;
            meteor->place.vy = meteor_start.vy;
            meteor->place.vz = meteor_start.vz + meteor_way->vz;
            meteor_way->vx = meteor_aim.vx - meteor_start.vx;
            meteor_way->vy = meteor_aim.vy - meteor_start.vy;
            meteor_way->vz = meteor_aim.vz - meteor_start.vz;
            length = rand() % 0x400 + 0x1400;
            meteor->way.vx = meteor_way->vx * length >> 12;
            meteor->way.vy = meteor_way->vy * length >> 12;
            meteor->way.vz = meteor_way->vz * length >> 12;
            *(u32 *)&meteor->turnX = rand() & 0xFFFFFF;
            meteor->stepX = rand() % 4 - 2;
            meteor->stepY = rand() % 4 - 2;
            meteor->stepZ = rand() % 4 - 2;
            meteor->size = rand() % 0x1000 + 0x2000;
            due -= 0x100;
        }
        task->frame++;
        if (task->frame >= 10) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_knights 801B9700 RunKnight9Flash
 * WHAT IT DOES: Runs the flash where a meteor comes down.
 * HOW: It grows for five frames and shrinks for five.
 * Entry: nothing; the running task holds the place and the size. Exit: the packet pointer moves on.
 */
void RunKnight9Flash(void)
{
    ImpactTask *task;
    s32 frame;
    s32 size;

    task = (ImpactTask *)&effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 5) {
        size = task->size * EaseKnightsShare((frame << 12) / 5, 0x1FF) >> 12;
    } else {
        frame -= 5;
        if (frame < 5) {
            size = task->size * (0x1000 - EaseKnightsShare((frame << 12) / 5, -0x1FF)) >> 12;
        } else {
            task->state = -1;
            return;
        }
    }
    SetKnightsSpriteMatrix(&task->place, size, -500);
    battle_packet_pointer = DrawEffectModel(&meteor_flash_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_knights 801B9834 RunKnight9Attack
 * WHAT IT DOES: Runs the ninth knight's magic.
 * HOW: The meteors start in the first frame. From frame 30 to 39 a flash is due in every second frame at a random place on the
 *      ground, but the task ends after frame 35. The hit is told in frame 30.
 * Entry: nothing; the running task holds the end of the staff. Exit: nothing.
 */
void RunKnight9Attack(void)
{
    MovingEffectTask *task;
    ImpactTask *made;
    s32 due;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (!task->frame) {
            made = (ImpactTask *)&effect_tasks[StartEffectTask(SendKnight9Meteors)];
            made->place.vx = task->place.vx * 2;
            made->place.vy = task->place.vy * 2;
            made->place.vz = task->place.vz * 2;
            made->step.vx = -made->place.vx / 30;
            made->step.vy = -made->place.vy / 30;
            made->step.vz = -made->place.vz / 30;
        }
        if (task->frame >= 30 && task->frame < 40) {
            due = ((task->frame - 30) * 0x80 & 0xFF) + 0x80;
            while (due >= 0x100) {
                made = (ImpactTask *)&effect_tasks[StartEffectTask(RunKnight9Flash)];
                made->place.vx = rand() % 6000 - 3000;
                made->place.vy = 0;
                made->place.vz = rand() % 6000 - 3000;
                made->size = rand() % 0x800 + 0x800;
                due -= 0x100;
            }
        }
        if (task->frame == 30) {
            ShowKnightDamage();
        }
        if (task->frame == 35) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_knights 801B9AA0 RunKnight9
 * WHAT IT DOES: Moves the ninth knight: it comes round far off, casts its magic, and goes away.
 * HOW: For forty frames it grows and gets its colours on part of a flat circle, for forty it stands, and for 15 it moves away.
 *      Behind the circle's middle it hangs upside down. The magic starts in frame 71.
 * Entry: nothing; the running task holds the knight. Exit: the knight's place, turn, size and bones.
 */
s32 RunKnight9(void)
{
    KnightTask *task;
    Knight *knight;
    MovingEffectTask *magic;
    s32 frame;
    s32 angle;
    s32 distance;
    s32 part;
    s32 amount;

    task = (KnightTask *)&effect_tasks[current_effect_task];
    knight = task->knight;
    if (task->frame) {
        DrawKnight(knight);
    } else {
        StartKnightTrail(knight, 95, &knight9_trail_a);
        StartKnightTrail(knight, 95, &knight9_trail_b);
    }
    if (!battle_paused) {
        if (task->frame == 71) {
            magic = &effect_tasks[StartEffectTask(RunKnight9Attack)];
            GetKnightPartPlace(&knight->bones[STAFF_BONE].matrix, &magic->place);
        }
        frame = task->frame;
        if (frame < 40) {
            if (!frame) {
                knight->turnMode = LOOK_FROM_CENTER;
                knight->turn.vx = 0;
                knight->turn.vy = 0;
                knight->turn.vz = 20000;
            }
            part = (frame << 12) / 40;
            amount = EaseKnightsShare(part, -0x3D0);
            angle = BETWEEN(0x300, 0x680, amount);
            distance = BETWEEN(5000, 12000, amount);
            amount = EaseKnightsShare(part, -0x1FF);
            knight->size = BETWEEN(8, 0x1000, amount);
            knight->fade = 0x1000 - amount;
        } else {
            frame -= 40;
            if (frame < 40) {
                if (!frame) {
                    knight->size = 0x1000;
                    knight->fade = 0;
                }
                angle = 0x680;
                distance = 12000;
            } else {
                frame -= 40;
                if (frame < 15) {
                    part = (frame << 12) / 15;
                    amount = EaseKnightsShare(part, 0x2FF);
                    angle = 0x680;
                    distance = BETWEEN(12000, 20000, amount);
                } else {
                    task->state = -1;
                    return;
                }
            }
        }
        RotMatrixYXZ(&knight9_circle_turn, &knight9_work->matrix);
        knight9_work->turn.vx = rcos(angle) * distance >> 12;
        knight9_work->turn.vy = rsin(angle) * distance >> 12;
        knight9_work->turn.vz = 0;
        knight9_work->scale.vx = knight9_work->scale.vz = 0x1000;
        knight9_work->scale.vy = 0x800;
        ScaleMatrix(&knight9_work->matrix, &knight9_work->scale);
        ApplyMatrixSV(&knight9_work->matrix, &knight9_work->turn, &knight9_work->turn);
        knight->place.vx = knight9_work->turn.vx;
        knight->place.vy = knight9_work->turn.vy;
        knight->place.vz = knight9_work->turn.vz + 20000;
        if (knight->place.vz > 20000) {
            knight->tilt.vz = 0x800;
        } else {
            knight->tilt.vz = 0;
        }
        AdvanceKnight(knight);
        task->frame++;
    }
}
