/* The spell Break: a whirl rises round the target, stone closes over it, and a gust blows the stone away. */
#include "../m_hado/attack_effects.h"

#define STONE_FRAME 15
#define GUST_FRAME 20
#define LARGEST 0x7FFF

typedef struct {
    s16 state;                  /* 00: -1 ends the task; before that the target's number */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 size;                   /* 0C: half the target's radius */
    u8 unk0E[0x12];             /* 0E */
} BreakTask;

#define BREAK_TASKS ((BreakTask *)effect_tasks)

/* Working memory in the fast RAM. */
#define FAST_MATRIX ((MATRIX *)0x1F800000)
#define FAST_SCALE ((VECTOR *)0x1F800020)

extern u8 break_textures[];
extern SVECTOR break_whirl_turn;
extern ModelDrawRequest break_whirl_request;
extern ModelDrawRequest break_stone_request;
extern MATRIX break_stone_matrix;
extern MATRIX break_gust_matrix;
extern ModelDrawRequest break_gust_request;
extern void *break_next_packet;

extern s32 GetActorScaledRadius(s32 actor);

extern void BreakPacketBufferTask(void);

/*
 * @routine m_break 801B0000 RunBreakWhirl
 * WHAT IT DOES: Draws the whirl that rises round the target.
 * HOW: A model that turns, gets wider and grows upwards with each frame. It is bright for 15 frames and fades over ten more.
 * Entry: nothing; the running task holds place and size. Exit: the packet pointer moves on.
 */
