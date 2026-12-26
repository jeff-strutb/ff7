/* The camera of the scene: a task that reads a script of small numbers, and how it finds a place on an actor. */
#include "dead_sephiroth.h"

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
    s16 curve;                  /* 28: how soft a soft move is, see EaseDeadSephirothProgress */
    s16 unk2A;                  /* 2A */
} CameraPoint;

extern s16 battleViewDistance;
extern CameraPoint dead_sephiroth_camera_eye;
extern CameraPoint dead_sephiroth_camera_target;
extern CameraPoint *dead_sephiroth_camera_point;
extern CameraPoint *dead_sephiroth_camera_other;

extern s32 VectorNormalS(VECTOR *v, SVECTOR *unit);

/*
 * @routine m_deadsef 801B0F18 GetDeadSephirothScenePlace
 * WHAT IT DOES: Gives the place of an actor or of one of its parts, as a matrix sees it.
 * HOW: Takes the matrix's own place off and turns the rest back.
 * Entry: the actor, its part or -1 for the actor itself, the matrix, where the place goes. Exit: the place.
 */
void GetDeadSephirothScenePlace(s32 actor, s32 part, MATRIX *matrix, SVECTOR *place)
{
    MATRIX back;

    if (part != -1) {
        GetActorBonePosition(actor, part, place);
    } else {
        place->vx = battleModels[actor].place.vx;
        place->vy = battleModels[actor].place.vy;
        place->vz = battleModels[actor].place.vz;
    }
    place->vx -= matrix->t[0];
    place->vy -= matrix->t[1];
    place->vz -= matrix->t[2];
    TransposeMatrix(matrix, &back);
    ApplyMatrixSV(&back, place, place);
}

/*
 * @routine m_deadsef 801B1014 RunDeadSephirothCameraScript
 * WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at.
 * HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the
 *      point looked at and sets its mode, its frames and what the mode needs. Then both points make one step: straight,
 *      with a growing speed, along a curve the script names, or at a changing distance from the other point. A point that is tied
 *      to an actor stays where it is: the actor's place is taken off it, and added again when the tie ends. One command sets the
 *      distance from the eye to the screen. The places go out through the parent matrix; without one they go out as they are. An
 *      unknown command ends the task at once. 256 bytes of its stack are never used.
 * Entry: nothing; the running task holds the script. Exit: the camera's two places.
 */
