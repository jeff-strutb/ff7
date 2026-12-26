/* The same code as magic/m_dokueki/poison_fluid.c, with the addresses of m_dokufuki (tools/clone.py). */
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
extern ActorState battleModels[];
extern MovingEffectTask effect_tasks[];
extern volatile u8 battle_paused;
extern s32 rsin(s32 angle);
extern SVECTOR *ApplyMatrixSV(MATRIX *m, SVECTOR *v, SVECTOR *result);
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
extern AttackActor battleModels[];
extern MATRIX *RotMatrixY(s32 angle, MATRIX *m);
extern MATRIX *RotMatrixZYX(SVECTOR *turn, MATRIX *m);
void DrawPoisonBreathPuff(void);
extern s32 rand(void);
extern s32 rcos(s32 angle);
extern s32 StartEffectTask(void (*task)(void));
#define SOUND_IN_THE_MIDDLE 64
extern s16 sound_command;
extern s32 sound_first_value;
extern s32 sound_second_value;
extern void RunSoundCommand(void);
extern s32 StartDrawTask(void (*task)(void));
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern void ShowTargetHit(s32 target);
#define JET_FRAMES 24                   /* how long a drop needs to the target */
extern s32 ratan2(s32 y, s32 x);
extern s32 SquareRoot0(s32 n);
void DrawPoisonBreathCloud(void);
void RunPoisonBreathJet(void);

/*
 * @routine m_dokufuki 801B031C RunPoisonBreathJet
 * WHAT IT DOES: Lets the jet give one puff in each frame.
 * HOW: The puff's step points to the target; it swings to the side with a sine wave while the jet lasts. Later puffs start with a later picture.
 *      Ends after 32 frames.
 * Entry: nothing; the running task holds the place, the way as an angle (valueC) and the speed (valueD). Exit: one task more.
 */
void RunPoisonBreathJet(void)
{
    SVECTOR turn;
    SVECTOR way;
    MATRIX matrix;
    MovingEffectTask *jet;
    MovingEffectTask *drop;

    jet = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        drop = &effect_tasks[StartEffectTask(DrawPoisonBreathPuff)];
        drop->place.vx = jet->place.vx;
        drop->place.vy = jet->place.vy;
        drop->place.vz = jet->place.vz;
        drop->stepD = jet->frame >> 1;
        way.vx = 0;
        way.vy = 0;
        way.vz = jet->valueD;
        turn.vx = 0;
        turn.vy = -rsin(jet->frame * 136) / 16;
        turn.vz = 512;
        RotMatrixZYX(&turn, &matrix);
        RotMatrixY(jet->valueC, &matrix);
        ApplyMatrixSV(&matrix, &way, &drop->step);
        jet->frame++;
        if (jet->frame == 32) {
            jet->state = -1;
        }
    }
}

/*
 * @routine m_dokufuki 801B0454 RunPoisonBreath
 * WHAT IT DOES: Runs the attack on one target.
 * HOW: The jet starts in frame 0, its speed so that a puff is at the target in 24 frames. From 41 to 47 two clouds start in each frame, one on a
 *      circle round the target's middle and one at a chance place. The hit and its sound come in 50; the task ends in 60.
 * Entry: nothing; the running task holds the source (place), the target's middle (step) and the target. Exit: nothing.
 */
void RunPoisonBreath(void)
{
    SVECTOR turn;               /* never used */
    SVECTOR way;
    MATRIX matrix;              /* never used */
    MovingEffectTask *task;
    MovingEffectTask *piece;
    s16 angle;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            piece = &effect_tasks[StartEffectTask(RunPoisonBreathJet)];
            piece->valueC = ratan2(task->step.vx - task->place.vx, task->step.vz - task->place.vz);
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            way.vx = task->step.vx - piece->place.vx;
            way.vz = task->step.vz - piece->place.vz;
            piece->valueD = SquareRoot0(way.vx * way.vx + way.vz * way.vz) / JET_FRAMES;
        }
        if (task->frame == 50) {
            ShowTargetHit(task->target);
            sound_command = 41;
            sound_first_value = SOUND_IN_THE_MIDDLE;
            sound_second_value = 149;
            RunSoundCommand();
        }
        if (task->frame > 40 && task->frame < 48) {
            angle = (task->frame - 40) * 512 - 0x400;
            piece = &effect_tasks[StartEffectTask(DrawPoisonBreathCloud)];
            GetActorBonePosition(task->target, battleModels[task->target].centerPart, &piece->place);
            piece->place.vx += rcos(angle) * 800 >> 12;
            piece->place.vy += rsin(angle) * 800 >> 12;
            piece->stepD = 1;
            piece = &effect_tasks[StartEffectTask(DrawPoisonBreathCloud)];
            GetActorBonePosition(task->target, battleModels[task->target].centerPart, &piece->place);
            piece->place.vx += rand() % 600 - 300;
            piece->place.vy += rand() % 600 - 300;
            piece->place.vz += rand() % 600 - 300;
            piece->stepD = 0;
        }
        task->frame++;
        if (task->frame == 60) {
            task->state = -1;
        }
    }
}
