/* The limit break Hammerblow: 15 frames in, a swirl, rings and sparks fly out in front of the attacker. A target that dies of it is thrown
 * away and gets smaller until it is gone. */
#include "../m_heatbu/special_effects.h"

#define STRIKE 15                       /* the frame of the blow */
#define STRIKE_SOUND 355
#define FULL_SIZE 0x1000
#define SWIRL_FRAMES 15
#define RING_FRAMES 10
#define THROW_FRAMES 20

/* The bit of ActorFigure.displayFlags that is set for a target while it flies. */
#define ACTOR_THROWN 0x10

/* Working memory for a model that keeps its turn in its task. */
typedef struct {
    VECTOR scale;               /* 00 */
    MATRIX matrix;              /* 10 */
} BlastWork;

/* Working memory for the target that flies. */
typedef struct {
    SVECTOR arm;                /* 00: from the point the target turns about to its place */
    MATRIX matrix;              /* 08 */
} ThrowWork;

/* An actor's place in the battle, from its matrix on. */
typedef struct {
    MATRIX matrix;              /* 00 */
    SVECTOR turn;               /* 20 */
    SVECTOR place;              /* 28 */
} ActorStand;

extern SpriteAnimation hammerblow_spark_animation;
extern ModelDrawRequest hammerblow_swirl_request;
extern BlastWork *hammerblow_swirl_work;
extern ModelDrawRequest hammerblow_ring_request;
extern BlastWork *hammerblow_ring_work;
extern SpriteFrameRequest hammerblow_spark_request;
extern ModelWork *hammerblow_spark_work;
extern ModelDrawRequest hammerblow_shadow_request;
extern MATRIX hammerblow_shadow_matrix;
extern ThrowWork *hammerblow_throw_work;
extern SVECTOR *hammerblow_attacker_middle;
extern void *hammerblow_packet_pointer;
extern s32 hammerblow_target;
extern s32 hammerblow_attacker;
extern SVECTOR hammerblow_target_place;
extern MATRIX hammerblow_matrix;
extern MATRIX hammerblow_seen_matrix;
extern u8 hammerblow_target_flags;

/*
 * @routine m_h_blow 801B0028 DrawHammerblowSwirl
 * WHAT IT DOES: Draws the swirl in front of the attacker.
 * HOW: The swirl grows to an eighth of its size, turns and gets darker for 15 frames.
 * Entry: nothing; the running task has the place and, as its step, the turn. Exit: nothing.
 */
void DrawHammerblowSwirl(void)
{
    MovingEffectTask *task;
    s32 time;
    s32 part;
    s32 size;

    task = &effect_tasks[current_effect_task];
    time = task->frame;
    if (time >= 0) {
        if (time >= SWIRL_FRAMES) {
            task->state = -1;
            return;
        }
        part = (time << 12) / SWIRL_FRAMES;
        hammerblow_swirl_request.fade = part;
    }
    time = task->frame;
    if (time < SWIRL_FRAMES) {
        part = (time << 12) / SWIRL_FRAMES;
        size = part * 512 >> 12;
    }
    RotMatrixYXZ(&task->step, &hammerblow_swirl_work->matrix);
    hammerblow_swirl_work->matrix.t[0] = task->place.vx;
    hammerblow_swirl_work->matrix.t[1] = task->place.vy;
    hammerblow_swirl_work->matrix.t[2] = task->place.vz;
    hammerblow_swirl_work->scale.vx = hammerblow_swirl_work->scale.vy = hammerblow_swirl_work->scale.vz = size;
    ScaleMatrix(&hammerblow_swirl_work->matrix, &hammerblow_swirl_work->scale);
    CompMatrix(&hammerblow_seen_matrix, &hammerblow_swirl_work->matrix, &hammerblow_swirl_work->matrix);
    SetRotMatrix(&hammerblow_swirl_work->matrix);
    SetTransMatrix(&hammerblow_swirl_work->matrix);
    SetFarColor(0, 0, 0);
    hammerblow_packet_pointer = DrawEffectModel(&hammerblow_swirl_request, battle_frame->depths, 12, hammerblow_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        task->step.vz += 32;
    }
}

