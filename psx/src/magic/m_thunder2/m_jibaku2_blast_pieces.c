/* The same code as magic/m_jibaku2/blast_pieces.c, with the addresses of m_thunder2 (tools/clone.py). */
#define PlayEffectSound playSoundAsInEffectMoreHeader
#include "ff7.h"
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
    u8 unk00[4];                /* 00 */
    u8 frames;                  /* 04: how many it has */
    u8 unk05[3];                /* 05 */
} SpriteAnimation;
typedef struct {
    SpriteAnimation *animation;              /* 00 */
    u32 colour;                 /* 04: and the kind of the packets */
    s16 frame;                  /* 08: 0x8000 takes the palette given here */
    s16 palette;                /* 0A */
} SpriteFrameRequest;
typedef struct {
    u8 screen[0x70];            /* 0000: drawing and display settings */
    u32 depths[0x1000];         /* 0070 */
    u8 layers[0x14];           /* 4070 */
    u32 behind;                 /* 4084: drawn before all else */
} BattleFrame;
extern s16 current_effect_task;
extern BattleFrame *battle_frame;
extern MovingEffectTask effect_tasks[];
extern volatile u8 battle_paused;
extern s32 StartEffectTask(void (*task)(void));
extern void *DrawEffectSpriteFrame(SpriteFrameRequest *request, u32 *order, s32 shift, void *packet);
typedef struct {
    SpriteAnimation *animation; /* 00 */
    CVECTOR colour;             /* 04 */
    u16 frame;                  /* 08 */
    s16 palette;                /* 0A */
} TintedSpriteRequest;
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s16 size, s32 nearer);
extern void PlayEffectSound(s32 kind, s32 pan, ...);
#undef PlayEffectSound
extern s32 StartDrawTask(void (*task)(void));
extern TintedSpriteRequest ground_lightning_smoke_request;
extern void *ground_lightning_packet_pointer;
extern void *battle_packet_pointer;
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern MATRIX *RotMatrixYXZ(SVECTOR *turn, MATRIX *m);
extern MATRIX battle_camera_matrix;
extern void RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);
extern s16 currentDrawTask;
extern MovingEffectTask drawTasks[];
extern MATRIX *MulMatrix(MATRIX *a, MATRIX *b);
extern TintedSpriteRequest ground_lightning_spark_request;
typedef struct {
    s32 *model;                 /* 00 */
    s32 flags;                  /* 04 */
    s16 textureScroll;          /* 08 */
    s16 fade;                   /* 0A: how far the model goes to the far colour, 0x1000 is all */
    u16 texturePage;            /* 0C */
    u16 palette;                /* 0E */
} ModelDrawRequest;
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *scale);
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *result);
extern void *DrawEffectModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern ModelDrawRequest ground_lightning_shock_wave_request;
extern VECTOR ground_lightning_shock_wave_scale;

/*
 * @routine m_thunder2 801B01A4 DrawGroundLightningSmoke
 * WHAT IT DOES: Draws one cloud of smoke.
 * HOW: It grows and gets darker all the time. After its eighth picture it keeps the last one until frame 24.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawGroundLightningSmoke(void)
{
    MovingEffectTask *task;
    s16 picture;

    task = &effect_tasks[current_effect_task];
    picture = task->frame < 8 ? task->frame : 7;
    PlaceScaledBillboard(&task->place, task->frame * 192 + 0x2000, 0);
    ground_lightning_smoke_request.frame = picture;
    ground_lightning_smoke_request.colour.r = ground_lightning_smoke_request.colour.g = ground_lightning_smoke_request.colour.b = 96 - task->frame * 4;
    ground_lightning_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&ground_lightning_smoke_request, battle_frame->depths, 12, ground_lightning_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 24) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_thunder2 801B04E8 DrawGroundLightningSpark
 * WHAT IT DOES: Draws one streak of light that flies from the middle.
 * HOW: A sprite with a turn of its own in space. It gets darker in each of its eight frames.
 * Entry: nothing; the running drawing task holds place and step, and its turn in valueC and stepC. Exit: the packet pointer moves on.
 */
void DrawGroundLightningSpark(void)
{
    MATRIX own;
    MATRIX screen;
    SVECTOR turn;
    s32 flag;
    MovingEffectTask *task;
    s16 i;

    task = &drawTasks[currentDrawTask];
    for (i = 0; i < 3; i++) {
        screen.m[0][i] = screen.m[1][i] = screen.m[2][i] = 0;
    }
    turn.vz = task->valueC + 0x400;
    turn.vx = 0;
    turn.vy = task->stepC;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&task->place, (VECTOR *)screen.t, &flag);
    screen.m[0][0] = screen.m[1][1] = screen.m[2][2] = 0x6000;
    MulMatrix(&screen, &battle_camera_matrix);
    RotMatrixYXZ(&turn, &own);
    MulMatrix(&screen, &own);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    ground_lightning_spark_request.colour.r = ground_lightning_spark_request.colour.g = ground_lightning_spark_request.colour.b = 128 - task->frame * 16;
    battle_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&ground_lightning_spark_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->frame++;
        if (task->frame == 8) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_thunder2 801B09F4 DrawGroundLightningShockWave
 * WHAT IT DOES: Draws one whirl at the ground.
 * HOW: A model that turns round its upright axis, grows and gets darker for 30 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawGroundLightningShockWave(void)
{
    SVECTOR turn;
    MATRIX screen;
    MATRIX world;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = task->frame << 6;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &world);
    ground_lightning_shock_wave_scale.vx = ground_lightning_shock_wave_scale.vz = task->frame * 256 + 0x3000;
    ground_lightning_shock_wave_scale.vy = task->frame * 256 + 0x2000;
    ScaleMatrix(&world, &ground_lightning_shock_wave_scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    ground_lightning_shock_wave_request.fade = 128 - task->frame * 4;
    ground_lightning_packet_pointer = DrawEffectModel(&ground_lightning_shock_wave_request, battle_frame->depths, 12, ground_lightning_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 30) {
            task->state = -1;
        }
    }
}
