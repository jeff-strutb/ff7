/* The same code as magic/m_koudan1/light_ball.c, with the addresses of m_koudan2 (tools/clone.py). */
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
#define FLASH_FRAMES 15
extern ModelDrawRequest koudan2_flash_request;
extern SVECTOR koudan2_flash_turn;
extern void *koudan2_packet_pointer;

/*
 * @routine m_koudan2 801B0684 DrawKoudan2Flash
 * WHAT IT DOES: Draws the flash where the ball bursts.
 * HOW: The model always faces the camera: its place goes through the camera's matrix, and only its size and a fixed turn are left of the matrix
 *      it is drawn with. It grows and goes to black, and ends after 15 frames.
 * Entry: nothing; the running task has the place. Exit: the effect's packet pointer moves on.
 */
void DrawKoudan2Flash(void)
{
    MATRIX size;
    MATRIX turned;
    s32 flag;
    MovingEffectTask *flash;
    s16 i;

    flash = &effect_tasks[current_effect_task];
    for (i = 0; i < 3; i++) {
        size.m[0][i] = size.m[1][i] = size.m[2][i] = 0;
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&flash->place, (VECTOR *)size.t, &flag);
    size.m[0][0] = size.m[1][1] = size.m[2][2] = flash->frame * 800 + 0x1000;
    RotMatrixYXZ(&koudan2_flash_turn, &turned);
    MulMatrix(&size, &turned);
    SetRotMatrix(&size);
    SetTransMatrix(&size);
    SetFarColor(0, 0, 0);
    koudan2_flash_request.fade = flash->frame * 256;
    koudan2_packet_pointer = DrawEffectModel(&koudan2_flash_request, battle_frame->depths, 12, koudan2_packet_pointer);
    if (!battle_paused) {
        flash->frame++;
        if (flash->frame == FLASH_FRAMES) {
            flash->state = -1;
        }
    }
}
