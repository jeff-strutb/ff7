/* The camera of the limit break Satan Slam: a task that reads a script of small numbers. */
#include "satan_slam.h"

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

extern CameraPoint satan_camera_eye;
extern CameraPoint satan_camera_aim;
extern CameraPoint *satan_camera_point;
extern CameraPoint *satan_camera_other_point;
extern s16 battleViewDistance;
extern s32 VectorNormalS(VECTOR *v, SVECTOR *unit);
extern void ApplyRotMatrix(SVECTOR *v, VECTOR *result);
extern s32 ReadSatanSlamCameraFrames(s16 **script);
extern s32 EaseSatanSlamCamera(s32 part, s32 softness);

/*
 * @routine m_satan 801B29CC RunSatanSlamCamera
 * WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at.
 * HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the point looked at
 *      and sets its mode, its frames and what the mode needs. Then both points make one step: straight, with a growing speed, softly,
 *      or at a changing distance from the other point. The places go out through the parent matrix and may be added to an actor's place
 *      or bone. Without a parent matrix they go out as they are. A script may also set how far away the screen is. An unknown command
 *      ends the task at once, and so does the end of the effect's second part. 256 bytes of its stack are never used.
 * Entry: nothing; the running task holds the script. Exit: the camera's two places.
 */
void RunSatanSlamCamera(void)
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

    task = (ScriptedEffectTask *)RUNNING_DRAW_TASK;
    if (satan_state & SECOND_PART_OVER) {
        task->state = -1;
        return;
    }
    way = (SVECTOR *)0x1F800000;
    place = way + 1;
    wide = (VECTOR *)(place + 1);
    if (!battle_paused) {
        if (!task->frame) {
            satan_camera_eye.actor = -1;
            satan_camera_aim.actor = -1;
            satan_camera_eye.framesLeft = 0;
            satan_camera_aim.framesLeft = 0;
            task->frame = 1;
        }
        while (!satan_camera_eye.framesLeft || !satan_camera_aim.framesLeft) {
            command = *task->script++;
            if (command & OF_EYE) {
                satan_camera_point = &satan_camera_eye;
                satan_camera_other_point = &satan_camera_aim;
            } else {
                satan_camera_point = &satan_camera_aim;
                satan_camera_other_point = &satan_camera_eye;
            }
            satan_camera_point->mode = command & ~OF_EITHER;
            switch (satan_camera_point->mode) {
            case SET_PLACE:
                satan_camera_point->place.vx = *task->script++;
                satan_camera_point->place.vy = *task->script++;
                satan_camera_point->place.vz = *task->script++;
                break;
            case MOVE_STRAIGHT:
                satan_camera_point->framesLeft = ReadSatanSlamCameraFrames(&task->script);
                satan_camera_point->step.vx = (*task->script++ - satan_camera_point->place.vx) / satan_camera_point->framesLeft;
                satan_camera_point->step.vy = (*task->script++ - satan_camera_point->place.vy) / satan_camera_point->framesLeft;
                satan_camera_point->step.vz = (*task->script++ - satan_camera_point->place.vz) / satan_camera_point->framesLeft;
                break;
            case KEEP_DISTANCE:
                way->vx = satan_camera_other_point->place.vx - satan_camera_point->place.vx;
                way->vy = satan_camera_other_point->place.vy - satan_camera_point->place.vy;
                way->vz = satan_camera_other_point->place.vz - satan_camera_point->place.vz;
                satan_camera_point->distance = SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz);
                satan_camera_point->second = satan_camera_point->place;
                satan_camera_point->framesLeft = ReadSatanSlamCameraFrames(&task->script);
                way->vx = *task->script++;
                way->vy = *task->script++;
                way->vz = *task->script++;
                satan_camera_point->step.vx = (way->vx - satan_camera_point->place.vx) / satan_camera_point->framesLeft;
                satan_camera_point->step.vy = (way->vy - satan_camera_point->place.vy) / satan_camera_point->framesLeft;
                satan_camera_point->step.vz = (way->vz - satan_camera_point->place.vz) / satan_camera_point->framesLeft;
                switch (satan_camera_other_point->mode) {
                case MOVE_STRAIGHT:
                    place->vx = satan_camera_other_point->place.vx + satan_camera_other_point->step.vx * satan_camera_point->framesLeft;
                    place->vy = satan_camera_other_point->place.vy + satan_camera_other_point->step.vy * satan_camera_point->framesLeft;
                    place->vz = satan_camera_other_point->place.vz + satan_camera_other_point->step.vz * satan_camera_point->framesLeft;
                    break;
                default:
                    place->vx = satan_camera_other_point->place.vx;
                    place->vy = satan_camera_other_point->place.vy;
                    place->vz = satan_camera_other_point->place.vz;
                }
                way->vx -= place->vx;
                way->vy -= place->vy;
                way->vz -= place->vz;
                satan_camera_point->distanceStep = (SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz) - satan_camera_point->distance) / satan_camera_point->framesLeft;
                break;
            case SPEED_UP:
                satan_camera_point->framesLeft = ReadSatanSlamCameraFrames(&task->script);
                way->vx = *task->script++ - satan_camera_point->place.vx;
                way->vy = *task->script++ - satan_camera_point->place.vy;
                way->vz = *task->script++ - satan_camera_point->place.vz;
                satan_camera_point->second.vx = (way->vx - satan_camera_point->step.vx * satan_camera_point->framesLeft) * 2 / (satan_camera_point->framesLeft * satan_camera_point->framesLeft);
                satan_camera_point->second.vy = (way->vy - satan_camera_point->step.vy * satan_camera_point->framesLeft) * 2 / (satan_camera_point->framesLeft * satan_camera_point->framesLeft);
                satan_camera_point->second.vz = (way->vz - satan_camera_point->step.vz * satan_camera_point->framesLeft) * 2 / (satan_camera_point->framesLeft * satan_camera_point->framesLeft);
                break;
            case MOVE_SOFTLY:
                satan_camera_point->framesLeft = ReadSatanSlamCameraFrames(&task->script);
                satan_camera_point->softness = *task->script++;
                satan_camera_point->distance = 0;
                satan_camera_point->distanceStep = 0x1000 / satan_camera_point->framesLeft;
                satan_camera_point->second.vx = satan_camera_point->place.vx;
                satan_camera_point->second.vy = satan_camera_point->place.vy;
                satan_camera_point->second.vz = satan_camera_point->place.vz;
                satan_camera_point->step.vx = *task->script++ - satan_camera_point->place.vx;
                satan_camera_point->step.vy = *task->script++ - satan_camera_point->place.vy;
                satan_camera_point->step.vz = *task->script++ - satan_camera_point->place.vz;
                break;
            case SET_ACTOR:
                if (!(satan_camera_point->actor = *task->script++)) {
                    satan_camera_point->actor = task->actor;
                }
                satan_camera_point->bone = *task->script++;
                break;
            case CLEAR_ACTOR:
                satan_camera_point->actor = -1;
                break;
            case STAY:
            case LEAVE_ALONE:
                satan_camera_point->framesLeft = ReadSatanSlamCameraFrames(&task->script);
                break;
            case SET_VIEW_DISTANCE:
                battleViewDistance = *task->script++;
                break;
            default:
                task->state = -1;
                return;
            }
        }
        satan_camera_point = &satan_camera_eye;
        satan_camera_other_point = &satan_camera_aim;
        for (i = 0; i < 2; i++) {
            switch (satan_camera_point->mode) {
            case STAY:
                break;
            case SPEED_UP:
                satan_camera_point->step.vx += satan_camera_point->second.vx;
                satan_camera_point->step.vy += satan_camera_point->second.vy;
                satan_camera_point->step.vz += satan_camera_point->second.vz;
            case MOVE_STRAIGHT:
                satan_camera_point->place.vx += satan_camera_point->step.vx;
                satan_camera_point->place.vy += satan_camera_point->step.vy;
                satan_camera_point->place.vz += satan_camera_point->step.vz;
                break;
            case KEEP_DISTANCE:
                satan_camera_point->second.vx += satan_camera_point->step.vx;
                satan_camera_point->second.vy += satan_camera_point->step.vy;
                satan_camera_point->second.vz += satan_camera_point->step.vz;
                satan_camera_point->distance += satan_camera_point->distanceStep;
                wide->vx = satan_camera_other_point->place.vx - satan_camera_point->second.vx;
                wide->vy = satan_camera_other_point->place.vy - satan_camera_point->second.vy;
                wide->vz = satan_camera_other_point->place.vz - satan_camera_point->second.vz;
                VectorNormalS(wide, way);
                satan_camera_point->place.vx = satan_camera_other_point->place.vx - (way->vx * satan_camera_point->distance >> 12);
                satan_camera_point->place.vy = satan_camera_other_point->place.vy - (way->vy * satan_camera_point->distance >> 12);
                satan_camera_point->place.vz = satan_camera_other_point->place.vz - (way->vz * satan_camera_point->distance >> 12);
                break;
            case MOVE_SOFTLY:
                satan_camera_point->distance += satan_camera_point->distanceStep;
                part = EaseSatanSlamCamera(satan_camera_point->distance, satan_camera_point->softness);
                satan_camera_point->place.vx = satan_camera_point->second.vx + (satan_camera_point->step.vx * part >> 12);
                satan_camera_point->place.vy = satan_camera_point->second.vy + (satan_camera_point->step.vy * part >> 12);
                satan_camera_point->place.vz = satan_camera_point->second.vz + (satan_camera_point->step.vz * part >> 12);
            }
            satan_camera_point->framesLeft--;
            satan_camera_point = &satan_camera_aim;
            satan_camera_other_point = &satan_camera_eye;
        }
    }
    if (task->parentMatrix) {
        if (satan_camera_eye.mode != LEAVE_ALONE) {
            SetRotMatrix(task->parentMatrix);
            SetTransMatrix(task->parentMatrix);
            if (satan_camera_eye.actor == -1) {
                RotTrans(&satan_camera_eye.place, wide, &flag);
                camera_eye.vx = wide->vx;
                camera_eye.vy = wide->vy;
                camera_eye.vz = wide->vz;
            } else {
                ApplyRotMatrix(&satan_camera_eye.place, wide);
                if (satan_camera_eye.bone != -1) {
                    GetActorBonePosition(satan_camera_eye.actor, satan_camera_eye.bone, way);
                } else {
                    way->vx = battleModels[satan_camera_eye.actor].root.place.vx;
                    way->vy = battleModels[satan_camera_eye.actor].root.place.vy;
                    way->vz = battleModels[satan_camera_eye.actor].root.place.vz;
                }
                camera_eye.vx = wide->vx + way->vx;
                camera_eye.vy = wide->vy + way->vy;
                camera_eye.vz = wide->vz + way->vz;
                SetRotMatrix(task->parentMatrix);
                SetTransMatrix(task->parentMatrix);
            }
        }
        if (satan_camera_aim.mode != LEAVE_ALONE) {
            if (satan_camera_aim.actor == -1) {
                RotTrans(&satan_camera_aim.place, wide, &flag);
                camera_target.vx = wide->vx;
                camera_target.vy = wide->vy;
                camera_target.vz = wide->vz;
            } else {
                ApplyRotMatrix(&satan_camera_aim.place, wide);
                if (satan_camera_aim.bone != -1) {
                    GetActorBonePosition(satan_camera_aim.actor, satan_camera_aim.bone, way);
                } else {
                    way->vx = battleModels[satan_camera_aim.actor].root.place.vx;
                    way->vy = battleModels[satan_camera_aim.actor].root.place.vy;
                    way->vz = battleModels[satan_camera_aim.actor].root.place.vz;
                }
                camera_target.vx = wide->vx + way->vx;
                camera_target.vy = wide->vy + way->vy;
                camera_target.vz = wide->vz + way->vz;
            }
        }
    } else {
        if (satan_camera_eye.mode != LEAVE_ALONE) {
            camera_eye = satan_camera_eye.place;
        }
        if (satan_camera_aim.mode != LEAVE_ALONE) {
            camera_target = satan_camera_aim.place;
        }
    }
}
