/* The ray of Atomic Ray: the beam, the light at both its ends, sparks along it, and what is seen at the target. */
#include "atomic.h"

/* A SpriteFrameRequest with its colour in bytes. */
typedef struct {
    SpriteAnimation *animation; /* 00 */
    u8 r, g, b, code;           /* 04 */
    s16 frame;                  /* 08 */
    s16 palette;                /* 0A */
} ColouredSpriteRequest;

extern SpriteFrameRequest atomic_hit_request;
extern SpriteAnimation *atomic_hit_animations[];
extern SpriteFrameRequest atomic_beam_request;
extern s16 atomic_beam_frames[];
extern ColouredSpriteRequest atomic_spark_request;
extern SpriteFrameRequest atomic_light_request;
extern SpriteAnimation *atomic_light_animations[];

extern MATRIX *MulMatrix0(MATRIX *a, MATRIX *b, MATRIX *result);

/*
 * @routine m_atomic 801B0168 DrawAtomicHit
 * WHAT IT DOES: Draws one burst at the target.
 * HOW: One of five sprites, one picture for each frame; the fifth is drawn twice as large. It ends after the last picture.
 * Entry: nothing; the running task holds place and sprite. Exit: the packet pointer moves on.
 */
void DrawAtomicHit(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, task->stepC == 4 ? 0x4000 : 0x2000, 0);
    atomic_hit_request.frame = task->frame;
    atomic_hit_request.animation = atomic_hit_animations[task->stepC];
    atomic_packet = DrawEffectSpriteFrame(&atomic_hit_request, battle_frame->depths, 12, atomic_packet);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == *(s32 *)&atomic_hit_animations[task->stepC]->frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_atomic 801B0268 DrawAtomicBeam
 * WHAT IT DOES: Draws the beam from the ball to the target.
 * HOW: A sprite whose long side lies along the way to the target and is stretched to that way's length. A table gives the picture for each of its 48
 *      frames.
 * Entry: nothing; the running task holds place, turn and length. Exit: the battle's packet pointer moves on.
 */
void DrawAtomicBeam(void)
{
    VECTOR scale;
    VECTOR unusedScale;
    MATRIX world;
    MATRIX unusedMatrix;
    MATRIX screen;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    RotMatrix(&task->step, &world);
    MulMatrix0(&atomic_beam_direction, &world, &world);
    scale.vy = task->valueD;
    scale.vx = scale.vz = 0x2000;
    ScaleMatrix(&world, &scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    atomic_beam_request.frame = atomic_beam_frames[task->frame];
    battle_packet_pointer = DrawEffectSpriteFrame(&atomic_beam_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 48) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_atomic 801B03AC DrawAtomicSpark
 * WHAT IT DOES: Draws one spark that circles round the target.
 * HOW: The task's turn tilts the circle. The spark gets darker in the last eight of its 30 frames.
 * Entry: nothing; the running task holds the middle, the turn, the angle and the size. Exit: the packet pointer moves on.
 */
void DrawAtomicSpark(void)
{
    SVECTOR place;
    VECTOR unusedScale;
    MATRIX matrix;
    s32 flag;
    MovingEffectTask *task;
    s16 light;

    task = &effect_tasks[current_effect_task];
    light = task->frame < 22 ? 8 : 30 - task->frame;
    place.vx = rcos(task->valueC) * 800 >> 12;
    place.vz = rsin(task->valueC) * 800 >> 12;
    place.vy = 0;
    RotMatrixYXZ(&task->step, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTransSV(&place, &place, &flag);
    PlaceScaledBillboard(&place, task->valueD, 0);
    atomic_spark_request.r = atomic_spark_request.g = atomic_spark_request.b = light << 4;
    atomic_packet = DrawEffectSpriteFrame((SpriteFrameRequest *)&atomic_spark_request, battle_frame->depths, 12, atomic_packet);
    if (!battle_paused) {
        task->valueC += 0x100;
        task->frame++;
        if (task->frame == 30) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_atomic 801B0548 DrawAtomicLight
 * WHAT IT DOES: Draws the light at one end of the beam.
 * HOW: One of two sprites, the one at the target twice as large. Its size changes from frame to frame, so it flickers.
 * Entry: nothing; the running task holds the place and which end it is. Exit: the packet pointer moves on.
 */
void DrawAtomicLight(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, (task->stepC == 0 ? 0x1000 : 0x2000) + task->frame % 2 * 0x400, -800);
    atomic_light_request.animation = atomic_light_animations[task->stepC];
    atomic_packet = DrawEffectSpriteFrame(&atomic_light_request, battle_frame->depths, 12, atomic_packet);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 48) {
            task->state = -1;
        }
    }
}
