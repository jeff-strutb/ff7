/* The camera of the summon Shiva: a task that reads a script of small numbers. */
#include "shiva.h"

/* The mode of a camera point: what it does until its frames are used up. */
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

/* Bits of a script's word. */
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

/* The eye of the camera, or the point it looks at. */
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

extern CameraPoint shiva_camera_eye;
extern CameraPoint shiva_camera_aim;
extern CameraPoint *shiva_camera_current;
extern CameraPoint *shiva_camera_other;

/*
 * @routine m_siva 801B02C4 RunShivaCameraScript
 * WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at.
 * HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the
 *      point looked at and sets its mode, its frames and what the mode needs. Then both points make one step: straight,
 *      with a growing speed, softly, or at a changing distance from the other point. The places go out through the parent
 *      matrix and may be added to an actor's place or bone. Without a parent matrix they go out as they are. A script may
 *      also set how far away the screen is. An unknown command ends the task at once. 256 bytes of its stack are never used.
 * Entry: nothing; the running task holds the script. Exit: the camera's two places.
 */
void RunShivaCameraScript(void)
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
            shiva_camera_eye.actor = -1;
            shiva_camera_aim.actor = -1;
            shiva_camera_eye.framesLeft = 0;
            shiva_camera_aim.framesLeft = 0;
            task->frame = 1;
        }
        while (!shiva_camera_eye.framesLeft || !shiva_camera_aim.framesLeft) {
            command = *task->script++;
            if (command & OF_EYE) {
                shiva_camera_current = &shiva_camera_eye;
                shiva_camera_other = &shiva_camera_aim;
            } else {
                shiva_camera_current = &shiva_camera_aim;
                shiva_camera_other = &shiva_camera_eye;
            }
            shiva_camera_current->mode = command & ~OF_EITHER;
            switch (shiva_camera_current->mode) {
            case SET_PLACE:
                shiva_camera_current->place.vx = *task->script++;
                shiva_camera_current->place.vy = *task->script++;
                shiva_camera_current->place.vz = *task->script++;
                break;
            case MOVE_STRAIGHT:
                shiva_camera_current->framesLeft = ReadShivaCameraFrames(&task->script);
                shiva_camera_current->step.vx = (*task->script++ - shiva_camera_current->place.vx) / shiva_camera_current->framesLeft;
                shiva_camera_current->step.vy = (*task->script++ - shiva_camera_current->place.vy) / shiva_camera_current->framesLeft;
                shiva_camera_current->step.vz = (*task->script++ - shiva_camera_current->place.vz) / shiva_camera_current->framesLeft;
                break;
            case KEEP_DISTANCE:
                way->vx = shiva_camera_other->place.vx - shiva_camera_current->place.vx;
                way->vy = shiva_camera_other->place.vy - shiva_camera_current->place.vy;
                way->vz = shiva_camera_other->place.vz - shiva_camera_current->place.vz;
                shiva_camera_current->distance = SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz);
                shiva_camera_current->second = shiva_camera_current->place;
                shiva_camera_current->framesLeft = ReadShivaCameraFrames(&task->script);
                way->vx = *task->script++;
                way->vy = *task->script++;
                way->vz = *task->script++;
                shiva_camera_current->step.vx = (way->vx - shiva_camera_current->place.vx) / shiva_camera_current->framesLeft;
                shiva_camera_current->step.vy = (way->vy - shiva_camera_current->place.vy) / shiva_camera_current->framesLeft;
                shiva_camera_current->step.vz = (way->vz - shiva_camera_current->place.vz) / shiva_camera_current->framesLeft;
                switch (shiva_camera_other->mode) {
                case MOVE_STRAIGHT:
                    place->vx = shiva_camera_other->place.vx + shiva_camera_other->step.vx * shiva_camera_other->framesLeft;
                    place->vy = shiva_camera_other->place.vy + shiva_camera_other->step.vy * shiva_camera_other->framesLeft;
                    place->vz = shiva_camera_other->place.vz + shiva_camera_other->step.vz * shiva_camera_other->framesLeft;
                    break;
                default:
                    place->vx = shiva_camera_other->place.vx;
                    place->vy = shiva_camera_other->place.vy;
                    place->vz = shiva_camera_other->place.vz;
                }
                way->vx -= place->vx;
                way->vy -= place->vy;
                way->vz -= place->vz;
                shiva_camera_current->distanceStep = (SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz) - shiva_camera_current->distance) / shiva_camera_current->framesLeft;
                break;
            case SPEED_UP:
                shiva_camera_current->framesLeft = ReadShivaCameraFrames(&task->script);
                way->vx = *task->script++ - shiva_camera_current->place.vx;
                way->vy = *task->script++ - shiva_camera_current->place.vy;
                way->vz = *task->script++ - shiva_camera_current->place.vz;
                shiva_camera_current->second.vx = (way->vx - shiva_camera_current->step.vx * shiva_camera_current->framesLeft) * 2 / (shiva_camera_current->framesLeft * shiva_camera_current->framesLeft);
                shiva_camera_current->second.vy = (way->vy - shiva_camera_current->step.vy * shiva_camera_current->framesLeft) * 2 / (shiva_camera_current->framesLeft * shiva_camera_current->framesLeft);
                shiva_camera_current->second.vz = (way->vz - shiva_camera_current->step.vz * shiva_camera_current->framesLeft) * 2 / (shiva_camera_current->framesLeft * shiva_camera_current->framesLeft);
                break;
            case MOVE_SOFTLY:
                shiva_camera_current->framesLeft = ReadShivaCameraFrames(&task->script);
                shiva_camera_current->softness = *task->script++;
                shiva_camera_current->distance = 0;
                shiva_camera_current->distanceStep = 0x1000 / shiva_camera_current->framesLeft;
                shiva_camera_current->second.vx = shiva_camera_current->place.vx;
                shiva_camera_current->second.vy = shiva_camera_current->place.vy;
                shiva_camera_current->second.vz = shiva_camera_current->place.vz;
                shiva_camera_current->step.vx = *task->script++ - shiva_camera_current->place.vx;
                shiva_camera_current->step.vy = *task->script++ - shiva_camera_current->place.vy;
                shiva_camera_current->step.vz = *task->script++ - shiva_camera_current->place.vz;
                break;
            case SET_ACTOR:
                if (!(shiva_camera_current->actor = *task->script++)) {
                    shiva_camera_current->actor = task->actor;
                }
                shiva_camera_current->bone = *task->script++;
                break;
            case CLEAR_ACTOR:
                shiva_camera_current->actor = -1;
                break;
            case STAY:
            case LEAVE_ALONE:
                shiva_camera_current->framesLeft = ReadShivaCameraFrames(&task->script);
                break;
            case SET_VIEW_DISTANCE:
                battleViewDistance = *task->script++;
                break;
            default:
                task->state = -1;
                return;
            }
        }
        shiva_camera_current = &shiva_camera_eye;
        shiva_camera_other = &shiva_camera_aim;
        for (i = 0; i < 2; i++) {
            switch (shiva_camera_current->mode) {
            case STAY:
                break;
            case SPEED_UP:
                shiva_camera_current->step.vx += shiva_camera_current->second.vx;
                shiva_camera_current->step.vy += shiva_camera_current->second.vy;
                shiva_camera_current->step.vz += shiva_camera_current->second.vz;
            case MOVE_STRAIGHT:
                shiva_camera_current->place.vx += shiva_camera_current->step.vx;
                shiva_camera_current->place.vy += shiva_camera_current->step.vy;
                shiva_camera_current->place.vz += shiva_camera_current->step.vz;
                break;
            case KEEP_DISTANCE:
                shiva_camera_current->second.vx += shiva_camera_current->step.vx;
                shiva_camera_current->second.vy += shiva_camera_current->step.vy;
                shiva_camera_current->second.vz += shiva_camera_current->step.vz;
                shiva_camera_current->distance += shiva_camera_current->distanceStep;
                wide->vx = shiva_camera_other->place.vx - shiva_camera_current->second.vx;
                wide->vy = shiva_camera_other->place.vy - shiva_camera_current->second.vy;
                wide->vz = shiva_camera_other->place.vz - shiva_camera_current->second.vz;
                VectorNormalS(wide, way);
                shiva_camera_current->place.vx = shiva_camera_other->place.vx - (way->vx * shiva_camera_current->distance >> 12);
                shiva_camera_current->place.vy = shiva_camera_other->place.vy - (way->vy * shiva_camera_current->distance >> 12);
                shiva_camera_current->place.vz = shiva_camera_other->place.vz - (way->vz * shiva_camera_current->distance >> 12);
                break;
            case MOVE_SOFTLY:
                shiva_camera_current->distance += shiva_camera_current->distanceStep;
                part = EaseShivaProgress(shiva_camera_current->distance, shiva_camera_current->softness);
                shiva_camera_current->place.vx = shiva_camera_current->second.vx + (shiva_camera_current->step.vx * part >> 12);
                shiva_camera_current->place.vy = shiva_camera_current->second.vy + (shiva_camera_current->step.vy * part >> 12);
                shiva_camera_current->place.vz = shiva_camera_current->second.vz + (shiva_camera_current->step.vz * part >> 12);
            }
            shiva_camera_current->framesLeft--;
            shiva_camera_current = &shiva_camera_aim;
            shiva_camera_other = &shiva_camera_eye;
        }
    }
    if (!battle_paused) {
        if (task->parentMatrix) {
            if (shiva_camera_eye.mode != LEAVE_ALONE) {
                SetRotMatrix(task->parentMatrix);
                SetTransMatrix(task->parentMatrix);
                if (shiva_camera_eye.actor == -1) {
                    RotTrans(&shiva_camera_eye.place, wide, &flag);
                    camera_eye.vx = wide->vx;
                    camera_eye.vy = wide->vy;
                    camera_eye.vz = wide->vz;
                } else {
                    ApplyRotMatrix(&shiva_camera_eye.place, wide);
                    if (shiva_camera_eye.bone != -1) {
                        GetActorBonePosition(shiva_camera_eye.actor, shiva_camera_eye.bone, way);
                    } else {
                        way->vx = battleModels[shiva_camera_eye.actor].x;
                        way->vy = battleModels[shiva_camera_eye.actor].y;
                        way->vz = battleModels[shiva_camera_eye.actor].z;
                    }
                    camera_eye.vx = wide->vx + way->vx;
                    camera_eye.vy = wide->vy + way->vy;
                    camera_eye.vz = wide->vz + way->vz;
                    SetRotMatrix(task->parentMatrix);
                    SetTransMatrix(task->parentMatrix);
                }
            }
            if (shiva_camera_aim.mode != LEAVE_ALONE) {
                if (shiva_camera_aim.actor == -1) {
                    RotTrans(&shiva_camera_aim.place, wide, &flag);
                    camera_target.vx = wide->vx;
                    camera_target.vy = wide->vy;
                    camera_target.vz = wide->vz;
                } else {
                    ApplyRotMatrix(&shiva_camera_aim.place, wide);
                    if (shiva_camera_aim.bone != -1) {
                        GetActorBonePosition(shiva_camera_aim.actor, shiva_camera_aim.bone, way);
                    } else {
                        way->vx = battleModels[shiva_camera_aim.actor].x;
                        way->vy = battleModels[shiva_camera_aim.actor].y;
                        way->vz = battleModels[shiva_camera_aim.actor].z;
                    }
                    camera_target.vx = wide->vx + way->vx;
                    camera_target.vy = wide->vy + way->vy;
                    camera_target.vz = wide->vz + way->vz;
                }
            }
        } else {
            if (shiva_camera_eye.mode != LEAVE_ALONE) {
                camera_eye = shiva_camera_eye.place;
            }
            if (shiva_camera_aim.mode != LEAVE_ALONE) {
                camera_target = shiva_camera_aim.place;
            }
        }
    }
}
