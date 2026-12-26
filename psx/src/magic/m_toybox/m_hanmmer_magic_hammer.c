/* The same code as magic/m_hanmmer/magic_hammer.c, with the addresses of m_toybox (tools/clone.py). */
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
extern s32 StartEffectTask(void (*task)(void));
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s16 size, s32 nearer);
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
typedef struct {
    s16 left, top;              /* 00: from the place */
    u8 u, v;                    /* 04 */
    u8 width, height;           /* 06 */
    CVECTOR colour;             /* 08: and the kind of the packet */
    u16 texturePage;            /* 0C */
    u16 palette;                /* 0E */
} SpriteRectRequest;
extern ActorFigure battleModels[];
extern s32 StartDrawTask(void (*task)(void));
extern void *DrawEffectSprite(SpriteRectRequest *request, u32 *order, s32 shift, void *packet);
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    u8 unk0C[6];                /* 0C */
    s16 size;                   /* 12 */
    u8 unk14[2];                /* 14 */
    s16 stepX;                  /* 16 */
    s16 stepZ;                  /* 18 */
    u8 unk1A[6];                /* 1A */
} DustTask;
extern SpriteRectRequest toy_box_hammer_puff_request;
extern void *toy_box_packet;

/*
 * @routine m_toybox 801B0960 DrawToyBoxHammerPuffTask
 * WHAT IT DOES: Draws one cloud of the dust that the hammer throws up and moves it.
 * HOW: Goes through eight pictures that stand side by side in the texture, one a frame.
 * Entry: nothing; the running task holds the cloud. Exit: the packet pointer moves on.
 */
void DrawToyBoxHammerPuffTask(void)
{
    DustTask *task;

    task = (DustTask *)&effect_tasks[current_effect_task];
    toy_box_hammer_puff_request.u = task->frame * 32;
    PlaceScaledBillboard(&task->place, task->size, 0);
    toy_box_packet = DrawEffectSprite(&toy_box_hammer_puff_request, battle_frame->depths, 12, toy_box_packet);
    if (task->frame >= 7) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->place.vx += task->stepX;
        task->place.vz += task->stepZ;
        task->frame++;
    }
}
