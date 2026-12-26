/* The same code as magic/m_mizu/water_jet.c, with the addresses of m_oil (tools/clone.py). */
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
extern MATRIX *RotMatrix(SVECTOR *turn, MATRIX *m);
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *scale);
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *result);
extern void *DrawEffectModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern MATRIX battle_camera_matrix;
extern MATRIX *MulMatrix0(MATRIX *a, MATRIX *b, MATRIX *result);
extern void PlayEffectSound(s32 kind, s32 pan, ...);
#undef battleModels
#undef PlayEffectSound
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u16 shadowScaleX;           /* 008 */
    u16 shadowScaleZ;           /* 00A */
    u8 unk00C[6];
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[0x11];
    u8 displayFlags;            /* 025 */
    u8 unk026[5];
    u8 centerPart;              /* 02B */
    u8 unk02C[6];
    u8 attachPart7;             /* 032: body parts an effect may hang on */
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 unk035[0x10B];
    MATRIX matrix;              /* 140 */
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} ActorFigure;
extern ActorFigure battleModels[];
extern void BuildDirectionMatrix(SVECTOR *way, MATRIX *matrix);
#define DRAW_MODEL(request, packets) \
    packets = DrawEffectModel(request, battle_frame->depths, 12, packets)
#define JET_FRAMES 8
extern ModelDrawRequest oil_jet_request;
extern VECTOR oil_jet_scale;
extern SVECTOR oil_jet_turn;
extern s16 oil_jet_quarters;
extern void *oil_packets;

/*
 * @routine m_oil 801B01FC DrawOilJet
 * WHAT IT DOES: Draws the jet of oil and changes its shape.
 * HOW: A model that points from the attacker to the target. In the first four frames it gets longer, a quarter of the way more in each; in the last
 *      four it gets thinner until nothing is left.
 * Entry: nothing; the running task holds the place, the way to the target in its step, and in valueD how long the model must be. Exit: the packet
 *        pointer moves on, and the jet's size changes.
 */
void DrawOilJet(void)
{
    MATRIX matrix;
    MATRIX direction;
    MATRIX view;
    MovingEffectTask *jet;

    jet = &effect_tasks[current_effect_task];
    BuildDirectionMatrix(&jet->step, &direction);
    RotMatrix(&oil_jet_turn, &matrix);
    MulMatrix0(&direction, &matrix, &matrix);
    oil_jet_scale.vy = jet->valueD * oil_jet_quarters / 4;
    ScaleMatrix(&matrix, &oil_jet_scale);
    matrix.t[0] = jet->place.vx;
    matrix.t[1] = jet->place.vy;
    matrix.t[2] = jet->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(&oil_jet_request, oil_packets);
    if (!battle_paused) {
        if (jet->frame < 4) {
            oil_jet_quarters++;
        } else {
            oil_jet_scale.vx -= 0x800;
            oil_jet_scale.vz -= 0x800;
        }
        jet->frame++;
        if (jet->frame == JET_FRAMES) {
            jet->state = -1;
        }
    }
}
