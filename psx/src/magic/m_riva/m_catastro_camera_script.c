/* The same code as magic/m_catastro/camera_script.c, with the addresses of m_riva (tools/clone.py). */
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
extern SVECTOR camera_eye;
extern SVECTOR camera_target;
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern s32 StartEffectTask(void (*task)(void));
extern s32 SquareRoot0(s32 n);
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern void RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);
#define STAY 0
#define SET_PLACE 1
#define MOVE_STRAIGHT 2
#define KEEP_DISTANCE 3
#define SPEED_UP 4
#define MOVE_SOFTLY 5
#define SET_ACTOR 6
#define CLEAR_ACTOR 7
#define SET_VIEW_DISTANCE 8
#define LEAVE_ALONE 9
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
    s16 softness;               /* 28: how a soft move starts and stops */
    u8 unk2A[2];                /* 2A */
} CameraPoint;
extern CameraPoint leviathan_camera_eye;
extern CameraPoint leviathan_camera_look_at;
extern CameraPoint *leviathan_camera_point;
extern CameraPoint *leviathan_camera_other_point;
extern s16 battleViewDistance;
extern s32 VectorNormalS(VECTOR *v, SVECTOR *unit);
extern void ApplyRotMatrix(SVECTOR *v, VECTOR *result);
extern s32 ReadLeviathanCameraFrames(s16 **script);
s32 EaseLeviathanProgress(s32 part, s32 amount);

/*
 * @routine m_riva 801B0194 RunLeviathanCameraScript
 * WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at.
 * HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the
 *      point looked at and sets its mode, its frames and what the mode needs. Then both points make one step: straight,
 *      with a growing speed, softly, or at a changing distance from the other point. The places go out through the parent
 *      matrix and may be added to an actor's place or bone. Without a parent matrix they go out as they are. A script may
 *      also set how far away the screen is. An unknown command ends the task at once. 256 bytes of its stack are never used.
 * Entry: nothing; the running task holds the script. Exit: the camera's two places.
 */
