/* The same code as magic/m_daionpa/great_sound_wave.c, with the addresses of m_jammer2 (tools/clone.py). */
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
extern void SetFarColor(s32 r, s32 g, s32 b);
extern MATRIX *RotMatrixYXZ(SVECTOR *turn, MATRIX *m);
extern void *DrawEffectModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern MATRIX battle_camera_matrix;
extern void RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);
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
extern MATRIX *MulMatrix(MATRIX *a, MATRIX *b);
#define RUNNING (&effect_tasks[current_effect_task])
#define DRAW_MODEL(request, packets) \
    packets = DrawEffectModel(request, battle_frame->depths, 12, packets)
extern ModelDrawRequest jammer2_burst_request;
extern SVECTOR jammer2_burst_turn;
extern void *jammer2_next_packet;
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
extern void *DrawEffectSpriteFrame(SpriteFrameRequest *request, u32 *order, s32 shift, void *packet);
typedef struct {
    u8 unk00[4];                /* 00 */
    s32 frames;                 /* 04 */
} LongAnimation;
#define DRAW_SPRITE(request, packets) \
    packets = DrawEffectSpriteFrame((SpriteFrameRequest *)(request), battle_frame->depths, 12, packets)
typedef struct {
    LongAnimation *animation;   /* 00 */
    u8 red, green, blue, code;  /* 04 */
    s16 frame;                  /* 08 */
    s16 palette;                /* 0A */
} LongAnimationRequest;
extern LongAnimationRequest jammer2_picture_request;
extern LongAnimation *jammer2_picture_animations[];

/*
 * @routine m_jammer2 801B01AC DrawJammer2Burst
 * WHAT IT DOES: Draws the light that opens at a target.
 * HOW: A model that always faces the picture: its place is taken through the camera's matrix first, its turn is not. It gets larger with each frame
 *      while it fades to black. The task ends after 15 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawJammer2Burst(void)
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
    RotMatrixYXZ(&jammer2_burst_turn, &turned);
    MulMatrix(&size, &turned);
    SetRotMatrix(&size);
    SetTransMatrix(&size);
    SetFarColor(0, 0, 0);
    jammer2_burst_request.fade = light->frame * 256;
    DRAW_MODEL(&jammer2_burst_request, jammer2_next_packet);
    if (!battle_paused) {
        light->frame++;
        if (light->frame == 15) {
            light->state = -1;
        }
    }
}

/*
 * @routine m_jammer2 801B04FC DrawJammer2Picture
 * WHAT IT DOES: Draws one piece that flies to the targets and moves it on.
 * HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight. It gets darker in its last 8 frames and
 *      ends after 20.
 * Entry: nothing; the running task holds the place, the step and which of seven animations it is. Exit: the packet pointer moves on.
 */
void DrawJammer2Picture(void)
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
    jammer2_picture_request.animation = jammer2_picture_animations[ring->valueC];
    jammer2_picture_request.red = jammer2_picture_request.green = jammer2_picture_request.blue = light << 4;
    DRAW_SPRITE(&jammer2_picture_request, jammer2_next_packet);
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
