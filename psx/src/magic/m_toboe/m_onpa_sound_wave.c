/* The same code as magic/m_onpa/sound_wave.c, with the addresses of m_toboe (tools/clone.py). */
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
extern s16 current_effect_task;
extern BattleFrame *battle_frame;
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
#define RING_FRAMES 20                  /* a ring takes so long for its way */
extern ModelDrawRequest war_cry_wave_request;
extern SVECTOR war_cry_wave_turn;
extern void *war_cry_packet;
extern void BuildDirectionMatrix(SVECTOR *way, MATRIX *m);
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
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
#define WAVE_PART(actor) (battleModels[actor].unk02C[7])
void RunWarCry(void);

/*
 * @routine m_toboe 801B0194 DrawWarCryWave
 * WHAT IT DOES: Draws one ring of sound on its way to the target, for 20 frames.
 * HOW: The ring's model is turned into the direction it goes and gets larger in every frame.
 * Entry: nothing; the running task has the place, the step and the size in valueC, and counts the frames. Exit: the effect's packet pointer moves
 *        on.
 */
void DrawWarCryWave(void)
{
    MATRIX matrix;
    MATRIX view;
    MATRIX direction;
    VECTOR scale;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    BuildDirectionMatrix(&task->step, &direction);
    RotMatrixYXZ(&war_cry_wave_turn, &matrix);
    MulMatrix0(&direction, &matrix, &matrix);
    scale.vx = scale.vy = scale.vz = task->valueC;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    war_cry_packet = DrawEffectModel(&war_cry_wave_request, battle_frame->depths, 12, war_cry_packet);
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->valueC += 400;
        task->frame++;
        if (task->frame == RING_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_toboe 801B0760 StartWarCryAtTarget
 * WHAT IT DOES: Starts the attack on one target.
 * HOW: The task gets the part of the attacker that the wave comes from and the middle of the target.
 * Entry: the target, the attacker. Exit: nothing.
 */
void StartWarCryAtTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;
    SVECTOR unused;

    task = &effect_tasks[StartEffectTask(RunWarCry)];
    GetActorBonePosition(attacker, WAVE_PART(attacker), &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->valueD = target;
}