void RunLeviathanCameraScript(void)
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

    task = (ScriptedEffectTask *)&effect_tasks[current_effect_task];
    way = (SVECTOR *)0x1F800000;
    place = way + 1;
    wide = (VECTOR *)(place + 1);
    if (!battle_paused) {
        if (!task->frame) {
            leviathan_camera_eye.actor = -1;
            leviathan_camera_look_at.actor = -1;
            leviathan_camera_eye.framesLeft = 0;
            leviathan_camera_look_at.framesLeft = 0;
            task->frame = 1;
        }
        while (!leviathan_camera_eye.framesLeft || !leviathan_camera_look_at.framesLeft) {
            command = *task->script++;
            if (command & OF_EYE) {
                leviathan_camera_point = &leviathan_camera_eye;
                leviathan_camera_other_point = &leviathan_camera_look_at;
            } else {
                leviathan_camera_point = &leviathan_camera_look_at;
                leviathan_camera_other_point = &leviathan_camera_eye;
            }
            leviathan_camera_point->mode = command & ~OF_EITHER;
            switch (leviathan_camera_point->mode) {
            case SET_PLACE:
                leviathan_camera_point->place.vx = *task->script++;
                leviathan_camera_point->place.vy = *task->script++;
                leviathan_camera_point->place.vz = *task->script++;
                break;
            case MOVE_STRAIGHT:
                leviathan_camera_point->framesLeft = ReadLeviathanCameraFrames(&task->script);
                leviathan_camera_point->step.vx = (*task->script++ - leviathan_camera_point->place.vx) / leviathan_camera_point->framesLeft;
                leviathan_camera_point->step.vy = (*task->script++ - leviathan_camera_point->place.vy) / leviathan_camera_point->framesLeft;
                leviathan_camera_point->step.vz = (*task->script++ - leviathan_camera_point->place.vz) / leviathan_camera_point->framesLeft;
                break;
            case KEEP_DISTANCE:
                way->vx = leviathan_camera_other_point->place.vx - leviathan_camera_point->place.vx;
                way->vy = leviathan_camera_other_point->place.vy - leviathan_camera_point->place.vy;
                way->vz = leviathan_camera_other_point->place.vz - leviathan_camera_point->place.vz;
                leviathan_camera_point->distance = SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz);
                leviathan_camera_point->second = leviathan_camera_point->place;
                leviathan_camera_point->framesLeft = ReadLeviathanCameraFrames(&task->script);
                way->vx = *task->script++;
                way->vy = *task->script++;
                way->vz = *task->script++;
                leviathan_camera_point->step.vx = (way->vx - leviathan_camera_point->place.vx) / leviathan_camera_point->framesLeft;
                leviathan_camera_point->step.vy = (way->vy - leviathan_camera_point->place.vy) / leviathan_camera_point->framesLeft;
                leviathan_camera_point->step.vz = (way->vz - leviathan_camera_point->place.vz) / leviathan_camera_point->framesLeft;
                switch (leviathan_camera_other_point->mode) {
                case MOVE_STRAIGHT:
                    place->vx = leviathan_camera_other_point->place.vx + leviathan_camera_other_point->step.vx * leviathan_camera_other_point->framesLeft;
                    place->vy = leviathan_camera_other_point->place.vy + leviathan_camera_other_point->step.vy * leviathan_camera_other_point->framesLeft;
                    place->vz = leviathan_camera_other_point->place.vz + leviathan_camera_other_point->step.vz * leviathan_camera_other_point->framesLeft;
                    break;
                default:
                    place->vx = leviathan_camera_other_point->place.vx;
                    place->vy = leviathan_camera_other_point->place.vy;
                    place->vz = leviathan_camera_other_point->place.vz;
                }
                way->vx -= place->vx;
                way->vy -= place->vy;
                way->vz -= place->vz;
                leviathan_camera_point->distanceStep = (SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz) - leviathan_camera_point->distance) / leviathan_camera_point->framesLeft;
                break;
            case SPEED_UP:
                leviathan_camera_point->framesLeft = ReadLeviathanCameraFrames(&task->script);
                way->vx = *task->script++ - leviathan_camera_point->place.vx;
                way->vy = *task->script++ - leviathan_camera_point->place.vy;
                way->vz = *task->script++ - leviathan_camera_point->place.vz;
                leviathan_camera_point->second.vx = (way->vx - leviathan_camera_point->step.vx * leviathan_camera_point->framesLeft) * 2 / (leviathan_camera_point->framesLeft * leviathan_camera_point->framesLeft);
                leviathan_camera_point->second.vy = (way->vy - leviathan_camera_point->step.vy * leviathan_camera_point->framesLeft) * 2 / (leviathan_camera_point->framesLeft * leviathan_camera_point->framesLeft);
                leviathan_camera_point->second.vz = (way->vz - leviathan_camera_point->step.vz * leviathan_camera_point->framesLeft) * 2 / (leviathan_camera_point->framesLeft * leviathan_camera_point->framesLeft);
                break;
            case MOVE_SOFTLY:
                leviathan_camera_point->framesLeft = ReadLeviathanCameraFrames(&task->script);
                leviathan_camera_point->softness = *task->script++;
                leviathan_camera_point->distance = 0;
                leviathan_camera_point->distanceStep = 0x1000 / leviathan_camera_point->framesLeft;
                leviathan_camera_point->second.vx = leviathan_camera_point->place.vx;
                leviathan_camera_point->second.vy = leviathan_camera_point->place.vy;
                leviathan_camera_point->second.vz = leviathan_camera_point->place.vz;
                leviathan_camera_point->step.vx = *task->script++ - leviathan_camera_point->place.vx;
                leviathan_camera_point->step.vy = *task->script++ - leviathan_camera_point->place.vy;
                leviathan_camera_point->step.vz = *task->script++ - leviathan_camera_point->place.vz;
                break;
            case SET_ACTOR:
                if (!(leviathan_camera_point->actor = *task->script++)) {
                    leviathan_camera_point->actor = task->actor;
                }
                leviathan_camera_point->bone = *task->script++;
                break;
            case CLEAR_ACTOR:
                leviathan_camera_point->actor = -1;
                break;
            case STAY:
            case LEAVE_ALONE:
                leviathan_camera_point->framesLeft = ReadLeviathanCameraFrames(&task->script);
                break;
            case SET_VIEW_DISTANCE:
                battleViewDistance = *task->script++;
                break;
            default:
                task->state = -1;
                return;
            }
        }
        leviathan_camera_point = &leviathan_camera_eye;
        leviathan_camera_other_point = &leviathan_camera_look_at;
        for (i = 0; i < 2; i++) {
            switch (leviathan_camera_point->mode) {
            case STAY:
                break;
            case SPEED_UP:
                leviathan_camera_point->step.vx += leviathan_camera_point->second.vx;
                leviathan_camera_point->step.vy += leviathan_camera_point->second.vy;
                leviathan_camera_point->step.vz += leviathan_camera_point->second.vz;
            case MOVE_STRAIGHT:
                leviathan_camera_point->place.vx += leviathan_camera_point->step.vx;
                leviathan_camera_point->place.vy += leviathan_camera_point->step.vy;
                leviathan_camera_point->place.vz += leviathan_camera_point->step.vz;
                break;
            case KEEP_DISTANCE:
                leviathan_camera_point->second.vx += leviathan_camera_point->step.vx;
                leviathan_camera_point->second.vy += leviathan_camera_point->step.vy;
                leviathan_camera_point->second.vz += leviathan_camera_point->step.vz;
                leviathan_camera_point->distance += leviathan_camera_point->distanceStep;
                wide->vx = leviathan_camera_other_point->place.vx - leviathan_camera_point->second.vx;
                wide->vy = leviathan_camera_other_point->place.vy - leviathan_camera_point->second.vy;
                wide->vz = leviathan_camera_other_point->place.vz - leviathan_camera_point->second.vz;
                VectorNormalS(wide, way);
                leviathan_camera_point->place.vx = leviathan_camera_other_point->place.vx - (way->vx * leviathan_camera_point->distance >> 12);
                leviathan_camera_point->place.vy = leviathan_camera_other_point->place.vy - (way->vy * leviathan_camera_point->distance >> 12);
                leviathan_camera_point->place.vz = leviathan_camera_other_point->place.vz - (way->vz * leviathan_camera_point->distance >> 12);
                break;
            case MOVE_SOFTLY:
                leviathan_camera_point->distance += leviathan_camera_point->distanceStep;
                part = EaseLeviathanProgress(leviathan_camera_point->distance, leviathan_camera_point->softness);
                leviathan_camera_point->place.vx = leviathan_camera_point->second.vx + (leviathan_camera_point->step.vx * part >> 12);
                leviathan_camera_point->place.vy = leviathan_camera_point->second.vy + (leviathan_camera_point->step.vy * part >> 12);
                leviathan_camera_point->place.vz = leviathan_camera_point->second.vz + (leviathan_camera_point->step.vz * part >> 12);
            }
            leviathan_camera_point->framesLeft--;
            leviathan_camera_point = &leviathan_camera_look_at;
            leviathan_camera_other_point = &leviathan_camera_eye;
        }
    }
    if (task->parentMatrix) {
        if (leviathan_camera_eye.mode != LEAVE_ALONE) {
            SetRotMatrix(task->parentMatrix);
            SetTransMatrix(task->parentMatrix);
            if (leviathan_camera_eye.actor == -1) {
                RotTrans(&leviathan_camera_eye.place, wide, &flag);
                camera_eye.vx = wide->vx;
                camera_eye.vy = wide->vy;
                camera_eye.vz = wide->vz;
            } else {
                ApplyRotMatrix(&leviathan_camera_eye.place, wide);
                if (leviathan_camera_eye.bone != -1) {
                    GetActorBonePosition(leviathan_camera_eye.actor, leviathan_camera_eye.bone, way);
                } else {
                    way->vx = battleModels[leviathan_camera_eye.actor].x;
                    way->vy = battleModels[leviathan_camera_eye.actor].y;
                    way->vz = battleModels[leviathan_camera_eye.actor].z;
                }
                camera_eye.vx = wide->vx + way->vx;
                camera_eye.vy = wide->vy + way->vy;
                camera_eye.vz = wide->vz + way->vz;
                SetRotMatrix(task->parentMatrix);
                SetTransMatrix(task->parentMatrix);
            }
        }
        if (leviathan_camera_look_at.mode != LEAVE_ALONE) {
            if (leviathan_camera_look_at.actor == -1) {
                RotTrans(&leviathan_camera_look_at.place, wide, &flag);
                camera_target.vx = wide->vx;
                camera_target.vy = wide->vy;
                camera_target.vz = wide->vz;
            } else {
                ApplyRotMatrix(&leviathan_camera_look_at.place, wide);
                if (leviathan_camera_look_at.bone != -1) {
                    GetActorBonePosition(leviathan_camera_look_at.actor, leviathan_camera_look_at.bone, way);
                } else {
                    way->vx = battleModels[leviathan_camera_look_at.actor].x;
                    way->vy = battleModels[leviathan_camera_look_at.actor].y;
                    way->vz = battleModels[leviathan_camera_look_at.actor].z;
                }
                camera_target.vx = wide->vx + way->vx;
                camera_target.vy = wide->vy + way->vy;
                camera_target.vz = wide->vz + way->vz;
            }
        }
    } else {
        if (leviathan_camera_eye.mode != LEAVE_ALONE) {
            camera_eye = leviathan_camera_eye.place;
        }
        if (leviathan_camera_look_at.mode != LEAVE_ALONE) {
            camera_target = leviathan_camera_look_at.place;
        }
    }
}
