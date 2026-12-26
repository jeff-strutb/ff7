/* The seventh knight: a flash and a wide model of light appear at its magic. */
#include "knights.h"

/* A task that shows something turned. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    u8 unk04[8];
    SVECTOR turn;               /* 0C */
    u8 unk14[12];
} TurnedEffectTask;

extern ModelDrawRequest knight7_flash_request;
extern SVECTOR knight7_flash_place;
extern ModelDrawRequest knight7_light_request;
extern ScaleWork *knight7_light_work;
extern SVECTOR knight7_circle_turn;
extern WeaponTrail knight7_trail_a;
extern WeaponTrail knight7_trail_b;
extern EffectWork *knight7_work;

/*
 * @routine m_knights 801B85F8 RunKnight7Circle
 * WHAT IT DOES: Runs the flash of the seventh knight's magic.
 * HOW: It shrinks from three times its size to a sixteenth in ten frames, and to nothing in ten more. It always faces the camera.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void RunKnight7Circle(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 size;
    s32 amount;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 10) {
        amount = EaseKnightsShare((frame << 12) / 10, 0x1FF);
        size = BETWEEN(0x3000, 0x100, amount);
    } else {
        frame -= 10;
        if (frame < 10) {
            amount = EaseKnightsShare((frame << 12) / 10, 0);
            size = BETWEEN(0x100, 0, amount);
        } else {
            task->state = -1;
            return;
        }
    }
    SetKnightsSpriteMatrix(&knight7_flash_place, size, -1000);
    battle_packet_pointer = DrawEffectModel(&knight7_flash_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_knights 801B8744 RunKnight7Ice
 * WHAT IT DOES: Runs the model that widens in the seventh knight's magic.
 * HOW: Grows to 1.25 times its size within twenty frames. In the last ten it is half clear and fades to black. Its turn is moved on
 *      by nothing.
 * Entry: nothing; the running task holds the turn. Exit: the packet pointer moves on.
 */
void RunKnight7Ice(void)
{
    TurnedEffectTask *task;
    s32 frame;

    task = (TurnedEffectTask *)&effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame >= 10) {
        frame -= 10;
        if (frame < 10) {
            if (!frame) {
                knight7_light_request.flags |= DRAW_HALF_CLEAR;
            }
            knight7_light_request.fade = (frame << 12) / 10;
        } else {
            task->state = -1;
            return;
        }
    }
    knight7_light_work->scale.vx = knight7_light_work->scale.vy = knight7_light_work->scale.vz = EaseKnightsShare((task->frame << 12) / 20, 0x2F0) * 0x1400 >> 12;
    RotMatrixYXZ(&task->turn, &knight7_light_work->matrix);
    knight7_light_work->matrix.t[0] = knight7_light_work->matrix.t[1] = knight7_light_work->matrix.t[2] = 0;
    ScaleMatrix(&knight7_light_work->matrix, &knight7_light_work->scale);
    CompMatrix(&knights_view, &knight7_light_work->matrix, &knight7_light_work->matrix);
    SetRotMatrix(&knight7_light_work->matrix);
    SetTransMatrix(&knight7_light_work->matrix);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&knight7_light_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        ADD_PLACE(task->turn, 0, 0, 0);
        task->frame++;
    }
}

/*
 * @routine m_knights 801B8924 RunKnight7Attack
 * WHAT IT DOES: Runs the seventh knight's magic.
 * HOW: The flash starts at once, the model in frame 10, and the hit is told in frame 20.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void RunKnight7Attack(void)
{
    MovingEffectTask *task;
    TurnedEffectTask *model;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (!task->frame) {
            StartEffectTask(RunKnight7Circle);
        }
        if (task->frame == 10) {
            model = (TurnedEffectTask *)&effect_tasks[StartEffectTask(RunKnight7Ice)];
            model->turn.vx = model->turn.vy = model->turn.vz = 0;
        }
        if (task->frame == 20) {
            ShowKnightDamage();
        }
        if (task->frame == 20) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_knights 801B8A00 RunKnight7
 * WHAT IT DOES: Moves the seventh knight: it comes up along a flat circle, casts its magic, and goes away.
 * HOW: For 15 frames it grows and gets its colours, for 31 it stands and bends in the second half of them, and for 25 it moves off
 *      and fades. The magic starts in frame 30.
 * Entry: nothing; the running task holds the knight. Exit: the knight's place, turn, size and bones.
 */
s32 RunKnight7(void)
{
    KnightTask *task;
    Knight *knight;
    s32 frame;
    s32 distance;
    s32 angle;
    s32 part;
    s32 amount;

    task = (KnightTask *)&effect_tasks[current_effect_task];
    knight = task->knight;
    if (task->frame) {
        DrawKnight(knight);
    } else {
        StartKnightTrail(knight, 71, &knight7_trail_a);
        StartKnightTrail(knight, 71, &knight7_trail_b);
    }
    if (!battle_paused) {
        if (task->frame == 30) {
            StartEffectTask(RunKnight7Attack);
        }
        frame = task->frame;
        if (frame < 15) {
            if (!frame) {
                knight->turnMode = LOOK_FROM_CENTER;
                knight->turn.vx = 0;
                knight->turn.vy = 0;
                knight->turn.vz = 15000;
            }
            part = (frame << 12) / 15;
            amount = EaseKnightsShare(part, -0x1FF);
            angle = BETWEEN(0, 0x600, amount);
            knight->tilt.vz = BETWEEN(-0x400, 0, part);
            distance = 5000;
            amount = EaseKnightsShare(part, -0x1FF);
            knight->size = BETWEEN(8, 0x1000, amount);
            knight->fade = 0x1000 - amount;
        } else {
            frame -= 15;
            if (frame < 31) {
                if (!frame) {
                    knight->size = 0x1000;
                    knight->fade = 0;
                    knight->tilt.vz = 0;
                }
                if (frame >= 16) {
                    part = ((frame - 15) << 12) / 16;
                    knight->tilt.vy = BETWEEN(0, 0x800, part);
                    knight->tilt.vx = BETWEEN(0, 0x300, part);
                }
                angle = 0x600;
                distance = 5000;
            } else {
                frame -= 31;
                if (frame < 25) {
                    part = (frame << 12) / 25;
                    amount = EaseKnightsShare(part, 0x2FF);
                    angle = 0x600;
                    distance = BETWEEN(5000, 10000, amount);
                    amount = EaseKnightsShare(part, -0x1FF);
                    knight->size = BETWEEN(0x1000, 8, amount);
                    knight->fade = amount;
                } else {
                    task->state = -1;
                    return;
                }
            }
        }
        RotMatrixYXZ(&knight7_circle_turn, &knight7_work->matrix);
        knight7_work->turn.vx = rcos(angle) * distance >> 12;
        knight7_work->turn.vy = rsin(angle) * distance >> 12;
        knight7_work->turn.vz = 0;
        knight7_work->scale.vx = knight7_work->scale.vz = 0x1000;
        knight7_work->scale.vy = 0x800;
        ScaleMatrix(&knight7_work->matrix, &knight7_work->scale);
        ApplyMatrixSV(&knight7_work->matrix, &knight7_work->turn, &knight7_work->turn);
        knight->place.vx = knight7_work->turn.vx;
        knight->place.vy = knight7_work->turn.vy;
        knight->place.vz = knight7_work->turn.vz + 15000;
        AdvanceKnight(knight);
        task->frame++;
    }
}
