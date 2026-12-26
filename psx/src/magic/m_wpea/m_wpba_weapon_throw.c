/* The same code as magic/m_wpba/weapon_throw.c, with the addresses of m_wpea (tools/clone.py). */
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
extern MATRIX *RotMatrix(SVECTOR *turn, MATRIX *m);
extern s32 StartEffectTask(void (*task)(void));
typedef struct {
    u8 unk000[0x160];
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} ActorBody;
#define ACTOR_BODIES ((ActorBody *)battleModels)
extern VECTOR *ApplyMatrixLV(MATRIX *m, VECTOR *v, VECTOR *result);
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern VECTOR aerith_model_axis;
extern s32 aerith_throw_target;
extern s32 aerith_throw_thrower;
extern SVECTOR aerith_throw_target_place;
extern SVECTOR aerith_throw_start_place;
extern VECTOR aerith_throw_facing;
extern s32 aerith_throw_motion;
void RunAerithStraightFlight(void);
void RunAerithSpinningFlight(void);
#define ACTORS 10
extern MovingEffectTask *aerith_packet_task;
extern s32 aerith_throw_target_mask;
extern void AerithThrowPacketBufferTask(void);
void BeginAerithWeaponFlight(void);

/*
 * @routine m_wpea 801B11E8 BeginAerithWeaponFlight
 * WHAT IT DOES: First step of the throw: takes the places of thrower and target and starts the task for the way the weapon flies.
 * HOW: Both places are the body parts that effects are aimed at. The turn of the thrower is kept beside its place and gives the direction it faces.
 *      Motion 0 is the first way to fly, motion 1 the second. It runs once.
 * Entry: nothing. Exit: the places, the direction the thrower faces.
 */
void BeginAerithWeaponFlight(void)
{
    SVECTOR turn;
    MATRIX matrix;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    task->state = -1;
    GetActorBonePosition(aerith_throw_target, battleModels[aerith_throw_target].centerPart, &aerith_throw_target_place);
    GetActorBonePosition(aerith_throw_thrower, battleModels[aerith_throw_thrower].centerPart, &aerith_throw_start_place);
    aerith_throw_start_place.pad = ACTOR_BODIES[aerith_throw_thrower].turn.vy;
    turn.vx = 0;
    turn.vy = aerith_throw_start_place.pad;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    ApplyMatrixLV(&matrix, &aerith_model_axis, &aerith_throw_facing);
    switch (aerith_throw_motion) {
    case 0:
        task = &effect_tasks[StartEffectTask(RunAerithStraightFlight)];
        break;
    case 1:
        task = &effect_tasks[StartEffectTask(RunAerithSpinningFlight)];
        break;
    }
    task->target = 0;
}

/*
 * @routine m_wpea 801B1384 StartAerithWeaponThrow
 * WHAT IT DOES: Starts the throw of the weapon that is chosen.
 * HOW: Starts the task that changes the buffers for drawing commands, takes the lowest actor of the mask as the target and starts the task that
 *      begins the flight.
 * Entry: the mask of the targets, the actor that throws. Exit: both are kept.
 */
void StartAerithWeaponThrow(s32 targets, s32 thrower)
{
    s32 count;
    s32 i;

    aerith_packet_task = &effect_tasks[StartEffectTask(AerithThrowPacketBufferTask)];
    aerith_throw_target_mask = targets;
    i = 0;
    for (count = 0; i < ACTORS; i++) {
        if (targets & 1 << i) {
            count++;
            if (count == 1) {
                aerith_throw_target = i;
            }
        }
    }
    aerith_throw_thrower = thrower;
    StartEffectTask(BeginAerithWeaponFlight);
}
