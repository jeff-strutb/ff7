/* The camera of the summon: a task that reads a script of small numbers. */
#include "knights.h"

/* The mode of a camera point: what it does until its frames are used up. */
#define STAY 0
#define SET_PLACE 1
#define MOVE_STRAIGHT 2
#define KEEP_DISTANCE 3
#define SPEED_UP 4
#define MOVE_SOFTLY 5
#define SWING_LEFT 6
#define SWING_RIGHT 7
#define SET_KNIGHT 8
#define CLEAR_KNIGHT 9
#define SET_VIEW_DISTANCE 10
#define LEAVE_ALONE 11

/* Bits of a script's word. */
#define OF_EYE 0x40
#define OF_EITHER 0xC0

typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02: not 0 once it has begun */
    u8 unk04[8];                /* 04 */
    s16 *script;                /* 0C: the next number */
    MATRIX *parentMatrix;       /* 10: what the script's places are measured in, or 0 */
    s16 variant;                /* 14: not read */
    u8 unk16[10];               /* 16 */
} ScriptedEffectTask;

/* The eye of the camera, or the point it looks at. */
typedef struct {
    s16 mode;                   /* 00 */
    s16 framesLeft;             /* 02 */
    s32 distance;               /* 04: from the other point, or how far a soft move is */
    s32 distanceStep;           /* 08 */
    s16 knight;                 /* 0C: the knight the place is added to, or -1 */
    s16 bone;                   /* 0E: its bone, or -1 for the knight's own place */
    SVECTOR place;              /* 10 */
    SVECTOR second;             /* 18: a speed, the start of a soft move, or a place aimed at */
    SVECTOR step;               /* 20 */
    s16 curve;                  /* 28: how a soft move begins and ends */
    s16 swing;                  /* 2A: how far a soft move goes to the side */
} CameraPoint;

extern void (*last_effect_task_routine)(void);
extern s16 effect_task_count;
extern s16 battleViewDistance;
extern s16 last_effect_task_state;
extern s16 *last_effect_task_script;
extern MATRIX *last_effect_task_matrix;
extern s16 last_effect_task_variant;
extern CameraPoint knights_eye;
extern CameraPoint knights_aim;
extern CameraPoint *knights_point;
extern CameraPoint *knights_other_point;

extern s32 ReadKnightsCameraFrames(s16 **script);

/*
 * @routine m_knights 801B1F74 GetKnightsCameraAnchor
 * WHAT IT DOES: Gives the place of a knight for the camera.
 * HOW: With a bone it is the end of that bone; without one it is the knight's own place. The matrix is not used.
 * Entry: which of the two knights, the bone or -1, a matrix, where the place goes. Exit: the place.
 */
void GetKnightsCameraAnchor(s32 knight, s32 bone, MATRIX *matrix, SVECTOR *place)
{
    MATRIX unused;

    if (bone != -1) {
        GetKnightPartPlace(&knights[knight].bones[bone].matrix, place);
    } else {
        place->vx = knights[knight].worldPlace.vx;
        place->vy = knights[knight].worldPlace.vy;
        place->vz = knights[knight].worldPlace.vz;
    }
}

/*
 * @routine m_knights 801B2048 RunKnightsCamera
 * WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at.
 * HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the
 *      point looked at and sets its mode, its frames and what the mode needs. Then both points make one step: straight,
 *      with a growing speed, along a curve, along a curve with a swing to the side, or at a changing distance from the
 *      other point. A place can be measured from a knight; taking or leaving a knight changes the numbers, not the place. The places
 *      go out through the parent matrix. Without one they go out as they are. An unknown command ends the task at once.
 *      256 bytes of its stack are never used.
 * Entry: nothing; the running task holds the script. Exit: the camera's two places.
 */
