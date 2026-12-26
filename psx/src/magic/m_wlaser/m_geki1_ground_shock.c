/* The same code as magic/m_geki1/ground_shock.c, with the addresses of m_wlaser (tools/clone.py). */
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
extern BattleFrame *battle_frame;
extern ActorState battleModels[];
extern void *battle_packet_pointer;
extern volatile u8 battle_paused;
extern void *DrawEffectSpriteFrame(SpriteFrameRequest *request, u32 *order, s32 shift, void *packet);
#undef battleModels
typedef struct {
    u8 unk000[0x12];
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[0x11];
    u8 displayFlags;            /* 025 */
    u8 unk026[5];
    u8 centerPart;              /* 02B */
    u8 unk02C[7];
    u8 attachPart8;             /* 033: body parts an effect may hang on */
    u8 attachPart9;             /* 034 */
    u8 attachPart10;            /* 035 */
    u8 unk036[8];
    u8 requestFlags;            /* 03E */
    u8 unk03F[0x121];
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} AttackActor;
typedef struct {
    u8 unk00[4];                /* 00 */
    s32 frames;                 /* 04 */
} SpriteSequence;
typedef struct {
    SpriteSequence *animation;  /* 00 */
    u8 red, green, blue;        /* 04 */
    u8 code;                    /* 07: the kind of the packets */
    s16 frame;                  /* 08 */
    s16 palette;                /* 0A */
} TintedSpriteRequest;
#define DRAW_SPRITE(request, packets) \
    packets = DrawEffectSpriteFrame((SpriteFrameRequest *)(request), battle_frame->depths, 12, packets)
extern AttackActor battleModels[];
extern s16 currentDrawTask;
extern MovingEffectTask drawTasks[];
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s32 size, s32 nearer);
extern TintedSpriteRequest twin_laser_picture_request;
extern SpriteSequence *twin_laser_picture_animations[];

/*
 * @routine m_wlaser 801B008C DrawTwinLaserPicture
 * WHAT IT DOES: Draws one explosion.
 * HOW: One of three animated sprites that faces the camera, one picture for each frame.
 * Entry: nothing; the running drawing task holds the place and, in stepC, which sprite. Exit: the packet pointer moves on.
 */
void DrawTwinLaserPicture(void)
{
    MovingEffectTask *explosion;

    explosion = &drawTasks[currentDrawTask];
    PlaceScaledBillboard(&explosion->place, 0x2000, 0);
    twin_laser_picture_request.animation = twin_laser_picture_animations[explosion->stepC];
    twin_laser_picture_request.frame = explosion->frame;
    DRAW_SPRITE(&twin_laser_picture_request, battle_packet_pointer);
    if (!battle_paused) {
        explosion->frame++;
        if (explosion->frame == twin_laser_picture_animations[explosion->stepC]->frames) {
            explosion->state = -1;
        }
    }
}
