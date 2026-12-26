/* The same code as magic/m_awa/foam_stream.c, with the addresses of m_pink (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
#include "ff7.h"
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
extern ActorState battleModels[];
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
#define FOAM_BUBBLES 200
typedef struct {
    s16 used;                   /* 00 */
    s16 distance;               /* 02 */
    s16 angle;                  /* 04 */
    s16 age;                    /* 06 */
} FoamBubble;
extern FoamBubble pink_rings[];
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
extern BattleFrame *battle_frame;
extern s32 rsin(s32 angle);
extern s32 rcos(s32 angle);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern MATRIX *RotMatrixYXZ(SVECTOR *turn, MATRIX *m);
extern void *DrawEffectSpriteFrame(SpriteFrameRequest *request, u32 *order, s32 shift, void *packet);
extern void RotTransSV(SVECTOR *v, SVECTOR *result, s32 *flag);
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s16 size, s32 nearer);
extern void *pink_hearts_packet_pointer;
#define LONGEST_AGE 25
typedef struct {
    SpriteAnimation *animation; /* 00 */
    u8 r, g, b, code;           /* 04 */
    s16 frame;                  /* 08 */
    s16 palette;                /* 0A */
} ColouredSpriteRequest;
extern ColouredSpriteRequest pink_ring_request;

/*
 * @routine m_pink 801B0148 TakePinkRing
 * WHAT IT DOES: Finds a free place for a ring and marks it as used.
 * HOW: Goes through the table from the front.
 * Entry: nothing. Exit: the ring with its age set to 0, or NULL when all are used.
 */
FoamBubble *TakePinkRing(void)
{
    s16 i;

    for (i = 0; i < FOAM_BUBBLES; i++) {
        if (!pink_rings[i].used) {
            pink_rings[i].used = 1;
            pink_rings[i].age = 0;
            return &pink_rings[i];
        }
    }
    return NULL;
}

/*
 * @routine m_pink 801B01C8 DrawPinkRings
 * WHAT IT DOES: Draws all rings of the stream.
 * HOW: A ring gets farther from the middle as it gets older, and with the stream's own width. Its angle and distance give a place
 *      that is turned the way the stream goes; to it comes the stream's start and its step for each frame of the ring's age.
 *      After frame 16 it gets darker, and it gets larger all the time.
 * Entry: the stream's task. Exit: the packet pointer moves on.
 */
void DrawPinkRings(MovingEffectTask *stream)
{
    SVECTOR turn;
    SVECTOR place;
    MATRIX matrix;
    s32 flag;
    s16 light;
    s16 i;

    turn.vx = turn.vz = 0;
    turn.vy = stream->valueC;
    RotMatrixYXZ(&turn, &matrix);
    matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
    for (i = 0; i < FOAM_BUBBLES; i++) {
        if (pink_rings[i].used) {
            place.vx = rcos(pink_rings[i].angle) * pink_rings[i].distance * pink_rings[i].age / 20 * (stream->stepD + 0x100) >> 20;
            place.vy = rsin(pink_rings[i].angle) * pink_rings[i].distance * pink_rings[i].age / 20 * (stream->stepD + 0x100) >> 20;
            place.vz = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&place, &place, &flag);
            place.vx += stream->place.vx + stream->step.vx * pink_rings[i].age;
            place.vy += stream->place.vy + stream->step.vy * pink_rings[i].age;
            place.vz += stream->place.vz + stream->step.vz * pink_rings[i].age;
            light = pink_rings[i].age < 17 ? 8 : LONGEST_AGE - pink_rings[i].age;
            PlaceScaledBillboard(&place, pink_rings[i].age * 64 + 0x800, 0);
            pink_ring_request.r = pink_ring_request.g = pink_ring_request.b = light << 4;
            pink_hearts_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&pink_ring_request, battle_frame->depths, 12, pink_hearts_packet_pointer);
        }
    }
}
