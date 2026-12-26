/* The limit break Fury Brand: burning marks before the target, sparks, then rings that rise and a wave. */
#include "../m_hado/attack_effects.h"

#define MARK_FRAME 55                   /* the first mark; the second and the third follow two frames apart */
#define SPARK_FRAME 65
#define SPARK_FRAMES 5
#define SPARKS 3                        /* in each frame */
#define SPARK_CIRCLE 400
#define RING_FRAME 75
#define HIT_FRAME 85
#define RINGS 30
#define RING_FRAMES 15

typedef struct {
    s16 state;                  /* 00: -1 ends the task; the target's number, or which picture it shows */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR turn;               /* 0C: for a spark vy is its speed */
    s16 distance;               /* 14: towards the camera, below 0 */
    s16 size;                   /* 16 */
    u8 unk18[8];                /* 18 */
} FuryBrandTask;

#define FURY_BRAND_TASKS ((FuryBrandTask *)effect_tasks)
#define FAST_MATRIX ((MATRIX *)0x1F800000)

extern u8 fury_brand_textures[];
extern SpriteAnimation fury_brand_spark_animation_first;
extern SpriteAnimation fury_brand_spark_animation_second;
extern TintedSpriteRequest fury_brand_mark_request;
extern VECTOR fury_brand_mark_size;
extern SpriteFrameRequest fury_brand_spark_request;
extern ModelDrawRequest fury_brand_ring_request;
extern ModelDrawRequest fury_brand_wave_request;
extern MATRIX fury_brand_wave_matrix;
extern void *fury_brand_next_packet;

extern void PlaceBillboard(SVECTOR *place, s32 nearer, MATRIX *matrix);
extern void FadeScreenToWhite(s32 frames);
extern void FadeScreenFromWhite(s32 frames);

extern void FuryBrandPacketBufferTask(void);

/*
 * @routine m_brand 801B0048 DrawFuryBrandMark
 * WHAT IT DOES: Draws one burning mark before the target.
 * HOW: A sprite three times as large as life with a turn of its own. Bright for five frames, darker and darker for five more, then gone.
 * Entry: nothing; the running task holds place, turn, distance and which picture. Exit: the packet pointer moves on.
 */