void RunDeadSephirothCameraScript(void)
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
            dead_sephiroth_camera_eye.actor = -1;
            dead_sephiroth_camera_target.actor = -1;
            dead_sephiroth_camera_eye.framesLeft = 0;
            dead_sephiroth_camera_target.framesLeft = 0;
            task->frame = 1;
        }
        while (!dead_sephiroth_camera_eye.framesLeft || !dead_sephiroth_camera_target.framesLeft) {
            command = *task->script++;
            if (command & OF_EYE) {
                dead_sephiroth_camera_point = &dead_sephiroth_camera_eye;
                dead_sephiroth_camera_other = &dead_sephiroth_camera_target;
            } else {
                dead_sephiroth_camera_point = &dead_sephiroth_camera_target;
                dead_sephiroth_camera_other = &dead_sephiroth_camera_eye;
            }
            dead_sephiroth_camera_point->mode = command & ~OF_EITHER;
            switch (dead_sephiroth_camera_point->mode) {
            case SET_PLACE:
                dead_sephiroth_camera_point->place.vx = *task->script++;
                dead_sephiroth_camera_point->place.vy = *task->script++;
                dead_sephiroth_camera_point->place.vz = *task->script++;
                break;
            case MOVE_STRAIGHT:
                dead_sephiroth_camera_point->framesLeft = ReadDeadSephirothCameraFrames(&task->script);
                dead_sephiroth_camera_point->step.vx = (*task->script++ - dead_sephiroth_camera_point->place.vx) / dead_sephiroth_camera_point->framesLeft;
                dead_sephiroth_camera_point->step.vy = (*task->script++ - dead_sephiroth_camera_point->place.vy) / dead_sephiroth_camera_point->framesLeft;
                dead_sephiroth_camera_point->step.vz = (*task->script++ - dead_sephiroth_camera_point->place.vz) / dead_sephiroth_camera_point->framesLeft;
                break;
            case KEEP_DISTANCE:
                way->vx = dead_sephiroth_camera_other->place.vx - dead_sephiroth_camera_point->place.vx;
                way->vy = dead_sephiroth_camera_other->place.vy - dead_sephiroth_camera_point->place.vy;
                way->vz = dead_sephiroth_camera_other->place.vz - dead_sephiroth_camera_point->place.vz;
                dead_sephiroth_camera_point->distance = SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz);
                dead_sephiroth_camera_point->second = dead_sephiroth_camera_point->place;
                dead_sephiroth_camera_point->framesLeft = ReadDeadSephirothCameraFrames(&task->script);
                way->vx = *task->script++;
                way->vy = *task->script++;
                way->vz = *task->script++;
                dead_sephiroth_camera_point->step.vx = (way->vx - dead_sephiroth_camera_point->place.vx) / dead_sephiroth_camera_point->framesLeft;
                dead_sephiroth_camera_point->step.vy = (way->vy - dead_sephiroth_camera_point->place.vy) / dead_sephiroth_camera_point->framesLeft;
                dead_sephiroth_camera_point->step.vz = (way->vz - dead_sephiroth_camera_point->place.vz) / dead_sephiroth_camera_point->framesLeft;
                switch (dead_sephiroth_camera_other->mode) {
                case MOVE_STRAIGHT:
                    place->vx = dead_sephiroth_camera_other->place.vx + dead_sephiroth_camera_other->step.vx * dead_sephiroth_camera_point->framesLeft;
                    place->vy = dead_sephiroth_camera_other->place.vy + dead_sephiroth_camera_other->step.vy * dead_sephiroth_camera_point->framesLeft;
                    place->vz = dead_sephiroth_camera_other->place.vz + dead_sephiroth_camera_other->step.vz * dead_sephiroth_camera_point->framesLeft;
                    break;
                default:
                    place->vx = dead_sephiroth_camera_other->place.vx;
                    place->vy = dead_sephiroth_camera_other->place.vy;
                    place->vz = dead_sephiroth_camera_other->place.vz;
                }
                way->vx -= place->vx;
                way->vy -= place->vy;
                way->vz -= place->vz;
                dead_sephiroth_camera_point->distanceStep = (SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz) - dead_sephiroth_camera_point->distance) / dead_sephiroth_camera_point->framesLeft;
                break;
            case SPEED_UP:
                dead_sephiroth_camera_point->framesLeft = ReadDeadSephirothCameraFrames(&task->script);
                way->vx = *task->script++ - dead_sephiroth_camera_point->place.vx;
                way->vy = *task->script++ - dead_sephiroth_camera_point->place.vy;
                way->vz = *task->script++ - dead_sephiroth_camera_point->place.vz;
                dead_sephiroth_camera_point->second.vx = (way->vx - dead_sephiroth_camera_point->step.vx * dead_sephiroth_camera_point->framesLeft) * 2 / (dead_sephiroth_camera_point->framesLeft * dead_sephiroth_camera_point->framesLeft);
                dead_sephiroth_camera_point->second.vy = (way->vy - dead_sephiroth_camera_point->step.vy * dead_sephiroth_camera_point->framesLeft) * 2 / (dead_sephiroth_camera_point->framesLeft * dead_sephiroth_camera_point->framesLeft);
                dead_sephiroth_camera_point->second.vz = (way->vz - dead_sephiroth_camera_point->step.vz * dead_sephiroth_camera_point->framesLeft) * 2 / (dead_sephiroth_camera_point->framesLeft * dead_sephiroth_camera_point->framesLeft);
                break;
            case MOVE_SOFTLY:
                dead_sephiroth_camera_point->framesLeft = ReadDeadSephirothCameraFrames(&task->script);
                dead_sephiroth_camera_point->curve = *task->script++;
                dead_sephiroth_camera_point->distance = 0;
                dead_sephiroth_camera_point->distanceStep = 0x1000 / dead_sephiroth_camera_point->framesLeft;
                dead_sephiroth_camera_point->second.vx = dead_sephiroth_camera_point->place.vx;
                dead_sephiroth_camera_point->second.vy = dead_sephiroth_camera_point->place.vy;
                dead_sephiroth_camera_point->second.vz = dead_sephiroth_camera_point->place.vz;
                dead_sephiroth_camera_point->step.vx = *task->script++ - dead_sephiroth_camera_point->place.vx;
                dead_sephiroth_camera_point->step.vy = *task->script++ - dead_sephiroth_camera_point->place.vy;
                dead_sephiroth_camera_point->step.vz = *task->script++ - dead_sephiroth_camera_point->place.vz;
                break;
            case SET_ACTOR:
                if (!(dead_sephiroth_camera_point->actor = *task->script++)) {
                    dead_sephiroth_camera_point->actor = task->actor;
                }
                dead_sephiroth_camera_point->bone = *task->script++;
                GetDeadSephirothScenePlace(dead_sephiroth_camera_point->actor, dead_sephiroth_camera_point->bone, task->parentMatrix, way);
                dead_sephiroth_camera_point->place.vx -= way->vx;
                dead_sephiroth_camera_point->place.vy -= way->vy;
                dead_sephiroth_camera_point->place.vz -= way->vz;
                break;
            case CLEAR_ACTOR:
                GetDeadSephirothScenePlace(dead_sephiroth_camera_point->actor, dead_sephiroth_camera_point->bone, task->parentMatrix, way);
                dead_sephiroth_camera_point->place.vx += way->vx;
                dead_sephiroth_camera_point->place.vy += way->vy;
                dead_sephiroth_camera_point->place.vz += way->vz;
                dead_sephiroth_camera_point->actor = -1;
                break;
            case STAY:
            case LEAVE_ALONE:
                dead_sephiroth_camera_point->framesLeft = ReadDeadSephirothCameraFrames(&task->script);
                break;
            case SET_VIEW_DISTANCE:
                battleViewDistance = *task->script++;
                break;
            default:
                task->state = -1;
                return;
            }
        }
        dead_sephiroth_camera_point = &dead_sephiroth_camera_eye;
        dead_sephiroth_camera_other = &dead_sephiroth_camera_target;
        for (i = 0; i < 2; i++) {
            switch (dead_sephiroth_camera_point->mode) {
            case STAY:
                break;
            case SPEED_UP:
                dead_sephiroth_camera_point->step.vx += dead_sephiroth_camera_point->second.vx;
                dead_sephiroth_camera_point->step.vy += dead_sephiroth_camera_point->second.vy;
                dead_sephiroth_camera_point->step.vz += dead_sephiroth_camera_point->second.vz;
            case MOVE_STRAIGHT:
                dead_sephiroth_camera_point->place.vx += dead_sephiroth_camera_point->step.vx;
                dead_sephiroth_camera_point->place.vy += dead_sephiroth_camera_point->step.vy;
                dead_sephiroth_camera_point->place.vz += dead_sephiroth_camera_point->step.vz;
                break;
            case KEEP_DISTANCE:
                dead_sephiroth_camera_point->second.vx += dead_sephiroth_camera_point->step.vx;
                dead_sephiroth_camera_point->second.vy += dead_sephiroth_camera_point->step.vy;
                dead_sephiroth_camera_point->second.vz += dead_sephiroth_camera_point->step.vz;
                dead_sephiroth_camera_point->distance += dead_sephiroth_camera_point->distanceStep;
                wide->vx = dead_sephiroth_camera_other->place.vx - dead_sephiroth_camera_point->second.vx;
                wide->vy = dead_sephiroth_camera_other->place.vy - dead_sephiroth_camera_point->second.vy;
                wide->vz = dead_sephiroth_camera_other->place.vz - dead_sephiroth_camera_point->second.vz;
                VectorNormalS(wide, way);
                dead_sephiroth_camera_point->place.vx = dead_sephiroth_camera_other->place.vx - (way->vx * dead_sephiroth_camera_point->distance >> 12);
                dead_sephiroth_camera_point->place.vy = dead_sephiroth_camera_other->place.vy - (way->vy * dead_sephiroth_camera_point->distance >> 12);
                dead_sephiroth_camera_point->place.vz = dead_sephiroth_camera_other->place.vz - (way->vz * dead_sephiroth_camera_point->distance >> 12);
                break;
            case MOVE_SOFTLY:
                dead_sephiroth_camera_point->distance += dead_sephiroth_camera_point->distanceStep;
                part = dead_sephiroth_camera_point->distance;
                part = EaseDeadSephirothProgress(part, dead_sephiroth_camera_point->curve);
                dead_sephiroth_camera_point->place.vx = dead_sephiroth_camera_point->second.vx + (dead_sephiroth_camera_point->step.vx * part >> 12);
                dead_sephiroth_camera_point->place.vy = dead_sephiroth_camera_point->second.vy + (dead_sephiroth_camera_point->step.vy * part >> 12);
                dead_sephiroth_camera_point->place.vz = dead_sephiroth_camera_point->second.vz + (dead_sephiroth_camera_point->step.vz * part >> 12);
            }
            dead_sephiroth_camera_point->framesLeft--;
            dead_sephiroth_camera_point = &dead_sephiroth_camera_target;
            dead_sephiroth_camera_other = &dead_sephiroth_camera_eye;
        }
    }
    if (task->parentMatrix) {
        if (dead_sephiroth_camera_eye.mode != LEAVE_ALONE) {
            SetRotMatrix(task->parentMatrix);
            SetTransMatrix(task->parentMatrix);
            if (dead_sephiroth_camera_eye.actor == -1) {
                RotTrans(&dead_sephiroth_camera_eye.place, wide, &flag);
                camera_eye.vx = wide->vx;
                camera_eye.vy = wide->vy;
                camera_eye.vz = wide->vz;
            } else {
                GetDeadSephirothScenePlace(dead_sephiroth_camera_eye.actor, dead_sephiroth_camera_eye.bone, task->parentMatrix, way);
                way->vx += dead_sephiroth_camera_eye.place.vx;
                way->vy += dead_sephiroth_camera_eye.place.vy;
                way->vz += dead_sephiroth_camera_eye.place.vz;
                SetRotMatrix(task->parentMatrix);
                SetTransMatrix(task->parentMatrix);
                RotTrans(way, wide, &flag);
                camera_eye.vx = wide->vx;
                camera_eye.vy = wide->vy;
                camera_eye.vz = wide->vz;
            }
        }
        if (dead_sephiroth_camera_target.mode != LEAVE_ALONE) {
            if (dead_sephiroth_camera_target.actor == -1) {
                RotTrans(&dead_sephiroth_camera_target.place, wide, &flag);
                camera_target.vx = wide->vx;
                camera_target.vy = wide->vy;
                camera_target.vz = wide->vz;
            } else {
                GetDeadSephirothScenePlace(dead_sephiroth_camera_target.actor, dead_sephiroth_camera_target.bone, task->parentMatrix, way);
                way->vx += dead_sephiroth_camera_target.place.vx;
                way->vy += dead_sephiroth_camera_target.place.vy;
                way->vz += dead_sephiroth_camera_target.place.vz;
                SetRotMatrix(task->parentMatrix);
                SetTransMatrix(task->parentMatrix);
                RotTrans(way, wide, &flag);
                camera_target.vx = wide->vx;
                camera_target.vy = wide->vy;
                camera_target.vz = wide->vz;
            }
        }
    } else {
        if (dead_sephiroth_camera_eye.mode != LEAVE_ALONE) {
            camera_eye = dead_sephiroth_camera_eye.place;
        }
        if (dead_sephiroth_camera_target.mode != LEAVE_ALONE) {
            camera_target = dead_sephiroth_camera_target.place;
        }
    }
}
