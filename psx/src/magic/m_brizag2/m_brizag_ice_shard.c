/* The same code as magic/m_brizag/ice_shard.c, with the addresses of m_brizag2 (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
#define PlayEffectSound effectSoundWithThreeSounds
#include "ff7.h"
#define DRAW_HALF_CLEAR 0x08
typedef struct {
    s16 state;                  /* 00: -1 ends the task; before that a value of the effect's own */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    s16 valueC;                 /* 14 */
    s16 stepC;                  /* 16 */
    s16 valueD;                 /* 18: often a size */
    s16 stepD;                  /* 1A */
    s16 target;                 /* 1C */
    s16 otherActor;             /* 1E */
} MovingEffectTask;
typedef struct {
    s32 *model;                 /* 00 */
    s32 flags;                  /* 04 */
    s16 textureScroll;          /* 08 */
    s16 fade;                   /* 0A: how far the model goes to the far colour, 0x1000 is all */
    u16 texturePage;            /* 0C */
    u16 palette;                /* 0E */
} ModelDrawRequest;
typedef struct {
    u8 screen[0x70];            /* 0000: drawing and display settings */
    u32 depths[0x1000];         /* 0070 */
    u8 layers[0x14];           /* 4070 */
    u32 behind;                 /* 4084: drawn before all else */
} BattleFrame;
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[0xC];
    s16 transparency;           /* 014: 0 solid, 0x1000 invisible */
    u8 unk016[0x12];
    u8 red, green, blue;        /* 028 */
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031: body parts an effect may hang on */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 unk035[0x133];
    s16 x, y, z;                /* 168 */
    u8 unk16E[0xA2E];
} ActorState;
extern s16 current_effect_task;
extern BattleFrame *battle_frame;
extern ActorState battleModels[];
extern MovingEffectTask effect_tasks[];
extern volatile u8 battle_paused;
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern MATRIX *RotMatrixYXZ(SVECTOR *turn, MATRIX *m);
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *scale);
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *result);
extern s32 StartEffectTask(void (*task)(void));
extern void *DrawEffectModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern VECTOR *ApplyMatrix(MATRIX *m, SVECTOR *v, VECTOR *result);
extern MATRIX battle_camera_matrix;
extern void PlayEffectSound(s32 kind, s32 pan, ...);
#undef battleModels
#undef PlayEffectSound
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[8];
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[0x17];
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031 */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 attachPart10;            /* 035 */
    u8 attachPart11;            /* 036 */
    u8 attachPart12;            /* 037 */
    u8 unk038[0x12A];
    s16 turnY;                  /* 162 */
    u8 unk164[4];
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} ActorFigure;
extern ActorFigure battleModels[];
extern s32 StartDrawTask(void (*task)(void));
#include "gte.h"
#define FAST_RAM 0x1F800000
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 turnX;                  /* 0C: the way a shard points */
    s16 turnY;                  /* 0E */
    s16 size;                   /* 10 */
    s16 unk12;                  /* 12 */
    s16 distance;               /* 14: how far a shard still is from the target */
    s16 speed;                  /* 16 */
    s16 value;                  /* 18: a shard's last frame; in the course, 1 when the ribbons came first */
    s16 volley;                 /* 1A: how many volleys of shards have started */
    s16 unk1C[2];               /* 1C */
} Ice3Task;
#define RUNNING(type) ((type *)&effect_tasks[current_effect_task])
extern s32 ice3_all_shard_model[];
extern void *ice3_all_next_packet;
extern void RunIce3AllStuckShard(void);
extern void RunIce3AllShard(void);

/*
 * @routine m_brizag2 801B3474 RunIce3AllStuckShard
 * WHAT IT DOES: Draws a shard that stays at the middle of the targets until the volleys are over.
 * HOW: The way it points and its distance give its place. It comes nearer with its speed until the distance is 0.
 * Entry: nothing; the running task holds place, turn, size, distance, speed and its last frame. Exit: the packet pointer moves on.
 */
void RunIce3AllStuckShard(void)
{
    SVECTOR turn;
    SVECTOR unused;
    SVECTOR point;
    MATRIX world;
    MATRIX unusedMatrix;
    VECTOR scale;
    Ice3Task *task;
    ModelDrawRequest *request;

    task = RUNNING(Ice3Task);
    turn.vx = task->turnX;
    turn.vy = task->turnY;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &world);
    point.vx = 0;
    point.vy = -task->distance;
    point.vz = 0;
    ApplyMatrix(&world, &point, (VECTOR *)world.t);
    world.t[0] += task->place.vx;
    world.t[1] += task->place.vy;
    world.t[2] += task->place.vz;
    scale.vx = scale.vy = scale.vz = task->size;
    ScaleMatrix(&world, &scale);
    CompMatrix(&battle_camera_matrix, &world, &world);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    request = (ModelDrawRequest *)FAST_RAM;
    request->model = ice3_all_shard_model;
    request->flags = DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    ice3_all_next_packet = DrawEffectModel(request, battle_frame->depths, 12, ice3_all_next_packet);
    if (task->frame >= task->value) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->distance -= task->speed;
        if (task->distance < 0) {
            task->distance = 0;
        }
        task->frame++;
    }
}

/*
 * @routine m_brizag2 801B3640 RunIce3AllShard
 * WHAT IT DOES: Draws a shard that goes out once it has arrived.
 * HOW: As the other kind, but after its last frame it gets darker for six more.
 * Entry: nothing; the running task holds place, turn, size, distance, speed and its last frame. Exit: the packet pointer moves on.
 */
void RunIce3AllShard(void)
{
    SVECTOR turn;
    SVECTOR unused;
    SVECTOR point;
    MATRIX world;
    MATRIX unusedMatrix;
    VECTOR scale;
    Ice3Task *task;
    ModelDrawRequest *request;

    task = RUNNING(Ice3Task);
    turn.vx = task->turnX;
    turn.vy = task->turnY;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &world);
    point.vx = 0;
    point.vy = -task->distance;
    point.vz = 0;
    ApplyMatrix(&world, &point, (VECTOR *)world.t);
    world.t[0] += task->place.vx;
    world.t[1] += task->place.vy;
    world.t[2] += task->place.vz;
    scale.vx = scale.vy = scale.vz = task->size;
    ScaleMatrix(&world, &scale);
    CompMatrix(&battle_camera_matrix, &world, &world);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    request = (ModelDrawRequest *)FAST_RAM;
    request->model = ice3_all_shard_model;
    request->flags = DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (task->frame >= task->value) {
        request->fade -= (task->frame - task->value) * 21;
    }
    ice3_all_next_packet = DrawEffectModel(request, battle_frame->depths, 12, ice3_all_next_packet);
    if (task->frame >= task->value + 6) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->distance -= task->speed;
        if (task->distance < 0) {
            task->distance = 0;
        }
        task->frame++;
    }
}
