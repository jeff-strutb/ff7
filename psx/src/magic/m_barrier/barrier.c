/* The spell Barrier: a shape of light stands in front of the target. It is put together from four mirrored halves of two models, one after the
 * other, and goes to pieces in the end. */
#include "../m_gas/attack_calls.h"

#define FADE_START 17                   /* the frame of the spell in which all halves begin to go */
#define FADE_FRAMES 8
#define FULL_SIZE 0xC00
#define SHAPE_FLAGS 0x80

/* Which way a half is mirrored; the first bits of ModelDrawRequest.flags. */
#define MIRROR_NONE 0
#define MIRROR_X 1
#define MIRROR_Y 2

/* The task of the spell on one target, and of each half. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task; a half keeps here in which frame of the spell it was started */
    s16 frame;                  /* 02 */
    s16 target;                 /* 04 */
    s16 unk06;                  /* 06 */
    SVECTOR place;              /* 08 */
    SVECTOR turn;               /* 10 */
    u16 mirror;                 /* 18 */
    s16 unk1A[3];               /* 1A */
} BarrierTask;

#define BARRIER_TASK(number) ((BarrierTask *)&effect_tasks[number])

extern SVECTOR barrier_shape_a_offset;
extern ModelDrawRequest barrier_shape_a_request;
extern SVECTOR barrier_shape_b_offset;
extern ModelDrawRequest barrier_shape_b_request;
extern s32 barrier_size;
extern void *barrier_packet_pointer;

extern VECTOR *ApplyMatrix(MATRIX *m, SVECTOR *v, VECTOR *result);

extern void BarrierSpellPacketBufferTask(void);

/*
 * @routine m_barrier 801B0020 RunBarrierSpellShapeA
 * WHAT IT DOES: Draws one half of the outer shape.
 * HOW: The half is turned as the target is and moved along the turned axes. From the frame on in which the spell fades, it grows to twice its size
 *      and goes to black within 8 frames, drawn half clear. While the battle is paused it is drawn but does not go on.
 * Entry: nothing; the running task is the half. Exit: the packet pointer moves on.
 */
