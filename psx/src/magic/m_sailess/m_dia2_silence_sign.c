/* The same code as magic/m_dia2/silence_sign.c, with the addresses of m_sailess (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
#define PlayEffectSound effectSoundWithThreeSounds
#include "ff7.h"
#define DRAW_HALF_CLEAR 0x08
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
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 stepX;                  /* 0C */
    s16 stepY;                  /* 0E: often an angle */
    s16 stepZ;                  /* 10 */
    s16 valueB;                 /* 12: often how fast that angle grows */
    s16 valueC;                 /* 14 */
    s16 stepC;                  /* 16 */
    s16 valueD;                 /* 18 */
    s16 stepD;                  /* 1A */
    s16 valueE;                 /* 1C: often which one of several it is */
    s16 valueF;                 /* 1E */
} ShownEffectTask;
#define RUNNING_TASK ((ShownEffectTask *)&effect_tasks[current_effect_task])
extern VECTOR *ApplyMatrix(MATRIX *m, SVECTOR *v, VECTOR *result);
extern MATRIX battle_camera_matrix;
extern void PlayEffectSound(s32 kind, s32 pan, ...);
extern void ShowTargetHit(s32 target);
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
#define REQUEST ((ModelDrawRequest *)0x1F800000)
extern s32 silence_sign_model[];
extern void *silence_packet_pointer;
#define START_TASK(run) ((ShownEffectTask *)&effect_tasks[StartEffectTask(run)])
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
void DrawSilenceSign(void);

/*
 * @routine m_sailess 801B0074 DrawSilenceSign
 * WHAT IT DOES: Draws the sign and moves it on.
 * HOW: It stands in front of the target, on the side the target looks to. It grows for 8 frames with an eighth of a turn in each, and from frame
 *      12 on goes back to the target and to the far colour. The target is hit in 20; the task ends in 28.
 * Entry: nothing; the running task holds the place, roll (stepX), side (stepY), distance (stepZ), size (valueC) and target (valueD). Exit: the
 *        packet pointer moves on.
 */
void DrawSilenceSign(void)
{
    SVECTOR turn;
    SVECTOR side;
    SVECTOR way;
    MATRIX matrix;
    MATRIX sideMatrix;
    VECTOR scale;
    ShownEffectTask *sign;

    sign = RUNNING_TASK;
    turn.vx = 0;
    turn.vy = sign->stepY;
    turn.vz = sign->stepX;
    RotMatrix(&turn, &matrix);
    side.vx = 0;
    side.vy = sign->stepY;
    side.vz = 0;
    RotMatrix(&side, &sideMatrix);
    way.vx = 0;
    way.vy = 0;
    way.vz = -sign->stepZ;
    ApplyMatrix(&sideMatrix, &way, (VECTOR *)matrix.t);
    matrix.t[0] += sign->place.vx;
    matrix.t[1] += sign->place.vy;
    matrix.t[2] += sign->place.vz;
    scale.vx = scale.vy = scale.vz = sign->valueC;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    REQUEST->model = silence_sign_model;
    REQUEST->flags = 0;
    REQUEST->textureScroll = 0;
    REQUEST->fade = 128;
    REQUEST->texturePage = 32;
    REQUEST->palette = 0;
    if (sign->frame >= 12) {
        REQUEST->flags = DRAW_HALF_CLEAR;
        REQUEST->fade -= (sign->frame - 12) * 8;
    }
    silence_packet_pointer = DrawEffectModel(REQUEST, battle_frame->depths, 12, silence_packet_pointer);
    if (sign->frame >= 28) {
        sign->state = -1;
    }
    if (!battle_paused) {
        if (sign->frame == 20) {
            ShowTargetHit(sign->valueD);
        }
        if (sign->frame < 8) {
            sign->stepX += 512;
            sign->valueC += sign->stepC;
        } else if (sign->frame >= 12) {
            sign->stepZ -= sign->valueB;
        }
        sign->frame++;
    }
}

/*
 * @routine m_sailess 801B02E0 StartSilenceOnTarget
 * WHAT IT DOES: Starts the sign in front of one target.
 * HOW: Its distance is 224 more than the target's body reaches, 1900 at most; it comes back a sixteenth of that a frame. Its size grows with the
 *      distance, up to 1266.
 * Entry: the target, the attacker (not used). Exit: the task runs.
 */
void StartSilenceOnTarget(s32 target, s32 attacker)
{
    ShownEffectTask *sign;
    s32 reach;

    sign = START_TASK(DrawSilenceSign);
    GetActorBonePosition(target, battleModels[target].centerPart, &sign->place);
    sign->stepX = 0;
    sign->stepY = battleModels[target].turnY;
    reach = battleModels[target].bodyRadius + 224;
    if (reach > 1900) {
        reach = 1900;
    }
    sign->stepZ = reach;
    sign->valueB = reach / 16;
    if (reach > 1266) {
        reach = 1266;
    }
    sign->valueC = 0;
    sign->stepC = (reach << 12) / 2000;
    sign->valueD = target;
}
