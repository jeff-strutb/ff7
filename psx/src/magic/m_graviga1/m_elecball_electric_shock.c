/* The same code as magic/m_elecball/electric_shock.c, with the addresses of m_graviga1 (tools/clone.py). */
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
#undef battleModels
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
#define BOLT_FRAMES 8
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    s16 target;                 /* 04: the one that starts the attack has all targets here */
    s16 attacker;               /* 06 */
    SVECTOR place;              /* 08 */
    SVECTOR step;               /* 10: for a ring of sparks its turn */
    s16 nearer;                 /* 18: how much nearer to the camera it is drawn */
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
} ShockTask;
#define SHOCK_TASKS ((ShockTask *)effect_tasks)
void DrawDemi3Trail(void);

/*
 * @routine m_graviga1 801B00E8 MoveDemi3Flight
 * WHAT IT DOES: Moves the ball to the target.
 * HOW: It is not drawn itself; it leaves one ball of the trail at each place it comes to. It ends after 8 frames, at the target.
 * Entry: nothing; the running task holds the place and the step. Exit: one task more a frame.
 */
void MoveDemi3Flight(void)
{
    ShockTask *bolt;
    ShockTask *spark;

    bolt = &SHOCK_TASKS[current_effect_task];
    if (!battle_paused) {
        bolt->place.vx += bolt->step.vx;
        bolt->place.vy += bolt->step.vy;
        bolt->place.vz += bolt->step.vz;
        spark = &SHOCK_TASKS[StartEffectTask(DrawDemi3Trail)];
        spark->place = bolt->place;
        bolt->frame++;
        if (bolt->frame >= BOLT_FRAMES) {
            bolt->state = -1;
        }
    }
}
