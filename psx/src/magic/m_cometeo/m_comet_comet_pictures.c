/* The same code as magic/m_comet/comet_pictures.c, with the addresses of m_cometeo (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
#define PlayEffectSound effectSoundWithThreeSounds
#include "ff7.h"
#define TOO_FAR_OUT 0x60000             /* the bits of the geometry processor's flag that spoil a face */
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
extern s32 rand(void);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern void AddPrim(u32 *order, void *packet);
extern s32 StartEffectTask(void (*task)(void));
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
extern void SetTile1(TILE_1 *tile);
extern s32 RotTransPers(SVECTOR *v, u32 *screen, s32 *cue, s32 *flag);
extern void *comet2_packet_pointer;
#define DRAW_HALF_CLEAR 0x08
#define DRAW_OWN_SHADE 0x80
typedef struct {
    s32 *model;                 /* 00 */
    s32 flags;                  /* 04 */
    s16 textureScroll;          /* 08 */
    s16 fade;                   /* 0A: how far the model goes to the far colour, 0x1000 is all */
    u16 texturePage;            /* 0C */
    u16 palette;                /* 0E */
} ModelDrawRequest;
extern void SetFarColor(s32 r, s32 g, s32 b);
extern MATRIX *RotMatrixYXZ(SVECTOR *turn, MATRIX *m);
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *scale);
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *result);
extern void *DrawEffectModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
#define UNDER_GROUND ((u32 *)&battle_frame->layers[8])
typedef struct {
    s16 state;                  /* 00: how often a stone has touched the ground, -1 ends the task */
    s16 frame;                  /* 02: a stone counts from the second touch on */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    u8 turnX, turnY, turnZ;     /* 14: 256 to the full turn */
    u8 unk17;                   /* 17 */
    u8 turnStepX, turnStepY, turnStepZ; /* 18 */
    u8 unk1B;                   /* 1B */
    s16 size;                   /* 1C */
    s16 kind;                   /* 1E: which of the two models */
} CometTask;
extern s32 comet2_stone_model_1[];
extern s32 comet2_stone_model_2[];
extern ModelDrawRequest comet2_stone_request;
extern MATRIX comet2_stone_shadow_matrix;
extern ModelDrawRequest comet2_stone_shadow_request;

/*
 * @routine m_cometeo 801B0020 DrawComet2Spark
 * WHAT IT DOES: Draws one spark of the rock and moves it on.
 * HOW: A single dot, red with a random part of green. It moves for six frames and ends after eight.
 * Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
 */
void DrawComet2Spark(void)
{
    MovingEffectTask *task;
    TILE_1 *dot;
    s32 depth;
    s32 cue;
    s32 flag;

    task = &effect_tasks[current_effect_task];
    dot = comet2_packet_pointer;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    depth = RotTransPers(&task->place, (u32 *)&dot->x0, &cue, &flag);
    if (!(flag & TOO_FAR_OUT)) {
        SetTile1(dot);
        dot->r0 = 255;
        dot->g0 = rand();
        dot->b0 = 0;
        AddPrim(&battle_frame->depths[depth >> 2], dot);
        comet2_packet_pointer = dot + 1;
    }
    if (!battle_paused) {
        if (task->frame < 6) {
            task->place.vx += task->step.vx;
            task->place.vy += task->step.vy;
            task->place.vz += task->step.vz;
        }
        task->frame++;
        if (task->frame >= 8) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_cometeo 801B0844 DrawComet2Stone
 * WHAT IT DOES: Draws one stone with its shadow and moves it on.
 * HOW: It falls, turning. Each time it touches the ground it jumps up again with a quarter of its speed, and the rest of its movement is halved.
 *      From the second touch on it fades and ends after eight frames.
 * Entry: nothing; the running task is the stone. Exit: the packet pointer moves on.
 */
void DrawComet2Stone(void)
{
    MATRIX matrix;
    VECTOR scale;
    SVECTOR turn;
    CometTask *task;

    task = (CometTask *)&effect_tasks[current_effect_task];
    if (task->kind == 0) {
        comet2_stone_request.model = comet2_stone_model_1;
    } else {
        comet2_stone_request.model = comet2_stone_model_2;
    }
    if (task->state < 2) {
        comet2_stone_request.flags = DRAW_OWN_SHADE;
        comet2_stone_request.fade = 0;
    } else {
        comet2_stone_request.flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
        comet2_stone_request.fade = task->frame * 0x200;
    }
    turn.vx = task->turnX * 16;
    turn.vy = task->turnY * 16;
    turn.vz = task->turnZ * 16;
    RotMatrixYXZ(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    comet2_packet_pointer = DrawEffectModel(&comet2_stone_request, battle_frame->depths, 12, comet2_packet_pointer);
    comet2_stone_shadow_matrix.t[0] = task->place.vx;
    comet2_stone_shadow_matrix.t[1] = 0;
    comet2_stone_shadow_matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &comet2_stone_shadow_matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    comet2_packet_pointer = DrawEffectModel(&comet2_stone_shadow_request, UNDER_GROUND, 1, comet2_packet_pointer);
    if (!battle_paused) {
        if (task->state >= 2 && ++task->frame >= 8) {
            task->state = -1;
        } else {
            task->place.vx += task->step.vx;
            task->place.vy += task->step.vy;
            task->place.vz += task->step.vz;
            task->step.vy += 50;
            if (task->place.vy > 0) {
                task->place.vy = -task->place.vy;
                task->step.vy = -task->step.vy / 4;
                task->step.vx >>= 1;
                task->step.vz >>= 1;
                task->turnStepX >>= 1;
                task->turnStepY >>= 1;
                task->turnStepZ >>= 1;
                task->state++;
            }
            task->turnX += task->turnStepX;
            task->turnY += task->turnStepY;
            task->turnZ += task->turnStepZ;
        }
    }
}
