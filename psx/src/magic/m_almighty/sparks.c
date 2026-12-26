/* The effect of m_almighty: sparks that fly out from the target's feet and turn upwards. */
#include "ff7.h"

typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    s16 target;                 /* 04 */
    s16 unk06;                  /* 06 */
    SVECTOR place;              /* 08 */
    SVECTOR turn;               /* 10: the way it flies */
    s16 speed;                  /* 18: in sixteenths */
    s16 size;                   /* 1A */
    s16 turnStep;               /* 1C: added to turn.vx in each frame */
    s16 unk1E;                  /* 1E */
} SparkEffectTask;

/* A part of a texture that is drawn at a place in the battle. */
typedef struct {
    u8 unk00[4];                /* 00 */
    u8 u;                       /* 04 */
    u8 v;                       /* 05 */
    u8 unk06[10];               /* 06 */
} SpriteRectRequest;

typedef struct {
    u8 screen[0x70];            /* 0000: what the picture is drawn with */
    u32 depths[0x1000];         /* 0070 */
} BattleFrame;

typedef struct {
    u8 unk000[0x2B];
    u8 centerPart;              /* 02B */
    u8 unk02C[0xB70];
} ActorState;

extern s16 current_effect_task;
extern BattleFrame *battle_frame;
extern ActorState battleModels[];
extern SparkEffectTask effect_tasks[];
extern volatile u8 battle_paused;
extern s16 barrier_targets;
extern SpriteRectRequest spark_picture;
extern u8 spark_picture_columns[];
extern SVECTOR spark_first_turn;
extern s32 sparks_per_frame;
extern void *spark_packet_pointer;

extern s32 rand(void);
extern void RotMatrixYXZ(SVECTOR *turn, MATRIX *m);
extern void ApplyMatrixSV(MATRIX *m, SVECTOR *v, SVECTOR *result);
extern s32 StartEffectTask(void (*task)(void));
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s16 size, s32 nearer);
extern void ForEachTarget(s32 targets, s32 arg1, s32 pause, void (*start)(s32 target));
extern s32 CountTargets(s32 targets);
extern void PlayEffectSound(s32 kind, s32 pan, s32 sound);
extern s32 GetSoundPan(SVECTOR *place);
extern void ShowTargetHit(s32 target);
extern void *DrawEffectSprite(SpriteRectRequest *request, u32 *order, s32 shift, void *packet);
extern void SparkPacketBufferTask(void);

/*
 * @routine m_almighty 801B0020 MoveRemedySparkle
 * WHAT IT DOES: Draws one spark and moves it on.
 * HOW: The frame's picture is a place in the texture, from a table. The way it goes is its turn put on a vector of its speed. The speed
 *      falls by an eighth in each frame and the turn about z comes closer to -0x400. It lasts 17 frames.
 * Entry: nothing; the running task is the spark. Exit: the packet pointer moves on.
 */
void MoveRemedySparkle(void)
{
    SparkEffectTask *task;
    SVECTOR *step;
    MATRIX *matrix;

    task = &effect_tasks[current_effect_task];
    step = (SVECTOR *)0x1F800000;
    matrix = (MATRIX *)(step + 1);
    spark_picture.u = spark_picture_columns[task->frame];
    PlaceScaledBillboard(&task->place, task->size, 0);
    spark_packet_pointer = DrawEffectSprite(&spark_picture, battle_frame->depths, 12, spark_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 17) {
            task->state = -1;
        } else {
            step->vx = task->speed;
            step->vy = 0;
            step->vz = 0;
            RotMatrixYXZ(&task->turn, matrix);
            ApplyMatrixSV(matrix, step, step);
            task->place.vx += step->vx >> 4;
            task->place.vy += step->vy >> 4;
            task->place.vz += step->vz >> 4;
            task->speed -= task->speed >> 3;
            task->turn.vz += (-0x400 - task->turn.vz) >> 2;
            task->turn.vx += task->turnStep;
        }
    }
}

/*
 * @routine m_almighty 801B01C0 ThrowRemedySparkles
 * WHAT IT DOES: Sends out sparks from one target, then hits it.
 * HOW: For ten frames it starts six sparks, or three when there are several targets. They are spread evenly round a
 *      circle that starts at a random angle; speed, size and spin are random.
 * Entry: nothing; the running task holds the target and its place. Exit: nothing.
 */
void ThrowRemedySparkles(void)
{
    SparkEffectTask *task;
    SparkEffectTask *spark;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame < 10) {
            spark_first_turn.vy = rand() & 0xFFF;
            for (i = 0; i < sparks_per_frame; i++) {
                spark = &effect_tasks[StartEffectTask(MoveRemedySparkle)];
                spark->place = task->place;
                spark->size = rand() % 0x2000 + 0x1000;
                spark->turn = spark_first_turn;
                spark->speed = (rand() % 400 + 100) * 16;
                spark->turnStep = rand() % 100 - 50;
                spark_first_turn.vy += 0x1000 / sparks_per_frame;
            }
        } else {
            ShowTargetHit(task->target);
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_almighty 801B03E4 StartRemedyBurst
 * WHAT IT DOES: Starts the effect at one target.
 * HOW: The task takes the place of the target's middle bone, but on the ground. The sound comes from its side.
 * Entry: the target. Exit: nothing.
 */
void StartRemedyBurst(s32 target)
{
    SparkEffectTask *task;

    task = &effect_tasks[StartEffectTask(ThrowRemedySparkles)];
    task->target = target;
    GetActorBonePosition(target, battleModels[target].centerPart, &task->place);
    task->place.vy = 0;
    PlayEffectSound(32, GetSoundPan(&task->place), 139);
}

/*
 * @routine m_almighty 801B04E8 StartRemedyTargets
 * WHAT IT DOES: Starts the whole effect.
 * HOW: A single target gets twice as many sparks. Up to three targets are done all at once, more of them
 *      ten frames apart. No barrier stops it.
 * Entry: the targets as bits, the action's number for the battle. Exit: the number of sparks for each frame.
 */
void StartRemedyTargets(s32 targets, s32 action)
{
    s32 count;

    StartEffectTask(SparkPacketBufferTask);
    count = CountTargets(targets);
    sparks_per_frame = count == 1 ? 6 : 3;
    ForEachTarget(targets, action, count <= 3 ? 0 : 10, StartRemedyBurst);
    barrier_targets = 0;
}