void RunKnightsCamera(void)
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
    s32 side;

    task = (ScriptedEffectTask *)&effect_tasks[current_effect_task];
    way = (SVECTOR *)0x1F800000;
    place = way + 1;
    wide = (VECTOR *)(place + 1);
    if (!battle_paused) {
        if (!task->frame) {
            knights_eye.knight = -1;
            knights_aim.knight = -1;
            knights_eye.framesLeft = 0;
            knights_aim.framesLeft = 0;
            task->frame = 1;
        }
        while (!knights_eye.framesLeft || !knights_aim.framesLeft) {
            command = *task->script++;
            if (command & OF_EYE) {
                knights_point = &knights_eye;
                knights_other_point = &knights_aim;
            } else {
                knights_point = &knights_aim;
                knights_other_point = &knights_eye;
            }
            knights_point->mode = command & ~OF_EITHER;
            switch (knights_point->mode) {
            case SET_PLACE:
                knights_point->place.vx = *task->script++;
                knights_point->place.vy = *task->script++;
                knights_point->place.vz = *task->script++;
                break;
            case MOVE_STRAIGHT:
                knights_point->framesLeft = ReadKnightsCameraFrames(&task->script);
                knights_point->step.vx = (*task->script++ - knights_point->place.vx) / knights_point->framesLeft;
                knights_point->step.vy = (*task->script++ - knights_point->place.vy) / knights_point->framesLeft;
                knights_point->step.vz = (*task->script++ - knights_point->place.vz) / knights_point->framesLeft;
                break;
            case KEEP_DISTANCE:
                way->vx = knights_other_point->place.vx - knights_point->place.vx;
                way->vy = knights_other_point->place.vy - knights_point->place.vy;
                way->vz = knights_other_point->place.vz - knights_point->place.vz;
                knights_point->distance = SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz);
                knights_point->second = knights_point->place;
                knights_point->framesLeft = ReadKnightsCameraFrames(&task->script);
                way->vx = *task->script++;
                way->vy = *task->script++;
                way->vz = *task->script++;
                knights_point->step.vx = (way->vx - knights_point->place.vx) / knights_point->framesLeft;
                knights_point->step.vy = (way->vy - knights_point->place.vy) / knights_point->framesLeft;
                knights_point->step.vz = (way->vz - knights_point->place.vz) / knights_point->framesLeft;
                switch (knights_other_point->mode) {
                case MOVE_STRAIGHT:
                    place->vx = knights_other_point->place.vx + knights_other_point->step.vx * knights_point->framesLeft;
                    place->vy = knights_other_point->place.vy + knights_other_point->step.vy * knights_point->framesLeft;
                    place->vz = knights_other_point->place.vz + knights_other_point->step.vz * knights_point->framesLeft;
                    break;
                default:
                    place->vx = knights_other_point->place.vx;
                    place->vy = knights_other_point->place.vy;
                    place->vz = knights_other_point->place.vz;
                }
                way->vx -= place->vx;
                way->vy -= place->vy;
                way->vz -= place->vz;
                knights_point->distanceStep = (SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz) - knights_point->distance) / knights_point->framesLeft;
                break;
            case SPEED_UP:
                knights_point->framesLeft = ReadKnightsCameraFrames(&task->script);
                way->vx = *task->script++ - knights_point->place.vx;
                way->vy = *task->script++ - knights_point->place.vy;
                way->vz = *task->script++ - knights_point->place.vz;
                knights_point->second.vx = (way->vx - knights_point->step.vx * knights_point->framesLeft) * 2 / (knights_point->framesLeft * knights_point->framesLeft);
                knights_point->second.vy = (way->vy - knights_point->step.vy * knights_point->framesLeft) * 2 / (knights_point->framesLeft * knights_point->framesLeft);
                knights_point->second.vz = (way->vz - knights_point->step.vz * knights_point->framesLeft) * 2 / (knights_point->framesLeft * knights_point->framesLeft);
                break;
            case MOVE_SOFTLY:
                knights_point->framesLeft = ReadKnightsCameraFrames(&task->script);
                knights_point->curve = *task->script++;
                knights_point->distance = 0;
                knights_point->distanceStep = 0x1000 / knights_point->framesLeft;
                knights_point->second.vx = knights_point->place.vx;
                knights_point->second.vy = knights_point->place.vy;
                knights_point->second.vz = knights_point->place.vz;
                knights_point->step.vx = *task->script++ - knights_point->place.vx;
                knights_point->step.vy = *task->script++ - knights_point->place.vy;
                knights_point->step.vz = *task->script++ - knights_point->place.vz;
                break;
            case SWING_LEFT:
            case SWING_RIGHT:
                knights_point->framesLeft = ReadKnightsCameraFrames(&task->script);
                knights_point->curve = *task->script++;
                knights_point->swing = *task->script++;
                knights_point->distance = 0;
                knights_point->distanceStep = 0x1000 / knights_point->framesLeft;
                knights_point->second.vx = knights_point->place.vx;
                knights_point->second.vy = knights_point->place.vy;
                knights_point->second.vz = knights_point->place.vz;
                knights_point->step.vx = *task->script++ - knights_point->place.vx;
                knights_point->step.vy = *task->script++ - knights_point->place.vy;
                knights_point->step.vz = *task->script++ - knights_point->place.vz;
                break;
            case SET_KNIGHT:
                knights_point->knight = *task->script++;
                knights_point->bone = *task->script++;
                GetKnightsCameraAnchor(knights_point->knight, knights_point->bone, task->parentMatrix, way);
                knights_point->place.vx -= way->vx;
                knights_point->place.vy -= way->vy;
                knights_point->place.vz -= way->vz;
                break;
            case CLEAR_KNIGHT:
                GetKnightsCameraAnchor(knights_point->knight, knights_point->bone, task->parentMatrix, way);
                knights_point->place.vx += way->vx;
                knights_point->place.vy += way->vy;
                knights_point->place.vz += way->vz;
                knights_point->knight = -1;
                break;
            case STAY:
            case LEAVE_ALONE:
                knights_point->framesLeft = ReadKnightsCameraFrames(&task->script);
                break;
            case SET_VIEW_DISTANCE:
                battleViewDistance = *task->script++;
                break;
            default:
                task->state = -1;
                return;
            }
        }
        knights_point = &knights_eye;
        knights_other_point = &knights_aim;
        for (i = 0; i < 2; i++) {
            switch (knights_point->mode) {
            case STAY:
            case SET_PLACE:
                break;
            case SPEED_UP:
                knights_point->step.vx += knights_point->second.vx;
                knights_point->step.vy += knights_point->second.vy;
                knights_point->step.vz += knights_point->second.vz;
            case MOVE_STRAIGHT:
                knights_point->place.vx += knights_point->step.vx;
                knights_point->place.vy += knights_point->step.vy;
                knights_point->place.vz += knights_point->step.vz;
                break;
            case KEEP_DISTANCE:
                knights_point->second.vx += knights_point->step.vx;
                knights_point->second.vy += knights_point->step.vy;
                knights_point->second.vz += knights_point->step.vz;
                knights_point->distance += knights_point->distanceStep;
                wide->vx = knights_other_point->place.vx - knights_point->second.vx;
                wide->vy = knights_other_point->place.vy - knights_point->second.vy;
                wide->vz = knights_other_point->place.vz - knights_point->second.vz;
                VectorNormalS(wide, way);
                knights_point->place.vx = knights_other_point->place.vx - (way->vx * knights_point->distance >> 12);
                knights_point->place.vy = knights_other_point->place.vy - (way->vy * knights_point->distance >> 12);
                knights_point->place.vz = knights_other_point->place.vz - (way->vz * knights_point->distance >> 12);
                break;
            case MOVE_SOFTLY:
                knights_point->distance += knights_point->distanceStep;
                part = EaseKnightsShare(knights_point->distance, knights_point->curve);
                knights_point->place.vx = knights_point->second.vx + (knights_point->step.vx * part >> 12);
                knights_point->place.vy = knights_point->second.vy + (knights_point->step.vy * part >> 12);
                knights_point->place.vz = knights_point->second.vz + (knights_point->step.vz * part >> 12);
                break;
            case SWING_LEFT:
                knights_point->distance += knights_point->distanceStep;
                part = knights_point->distance;
                side = rsin(EaseKnightsShare(part, knights_point->curve) / 2);
                side = side * knights_point->swing >> 12;
                part = EaseKnightsShare(part, knights_point->curve);
                knights_point->place.vx = knights_point->second.vx + (knights_point->step.vx * part >> 12) - (knights_point->step.vz * side >> 12);
                knights_point->place.vy = knights_point->second.vy + (knights_point->step.vy * part >> 12);
                knights_point->place.vz = knights_point->second.vz + (knights_point->step.vz * part >> 12) + (knights_point->step.vx * side >> 12);
                break;
            case SWING_RIGHT:
                knights_point->distance += knights_point->distanceStep;
                part = knights_point->distance;
                side = rsin(EaseKnightsShare(part, -knights_point->curve) / 2);
                side = side * knights_point->swing >> 12;
                part = EaseKnightsShare(part, knights_point->curve);
                knights_point->place.vx = knights_point->second.vx + (knights_point->step.vx * part >> 12) - (knights_point->step.vz * side >> 12);
                knights_point->place.vy = knights_point->second.vy + (knights_point->step.vy * part >> 12);
                knights_point->place.vz = knights_point->second.vz + (knights_point->step.vz * part >> 12) + (knights_point->step.vx * side >> 12);
            }
            knights_point->framesLeft--;
            knights_point = &knights_aim;
            knights_other_point = &knights_eye;
        }
    }
    if (task->parentMatrix) {
        if (knights_eye.mode != LEAVE_ALONE) {
            SetRotMatrix(task->parentMatrix);
            SetTransMatrix(task->parentMatrix);
            if (knights_eye.knight == -1) {
                RotTrans(&knights_eye.place, wide, &flag);
                camera_eye.vx = wide->vx;
                camera_eye.vy = wide->vy;
                camera_eye.vz = wide->vz;
            } else {
                GetKnightsCameraAnchor(knights_eye.knight, knights_eye.bone, task->parentMatrix, way);
                way->vx += knights_eye.place.vx;
                way->vy += knights_eye.place.vy;
                way->vz += knights_eye.place.vz;
                SetRotMatrix(task->parentMatrix);
                SetTransMatrix(task->parentMatrix);
                RotTrans(way, wide, &flag);
                camera_eye.vx = wide->vx;
                camera_eye.vy = wide->vy;
                camera_eye.vz = wide->vz;
            }
        }
        if (knights_aim.mode != LEAVE_ALONE) {
            if (knights_aim.knight == -1) {
                RotTrans(&knights_aim.place, wide, &flag);
                camera_target.vx = wide->vx;
                camera_target.vy = wide->vy;
                camera_target.vz = wide->vz;
            } else {
                GetKnightsCameraAnchor(knights_aim.knight, knights_aim.bone, task->parentMatrix, way);
                way->vx += knights_aim.place.vx;
                way->vy += knights_aim.place.vy;
                way->vz += knights_aim.place.vz;
                SetRotMatrix(task->parentMatrix);
                SetTransMatrix(task->parentMatrix);
                RotTrans(way, wide, &flag);
                camera_target.vx = wide->vx;
                camera_target.vy = wide->vy;
                camera_target.vz = wide->vz;
            }
        }
    } else {
        if (knights_eye.mode != LEAVE_ALONE) {
            camera_eye = knights_eye.place;
        }
        if (knights_aim.mode != LEAVE_ALONE) {
            camera_target = knights_aim.place;
        }
    }
}

/*
 * @routine m_knights 801B3154 StartKnightsCamera
 * WHAT IT DOES: Starts the task that runs the camera script.
 * HOW: Takes the last place among the effect tasks, whether it is free or not, and gives it what the script needs.
 * Entry: the script, the matrix its places are measured in, a number that is kept but not read. Exit: nothing.
 */
void StartKnightsCamera(s16 *script, MATRIX *parentMatrix, s32 variant)
{
    last_effect_task_routine = RunKnightsCamera;
    last_effect_task_state = 0;
    last_effect_task_script = script;
    last_effect_task_matrix = parentMatrix;
    last_effect_task_variant = variant;
    effect_task_count++;
}
