/* The same code as magic/m_bio/bio.c, with the addresses of m_biora (tools/clone.py). */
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
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    s16 target;                 /* 04 */
    s16 action;                 /* 06 */
    SVECTOR place;              /* 08 */
    s16 size;                   /* 10: 0x1000 is 1 */
    s16 rise;                   /* 12: how far it goes up in a frame */
    s16 unk14[6];               /* 14 */
} BioTask;
#define BIO_TASK(number) ((BioTask *)&effect_tasks[number])
extern TintedSpriteRequest bio2_bubble_request;
extern void *bio2_next_packet;
#define setSpriteColour(request, c) (*(u32 *)&(request).colour = (c))
#define HALF_CLEAR_SPRITE 0x2E          /* the kind of the packet, behind the colour */
#define FUME_FRAMES 10                  /* to stay, and again to go */
extern TintedSpriteRequest bio2_fume_request;

/*
 * @routine m_biora 801B0350 RunBio2Bubble
 * WHAT IT DOES: Draws one bubble that bursts.
 * HOW: It stays in its place and shows a new picture in each of its 6 frames. While the battle is paused it is drawn but does not go on.
 * Entry: nothing; the running task holds the place and the size. Exit: the packet pointer moves on.
 */
void RunBio2Bubble(void)
{
    BioTask *bubble;

    bubble = BIO_TASK(current_effect_task);
    bio2_bubble_request.frame = bubble->frame;
    PlaceScaledBillboard(&bubble->place, bubble->size, 0);
    bio2_next_packet = DrawEffectSpriteFrame((SpriteFrameRequest *)&bio2_bubble_request, battle_frame->depths, 12, bio2_next_packet);
    if (!battle_paused) {
        bubble->frame++;
        if (bubble->frame >= 6) {
            bubble->state = -1;
        }
    }
}

/*
 * @routine m_biora 801B0410 RunBio2Fume
 * WHAT IT DOES: Draws one cloud of fumes and lets it rise.
 * HOW: Seven pictures follow one another. The cloud stays bright for 10 frames, gets dark in 10 more and ends. While the battle is paused it is drawn
 *      but does not move.
 * Entry: nothing; the running task holds the place, the size and the speed. Exit: the packet pointer moves on.
 */
void RunBio2Fume(void)
{
    BioTask *fume;
    s32 frame;

    fume = BIO_TASK(current_effect_task);
    frame = fume->frame;
    if (frame < FUME_FRAMES) {
        setSpriteColour(bio2_fume_request, 0x2C808080);
    } else {
        frame -= FUME_FRAMES;
        if (frame < FUME_FRAMES) {
            bio2_fume_request.colour.cd = HALF_CLEAR_SPRITE;
            bio2_fume_request.colour.r = bio2_fume_request.colour.g = bio2_fume_request.colour.b = frame * -128 / FUME_FRAMES + 128;
        } else {
            fume->state = -1;
            return;
        }
    }
    bio2_fume_request.frame = fume->frame % 7;
    PlaceScaledBillboard(&fume->place, fume->size, 0);
    bio2_next_packet = DrawEffectSpriteFrame((SpriteFrameRequest *)&bio2_fume_request, battle_frame->depths, 12, bio2_next_packet);
    if (!battle_paused) {
        fume->frame++;
        fume->place.vy -= fume->rise;
    }
}
