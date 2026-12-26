/* The camera of the summon Ifrit: a task that reads a script of small numbers. */
#include "ifrit.h"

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

extern CameraPoint ifrit_camera_eye;
extern CameraPoint ifrit_camera_target;
extern CameraPoint *ifrit_camera_point;
extern CameraPoint *ifrit_camera_other_point;
extern s16 battleViewDistance;
extern s32 VectorNormalS(VECTOR *v, SVECTOR *unit);
extern s32 ReadIfritCameraLength(s16 **script);
extern s32 EaseIfritCamera(s32 part, s32 softness);

/*
 * @routine m_ifleet 801B00A4 EaseIfritCamera
 * WHAT IT DOES: Bends an even move so that it ends softly, or begins softly when the amount is below zero.
 * HOW: The upper bits of the amount tell how often the part goes through a sine. Its low eight bits then mix the result with the part as it came.
 * Entry: the part done, 0x1000 for all; the amount. Exit: the part to use.
 */
s32 EaseIfritCamera(s32 part, s32 amount)
{
    s32 even;
    s32 n;
    s32 i;

    even = part;
    if (amount > 0) {
        n = amount >> 8;
        for (i = 0; i < n; i++) {
            part = rsin(part / 4);
        }
    } else {
        amount = -amount;
        n = amount >> 8;
        part = 0x1000 - part;
        for (i = 0; i < n; i++) {
            part = rsin(part / 4);
        }
        part = 0x1000 - part;
    }
    n = (amount & 0xFF) + 1;
    part = part * n + even * (256 - n) >> 8;
    return part;
}

/*
 * @routine m_ifleet 801B0194 RunIfritCameraScript
 * WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at.
 * HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the
 *      point looked at and sets its mode, its frames and what the mode needs. Then both points make one step: straight,
 *      with a growing speed, softly, or at a changing distance from the other point. The places go out through the parent
 *      matrix and may be added to an actor's place or bone. Without a parent matrix they go out as they are. A script may
 *      also set how far away the screen is. An unknown command ends the task at once. 256 bytes of its stack are never used.
 * Entry: nothing; the running task holds the script. Exit: the camera's two places.
 */
