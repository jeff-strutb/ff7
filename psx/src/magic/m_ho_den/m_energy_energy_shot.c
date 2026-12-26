/* The same code as magic/m_energy/energy_shot.c, with the addresses of m_ho_den (tools/clone.py). */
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
extern void *DrawEffectSpriteFrame(SpriteFrameRequest *request, u32 *order, s32 shift, void *packet);
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s16 size, s32 nearer);
#undef battleModels
#define DRAW_SPRITE(request, packets) \
    packets = DrawEffectSpriteFrame((SpriteFrameRequest *)(request), battle_frame->depths, 12, packets)
typedef struct {
    MATRIX matrix;              /* 00 */
    SVECTOR turn;               /* 20 */
    SVECTOR place;              /* 28 */
    s32 unk30;                  /* 30 */
} FigurePart;
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[8];
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[4];
    s16 homeTurn;               /* 018 */
    u8 unk01A[0xB];
    u8 displayFlags;            /* 025 */
    u8 unk026[5];
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031 */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 attachPart10;            /* 035 */
    u8 unk036[0x12A];
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[4];
    FigurePart parts[50];       /* 174 */
} JointedFigure;
extern JointedFigure battleModels[];
extern s32 ho_den_spark_pictures;
extern SpriteFrameRequest ho_den_spark_request;
extern void *ho_den_packet_pointer;
extern void EffectTexturesLoad(u8 *textures, s32 slot, s32 x, s32 y);
extern u8 ho_den_textures[];
extern void HoDenPacketBufferTask(void);
void StartHoDenOnTarget(s32 target, s32 attacker);

/*
 * @routine m_ho_den 801B008C DrawHoDenSpark
 * WHAT IT DOES: Draws one explosion near the target.
 * HOW: An animated sprite that faces the camera, one picture for each frame. It ends with its last picture.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawHoDenSpark(void)
{
    MovingEffectTask *explosion;

    explosion = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&explosion->place, 0x2000, 0);
    ho_den_spark_request.frame = explosion->frame;
    DRAW_SPRITE(&ho_den_spark_request, ho_den_packet_pointer);
    if (!battle_paused) {
        explosion->frame++;
        if (explosion->frame >= ho_den_spark_pictures) {
            explosion->state = -1;
        }
    }
}

/*
 * @routine m_ho_den 801B10B0 StartHoDen
 * WHAT IT DOES: Starts the discharge.
 * HOW: Starts the task that changes the packet buffers, loads the textures and lets the shots at the targets follow each other, 4 frames apart.
 * Entry: targets, attacker. Exit: the tasks run.
 */
void StartHoDen(s32 targets, s32 attacker)
{
    StartEffectTask(HoDenPacketBufferTask);
    EffectTexturesLoad(ho_den_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartHoDenOnTarget);
}
