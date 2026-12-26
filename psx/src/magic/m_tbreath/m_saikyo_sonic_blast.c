/* The same code as magic/m_saikyo/sonic_blast.c, with the addresses of m_tbreath (tools/clone.py). */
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
extern MATRIX *RotMatrix(SVECTOR *turn, MATRIX *m);
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *scale);
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *result);
extern void *DrawEffectModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern MATRIX battle_camera_matrix;
extern void PlayEffectSound(s32 kind, s32 pan, ...);
#undef battleModels
#undef PlayEffectSound
typedef struct {
    u8 unk000[0x12];
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    s16 transparency;           /* 014: 0 solid, 0x1000 invisible */
    u8 unk016[0xE];
    u8 pulseTimer;              /* 024 */
    u8 displayFlags;            /* 025 */
    u8 unk026[2];
    u8 red, green, blue;        /* 028 */
    u8 centerPart;              /* 02B */
    u8 unk02C[4];
    u8 attachPart5;             /* 030: a part, where Falling Rock starts */
    u8 unk031[2];
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 attachPart10;            /* 035 */
    u8 unk036[0x12A];
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} ActorLook;
#define DRAW_MODEL(request, packets) \
    packets = DrawEffectModel(request, battle_frame->depths, 12, packets)
extern ActorLook battleModels[];
extern ModelDrawRequest electric_blast_stone_request;
extern s32 *electric_blast_stone_models[];
extern VECTOR electric_blast_stone_scale;
extern void *electric_blast_packet_pointer;

/*
 * @routine m_tbreath 801B0E8C DrawElectricBlastStone
 * WHAT IT DOES: Draws one stone that flies up from the ground and moves it on.
 * HOW: It goes 400 up and turns by a sixteenth in each frame, and gets darker. It ends after 15 frames.
 * Entry: nothing; the running task holds the place, the turn in valueC and which model it is in stepC. Exit: the packet pointer moves on.
 */
void DrawElectricBlastStone(void)
{
    MATRIX matrix;
    MATRIX view;
    SVECTOR turn;
    MovingEffectTask *stone;

    stone = &effect_tasks[current_effect_task];
    turn.vx = turn.vy = 0;
    turn.vz = stone->valueC;
    RotMatrix(&turn, &matrix);
    electric_blast_stone_scale.vx = electric_blast_stone_scale.vy = electric_blast_stone_scale.vz = 0x1000;
    ScaleMatrix(&matrix, &electric_blast_stone_scale);
    matrix.t[0] = stone->place.vx;
    matrix.t[1] = stone->place.vy;
    matrix.t[2] = stone->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    electric_blast_stone_request.fade = 128 - stone->frame * 8;
    electric_blast_stone_request.model = electric_blast_stone_models[stone->stepC];
    DRAW_MODEL(&electric_blast_stone_request, electric_blast_packet_pointer);
    if (!battle_paused) {
        stone->place.vy -= 400;
        stone->valueC += 256;
        stone->frame++;
        if (stone->frame == 15) {
            stone->state = -1;
        }
    }
}
