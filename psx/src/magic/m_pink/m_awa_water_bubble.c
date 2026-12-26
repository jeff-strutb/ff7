/* The same code as magic/m_awa/water_bubble.c, with the addresses of m_pink (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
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
extern void *DrawEffectSpriteFrame(SpriteFrameRequest *request, u32 *order, s32 shift, void *packet);
#undef battleModels
typedef struct {
    u8 unk000[8];
    u16 shadowScaleX;           /* 008 */
    u16 shadowScaleZ;           /* 00A */
    s16 shadowOffsetZ;          /* 00C: -1 for a shadow in the actor's middle */
    s16 unk00E;
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    s16 transparency;           /* 014: 0 solid, 0x1000 invisible */
    u8 unk016[0xF];
    u8 displayFlags;            /* 025 */
    u8 unk026[2];
    u8 red, green, blue;        /* 028: the colour it goes to as it fades */
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031: body parts an effect may hang on */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 unk035[0xA];
    u8 partFlags[0x101];        /* 03F: one for each part; how many there can be is not known */
    MATRIX matrix;              /* 140 */
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[0x2C];
    s16 firstPartX;             /* 19C */
    s16 firstPartY;             /* 19E */
    s16 firstPartZ;             /* 1A0 */
    u8 unk1A2[0x9FA];
} ActorBody;
extern ActorBody battleModels[];
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s16 size, s32 nearer);
extern void *pink_hearts_packet_pointer;
extern void DrawPinkHeartsSplash(void);
extern s32 pink_hearts_splash_frames;
extern SpriteFrameRequest pink_hearts_splash_request;

/*
 * @routine m_pink 801B008C DrawPinkHeartsSplash
 * WHAT IT DOES: Draws one splash. Nothing in this program starts it.
 * HOW: A sprite that faces the camera, one picture for each frame; it ends after the last picture.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawPinkHeartsSplash(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, 0x1000, 0);
    pink_hearts_splash_request.frame = task->frame;
    pink_hearts_packet_pointer = DrawEffectSpriteFrame(&pink_hearts_splash_request, battle_frame->depths, 12, pink_hearts_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= pink_hearts_splash_frames) {
            task->state = -1;
        }
    }
}
