/* The same code as magic/m_alex/camera_script.c, with the addresses of m_debucho (tools/clone.py). */
#include "ff7.h"
extern u8 fat_chocobo_data[];
extern void StartFatChocoboScene(void);
extern s16 fat_chocobo_script_numbers[];
#define STAY 0
#define SET_PLACE 1
#define MOVE_STRAIGHT 2
#define KEEP_DISTANCE 3
#define SPEED_UP 4
#define MOVE_SOFTLY 5
#define SET_ACTOR 6
#define CLEAR_ACTOR 7
#define LEAVE_ALONE 8
#define OF_EYE 0x40
#define OF_EITHER 0xC0
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02: not 0 once it has begun */
    u8 unk04[8];                /* 04 */
    s16 *script;                /* 0C: the next number */
    MATRIX *parentMatrix;       /* 10: what the script's places are measured in, or 0 */
    s16 actor;                  /* 14: the actor a script means by 0 */
    u8 unk16[10];               /* 16 */
} ScriptedEffectTask;
typedef struct {
    s16 mode;                   /* 00 */
    s16 framesLeft;             /* 02 */
    s32 distance;               /* 04: from the other point, or how far a soft move is */
    s32 distanceStep;           /* 08 */
    s16 actor;                  /* 0C: the actor the place is added to, or -1 */
    s16 bone;                   /* 0E: its bone, or -1 for the actor's own place */
    SVECTOR place;              /* 10 */
    SVECTOR second;             /* 18: a speed, the start of a soft move, or a place aimed at */
    SVECTOR step;               /* 20 */
} CameraPoint;
typedef struct {
    u8 unk000[0x168];
    s16 x, y, z;                /* 168 */
    u8 unk16E[0xA2E];
} ActorState;
extern s16 current_effect_task;
extern volatile u8 battle_paused;
extern ActorState battleModels[];
extern SVECTOR camera_eye;
extern SVECTOR camera_target;
extern ScriptedEffectTask effect_tasks[];
extern CameraPoint fat_chocobo_camera_eye;
extern CameraPoint fat_chocobo_camera_target;
extern CameraPoint *fat_chocobo_camera_point;
extern CameraPoint *fat_chocobo_camera_other;
extern s32 rsin(s32 angle);
extern s32 SquareRoot0(s32 n);
extern s32 VectorNormalS(VECTOR *v, SVECTOR *unit);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern void RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);
extern void ApplyRotMatrix(SVECTOR *v, VECTOR *result);
extern s32 StartEffectTask(void (*task)(void));
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
s32 ReadFatChocoboCameraFrames(s16 **script);
void RunFatChocoboCamera(void);

/*
 * @routine m_debucho 801B0040 StartFatChocoboSummon
 * WHAT IT DOES: Calls StartFatChocoboScene, which starts the summon.
 * HOW: Hands the data of the summon back to the battle.
 * Entry and exit: those of what it calls.
 */
u8 *StartFatChocoboSummon(void)
{
    StartFatChocoboScene();
    return fat_chocobo_data;
}

/*
 * @routine m_debucho 801B0184 ReadFatChocoboCameraFrames
 * WHAT IT DOES: Reads the next number of a script.
 * HOW: A number below zero stands for a variable, whose value is given in its place.
 * Entry: where the script's place is kept. Exit: the number; the place moves on.
 */
s32 ReadFatChocoboCameraFrames(s16 **script)
{
    s32 n;

    n = *(*script)++;
    if (n < 0) {
        n = fat_chocobo_script_numbers[-n];
    }
    return n;
}

/*
 * @routine m_debucho 801B01C0 RunFatChocoboCamera
 * WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at.
 * HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the
 *      point looked at and sets its mode, its frames and what the mode needs. Then both points make one step: straight,
 *      with a growing speed, along a sine, or at a changing distance from the other point. The places
 *      go out through the parent matrix and may be added to an actor's place or bone. Without a parent
 *      matrix they go out as they are. An unknown command ends the task at once. 256 bytes of its stack are never used.
 * Entry: nothing; the running task holds the script. Exit: the camera's two places.
 */
