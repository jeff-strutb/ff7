/* The same code as magic/m_daionpa/great_sound_wave.c, with the addresses of m_jammer (tools/clone.py). */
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
    u8 unk00[4];                /* 00 */
    s32 frames;                 /* 04 */
} LongAnimation;
extern ActorFigure battleModels[];
#define RUNNING (&effect_tasks[current_effect_task])
#define DRAW_SPRITE(request, packets) \
    packets = DrawEffectSpriteFrame((SpriteFrameRequest *)(request), battle_frame->depths, 12, packets)
typedef struct {
    LongAnimation *animation;   /* 00 */
    u8 red, green, blue, code;  /* 04 */
    s16 frame;                  /* 08 */
    s16 palette;                /* 0A */
} LongAnimationRequest;
extern LongAnimationRequest jammer_spark_request;
extern LongAnimation *jammer_spark_animations[];
extern void *jammer_packet_pointer;
typedef struct {
    s32 *model;                 /* 00 */
    s32 flags;                  /* 04 */
    s16 textureScroll;          /* 08 */
    s16 fade;                   /* 0A: how far the model goes to the far colour, 0x1000 is all */
    u16 texturePage;            /* 0C */
    u16 palette;                /* 0E */
} ModelDrawRequest;
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern void SetFarColor(s32 r, s32 g, s32 b);
extern MATRIX *RotMatrixYXZ(SVECTOR *turn, MATRIX *m);
extern void *DrawEffectModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern MATRIX battle_camera_matrix;
extern void RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);
extern MATRIX *MulMatrix(MATRIX *a, MATRIX *b);
#define DRAW_MODEL(request, packets) \
    packets = DrawEffectModel(request, battle_frame->depths, 12, packets)
extern ModelDrawRequest jammer_burst_request;
extern SVECTOR jammer_burst_turn;
extern LongAnimationRequest jammer_picture_request;
extern LongAnimation *jammer_picture_animations[];

/*
 * @routine m_jammer 801B008C DrawJammerSpark
 * WHAT IT DOES: Draws one spark at a target and moves it on.
 * HOW: A sprite that faces the camera at one and a half times its size. The task holds which of three animations it is; it ends after that one's last
 *      picture.
 * Entry: nothing; the running task is the spark. Exit: the packet pointer moves on.
 */
void DrawJammerSpark(void)
{
    MovingEffectTask *spark;

    spark = RUNNING;
    PlaceScaledBillboard(&spark->place, 0x1800, 0);
    jammer_spark_request.frame = spark->frame;
    jammer_spark_request.animation = jammer_spark_animations[spark->valueC];
    DRAW_SPRITE(&jammer_spark_request, jammer_packet_pointer);
    if (!battle_paused) {
        spark->place.vx += spark->step.vx;
        spark->place.vy += spark->step.vy;
        spark->place.vz += spark->step.vz;
        spark->frame++;
        if (spark->frame == jammer_spark_animations[spark->valueC]->frames) {
            spark->state = -1;
        }
    }
}

/*
 * @routine m_jammer 801B01AC DrawJammerBurst
 * WHAT IT DOES: Draws the light that opens at a target.
 * HOW: A model that always faces the picture: its place is taken through the camera's matrix first, its turn is not. It gets larger with each frame
 *      while it fades to black. The task ends after 15 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawJammerBurst(void)
{
    MATRIX size;
    MATRIX turned;
    s32 flag;
    s16 i;
    MovingEffectTask *light;

    light = RUNNING;
    for (i = 0; i < 3; i++) {
        size.m[0][i] = size.m[1][i] = size.m[2][i] = 0;
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&light->place, (VECTOR *)size.t, &flag);
    size.m[0][0] = size.m[1][1] = size.m[2][2] = light->frame * 600 + 0x800;
    RotMatrixYXZ(&jammer_burst_turn, &turned);
    MulMatrix(&size, &turned);
    SetRotMatrix(&size);
    SetTransMatrix(&size);
    SetFarColor(0, 0, 0);
    jammer_burst_request.fade = light->frame * 256;
    DRAW_MODEL(&jammer_burst_request, jammer_packet_pointer);
    if (!battle_paused) {
        light->frame++;
        if (light->frame == 15) {
            light->state = -1;
        }
    }
}

/*
 * @routine m_jammer 801B0324 DrawJammerPicture
 * WHAT IT DOES: Draws one piece that flies to the targets and moves it on.
 * HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight. It gets darker in its last 8 frames and
 *      ends after 20.
 * Entry: nothing; the running task holds the place, the step and which of seven animations it is. Exit: the packet pointer moves on.
 */
void DrawJammerPicture(void)
{
    MATRIX size;
    MATRIX turned;
    SVECTOR turn;
    s32 flag;
    s16 light;
    s16 i;
    MovingEffectTask *ring;

    ring = RUNNING;
    turn.vx = turn.vy = 0;
    turn.vz = ring->frame << 8;
    for (i = 0; i < 3; i++) {
        size.m[i][0] = size.m[i][1] = size.m[i][2] = 0;
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&ring->place, (VECTOR *)size.t, &flag);
    size.m[0][0] = size.m[1][1] = size.m[2][2] = 0x1400;
    RotMatrixYXZ(&turn, &turned);
    MulMatrix(&size, &turned);
    SetRotMatrix(&size);
    SetTransMatrix(&size);
    light = ring->frame < 12 ? 8 : 20 - ring->frame;
    jammer_picture_request.animation = jammer_picture_animations[ring->valueC];
    jammer_picture_request.red = jammer_picture_request.green = jammer_picture_request.blue = light << 4;
    DRAW_SPRITE(&jammer_picture_request, jammer_packet_pointer);
    if (!battle_paused) {
        ring->place.vx += ring->step.vx;
        ring->place.vy += ring->step.vy;
        ring->place.vz += ring->step.vz;
        ring->frame++;
        if (ring->frame == 20) {
            ring->state = -1;
        }
    }
}