void RunBarrierSpellShapeA(void)
{
    MATRIX *matrix;
    VECTOR *scale;
    BarrierTask *half;
    s32 fading;
    s32 flags;
    s32 fade;

    half = BARRIER_TASK(current_effect_task);
    matrix = (MATRIX *)0x1F800000;
    scale = (VECTOR *)0x1F800020;
    fading = half->frame + half->state - FADE_START;
    if (fading < 0) {
        scale->vx = scale->vy = scale->vz = barrier_size * FULL_SIZE >> 12;
        flags = half->mirror;
        fade = 0;
    } else {
        if (fading >= FADE_FRAMES) {
            half->state = -1;
            return;
        }
        flags = half->mirror | DRAW_HALF_CLEAR;
        scale->vx = scale->vy = scale->vz = (fading * FULL_SIZE / FADE_FRAMES + FULL_SIZE) * barrier_size >> 12;
        fade = fading * 0x1000 / FADE_FRAMES;
    }
    SetFarColor(0, 0, 0);
    RotMatrixYXZ(&half->turn, matrix);
    ScaleMatrix(matrix, scale);
    ApplyMatrix(matrix, &barrier_shape_a_offset, (VECTOR *)matrix->t);
    matrix->t[0] += half->place.vx;
    matrix->t[1] += half->place.vy;
    matrix->t[2] += half->place.vz;
    CompMatrix(&battle_camera_matrix, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    barrier_shape_a_request.flags = flags | SHAPE_FLAGS;
    barrier_shape_a_request.fade = fade;
    DRAW_MODEL(&barrier_shape_a_request, barrier_packet_pointer);
    if (!battle_paused) {
        half->frame++;
    }
}

/*
 * @routine m_barrier 801B0220 RunBarrierSpellShapeB
 * WHAT IT DOES: Draws one half of the inner shape.
 * HOW: As the outer one, but it grows from nothing in its first 6 frames. Its place always lies as far out as at full size, so a second matrix is
 *      made for it. While the battle is paused it is drawn but does not go on.
 * Entry: nothing; the running task is the half. Exit: the packet pointer moves on.
 */
void RunBarrierSpellShapeB(void)
{
    MATRIX *matrix;
    MATRIX *placing;
    VECTOR *scale;
    VECTOR *placingScale;
    BarrierTask *half;
    s32 fading;
    s32 flags;
    s32 fade;

    half = BARRIER_TASK(current_effect_task);
    matrix = (MATRIX *)0x1F800000;
    placing = (MATRIX *)0x1F800020;
    scale = (VECTOR *)0x1F800040;
    placingScale = (VECTOR *)0x1F800050;
    fading = half->frame + half->state - FADE_START;
    if (fading < 0) {
        if (half->frame < 6) {
            scale->vx = scale->vy = scale->vz = half->frame * FULL_SIZE / 6 * barrier_size >> 12;
        } else {
            scale->vx = scale->vy = scale->vz = barrier_size * FULL_SIZE >> 12;
        }
        placingScale->vx = placingScale->vy = placingScale->vz = barrier_size * FULL_SIZE >> 12;
        flags = half->mirror;
        fade = 0;
    } else {
        if (fading >= FADE_FRAMES) {
            half->state = -1;
            return;
        }
        flags = half->mirror | DRAW_HALF_CLEAR;
        placingScale->vx = placingScale->vy = placingScale->vz = (fading * FULL_SIZE / FADE_FRAMES + FULL_SIZE) * barrier_size >> 12;
        scale->vx = scale->vy = scale->vz = placingScale->vx;
        fade = fading * 0x1000 / FADE_FRAMES;
    }
    SetFarColor(0, 0, 0);
    RotMatrixYXZ(&half->turn, matrix);
    *placing = *matrix;
    ScaleMatrix(matrix, scale);
    ScaleMatrix(placing, placingScale);
    ApplyMatrix(placing, &barrier_shape_b_offset, (VECTOR *)matrix->t);
    matrix->t[0] += half->place.vx;
    matrix->t[1] += half->place.vy;
    matrix->t[2] += half->place.vz;
    CompMatrix(&battle_camera_matrix, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    barrier_shape_b_request.flags = flags | SHAPE_FLAGS;
    barrier_shape_b_request.fade = fade;
    DRAW_MODEL(&barrier_shape_b_request, barrier_packet_pointer);
    if (!battle_paused) {
        half->frame++;
    }
}

/* Starts one half of a shape where the target's own task is. */
#define START_HALF(run, way) \
    half = BARRIER_TASK(StartEffectTask(run)); \
    half->state = task->frame; \
    half->mirror = (way); \
    half->turn = task->turn; \
    half->place = task->place

/*
 * @routine m_barrier 801B04F4 RunBarrierSpell
 * WHAT IT DOES: Runs Barrier on one target frame by frame.
 * HOW: In the frames 0 to 7 a half is started in each, the outer shape in the even ones and the inner shape in the odd ones; each goes round through
 *      the four ways to mirror it. Frame 17 tells the battle of the hit and ends the task. Nothing happens while the battle is paused.
 * Entry: nothing; the running task holds the target, the place and the turn. Exit: nothing.
 */
void RunBarrierSpell(void)
{
    BarrierTask *task;
    BarrierTask *half;

    task = BARRIER_TASK(current_effect_task);
    if (!battle_paused) {
        if (task->frame == 0) {
            START_HALF(RunBarrierSpellShapeA, MIRROR_NONE);
        }
        if (task->frame == 2) {
            START_HALF(RunBarrierSpellShapeA, MIRROR_X);
        }
        if (task->frame == 4) {
            START_HALF(RunBarrierSpellShapeA, MIRROR_X | MIRROR_Y);
        }
        if (task->frame == 6) {
            START_HALF(RunBarrierSpellShapeA, MIRROR_Y);
        }
        if (task->frame == 1) {
            START_HALF(RunBarrierSpellShapeB, MIRROR_NONE);
        }
        if (task->frame == 3) {
            START_HALF(RunBarrierSpellShapeB, MIRROR_X);
        }
        if (task->frame == 5) {
            START_HALF(RunBarrierSpellShapeB, MIRROR_X | MIRROR_Y);
        }
        if (task->frame == 7) {
            START_HALF(RunBarrierSpellShapeB, MIRROR_Y);
        }
        if (task->frame == FADE_START) {
            ShowTargetHit(task->target);
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_barrier 801B092C StartBarrierSpellOnTarget
 * WHAT IT DOES: Starts Barrier on one target.
 * HOW: The shape stands at the height of the target's middle, as far in front of it as its body reaches, and is turned as the target is.
 * Entry: the target. Exit: nothing.
 */
void StartBarrierSpellOnTarget(s32 target)
{
    BarrierTask *task;

    task = BARRIER_TASK(StartEffectTask(RunBarrierSpell));
    GetActorBonePosition(target, battleModels[target].centerPart, &task->place);
    task->place.vx -= rsin(battleModels[target].turn.vy) * battleModels[target].bodyRadius >> 12;
    task->place.vz -= rcos(battleModels[target].turn.vy) * battleModels[target].bodyRadius >> 12;
    task->turn = battleModels[target].turn;
    task->target = target;
}

/*
 * @routine m_barrier 801B0AF0 StartBarrierSpellOnTargets
 * WHAT IT DOES: Starts Barrier.
 * HOW: Sets the size, starts the task for the drawing memory, starts the spell on each target four frames apart and plays its sound from the middle
 *      of the targets.
 * Entry: the targets as bits, the actor who casts it. Exit: nothing.
 */
void StartBarrierSpellOnTargets(s32 targets, s32 caster)
{
    barrier_size = 0x3000;
    StartEffectTask(BarrierSpellPacketBufferTask);
    ForEachTarget(targets, caster, 4, StartBarrierSpellOnTarget);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 94);
}
