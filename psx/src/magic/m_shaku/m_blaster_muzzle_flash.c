/* The same code as magic/m_blaster/muzzle_flash.c, with the addresses of m_shaku (tools/clone.py). */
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
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *scale);
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *result);
extern s32 StartEffectTask(void (*task)(void));
extern void *DrawEffectModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern MATRIX battle_camera_matrix;
extern MATRIX *MulMatrix0(MATRIX *a, MATRIX *b, MATRIX *result);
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
extern s32 StartDrawTask(void (*task)(void));
extern SVECTOR wave_artillery_muzzle_flash_turn;
extern ModelDrawRequest wave_artillery_muzzle_flash_request;
extern MATRIX wave_artillery_way_matrix;
extern void *wave_artillery_packet_pointer;

/*
 * @routine m_shaku 801B09E0 DrawWaveArtilleryMuzzleFlash
 * WHAT IT DOES: Draws the flash at the attacker when the power begins to gather.
 * HOW: A model turned the way the ball will go. Grows by 1500 a frame and fades. Ends at 20.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawWaveArtilleryMuzzleFlash(void)
{
    MATRIX world;
    MATRIX screen;
    VECTOR scale;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    RotMatrixYXZ(&wave_artillery_muzzle_flash_turn, &world);
    MulMatrix0(&wave_artillery_way_matrix, &world, &world);
    scale.vx = scale.vy = scale.vz = task->frame * 1500;
    ScaleMatrix(&world, &scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    SetFarColor(0, 0, 0);
    wave_artillery_muzzle_flash_request.fade = task->frame * 256;
    wave_artillery_packet_pointer = DrawEffectModel(&wave_artillery_muzzle_flash_request, battle_frame->depths, 12, wave_artillery_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}
