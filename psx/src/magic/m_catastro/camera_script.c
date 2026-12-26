/* The camera of Catastrophe: a task that reads a script of small numbers. */
#include "../effect_more.h"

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

extern CameraPoint catastrophe_camera_eye;
extern CameraPoint catastrophe_camera_look_at;
extern CameraPoint *catastrophe_camera_point;
extern CameraPoint *catastrophe_camera_other_point;
extern s16 battleViewDistance;
extern s32 VectorNormalS(VECTOR *v, SVECTOR *unit);
extern void RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);
extern void ApplyRotMatrix(SVECTOR *v, VECTOR *result);
extern s32 ReadCatastropheFrames(s16 **script);

/*
 * @routine m_catastro 801B0B7C EaseCatastropheMove
 * WHAT IT DOES: Bends an even move so that it ends softly, or begins softly when the amount is below zero.
 * HOW: The upper bits of the amount tell how often the part goes through a sine. Its low eight bits then mix the result with the part as it came.
 * Entry: the part done, 0x1000 for all; the amount. Exit: the part to use.
 */
s32 EaseCatastropheMove(s32 part, s32 amount)
{
    s32 even;
    s32 n;
    s32 i;

    even = part;
    n = amount >> 8;
    if (n > 0) {
        for (i = 0; i < n; i++) {
            part = rsin(part / 4);
        }
    } else {
        part = 0x1000 - part;
        for (i = 0; i < -n; i++) {
            part = rsin(part / 4);
        }
        part = 0x1000 - part;
    }
    n = amount & 0xFF;
    part = part * n + even * (256 - n) >> 8;
    return part;
}

/*
 * @routine m_catastro 801B0C68 RunCatastropheCamera
 * WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at.
 * HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the
 *      point looked at and sets its mode, its frames and what the mode needs. Then both points make one step: straight,
 *      with a growing speed, softly, or at a changing distance from the other point. The places go out through the parent
 *      matrix and may be added to an actor's place or bone. Without a parent matrix they go out as they are. A script may
 *      also set how far away the screen is. An unknown command ends the task at once. 256 bytes of its stack are never used.
 * Entry: nothing; the running task holds the script. Exit: the camera's two places.
 */