void RunIfritCameraScript(void)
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
            ifrit_camera_eye.actor = -1;
            ifrit_camera_target.actor = -1;
            ifrit_camera_eye.framesLeft = 0;
            ifrit_camera_target.framesLeft = 0;
            task->frame = 1;
        }
        while (!ifrit_camera_eye.framesLeft || !ifrit_camera_target.framesLeft) {
            command = *task->script++;
            if (command & OF_EYE) {
                ifrit_camera_point = &ifrit_camera_eye;
                ifrit_camera_other_point = &ifrit_camera_target;
            } else {
                ifrit_camera_point = &ifrit_camera_target;
                ifrit_camera_other_point = &ifrit_camera_eye;
            }
            ifrit_camera_point->mode = command & ~OF_EITHER;
            switch (ifrit_camera_point->mode) {
            case SET_PLACE:
                ifrit_camera_point->place.vx = *task->script++;
                ifrit_camera_point->place.vy = *task->script++;
                ifrit_camera_point->place.vz = *task->script++;
                break;
            case MOVE_STRAIGHT:
                ifrit_camera_point->framesLeft = ReadIfritCameraLength(&task->script);
                ifrit_camera_point->step.vx = (*task->script++ - ifrit_camera_point->place.vx) / ifrit_camera_point->framesLeft;
                ifrit_camera_point->step.vy = (*task->script++ - ifrit_camera_point->place.vy) / ifrit_camera_point->framesLeft;
                ifrit_camera_point->step.vz = (*task->script++ - ifrit_camera_point->place.vz) / ifrit_camera_point->framesLeft;
                break;
            case KEEP_DISTANCE:
                way->vx = ifrit_camera_other_point->place.vx - ifrit_camera_point->place.vx;
                way->vy = ifrit_camera_other_point->place.vy - ifrit_camera_point->place.vy;
                way->vz = ifrit_camera_other_point->place.vz - ifrit_camera_point->place.vz;
                ifrit_camera_point->distance = SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz);
                ifrit_camera_point->second = ifrit_camera_point->place;
                ifrit_camera_point->framesLeft = ReadIfritCameraLength(&task->script);
                way->vx = *task->script++;
                way->vy = *task->script++;
                way->vz = *task->script++;
                ifrit_camera_point->step.vx = (way->vx - ifrit_camera_point->place.vx) / ifrit_camera_point->framesLeft;
                ifrit_camera_point->step.vy = (way->vy - ifrit_camera_point->place.vy) / ifrit_camera_point->framesLeft;
                ifrit_camera_point->step.vz = (way->vz - ifrit_camera_point->place.vz) / ifrit_camera_point->framesLeft;
                switch (ifrit_camera_other_point->mode) {
                case MOVE_STRAIGHT:
                    place->vx = ifrit_camera_other_point->place.vx + ifrit_camera_other_point->step.vx * ifrit_camera_other_point->framesLeft;
                    place->vy = ifrit_camera_other_point->place.vy + ifrit_camera_other_point->step.vy * ifrit_camera_other_point->framesLeft;
                    place->vz = ifrit_camera_other_point->place.vz + ifrit_camera_other_point->step.vz * ifrit_camera_other_point->framesLeft;
                    break;
                default:
                    place->vx = ifrit_camera_other_point->place.vx;
                    place->vy = ifrit_camera_other_point->place.vy;
                    place->vz = ifrit_camera_other_point->place.vz;
                }
                way->vx -= place->vx;
                way->vy -= place->vy;
                way->vz -= place->vz;
                ifrit_camera_point->distanceStep = (SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz) - ifrit_camera_point->distance) / ifrit_camera_point->framesLeft;
                break;
            case SPEED_UP:
                ifrit_camera_point->framesLeft = ReadIfritCameraLength(&task->script);
                way->vx = *task->script++ - ifrit_camera_point->place.vx;
                way->vy = *task->script++ - ifrit_camera_point->place.vy;
                way->vz = *task->script++ - ifrit_camera_point->place.vz;
                ifrit_camera_point->second.vx = (way->vx - ifrit_camera_point->step.vx * ifrit_camera_point->framesLeft) * 2 / (ifrit_camera_point->framesLeft * ifrit_camera_point->framesLeft);
                ifrit_camera_point->second.vy = (way->vy - ifrit_camera_point->step.vy * ifrit_camera_point->framesLeft) * 2 / (ifrit_camera_point->framesLeft * ifrit_camera_point->framesLeft);
                ifrit_camera_point->second.vz = (way->vz - ifrit_camera_point->step.vz * ifrit_camera_point->framesLeft) * 2 / (ifrit_camera_point->framesLeft * ifrit_camera_point->framesLeft);
                break;
            case MOVE_SOFTLY:
                ifrit_camera_point->framesLeft = ReadIfritCameraLength(&task->script);
                ifrit_camera_point->softness = *task->script++;
                ifrit_camera_point->distance = 0;
                ifrit_camera_point->distanceStep = 0x1000 / ifrit_camera_point->framesLeft;
                ifrit_camera_point->second.vx = ifrit_camera_point->place.vx;
                ifrit_camera_point->second.vy = ifrit_camera_point->place.vy;
                ifrit_camera_point->second.vz = ifrit_camera_point->place.vz;
                ifrit_camera_point->step.vx = *task->script++ - ifrit_camera_point->place.vx;
                ifrit_camera_point->step.vy = *task->script++ - ifrit_camera_point->place.vy;
                ifrit_camera_point->step.vz = *task->script++ - ifrit_camera_point->place.vz;
                break;
            case SET_ACTOR:
                if (!(ifrit_camera_point->actor = *task->script++)) {
                    ifrit_camera_point->actor = task->actor;
                }
                ifrit_camera_point->bone = *task->script++;
                break;
            case CLEAR_ACTOR:
                ifrit_camera_point->actor = -1;
                break;
            case STAY:
            case LEAVE_ALONE:
                ifrit_camera_point->framesLeft = ReadIfritCameraLength(&task->script);
                break;
            case SET_VIEW_DISTANCE:
                battleViewDistance = *task->script++;
                break;
            default:
                task->state = -1;
                return;
            }
        }
        ifrit_camera_point = &ifrit_camera_eye;
        ifrit_camera_other_point = &ifrit_camera_target;
        for (i = 0; i < 2; i++) {
            switch (ifrit_camera_point->mode) {
            case STAY:
                break;
            case SPEED_UP:
                ifrit_camera_point->step.vx += ifrit_camera_point->second.vx;
                ifrit_camera_point->step.vy += ifrit_camera_point->second.vy;
                ifrit_camera_point->step.vz += ifrit_camera_point->second.vz;
            case MOVE_STRAIGHT:
                ifrit_camera_point->place.vx += ifrit_camera_point->step.vx;
                ifrit_camera_point->place.vy += ifrit_camera_point->step.vy;
                ifrit_camera_point->place.vz += ifrit_camera_point->step.vz;
                break;
            case KEEP_DISTANCE:
                ifrit_camera_point->second.vx += ifrit_camera_point->step.vx;
                ifrit_camera_point->second.vy += ifrit_camera_point->step.vy;
                ifrit_camera_point->second.vz += ifrit_camera_point->step.vz;
                ifrit_camera_point->distance += ifrit_camera_point->distanceStep;
                wide->vx = ifrit_camera_other_point->place.vx - ifrit_camera_point->second.vx;
                wide->vy = ifrit_camera_other_point->place.vy - ifrit_camera_point->second.vy;
                wide->vz = ifrit_camera_other_point->place.vz - ifrit_camera_point->second.vz;
                VectorNormalS(wide, way);
                ifrit_camera_point->place.vx = ifrit_camera_other_point->place.vx - (way->vx * ifrit_camera_point->distance >> 12);
                ifrit_camera_point->place.vy = ifrit_camera_other_point->place.vy - (way->vy * ifrit_camera_point->distance >> 12);
                ifrit_camera_point->place.vz = ifrit_camera_other_point->place.vz - (way->vz * ifrit_camera_point->distance >> 12);
                break;
            case MOVE_SOFTLY:
                ifrit_camera_point->distance += ifrit_camera_point->distanceStep;
                part = EaseIfritCamera(ifrit_camera_point->distance, ifrit_camera_point->softness);
                ifrit_camera_point->place.vx = ifrit_camera_point->second.vx + (ifrit_camera_point->step.vx * part >> 12);
                ifrit_camera_point->place.vy = ifrit_camera_point->second.vy + (ifrit_camera_point->step.vy * part >> 12);
                ifrit_camera_point->place.vz = ifrit_camera_point->second.vz + (ifrit_camera_point->step.vz * part >> 12);
            }
            ifrit_camera_point->framesLeft--;
            ifrit_camera_point = &ifrit_camera_target;
            ifrit_camera_other_point = &ifrit_camera_eye;
        }
    }
    if (task->parentMatrix) {
        if (ifrit_camera_eye.mode != LEAVE_ALONE) {
            SetRotMatrix(task->parentMatrix);
            SetTransMatrix(task->parentMatrix);
            if (ifrit_camera_eye.actor == -1) {
                RotTrans(&ifrit_camera_eye.place, wide, &flag);
                camera_eye.vx = wide->vx;
                camera_eye.vy = wide->vy;
                camera_eye.vz = wide->vz;
            } else {
                ApplyRotMatrix(&ifrit_camera_eye.place, wide);
                if (ifrit_camera_eye.bone != -1) {
                    GetActorBonePosition(ifrit_camera_eye.actor, ifrit_camera_eye.bone, way);
                } else {
                    way->vx = battleModels[ifrit_camera_eye.actor].x;
                    way->vy = battleModels[ifrit_camera_eye.actor].y;
                    way->vz = battleModels[ifrit_camera_eye.actor].z;
                }
                camera_eye.vx = wide->vx + way->vx;
                camera_eye.vy = wide->vy + way->vy;
                camera_eye.vz = wide->vz + way->vz;
                SetRotMatrix(task->parentMatrix);
                SetTransMatrix(task->parentMatrix);
            }
        }
        if (ifrit_camera_target.mode != LEAVE_ALONE) {
            if (ifrit_camera_target.actor == -1) {
                RotTrans(&ifrit_camera_target.place, wide, &flag);
                camera_target.vx = wide->vx;
                camera_target.vy = wide->vy;
                camera_target.vz = wide->vz;
            } else {
                ApplyRotMatrix(&ifrit_camera_target.place, wide);
                if (ifrit_camera_target.bone != -1) {
                    GetActorBonePosition(ifrit_camera_target.actor, ifrit_camera_target.bone, way);
                } else {
                    way->vx = battleModels[ifrit_camera_target.actor].x;
                    way->vy = battleModels[ifrit_camera_target.actor].y;
                    way->vz = battleModels[ifrit_camera_target.actor].z;
                }
                camera_target.vx = wide->vx + way->vx;
                camera_target.vy = wide->vy + way->vy;
                camera_target.vz = wide->vz + way->vz;
            }
        }
    } else {
        if (ifrit_camera_eye.mode != LEAVE_ALONE) {
            camera_eye = ifrit_camera_eye.place;
        }
        if (ifrit_camera_target.mode != LEAVE_ALONE) {
            camera_target = ifrit_camera_target.place;
        }
    }
}