/*
 * @routine m_h_blow 801B01E0 DrawHammerblowRing
 * WHAT IT DOES: Draws one ring of the blow.
 * HOW: The ring grows fast at first, then slower, and gets darker for ten frames.
 * Entry: nothing; the running task has the place, the turn as its step and the full size in target. Exit: nothing.
 */
void DrawHammerblowRing(void)
{
    MovingEffectTask *task;
    s32 time;
    s32 part;
    s32 size;
    s32 i;

    task = &effect_tasks[current_effect_task];
    time = task->frame;
    if (time >= 0) {
        if (time >= RING_FRAMES) {
            task->state = -1;
            return;
        }
        part = (time << 12) / RING_FRAMES;
        hammerblow_ring_request.fade = part;
    }
    time = task->frame;
    if (time < RING_FRAMES) {
        part = (time << 12) / RING_FRAMES;
        for (i = 0; i < 2; i++) {
            part = rsin(part / 4);
        }
        size = task->target * part >> 12;
    }
    RotMatrixYXZ(&task->step, &hammerblow_ring_work->matrix);
    hammerblow_ring_work->matrix.t[0] = task->place.vx;
    hammerblow_ring_work->matrix.t[1] = task->place.vy;
    hammerblow_ring_work->matrix.t[2] = task->place.vz;
    hammerblow_ring_work->scale.vx = hammerblow_ring_work->scale.vy = hammerblow_ring_work->scale.vz = size;
    ScaleMatrix(&hammerblow_ring_work->matrix, &hammerblow_ring_work->scale);
    CompMatrix(&hammerblow_seen_matrix, &hammerblow_ring_work->matrix, &hammerblow_ring_work->matrix);
    SetRotMatrix(&hammerblow_ring_work->matrix);
    SetTransMatrix(&hammerblow_ring_work->matrix);
    SetFarColor(0, 0, 0);
    hammerblow_packet_pointer = DrawEffectModel(&hammerblow_ring_request, battle_frame->depths, 12, hammerblow_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_h_blow 801B03C0 StartHammerblowRings
 * WHAT IT DOES: Starts the three rings.
 * HOW: One every third frame, each 300 farther out than the last.
 * Entry: nothing; the running task has the number of rings so far in state. Exit: nothing.
 */
void StartHammerblowRings(void)
{
    MovingEffectTask *task;
    MovingEffectTask *ring;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame % 3 == 0) {
            ring = &effect_tasks[StartEffectTask(DrawHammerblowRing)];
            ring->place.vx = 0;
            ring->place.vy = -500;
            ring->place.vz = task->state * -300 - 500;
            ring->step.vx = ring->step.vy = ring->step.vz = 0;
            ring->target = 512;
            task->state++;
            if (task->state >= 3) {
                task->state = -1;
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_h_blow 801B04DC DrawHammerblowSpark
 * WHAT IT DOES: Draws one spark of the blow.
 * HOW: The sprite leans by one angle and is turned by another. It shows one picture each frame and ends after the last.
 * Entry: nothing; the running task has the place, the two angles in step.vx and step.vz, and the size in target. Exit: nothing.
 */
void DrawHammerblowSpark(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    hammerblow_spark_work->turn.vx = task->step.vx;
    hammerblow_spark_work->turn.vy = 0;
    hammerblow_spark_work->turn.vz = 0;
    RotMatrixYXZ(&hammerblow_spark_work->turn, &hammerblow_spark_work->matrix);
    RotMatrixZ(task->step.vz, &hammerblow_spark_work->matrix);
    hammerblow_spark_work->matrix.t[0] = task->place.vx;
    hammerblow_spark_work->matrix.t[1] = task->place.vy;
    hammerblow_spark_work->matrix.t[2] = task->place.vz;
    hammerblow_spark_work->scale.vx = hammerblow_spark_work->scale.vy = hammerblow_spark_work->scale.vz = task->target;
    ScaleMatrix(&hammerblow_spark_work->matrix, &hammerblow_spark_work->scale);
    CompMatrix(&hammerblow_seen_matrix, &hammerblow_spark_work->matrix, &hammerblow_spark_work->matrix);
    SetRotMatrix(&hammerblow_spark_work->matrix);
    SetTransMatrix(&hammerblow_spark_work->matrix);
    hammerblow_spark_request.frame = task->frame;
    hammerblow_packet_pointer = DrawEffectSpriteFrame(&hammerblow_spark_request, battle_frame->depths, 12, hammerblow_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= hammerblow_spark_animation.frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_h_blow 801B0640 StartHammerblowSparks
 * WHAT IT DOES: Starts the sparks of the blow.
 * HOW: Two a frame for five frames, at random places on a circle of 100 in front of the attacker.
 * Entry: nothing. Exit: nothing.
 */
void StartHammerblowSparks(void)
{
    MovingEffectTask *task;
    MovingEffectTask *spark;
    s32 due;
    s32 angle;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        due = (task->frame * 512 & 0xFF) + 512;
        while (due >= 256) {
            spark = &effect_tasks[StartEffectTask(DrawHammerblowSpark)];
            angle = rand() & 0xFFF;
            spark->place.vx = rsin(angle) * 100 >> 12;
            spark->place.vy = (rcos(angle) * 100 >> 12) - 500;
            spark->place.vz = -500;
            spark->step.vx = rand() % 128 - 576;
            spark->step.vy = 0;
            spark->step.vz = angle;
            spark->target = 0x2000;
            due -= 256;
        }
        task->frame++;
        if (task->frame >= 5) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_h_blow 801B078C ThrowHammerblowTarget
 * WHAT IT DOES: Throws the target away, turns it and makes it smaller, and puts it back at the end.
 * HOW: The target flies for 20 frames, falls faster by 30 a frame and turns by an eighth of a circle a frame about its middle. Its shadow is
 *      drawn on the ground under it. At the end it has its size, place and flags of before, and the battle is told that it is gone.
 * Entry: nothing; the running task has the place, the step, the target's middle seen from its place in valueC, stepC and valueD, and its
 *        size in target. Exit: nothing.
 */
void ThrowHammerblowTarget(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= THROW_FRAMES) {
            battleModels[hammerblow_target].scale = task->target;
            battleModels[hammerblow_target].place = hammerblow_target_place;
            battleModels[hammerblow_target].turn.vz = 0;
            battleModels[hammerblow_target].displayFlags = hammerblow_target_flags;
            EndActorSpecialLook(hammerblow_target);
            task->state = -1;
            return;
        }
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->step.vy += 30;
        battleModels[hammerblow_target].turn.vz += 512;
    }
    hammerblow_throw_work->arm.vx = task->valueC;
    hammerblow_throw_work->arm.vy = task->stepC;
    hammerblow_throw_work->arm.vz = task->valueD;
    RotMatrixYXZ(&battleModels[hammerblow_target].turn, &hammerblow_throw_work->matrix);
    ApplyMatrixSV(&hammerblow_throw_work->matrix, &hammerblow_throw_work->arm, &hammerblow_throw_work->arm);
    battleModels[hammerblow_target].place.vx = task->place.vx - hammerblow_throw_work->arm.vx + task->valueC;
    battleModels[hammerblow_target].place.vy = task->place.vy - hammerblow_throw_work->arm.vy + task->stepC;
    battleModels[hammerblow_target].place.vz = task->place.vz - hammerblow_throw_work->arm.vz + task->valueD;
    battleModels[hammerblow_target].scale = task->target + (0 - task->target) * task->frame / THROW_FRAMES;
    hammerblow_shadow_matrix.m[0][0] = battleModels[hammerblow_target].shadowScaleX * battleModels[hammerblow_target].scale >> 12;
    hammerblow_shadow_matrix.m[2][2] = battleModels[hammerblow_target].shadowScaleZ * battleModels[hammerblow_target].scale >> 12;
    hammerblow_shadow_matrix.t[0] = task->place.vx;
    hammerblow_shadow_matrix.t[1] = 0;
    hammerblow_shadow_matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &hammerblow_shadow_matrix, &hammerblow_throw_work->matrix);
    SetRotMatrix(&hammerblow_throw_work->matrix);
    SetTransMatrix(&hammerblow_throw_work->matrix);
    hammerblow_packet_pointer = DrawEffectModel(&hammerblow_shadow_request, (u32 *)&battle_frame->layers[8], 0, hammerblow_packet_pointer);
}

/*
 * @routine m_h_blow 801B0BAC RunHammerblow
 * WHAT IT DOES: Runs Hammerblow on one target frame by frame.
 * HOW: Frame 15 notes where the attacker stands and starts the swirl with the sound, the sparks and the rings there. A target that dies
 *      is thrown away from the attacker, for another the hit is shown. The task ends 60 frames in.
 * Entry: nothing; the attacker and the target are noted in globals. Exit: nothing.
 */
void RunHammerblow(void)
{
    MovingEffectTask *task;
    MovingEffectTask *piece;
    SVECTOR middle;

    task = &effect_tasks[current_effect_task];
    CompMatrix(&battle_camera_matrix, &hammerblow_matrix, &hammerblow_seen_matrix);
    if (!battle_paused) {
        if (task->frame == STRIKE) {
            RotMatrixYXZ(&((ActorStand *)&battleModels[hammerblow_attacker].matrix)->turn, &hammerblow_matrix);
            GetActorBonePosition(hammerblow_attacker, battleModels[hammerblow_attacker].centerPart, hammerblow_attacker_middle);
            hammerblow_matrix.t[0] = hammerblow_attacker_middle->vx;
            hammerblow_matrix.t[1] = 0;
            hammerblow_matrix.t[2] = hammerblow_attacker_middle->vz;
            piece = &effect_tasks[StartEffectTask(DrawHammerblowSwirl)];
            piece->place.vx = 0;
            piece->place.vy = -500;
            piece->place.vz = -500;
            piece->step.vx = piece->step.vy = piece->step.vz = 0;
            PlayEffectSound(32, GetSoundPan(hammerblow_attacker_middle), STRIKE_SOUND);
        }
        if (task->frame == STRIKE) {
            piece = &effect_tasks[StartEffectTask(StartHammerblowSparks)];
        }
        if (task->frame == STRIKE) {
            piece = &effect_tasks[StartEffectTask(StartHammerblowRings)];
            piece->state = 0;
        }
        if (task->frame == STRIKE) {
            if (deathTargets & 1 << hammerblow_target) {
                GetActorBonePosition(hammerblow_target, battleModels[hammerblow_target].centerPart, &middle);
                hammerblow_target_place = battleModels[hammerblow_target].place;
                piece = &effect_tasks[StartEffectTask(ThrowHammerblowTarget)];
                piece->place = battleModels[hammerblow_target].place;
                piece->step.vx = rsin(battleModels[hammerblow_attacker].turn.vy) * -500 >> 12;
                piece->step.vy = -500;
                piece->step.vz = rcos(battleModels[hammerblow_attacker].turn.vy) * -500 >> 12;
                piece->valueC = rsin(battleModels[hammerblow_target].turn.vy) * (middle.vx - battleModels[hammerblow_target].place.vx) >> 12;
                piece->stepC = middle.vy - battleModels[hammerblow_target].place.vy;
                piece->valueD = rcos(battleModels[hammerblow_target].turn.vy) * (middle.vz - battleModels[hammerblow_target].place.vz) >> 12;
                piece->target = battleModels[hammerblow_target].scale;
                hammerblow_target_flags = battleModels[hammerblow_target].displayFlags;
                battleModels[hammerblow_target].displayFlags |= ACTOR_THROWN;
            } else {
                ShowTargetHit(hammerblow_target);
            }
        }
        if (task->frame == 60) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_h_blow 801B111C StartHammerblowOnTarget
 * WHAT IT DOES: Starts Hammerblow on one target.
 * HOW: Notes the target and the attacker for the task that runs it.
 * Entry: the target, the attacker. Exit: nothing.
 */
void StartHammerblowOnTarget(s32 target, s32 attacker)
{
    hammerblow_target = target;
    hammerblow_attacker = attacker;
    StartEffectTask(RunHammerblow);
}