void RunCatastropheCamera(void)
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
            catastrophe_camera_eye.actor = -1;
            catastrophe_camera_look_at.actor = -1;
            catastrophe_camera_eye.framesLeft = 0;
            catastrophe_camera_look_at.framesLeft = 0;
            task->frame = 1;
        }
        while (!catastrophe_camera_eye.framesLeft || !catastrophe_camera_look_at.framesLeft) {
            command = *task->script++;
            if (command & OF_EYE) {
                catastrophe_camera_point = &catastrophe_camera_eye;
                catastrophe_camera_other_point = &catastrophe_camera_look_at;
            } else {
                catastrophe_camera_point = &catastrophe_camera_look_at;
                catastrophe_camera_other_point = &catastrophe_camera_eye;
            }
            catastrophe_camera_point->mode = command & ~OF_EITHER;
            switch (catastrophe_camera_point->mode) {
            case SET_PLACE:
                catastrophe_camera_point->place.vx = *task->script++;
                catastrophe_camera_point->place.vy = *task->script++;
                catastrophe_camera_point->place.vz = *task->script++;
                break;
            case MOVE_STRAIGHT:
                catastrophe_camera_point->framesLeft = ReadCatastropheFrames(&task->script);
                catastrophe_camera_point->step.vx = (*task->script++ - catastrophe_camera_point->place.vx) / catastrophe_camera_point->framesLeft;
                catastrophe_camera_point->step.vy = (*task->script++ - catastrophe_camera_point->place.vy) / catastrophe_camera_point->framesLeft;
                catastrophe_camera_point->step.vz = (*task->script++ - catastrophe_camera_point->place.vz) / catastrophe_camera_point->framesLeft;
                break;
            case KEEP_DISTANCE:
                way->vx = catastrophe_camera_other_point->place.vx - catastrophe_camera_point->place.vx;
                way->vy = catastrophe_camera_other_point->place.vy - catastrophe_camera_point->place.vy;
                way->vz = catastrophe_camera_other_point->place.vz - catastrophe_camera_point->place.vz;
                catastrophe_camera_point->distance = SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz);
                catastrophe_camera_point->second = catastrophe_camera_point->place;
                catastrophe_camera_point->framesLeft = ReadCatastropheFrames(&task->script);
                way->vx = *task->script++;
                way->vy = *task->script++;
                way->vz = *task->script++;
                catastrophe_camera_point->step.vx = (way->vx - catastrophe_camera_point->place.vx) / catastrophe_camera_point->framesLeft;
                catastrophe_camera_point->step.vy = (way->vy - catastrophe_camera_point->place.vy) / catastrophe_camera_point->framesLeft;
                catastrophe_camera_point->step.vz = (way->vz - catastrophe_camera_point->place.vz) / catastrophe_camera_point->framesLeft;
                switch (catastrophe_camera_other_point->mode) {
                case MOVE_STRAIGHT:
                    place->vx = catastrophe_camera_other_point->place.vx + catastrophe_camera_other_point->step.vx * catastrophe_camera_other_point->framesLeft;
                    place->vy = catastrophe_camera_other_point->place.vy + catastrophe_camera_other_point->step.vy * catastrophe_camera_other_point->framesLeft;
                    place->vz = catastrophe_camera_other_point->place.vz + catastrophe_camera_other_point->step.vz * catastrophe_camera_other_point->framesLeft;
                    break;
                default:
                    place->vx = catastrophe_camera_other_point->place.vx;
                    place->vy = catastrophe_camera_other_point->place.vy;
                    place->vz = catastrophe_camera_other_point->place.vz;
                }
                way->vx -= place->vx;
                way->vy -= place->vy;
                way->vz -= place->vz;
                catastrophe_camera_point->distanceStep = (SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz) - catastrophe_camera_point->distance) / catastrophe_camera_point->framesLeft;
                break;
            case SPEED_UP:
                catastrophe_camera_point->framesLeft = ReadCatastropheFrames(&task->script);
                way->vx = *task->script++ - catastrophe_camera_point->place.vx;
                way->vy = *task->script++ - catastrophe_camera_point->place.vy;
                way->vz = *task->script++ - catastrophe_camera_point->place.vz;
                catastrophe_camera_point->second.vx = (way->vx - catastrophe_camera_point->step.vx * catastrophe_camera_point->framesLeft) * 2 / (catastrophe_camera_point->framesLeft * catastrophe_camera_point->framesLeft);
                catastrophe_camera_point->second.vy = (way->vy - catastrophe_camera_point->step.vy * catastrophe_camera_point->framesLeft) * 2 / (catastrophe_camera_point->framesLeft * catastrophe_camera_point->framesLeft);
                catastrophe_camera_point->second.vz = (way->vz - catastrophe_camera_point->step.vz * catastrophe_camera_point->framesLeft) * 2 / (catastrophe_camera_point->framesLeft * catastrophe_camera_point->framesLeft);
                break;
            case MOVE_SOFTLY:
                catastrophe_camera_point->framesLeft = ReadCatastropheFrames(&task->script);
                catastrophe_camera_point->softness = *task->script++;
                catastrophe_camera_point->distance = 0;
                catastrophe_camera_point->distanceStep = 0x1000 / catastrophe_camera_point->framesLeft;
                catastrophe_camera_point->second.vx = catastrophe_camera_point->place.vx;
                catastrophe_camera_point->second.vy = catastrophe_camera_point->place.vy;
                catastrophe_camera_point->second.vz = catastrophe_camera_point->place.vz;
                catastrophe_camera_point->step.vx = *task->script++ - catastrophe_camera_point->place.vx;
                catastrophe_camera_point->step.vy = *task->script++ - catastrophe_camera_point->place.vy;
                catastrophe_camera_point->step.vz = *task->script++ - catastrophe_camera_point->place.vz;
                break;
            case SET_ACTOR:
                if (!(catastrophe_camera_point->actor = *task->script++)) {
                    catastrophe_camera_point->actor = task->actor;
                }
                catastrophe_camera_point->bone = *task->script++;
                break;
            case CLEAR_ACTOR:
                catastrophe_camera_point->actor = -1;
                break;
            case STAY:
            case LEAVE_ALONE:
                catastrophe_camera_point->framesLeft = ReadCatastropheFrames(&task->script);
                break;
            case SET_VIEW_DISTANCE:
                battleViewDistance = *task->script++;
                break;
            default:
                task->state = -1;
                return;
            }
        }
        catastrophe_camera_point = &catastrophe_camera_eye;
        catastrophe_camera_other_point = &catastrophe_camera_look_at;
        for (i = 0; i < 2; i++) {
            switch (catastrophe_camera_point->mode) {
            case STAY:
                break;
            case SPEED_UP:
                catastrophe_camera_point->step.vx += catastrophe_camera_point->second.vx;
                catastrophe_camera_point->step.vy += catastrophe_camera_point->second.vy;
                catastrophe_camera_point->step.vz += catastrophe_camera_point->second.vz;
            case MOVE_STRAIGHT:
                catastrophe_camera_point->place.vx += catastrophe_camera_point->step.vx;
                catastrophe_camera_point->place.vy += catastrophe_camera_point->step.vy;
                catastrophe_camera_point->place.vz += catastrophe_camera_point->step.vz;
                break;
            case KEEP_DISTANCE:
                catastrophe_camera_point->second.vx += catastrophe_camera_point->step.vx;
                catastrophe_camera_point->second.vy += catastrophe_camera_point->step.vy;
                catastrophe_camera_point->second.vz += catastrophe_camera_point->step.vz;
                catastrophe_camera_point->distance += catastrophe_camera_point->distanceStep;
                wide->vx = catastrophe_camera_other_point->place.vx - catastrophe_camera_point->second.vx;
                wide->vy = catastrophe_camera_other_point->place.vy - catastrophe_camera_point->second.vy;
                wide->vz = catastrophe_camera_other_point->place.vz - catastrophe_camera_point->second.vz;
                VectorNormalS(wide, way);
                catastrophe_camera_point->place.vx = catastrophe_camera_other_point->place.vx - (way->vx * catastrophe_camera_point->distance >> 12);
                catastrophe_camera_point->place.vy = catastrophe_camera_other_point->place.vy - (way->vy * catastrophe_camera_point->distance >> 12);
                catastrophe_camera_point->place.vz = catastrophe_camera_other_point->place.vz - (way->vz * catastrophe_camera_point->distance >> 12);
                break;
            case MOVE_SOFTLY:
                catastrophe_camera_point->distance += catastrophe_camera_point->distanceStep;
                part = EaseCatastropheMove(catastrophe_camera_point->distance, catastrophe_camera_point->softness);
                catastrophe_camera_point->place.vx = catastrophe_camera_point->second.vx + (catastrophe_camera_point->step.vx * part >> 12);
                catastrophe_camera_point->place.vy = catastrophe_camera_point->second.vy + (catastrophe_camera_point->step.vy * part >> 12);
                catastrophe_camera_point->place.vz = catastrophe_camera_point->second.vz + (catastrophe_camera_point->step.vz * part >> 12);
            }
            catastrophe_camera_point->framesLeft--;
            catastrophe_camera_point = &catastrophe_camera_look_at;
            catastrophe_camera_other_point = &catastrophe_camera_eye;
        }
    }
    if (task->parentMatrix) {
        if (catastrophe_camera_eye.mode != LEAVE_ALONE) {
            SetRotMatrix(task->parentMatrix);
            SetTransMatrix(task->parentMatrix);
            if (catastrophe_camera_eye.actor == -1) {
                RotTrans(&catastrophe_camera_eye.place, wide, &flag);
                camera_eye.vx = wide->vx;
                camera_eye.vy = wide->vy;
                camera_eye.vz = wide->vz;
            } else {
                ApplyRotMatrix(&catastrophe_camera_eye.place, wide);
                if (catastrophe_camera_eye.bone != -1) {
                    GetActorBonePosition(catastrophe_camera_eye.actor, catastrophe_camera_eye.bone, way);
                } else {
                    way->vx = battleModels[catastrophe_camera_eye.actor].x;
                    way->vy = battleModels[catastrophe_camera_eye.actor].y;
                    way->vz = battleModels[catastrophe_camera_eye.actor].z;
                }
                camera_eye.vx = wide->vx + way->vx;
                camera_eye.vy = wide->vy + way->vy;
                camera_eye.vz = wide->vz + way->vz;
                SetRotMatrix(task->parentMatrix);
                SetTransMatrix(task->parentMatrix);
            }
        }
        if (catastrophe_camera_look_at.mode != LEAVE_ALONE) {
            if (catastrophe_camera_look_at.actor == -1) {
                RotTrans(&catastrophe_camera_look_at.place, wide, &flag);
                camera_target.vx = wide->vx;
                camera_target.vy = wide->vy;
                camera_target.vz = wide->vz;
            } else {
                ApplyRotMatrix(&catastrophe_camera_look_at.place, wide);
                if (catastrophe_camera_look_at.bone != -1) {
                    GetActorBonePosition(catastrophe_camera_look_at.actor, catastrophe_camera_look_at.bone, way);
                } else {
                    way->vx = battleModels[catastrophe_camera_look_at.actor].x;
                    way->vy = battleModels[catastrophe_camera_look_at.actor].y;
                    way->vz = battleModels[catastrophe_camera_look_at.actor].z;
                }
                camera_target.vx = wide->vx + way->vx;
                camera_target.vy = wide->vy + way->vy;
                camera_target.vz = wide->vz + way->vz;
            }
        }
    } else {
        if (catastrophe_camera_eye.mode != LEAVE_ALONE) {
            camera_eye = catastrophe_camera_eye.place;
        }
        if (catastrophe_camera_look_at.mode != LEAVE_ALONE) {
            camera_target = catastrophe_camera_look_at.place;
        }
    }
}
