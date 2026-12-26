/* The same code as magic/m_flea/flare_lights.c, with the addresses of m_sflea (tools/clone.py). */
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
typedef struct {
    SpriteAnimation *animation; /* 00 */
    CVECTOR colour;             /* 04 */
    u16 frame;                  /* 08 */
    s16 palette;                /* 0A */
} TintedSpriteRequest;
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s16 size, s32 nearer);
#undef battleModels
typedef struct {
    MATRIX matrix;              /* 00 */
    SVECTOR turn;               /* 20 */
    SVECTOR place;              /* 28 */
    s32 unk30;                  /* 30 */
} SpellActorPart;
typedef struct {
    u8 unk000[0x10];
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[0x17];
    u8 centerPart;              /* 02B */
    u8 unk02C[7];
    u8 attachPart8;             /* 033: body parts an effect may hang on */
    u8 attachPart9;             /* 034 */
    u8 unk035[0x12B];
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[4];
    SpellActorPart parts[50];   /* 174 */
} SpellActor;
#define THIS_TASK(kind) ((kind *)&effect_tasks[current_effect_task])
#define DRAW_SPRITE(request, packets) \
    packets = DrawEffectSpriteFrame((SpriteFrameRequest *)(request), battle_frame->depths, 12, packets)
extern SpellActor battleModels[];
typedef struct {
    s16 state;                  /* 00 */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    s16 nearer;                 /* 14 */
    s16 size;                   /* 16: only for a light that flies away */
    s16 leaves;                 /* 18: 1 when it flies away */
    s16 unk1A[3];               /* 1A */
} LightTask;
extern void *shadow_flare_packets;
extern s16 shadow_flare_flicker_pictures[];
extern TintedSpriteRequest shadow_flare_flicker_request;
#define MIDDLE_BRIGHTNESS 0x80          /* a texture has its own colours at this brightness */
extern TintedSpriteRequest shadow_flare_light_request;

/*
 * @routine m_sflea 801B0BC4 DrawShadowFlareFlicker
 * WHAT IT DOES: Draws a spark near the target.
 * HOW: A sprite whose pictures go by a table of twelve.
 * Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
 */
void DrawShadowFlareFlicker(void)
{
    LightTask *task;

    task = THIS_TASK(LightTask);
    PlaceScaledBillboard(&task->place, 0x1800, 0);
    shadow_flare_flicker_request.frame = shadow_flare_flicker_pictures[task->frame];
    DRAW_SPRITE(&shadow_flare_flicker_request, shadow_flare_packets);
    if (task->frame >= 11) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_sflea 801B0C90 DrawShadowFlareOrb
 * WHAT IT DOES: Draws one light and moves it on.
 * HOW: One that comes to the target gets smaller and goes through eight pictures. One that leaves it keeps its size, goes through them backwards at
 *      half the speed and fades from frame 8 on.
 * Entry: nothing; the running task has the place, the step, the size and which of the two it is. Exit: the packet pointer moves on.
 */
void DrawShadowFlareOrb(void)
{
    LightTask *task;
    s16 size;
    s16 last;
    s16 shade;

    task = THIS_TASK(LightTask);
    if (task->leaves) {
        size = task->size;
        shadow_flare_light_request.frame = 7 - (task->frame >> 1);
        last = 14;
        shade = MIDDLE_BRIGHTNESS;
        if (task->frame >= 8) {
            shade -= (task->frame - 8) * 21;
        }
        shadow_flare_light_request.colour.r = shadow_flare_light_request.colour.g = shadow_flare_light_request.colour.b = shade;
    } else {
        size = 0x2000 - task->frame * 512;
        shadow_flare_light_request.frame = task->frame;
        last = 7;
    }
    PlaceScaledBillboard(&task->place, size, task->nearer);
    DRAW_SPRITE(&shadow_flare_light_request, shadow_flare_packets);
    if (task->frame >= last) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->frame++;
    }
}