void RunFatChocoboCamera(void)
{
    s32 unused[64];
    s32 flag;
    ScriptedEffectTask *task;
    SVECTOR *way;
    SVECTOR *place;
    VECTOR *wide;
    s16 command;
    s32 i;
    s32 part;

    task = &effect_tasks[current_effect_task];
    way = (SVECTOR *)0x1F800000;
    place = way + 1;
    wide = (VECTOR *)(place + 1);
    if (!battle_paused) {
        if (!task->frame) {
            fat_chocobo_camera_eye.actor = -1;
            fat_chocobo_camera_target.actor = -1;
            fat_chocobo_camera_eye.framesLeft = 0;
            fat_chocobo_camera_target.framesLeft = 0;
            task->frame = 1;
        }
        while (!fat_chocobo_camera_eye.framesLeft || !fat_chocobo_camera_target.framesLeft) {
            command = *task->script++;
            if (command & OF_EYE) {
                fat_chocobo_camera_point = &fat_chocobo_camera_eye;
                fat_chocobo_camera_other = &fat_chocobo_camera_target;
            } else {
                fat_chocobo_camera_point = &fat_chocobo_camera_target;
                fat_chocobo_camera_other = &fat_chocobo_camera_eye;
            }
            fat_chocobo_camera_point->mode = command & ~OF_EITHER;
            switch (fat_chocobo_camera_point->mode) {
            case SET_PLACE:
                fat_chocobo_camera_point->place.vx = *task->script++;
                fat_chocobo_camera_point->place.vy = *task->script++;
                fat_chocobo_camera_point->place.vz = *task->script++;
                break;
            case MOVE_STRAIGHT:
                fat_chocobo_camera_point->framesLeft = ReadFatChocoboCameraFrames(&task->script);
                fat_chocobo_camera_point->step.vx = (*task->script++ - fat_chocobo_camera_point->place.vx) / fat_chocobo_camera_point->framesLeft;
                fat_chocobo_camera_point->step.vy = (*task->script++ - fat_chocobo_camera_point->place.vy) / fat_chocobo_camera_point->framesLeft;
                fat_chocobo_camera_point->step.vz = (*task->script++ - fat_chocobo_camera_point->place.vz) / fat_chocobo_camera_point->framesLeft;
                break;
            case KEEP_DISTANCE:
                way->vx = fat_chocobo_camera_other->place.vx - fat_chocobo_camera_point->place.vx;
                way->vy = fat_chocobo_camera_other->place.vy - fat_chocobo_camera_point->place.vy;
                way->vz = fat_chocobo_camera_other->place.vz - fat_chocobo_camera_point->place.vz;
                fat_chocobo_camera_point->distance = SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz);
                fat_chocobo_camera_point->second = fat_chocobo_camera_point->place;
                fat_chocobo_camera_point->framesLeft = ReadFatChocoboCameraFrames(&task->script);
                way->vx = *task->script++;
                way->vy = *task->script++;
                way->vz = *task->script++;
                fat_chocobo_camera_point->step.vx = (way->vx - fat_chocobo_camera_point->place.vx) / fat_chocobo_camera_point->framesLeft;
                fat_chocobo_camera_point->step.vy = (way->vy - fat_chocobo_camera_point->place.vy) / fat_chocobo_camera_point->framesLeft;
                fat_chocobo_camera_point->step.vz = (way->vz - fat_chocobo_camera_point->place.vz) / fat_chocobo_camera_point->framesLeft;
                switch (fat_chocobo_camera_other->mode) {
                case MOVE_STRAIGHT:
                    place->vx = fat_chocobo_camera_other->place.vx + fat_chocobo_camera_other->step.vx * fat_chocobo_camera_other->framesLeft;
                    place->vy = fat_chocobo_camera_other->place.vy + fat_chocobo_camera_other->step.vy * fat_chocobo_camera_other->framesLeft;
                    place->vz = fat_chocobo_camera_other->place.vz + fat_chocobo_camera_other->step.vz * fat_chocobo_camera_other->framesLeft;
                    break;
                default:
                    place->vx = fat_chocobo_camera_other->place.vx;
                    place->vy = fat_chocobo_camera_other->place.vy;
                    place->vz = fat_chocobo_camera_other->place.vz;
                }
                way->vx -= place->vx;
                way->vy -= place->vy;
                way->vz -= place->vz;
                fat_chocobo_camera_point->distanceStep = (SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz) - fat_chocobo_camera_point->distance) / fat_chocobo_camera_point->framesLeft;
                break;
            case SPEED_UP:
                fat_chocobo_camera_point->framesLeft = ReadFatChocoboCameraFrames(&task->script);
                way->vx = *task->script++ - fat_chocobo_camera_point->place.vx;
                way->vy = *task->script++ - fat_chocobo_camera_point->place.vy;
                way->vz = *task->script++ - fat_chocobo_camera_point->place.vz;
                fat_chocobo_camera_point->second.vx = (way->vx - fat_chocobo_camera_point->step.vx * fat_chocobo_camera_point->framesLeft) * 2 / (fat_chocobo_camera_point->framesLeft * fat_chocobo_camera_point->framesLeft);
                fat_chocobo_camera_point->second.vy = (way->vy - fat_chocobo_camera_point->step.vy * fat_chocobo_camera_point->framesLeft) * 2 / (fat_chocobo_camera_point->framesLeft * fat_chocobo_camera_point->framesLeft);
                fat_chocobo_camera_point->second.vz = (way->vz - fat_chocobo_camera_point->step.vz * fat_chocobo_camera_point->framesLeft) * 2 / (fat_chocobo_camera_point->framesLeft * fat_chocobo_camera_point->framesLeft);
                break;
            case MOVE_SOFTLY:
                fat_chocobo_camera_point->framesLeft = ReadFatChocoboCameraFrames(&task->script);
                fat_chocobo_camera_point->distance = 0;
                fat_chocobo_camera_point->distanceStep = 0x1000 / fat_chocobo_camera_point->framesLeft;
                fat_chocobo_camera_point->second.vx = fat_chocobo_camera_point->place.vx;
                fat_chocobo_camera_point->second.vy = fat_chocobo_camera_point->place.vy;
                fat_chocobo_camera_point->second.vz = fat_chocobo_camera_point->place.vz;
                fat_chocobo_camera_point->step.vx = *task->script++ - fat_chocobo_camera_point->place.vx;
                fat_chocobo_camera_point->step.vy = *task->script++ - fat_chocobo_camera_point->place.vy;
                fat_chocobo_camera_point->step.vz = *task->script++ - fat_chocobo_camera_point->place.vz;
                break;
            case SET_ACTOR:
                if (!(fat_chocobo_camera_point->actor = *task->script++)) {
                    fat_chocobo_camera_point->actor = task->actor;
                }
                fat_chocobo_camera_point->bone = *task->script++;
                break;
            case CLEAR_ACTOR:
                fat_chocobo_camera_point->actor = -1;
                break;
            case STAY:
            case LEAVE_ALONE:
                fat_chocobo_camera_point->framesLeft = ReadFatChocoboCameraFrames(&task->script);
                break;
            default:
                task->state = -1;
                return;
            }
        }
        fat_chocobo_camera_point = &fat_chocobo_camera_eye;
        fat_chocobo_camera_other = &fat_chocobo_camera_target;
        for (i = 0; i < 2; i++) {
            switch (fat_chocobo_camera_point->mode) {
            case STAY:
                break;
            case SPEED_UP:
                fat_chocobo_camera_point->step.vx += fat_chocobo_camera_point->second.vx;
                fat_chocobo_camera_point->step.vy += fat_chocobo_camera_point->second.vy;
                fat_chocobo_camera_point->step.vz += fat_chocobo_camera_point->second.vz;
            case MOVE_STRAIGHT:
                fat_chocobo_camera_point->place.vx += fat_chocobo_camera_point->step.vx;
                fat_chocobo_camera_point->place.vy += fat_chocobo_camera_point->step.vy;
                fat_chocobo_camera_point->place.vz += fat_chocobo_camera_point->step.vz;
                break;
            case KEEP_DISTANCE:
                fat_chocobo_camera_point->second.vx += fat_chocobo_camera_point->step.vx;
                fat_chocobo_camera_point->second.vy += fat_chocobo_camera_point->step.vy;
                fat_chocobo_camera_point->second.vz += fat_chocobo_camera_point->step.vz;
                fat_chocobo_camera_point->distance += fat_chocobo_camera_point->distanceStep;
                wide->vx = fat_chocobo_camera_other->place.vx - fat_chocobo_camera_point->second.vx;
                wide->vy = fat_chocobo_camera_other->place.vy - fat_chocobo_camera_point->second.vy;
                wide->vz = fat_chocobo_camera_other->place.vz - fat_chocobo_camera_point->second.vz;
                VectorNormalS(wide, way);
                fat_chocobo_camera_point->place.vx = fat_chocobo_camera_other->place.vx - (way->vx * fat_chocobo_camera_point->distance >> 12);
                fat_chocobo_camera_point->place.vy = fat_chocobo_camera_other->place.vy - (way->vy * fat_chocobo_camera_point->distance >> 12);
                fat_chocobo_camera_point->place.vz = fat_chocobo_camera_other->place.vz - (way->vz * fat_chocobo_camera_point->distance >> 12);
                break;
            case MOVE_SOFTLY:
                fat_chocobo_camera_point->distance += fat_chocobo_camera_point->distanceStep;
                part = fat_chocobo_camera_point->distance;
                part = rsin(rsin(part / 4) / 4);
                fat_chocobo_camera_point->place.vx = fat_chocobo_camera_point->second.vx + (fat_chocobo_camera_point->step.vx * part >> 12);
                fat_chocobo_camera_point->place.vy = fat_chocobo_camera_point->second.vy + (fat_chocobo_camera_point->step.vy * part >> 12);
                fat_chocobo_camera_point->place.vz = fat_chocobo_camera_point->second.vz + (fat_chocobo_camera_point->step.vz * part >> 12);
            }
            fat_chocobo_camera_point->framesLeft--;
            fat_chocobo_camera_point = &fat_chocobo_camera_target;
            fat_chocobo_camera_other = &fat_chocobo_camera_eye;
        }
    }
    if (task->parentMatrix) {
        if (fat_chocobo_camera_eye.mode != LEAVE_ALONE) {
            SetRotMatrix(task->parentMatrix);
            SetTransMatrix(task->parentMatrix);
            if (fat_chocobo_camera_eye.actor == -1) {
                RotTrans(&fat_chocobo_camera_eye.place, wide, &flag);
                camera_eye.vx = wide->vx;
                camera_eye.vy = wide->vy;
                camera_eye.vz = wide->vz;
            } else {
                ApplyRotMatrix(&fat_chocobo_camera_eye.place, wide);
                if (fat_chocobo_camera_eye.bone != -1) {
                    GetActorBonePosition(fat_chocobo_camera_eye.actor, fat_chocobo_camera_eye.bone, way);
                } else {
                    way->vx = battleModels[fat_chocobo_camera_eye.actor].x;
                    way->vy = battleModels[fat_chocobo_camera_eye.actor].y;
                    way->vz = battleModels[fat_chocobo_camera_eye.actor].z;
                }
                camera_eye.vx = wide->vx + way->vx;
                camera_eye.vy = wide->vy + way->vy;
                camera_eye.vz = wide->vz + way->vz;
                SetRotMatrix(task->parentMatrix);
                SetTransMatrix(task->parentMatrix);
            }
        }
        if (fat_chocobo_camera_target.mode != LEAVE_ALONE) {
            if (fat_chocobo_camera_target.actor == -1) {
                RotTrans(&fat_chocobo_camera_target.place, wide, &flag);
                camera_target.vx = wide->vx;
                camera_target.vy = wide->vy;
                camera_target.vz = wide->vz;
            } else {
                ApplyRotMatrix(&fat_chocobo_camera_target.place, wide);
                if (fat_chocobo_camera_target.bone != -1) {
                    GetActorBonePosition(fat_chocobo_camera_target.actor, fat_chocobo_camera_target.bone, way);
                } else {
                    way->vx = battleModels[fat_chocobo_camera_target.actor].x;
                    way->vy = battleModels[fat_chocobo_camera_target.actor].y;
                    way->vz = battleModels[fat_chocobo_camera_target.actor].z;
                }
                camera_target.vx = wide->vx + way->vx;
                camera_target.vy = wide->vy + way->vy;
                camera_target.vz = wide->vz + way->vz;
            }
        }
    } else {
        if (fat_chocobo_camera_eye.mode != LEAVE_ALONE) {
            camera_eye = fat_chocobo_camera_eye.place;
        }
        if (fat_chocobo_camera_target.mode != LEAVE_ALONE) {
            camera_target = fat_chocobo_camera_target.place;
        }
    }
}

/*
 * @routine m_debucho 801B11DC StartFatChocoboCamera
 * WHAT IT DOES: Starts the task that runs a camera script.
 * HOW: Takes a free task and gives it what the script needs.
 * Entry: the script, the matrix its places are measured in, the actor it means by 0. Exit: nothing.
 */
void StartFatChocoboCamera(s16 *script, MATRIX *parentMatrix, s32 actor)
{
    ScriptedEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunFatChocoboCamera)];
    task->script = script;
    task->parentMatrix = parentMatrix;
    task->actor = actor;
}
