/* The same code as magic/m_club1/ground_quake.c, with the addresses of m_queik (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
#define PlayEffectSound effectSoundWithThreeSounds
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
extern MATRIX *RotMatrix(SVECTOR *turn, MATRIX *m);
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *scale);
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *result);
extern s32 StartEffectTask(void (*task)(void));
extern void *DrawEffectModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern MATRIX battle_camera_matrix;
extern void PlayEffectSound(s32 kind, s32 pan, ...);
extern void ShowTargetHit(s32 target);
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
#define FAST_RAM 0x1F800000
#define GROW_FRAMES 8
#define SINK_FRAME 14
extern s32 quake1_block_model[];
extern void *quake1_packet_pointer;
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
#define LARGEST_BLOCK 1900
void DrawQuake1Ground(void);

/*
 * @routine m_queik 801B0074 DrawQuake1Ground
 * WHAT IT DOES: Draws the block at the target.
 * HOW: It grows for eight frames, stays for six and shrinks for eight. The hit comes in the frame in which it begins to shrink.
 * Entry: nothing; the running task has the place, the radius in stepX, its step in stepY and the target in stepZ. Exit: the packet pointer moves
 *        on.
 */
void DrawQuake1Ground(void)
{
    SVECTOR turn;
    MATRIX world;
    VECTOR scale;
    MovingEffectTask *task;
    ModelDrawRequest *request;
    s32 size;

    task = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &world);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    size = (task->step.vx << 12) / 600;
    scale.vx = scale.vy = scale.vz = size;
    ScaleMatrix(&world, &scale);
    CompMatrix(&battle_camera_matrix, &world, &world);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    request = (ModelDrawRequest *)FAST_RAM;
    request->model = quake1_block_model;
    request->flags = 0;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 0;
    request->palette = 0;
    quake1_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, quake1_packet_pointer);
    if (task->frame >= 22) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame == SINK_FRAME) {
            ShowTargetHit(task->step.vz);
        }
        if (task->frame < GROW_FRAMES) {
            task->step.vx += task->step.vy;
        } else if (task->frame >= SINK_FRAME) {
            task->step.vx -= task->step.vy;
        }
        task->frame++;
    }
}

/*
 * @routine m_queik 801B024C StartQuake1OnTarget
 * WHAT IT DOES: Puts the block on the ground under the target.
 * HOW: It gets 224 wider than the target's body, but at most 1900, in eight equal steps.
 * Entry: the target's number. Exit: nothing.
 */
void StartQuake1OnTarget(s32 target)
{
    MovingEffectTask *made;

    made = &effect_tasks[StartEffectTask(DrawQuake1Ground)];
    GetActorBonePosition(target, battleModels[target].centerPart, &made->place);
    made->place.vy = 0;
    made->step.vx = 0;
    made->step.vy = battleModels[target].bodyRadius + 224;
    if (made->step.vy > LARGEST_BLOCK) {
        made->step.vy = LARGEST_BLOCK;
    }
    made->step.vy = made->step.vy / GROW_FRAMES;
    made->step.vz = target;
}
