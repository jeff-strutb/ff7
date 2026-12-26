/* The same code as magic/m_wpbi/weapon_throw.c, with the addresses of m_wpcu (tools/clone.py). */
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
extern VECTOR cloud_model_axis;
extern s32 cloud_throw_target;
extern s32 cloud_throw_thrower;
extern SVECTOR cloud_throw_target_place;
extern SVECTOR cloud_throw_start_place;
extern VECTOR cloud_throw_facing;
extern s32 cloud_throw_motion;
void RunCloudWeaponFlight(void);

/*
 * @routine m_wpcu 801B0BDC BeginCloudWeaponFlight
 * WHAT IT DOES: First step of the throw: takes the places of thrower and target and starts the task for the way the weapon flies.
 * HOW: Both places are the body parts that effects are aimed at. The turn of the thrower is kept beside its place and gives the direction it faces.
 *      Motion 0 is the only one there is. It runs once.
 * Entry: nothing. Exit: the places, the direction the thrower faces.
 */
void BeginCloudWeaponFlight(void)
{
    SVECTOR turn;
    MATRIX matrix;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    task->state = -1;
    GetActorBonePosition(cloud_throw_target, battleModels[cloud_throw_target].centerPart, &cloud_throw_target_place);
    GetActorBonePosition(cloud_throw_thrower, battleModels[cloud_throw_thrower].centerPart, &cloud_throw_start_place);
    cloud_throw_start_place.pad = ACTOR_BODIES[cloud_throw_thrower].turn.vy;
    turn.vx = 0;
    turn.vy = cloud_throw_start_place.pad;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    ApplyMatrixLV(&matrix, &cloud_model_axis, &cloud_throw_facing);
    if (cloud_throw_motion == 0) {
        task = &effect_tasks[StartEffectTask(RunCloudWeaponFlight)];
    }
    task->target = 0;
}