void DrawFuryBrandMark(void)
{
    FuryBrandTask *task;
    MATRIX *matrix;
    s32 frame;

    task = &FURY_BRAND_TASKS[current_effect_task];
    matrix = FAST_MATRIX;
    frame = task->frame;
    if (frame < 5) {
        setSpriteColour(fury_brand_mark_request, 0x2E808080);
    } else {
        frame -= 5;
        if (frame < 5) {
            fury_brand_mark_request.colour.r = fury_brand_mark_request.colour.g = fury_brand_mark_request.colour.b = frame * -128 / 5 + 128;
            fury_brand_mark_request.colour.cd = 0x2E;
        } else {
            task->state = -1;
            return;
        }
    }
    RotMatrixYXZ(&task->turn, matrix);
    ScaleMatrix(matrix, &fury_brand_mark_size);
    PlaceBillboard(&task->place, task->distance, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    fury_brand_mark_request.frame = task->state;
    fury_brand_next_packet = DrawEffectSpriteFrame((SpriteFrameRequest *)&fury_brand_mark_request, battle_frame->depths, 12, fury_brand_next_packet);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_brand 801B01B0 DrawFuryBrandSpark
 * WHAT IT DOES: Draws one spark and moves it upwards.
 * HOW: One of two sprites, half as large again as life. Ends after its last picture; both are taken to have as many as the first.
 * Entry: nothing; the running task holds place, speed, distance and which sprite. Exit: the packet pointer moves on.
 */
void DrawFuryBrandSpark(void)
{
    FuryBrandTask *task;

    task = &FURY_BRAND_TASKS[current_effect_task];
    fury_brand_spark_request.animation = task->state == 0 ? &fury_brand_spark_animation_first : &fury_brand_spark_animation_second;
    fury_brand_spark_request.frame = task->frame;
    PlaceScaledBillboard(&task->place, 0x1800, task->distance);
    fury_brand_next_packet = DrawEffectSpriteFrame(&fury_brand_spark_request, battle_frame->depths, 12, fury_brand_next_packet);
    if (!battle_paused) {
        task->place.vy += task->turn.vy;
        task->frame++;
        if (task->frame >= fury_brand_spark_animation_first.frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_brand 801B02A8 DrawFuryBrandRing
 * WHAT IT DOES: Draws one ring round the target.
 * HOW: A model that fades to black over eight frames.
 * Entry: nothing; the running task holds place and size. Exit: the packet pointer moves on.
 */
void DrawFuryBrandRing(void)
{
    MATRIX world = {{{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, {0, 0, 0}};
    FuryBrandTask *task;
    MATRIX *screen;

    task = &FURY_BRAND_TASKS[current_effect_task];
    screen = FAST_MATRIX;
    fury_brand_ring_request.fade = task->frame * 512;
    world.m[0][0] = world.m[1][1] = world.m[2][2] = task->size;
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, screen);
    SetRotMatrix(screen);
    SetTransMatrix(screen);
    SetFarColor(0, 0, 0);
    fury_brand_next_packet = DrawEffectModel(&fury_brand_ring_request, battle_frame->depths, 12, fury_brand_next_packet);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 8) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_brand 801B0404 StartFuryBrandRings
 * WHAT IT DOES: Starts the rings that rise round the target.
 * HOW: Two a frame for 15 frames. Together they lie on a dome: each one's height goes with the cosine of its angle, its size with the sine.
 * Entry: nothing; the running task holds the target's place. Exit: nothing.
 */
void StartFuryBrandRings(void)
{
    FuryBrandTask *task;
    FuryBrandTask *ring;
    s32 angle;
    s32 i;

    task = &FURY_BRAND_TASKS[current_effect_task];
    if (!battle_paused) {
        for (i = 0; i < 2; i++) {
            ring = &FURY_BRAND_TASKS[StartEffectTask(DrawFuryBrandRing)];
            angle = (task->frame * 2 + i) * 0x800 / RINGS;
            ring->place.vx = task->place.vx;
            ring->place.vy = -((0x1000 - rcos(angle)) * 500 >> 12);
            ring->place.vz = task->place.vz;
            ring->size = rsin(angle) * 768 >> 12;
        }
        task->frame++;
        if (task->frame >= RING_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_brand 801B0540 DrawFuryBrandWave
 * WHAT IT DOES: Draws the wave that spreads from the target.
 * HOW: A model that grows to its whole size in 15 frames and fades from the fifth on.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawFuryBrandWave(void)
{
    FuryBrandTask *task;
    MATRIX *screen;
    s32 frame;

    task = &FURY_BRAND_TASKS[current_effect_task];
    screen = FAST_MATRIX;
    frame = task->frame;
    if (frame < 5) {
        fury_brand_wave_request.fade = 0;
    } else {
        frame -= 5;
        if (frame < 10) {
            fury_brand_wave_request.fade = (frame << 12) / 10;
        } else {
            task->state = -1;
            return;
        }
    }
    fury_brand_wave_matrix.m[0][0] = fury_brand_wave_matrix.m[1][1] = fury_brand_wave_matrix.m[2][2] = (task->frame << 12) / 15;
    fury_brand_wave_matrix.t[0] = task->place.vx;
    fury_brand_wave_matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &fury_brand_wave_matrix, screen);
    SetRotMatrix(screen);
    SetTransMatrix(screen);
    SetFarColor(0, 0, 0);
    fury_brand_next_packet = DrawEffectModel(&fury_brand_wave_request, battle_frame->depths, 12, fury_brand_next_packet);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_brand 801B06C4 RunFuryBrand
 * WHAT IT DOES: Runs the limit break at one target.
 * HOW: Three marks, the first two crossed and the third upright, each with one white frame of the screen. In frames 65 to 69 three sparks a frame at
 *      random places round the target. At 75 the rings and the wave, at 85 the hit and the end.
 * Entry: nothing; the running task holds the target in state, its place and its distance. Exit: nothing.
 */
void RunFuryBrand(void)
{
    FuryBrandTask *task;
    FuryBrandTask *piece;
    s32 angle;
    s32 i;

    task = &FURY_BRAND_TASKS[current_effect_task];
    if (!battle_paused) {
        if (task->frame == MARK_FRAME) {
            piece = &FURY_BRAND_TASKS[StartEffectTask(DrawFuryBrandMark)];
            piece->state = 0;
            piece->place.vx = task->place.vx;
            piece->place.vy = 0;
            piece->place.vz = task->place.vz;
            piece->turn.vx = 0;
            piece->turn.vy = 0;
            piece->turn.vz = -0x100;
            piece->distance = task->distance;
            FadeScreenToWhite(1);
        }
        if (task->frame == MARK_FRAME + 1) {
            FadeScreenFromWhite(1);
        }
        if (task->frame == MARK_FRAME + 2) {
            piece = &FURY_BRAND_TASKS[StartEffectTask(DrawFuryBrandMark)];
            piece->state = 0;
            piece->place.vx = task->place.vx;
            piece->place.vy = 0;
            piece->place.vz = task->place.vz;
            piece->turn.vx = 0;
            piece->turn.vy = 0;
            piece->turn.vz = 0x100;
            piece->distance = task->distance;
            FadeScreenToWhite(1);
        }
        if (task->frame == MARK_FRAME + 3) {
            FadeScreenFromWhite(1);
        }
        if (task->frame == MARK_FRAME + 4) {
            piece = &FURY_BRAND_TASKS[StartEffectTask(DrawFuryBrandMark)];
            piece->state = 1;
            piece->place.vx = task->place.vx;
            piece->place.vy = 0;
            piece->place.vz = task->place.vz;
            piece->turn.vx = 0;
            piece->turn.vy = 0;
            piece->turn.vz = 0;
            piece->distance = task->distance;
            FadeScreenToWhite(1);
        }
        if (task->frame == MARK_FRAME + 5) {
            FadeScreenFromWhite(1);
        }
        if (task->frame >= SPARK_FRAME && task->frame < SPARK_FRAME + SPARK_FRAMES) {
            for (i = 0; i < SPARKS; i++) {
                piece = &FURY_BRAND_TASKS[StartEffectTask(DrawFuryBrandSpark)];
                piece->state = rand() & 1;
                angle = rand() & 0xFFF;
                piece->place.vx = task->place.vx + (rsin(angle) * SPARK_CIRCLE >> 12);
                piece->place.vy = -(rand() % 1000);
                piece->place.vz = task->place.vz + (rcos(angle) * SPARK_CIRCLE >> 12);
                piece->turn.vy = -(rand() % 50 + 50);
                piece->distance = 0;
            }
        }
        if (task->frame == RING_FRAME) {
            piece = &FURY_BRAND_TASKS[StartEffectTask(StartFuryBrandRings)];
            piece->place = task->place;
        }
        if (task->frame == RING_FRAME) {
            piece = &FURY_BRAND_TASKS[StartEffectTask(DrawFuryBrandWave)];
            piece->place.vx = task->place.vx;
            piece->place.vz = task->place.vz;
        }
        if (task->frame == HIT_FRAME) {
            ShowTargetHit(task->state);
        }
        if (task->frame == HIT_FRAME) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_brand 801B0A8C StartFuryBrandOnTarget
 * WHAT IT DOES: Starts the limit break at one target.
 * HOW: The task gets the target in state, the middle of its body, and how far before it the marks stand.
 * Entry: the target's number. Exit: nothing.
 */
void StartFuryBrandOnTarget(s32 target)
{
    FuryBrandTask *task;

    task = &FURY_BRAND_TASKS[StartEffectTask(RunFuryBrand)];
    task->state = target;
    GetActorBonePosition(target, battleModels[target].centerPart, &task->place);
    task->distance = -battleModels[target].bodyRadius;
}

/*
 * @routine m_brand 801B0B2C PlayFuryBrandSounds
 * WHAT IT DOES: Plays the sounds of the limit break.
 * HOW: A task for all targets together: one sound with the first mark, one with the rings, both from the targets' side of the picture.
 * Entry: nothing; the running task holds the middle of the targets. Exit: nothing.
 */
void PlayFuryBrandSounds(void)
{
    FuryBrandTask *task;

    task = &FURY_BRAND_TASKS[current_effect_task];
    if (!battle_paused) {
        if (task->frame == MARK_FRAME) {
            PlayEffectSound(32, GetSoundPan(&task->place), 314);
        } else if (task->frame == RING_FRAME) {
            PlayEffectSound(32, GetSoundPan(&task->place), 372);
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_brand 801B0C38 StartFuryBrand
 * WHAT IT DOES: Starts the limit break.
 * HOW: Loads the textures, starts the task that gives out the packet buffers, has the battle start it at every target, and starts the task of the
 *      sounds at the middle of the targets.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartFuryBrand(s32 targets, s32 attacker)
{
    EffectTexturesLoad(fury_brand_textures, 0, 0, 0);
    StartEffectTask(FuryBrandPacketBufferTask);
    ForEachTarget(targets, attacker, 0, StartFuryBrandOnTarget);
    GetTargetsCentre(targets, &FURY_BRAND_TASKS[StartEffectTask(PlayFuryBrandSounds)].place);
}