void RunBreakWhirl(void)
{
    BreakTask *task;
    MATRIX *matrix;
    VECTOR *scale;
    s32 frame;

    task = &BREAK_TASKS[current_effect_task];
    matrix = FAST_MATRIX;
    scale = FAST_SCALE;
    scale->vx = scale->vz = (task->frame * 848 / 25 + 0x100) * task->size >> 12;
    scale->vy = task->frame * 896 / 25 * task->size >> 12;
    if (scale->vz > LARGEST) {
        scale->vz = LARGEST;
    }
    if (scale->vy > LARGEST) {
        scale->vy = LARGEST;
    }
    frame = task->frame;
    if (frame < 15) {
        break_whirl_request.fade = 128;
    } else {
        frame -= 15;
        if (frame < 10) {
            break_whirl_request.fade = frame * -128 / 10 + 128;
        } else {
            task->state = -1;
            return;
        }
    }
    RotMatrixYXZ(&break_whirl_turn, matrix);
    matrix->t[0] = task->place.vx;
    matrix->t[1] = task->place.vy;
    matrix->t[2] = task->place.vz;
    ScaleMatrix(matrix, scale);
    CompMatrix(&battle_camera_matrix, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    break_next_packet = DrawEffectModel(&break_whirl_request, battle_frame->depths, 12, break_next_packet);
    if (!battle_paused) {
        break_whirl_turn.vy -= 192;
        task->frame++;
    }
}

/*
 * @routine m_break 801B024C RunBreakStone
 * WHAT IT DOES: Draws the stone round the target.
 * HOW: It comes in over five frames, stands solid for 15, and goes over ten.
 * Entry: nothing; the running task holds place and size. Exit: the packet pointer moves on.
 */
void RunBreakStone(void)
{
    BreakTask *task;
    MATRIX *matrix;
    VECTOR *scale;
    s32 frame;
    s32 size;

    task = &BREAK_TASKS[current_effect_task];
    matrix = FAST_MATRIX;
    scale = FAST_SCALE;
    frame = task->frame;
    if (frame < 5) {
        break_stone_request.flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
        break_stone_request.fade = frame * -0x1000 / 5 + 0x1000;
    } else {
        frame -= 5;
        if (frame < 15) {
            break_stone_request.flags = DRAW_OWN_SHADE;
            break_stone_request.fade = 0;
        } else {
            frame -= 15;
            if (frame < 10) {
                break_stone_request.flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
                break_stone_request.fade = (frame << 12) / 10;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    size = task->size * 768 >> 12;
    if (size > LARGEST) {
        size = LARGEST;
    }
    scale->vx = scale->vy = scale->vz = size;
    break_stone_matrix.t[0] = task->place.vx;
    break_stone_matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &break_stone_matrix, matrix);
    ScaleMatrix(matrix, scale);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    break_next_packet = DrawEffectModel(&break_stone_request, battle_frame->depths, 12, break_next_packet);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_break 801B0440 RunBreakGust
 * WHAT IT DOES: Draws the gust that spreads from the stone.
 * HOW: A model that gets wider with each frame and fades over 20.
 * Entry: nothing; the running task holds place and size. Exit: the packet pointer moves on.
 */
void RunBreakGust(void)
{
    BreakTask *task;
    MATRIX *matrix;
    s32 frame;
    s32 size;

    task = &BREAK_TASKS[current_effect_task];
    matrix = FAST_MATRIX;
    size = (task->frame * 0x1100 / 20 + 0x400) * task->size >> 12;
    break_gust_matrix.m[0][0] = break_gust_matrix.m[2][2] = size <= LARGEST ? size : LARGEST;
    break_gust_matrix.t[0] = task->place.vx;
    break_gust_matrix.t[2] = task->place.vz;
    frame = task->frame;
    if (frame < 0) {
        break_gust_request.fade = 0;
    } else if (frame < 20) {
        break_gust_request.fade = (frame << 12) / 20;
    } else {
        task->state = -1;
        return;
    }
    SetFarColor(0, 0, 0);
    CompMatrix(&battle_camera_matrix, &break_gust_matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    break_next_packet = DrawEffectModel(&break_gust_request, battle_frame->depths, 12, break_next_packet);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_break 801B05E0 RunBreakEffect
 * WHAT IT DOES: Runs the spell at one target.
 * HOW: The whirl starts at once, the stone at frame 15, the gust at 20. The battle is told of the hit at 20, where the task ends.
 * Entry: nothing; the running task holds the target in state, its place and size. Exit: nothing.
 */
void RunBreakEffect(void)
{
    BreakTask *task;
    BreakTask *piece;

    task = &BREAK_TASKS[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            piece = &BREAK_TASKS[StartEffectTask(RunBreakWhirl)];
            piece->place.vx = task->place.vx;
            piece->place.vy = 0;
            piece->place.vz = task->place.vz;
            piece->size = task->size;
        }
        if (task->frame == STONE_FRAME) {
            piece = &BREAK_TASKS[StartEffectTask(RunBreakStone)];
            piece->place.vx = task->place.vx;
            piece->place.vy = 0;
            piece->place.vz = task->place.vz;
            piece->size = task->size;
        }
        if (task->frame == GUST_FRAME) {
            piece = &BREAK_TASKS[StartEffectTask(RunBreakGust)];
            piece->place.vx = task->place.vx;
            piece->place.vy = 0;
            piece->place.vz = task->place.vz;
            piece->size = task->size;
        }
        if (task->frame == GUST_FRAME) {
            ShowTargetHit(task->state);
        }
        if (task->frame == GUST_FRAME) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_break 801B0758 StartBreakOnTarget
 * WHAT IT DOES: Starts the spell at one target.
 * HOW: The task gets the target in state, half its radius as the size, and the middle of its body.
 * Entry: the target's number. Exit: nothing.
 */
void StartBreakOnTarget(s32 target)
{
    BreakTask *task;

    task = &BREAK_TASKS[StartEffectTask(RunBreakEffect)];
    task->state = target;
    task->size = GetActorScaledRadius(target) / 2;
    GetActorBonePosition(target, battleModels[target].centerPart, &task->place);
}

/*
 * @routine m_break 801B0854 StartBreakEffect
 * WHAT IT DOES: Starts the spell.
 * HOW: Loads the textures, starts the task that gives out the packet buffers, has the battle start the spell at every target, and plays its sound
 *      from the targets' side of the picture.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartBreakEffect(s32 targets, s32 attacker)
{
    EffectTexturesLoad(break_textures, 0, 0, 0);
    StartEffectTask(BreakPacketBufferTask);
    ForEachTarget(targets, attacker, 0, StartBreakOnTarget);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 85);
}
