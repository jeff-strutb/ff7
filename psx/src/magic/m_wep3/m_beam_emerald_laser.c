/* The same code as magic/m_beam/emerald_laser.c, with the addresses of m_wep3 (tools/clone.py). */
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
extern void *DrawEffectSpriteFrame(SpriteFrameRequest *request, u32 *order, s32 shift, void *packet);
typedef struct {
    SpriteAnimation *animation; /* 00 */
    CVECTOR colour;             /* 04 */
    u16 frame;                  /* 08 */
    s16 palette;                /* 0A */
} TintedSpriteRequest;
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
extern ActorFigure battleModels[];
extern TintedSpriteRequest emerald_beam_bubble_request;
extern void *emerald_beam_packets;

/*
 * @routine m_wep3 801B0F78 DrawEmeraldBeamBubble
 * WHAT IT DOES: Draws one bubble that flies away from the eye and moves it on.
 * HOW: It flies slower to the sides and faster upwards in every frame, by an eighth. It gets darker from frame 10 on and ends after frame 16. While
 *      the battle is paused it is drawn but does not move.
 * Entry: nothing; the running task holds the place, the step and, in valueC, the size. Exit: the packet pointer moves on.
 */
void DrawEmeraldBeamBubble(void)
{
    MovingEffectTask *bubble;
    u8 light;

    bubble = &effect_tasks[current_effect_task];
    if (bubble->frame >= 10) {
        light = 128 - (bubble->frame - 10) * 21;
    } else {
        light = 128;
    }
    emerald_beam_bubble_request.colour.r = emerald_beam_bubble_request.colour.g = emerald_beam_bubble_request.colour.b = light;
    PlaceScaledBillboard(&bubble->place, bubble->valueC, -(bubble->valueC >> 3));
    emerald_beam_packets = DrawEffectSpriteFrame((SpriteFrameRequest *)&emerald_beam_bubble_request, battle_frame->depths, 12, emerald_beam_packets);
    if (bubble->frame >= 16) {
        bubble->state = -1;
    }
    if (!battle_paused) {
        bubble->place.vx += bubble->step.vx;
        bubble->place.vy += bubble->step.vy;
        bubble->place.vz += bubble->step.vz;
        bubble->step.vx -= bubble->step.vx >> 3;
        bubble->step.vy += bubble->step.vy >> 3;
        bubble->step.vz -= bubble->step.vz >> 3;
        bubble->frame++;
    }
}
