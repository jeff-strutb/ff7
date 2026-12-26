/* The camera of Odin's lance: a task that reads a script of small numbers. */
#include "lance.h"

/* The mode of a camera point: what it does until its frames are used up. */
#define STAY 0
#define SET_PLACE 1
#define MOVE_STRAIGHT 2
#define KEEP_DISTANCE 3
#define SPEED_UP 4
#define MOVE_SOFTLY 5
#define SET_ACTOR 6
#define CLEAR_ACTOR 7
#define LEAVE_ALONE 8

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
    s16 curve;                  /* 28: how soft a soft move is, see EaseOdinLanceMove */
    s16 unk2A;                  /* 2A */
} CameraPoint;

extern CameraPoint odin_lance_camera_eye;
extern CameraPoint odin_lance_camera_aim;
extern CameraPoint *odin_lance_camera_point;
extern CameraPoint *odin_lance_camera_other_point;

/*
 * @routine m_odin1 801B1758 RunOdinLanceCamera
 * WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at.
 * HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the point looked at and sets its
 *      mode, its frames and what the mode needs. Then both points make one step: straight, with a growing speed, along a curve the script names, or
 *      at a changing distance from the other point. The places go out through the parent matrix and may be added to an actor's place or bone. Without
 *      a parent matrix they go out as they are. While the battle is paused nothing goes out. An unknown command ends the task at once. 256 bytes of
 *      its stack are never used.
 * Entry: nothing; the running task holds the script. Exit: the camera's two places.
 */
void RunOdinLanceCamera(void)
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
            odin_lance_camera_eye.actor = -1;
            odin_lance_camera_aim.actor = -1;
            odin_lance_camera_eye.framesLeft = 0;
            odin_lance_camera_aim.framesLeft = 0;
            task->frame = 1;
        }
        while (!odin_lance_camera_eye.framesLeft || !odin_lance_camera_aim.framesLeft) {
            command = *task->script++;
            if (command & OF_EYE) {
                odin_lance_camera_point = &odin_lance_camera_eye;
                odin_lance_camera_other_point = &odin_lance_camera_aim;
            } else {
                odin_lance_camera_point = &odin_lance_camera_aim;
                odin_lance_camera_other_point = &odin_lance_camera_eye;
            }
            odin_lance_camera_point->mode = command & ~OF_EITHER;
            switch (odin_lance_camera_point->mode) {
            case SET_PLACE:
                odin_lance_camera_point->place.vx = *task->script++;
                odin_lance_camera_point->place.vy = *task->script++;
                odin_lance_camera_point->place.vz = *task->script++;
                break;
            case MOVE_STRAIGHT:
                odin_lance_camera_point->framesLeft = ReadOdinLanceCameraFrames(&task->script);
                odin_lance_camera_point->step.vx = (*task->script++ - odin_lance_camera_point->place.vx) / odin_lance_camera_point->framesLeft;
                odin_lance_camera_point->step.vy = (*task->script++ - odin_lance_camera_point->place.vy) / odin_lance_camera_point->framesLeft;
                odin_lance_camera_point->step.vz = (*task->script++ - odin_lance_camera_point->place.vz) / odin_lance_camera_point->framesLeft;
                break;
            case KEEP_DISTANCE:
                way->vx = odin_lance_camera_other_point->place.vx - odin_lance_camera_point->place.vx;
                way->vy = odin_lance_camera_other_point->place.vy - odin_lance_camera_point->place.vy;
                way->vz = odin_lance_camera_other_point->place.vz - odin_lance_camera_point->place.vz;
                odin_lance_camera_point->distance = SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz);
                odin_lance_camera_point->second = odin_lance_camera_point->place;
                odin_lance_camera_point->framesLeft = ReadOdinLanceCameraFrames(&task->script);
                way->vx = *task->script++;
                way->vy = *task->script++;
                way->vz = *task->script++;
                odin_lance_camera_point->step.vx = (way->vx - odin_lance_camera_point->place.vx) / odin_lance_camera_point->framesLeft;
                odin_lance_camera_point->step.vy = (way->vy - odin_lance_camera_point->place.vy) / odin_lance_camera_point->framesLeft;
                odin_lance_camera_point->step.vz = (way->vz - odin_lance_camera_point->place.vz) / odin_lance_camera_point->framesLeft;
                switch (odin_lance_camera_other_point->mode) {
                case MOVE_STRAIGHT:
                    place->vx = odin_lance_camera_other_point->place.vx + odin_lance_camera_other_point->step.vx * odin_lance_camera_other_point->framesLeft;
                    place->vy = odin_lance_camera_other_point->place.vy + odin_lance_camera_other_point->step.vy * odin_lance_camera_other_point->framesLeft;
                    place->vz = odin_lance_camera_other_point->place.vz + odin_lance_camera_other_point->step.vz * odin_lance_camera_other_point->framesLeft;
                    break;
                default:
                    place->vx = odin_lance_camera_other_point->place.vx;
                    place->vy = odin_lance_camera_other_point->place.vy;
                    place->vz = odin_lance_camera_other_point->place.vz;
                }
                way->vx -= place->vx;
                way->vy -= place->vy;
                way->vz -= place->vz;
                odin_lance_camera_point->distanceStep = (SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz) - odin_lance_camera_point->distance) / odin_lance_camera_point->framesLeft;
                break;
            case SPEED_UP:
                odin_lance_camera_point->framesLeft = ReadOdinLanceCameraFrames(&task->script);
                way->vx = *task->script++ - odin_lance_camera_point->place.vx;
                way->vy = *task->script++ - odin_lance_camera_point->place.vy;
                way->vz = *task->script++ - odin_lance_camera_point->place.vz;
                odin_lance_camera_point->second.vx = (way->vx - odin_lance_camera_point->step.vx * odin_lance_camera_point->framesLeft) * 2 / (odin_lance_camera_point->framesLeft * odin_lance_camera_point->framesLeft);
                odin_lance_camera_point->second.vy = (way->vy - odin_lance_camera_point->step.vy * odin_lance_camera_point->framesLeft) * 2 / (odin_lance_camera_point->framesLeft * odin_lance_camera_point->framesLeft);
                odin_lance_camera_point->second.vz = (way->vz - odin_lance_camera_point->step.vz * odin_lance_camera_point->framesLeft) * 2 / (odin_lance_camera_point->framesLeft * odin_lance_camera_point->framesLeft);
                break;
            case MOVE_SOFTLY:
                odin_lance_camera_point->framesLeft = ReadOdinLanceCameraFrames(&task->script);
                odin_lance_camera_point->curve = *task->script++;
                odin_lance_camera_point->distance = 0;
                odin_lance_camera_point->distanceStep = 0x1000 / odin_lance_camera_point->framesLeft;
                odin_lance_camera_point->second.vx = odin_lance_camera_point->place.vx;
                odin_lance_camera_point->second.vy = odin_lance_camera_point->place.vy;
                odin_lance_camera_point->second.vz = odin_lance_camera_point->place.vz;
                odin_lance_camera_point->step.vx = *task->script++ - odin_lance_camera_point->place.vx;
                odin_lance_camera_point->step.vy = *task->script++ - odin_lance_camera_point->place.vy;
                odin_lance_camera_point->step.vz = *task->script++ - odin_lance_camera_point->place.vz;
                break;
            case SET_ACTOR:
                if (!(odin_lance_camera_point->actor = *task->script++)) {
                    odin_lance_camera_point->actor = task->actor;
                }
                odin_lance_camera_point->bone = *task->script++;
                break;
            case CLEAR_ACTOR:
                odin_lance_camera_point->actor = -1;
                break;
            case STAY:
            case LEAVE_ALONE:
                odin_lance_camera_point->framesLeft = ReadOdinLanceCameraFrames(&task->script);
                break;
            default:
                task->state = -1;
                return;
            }
        }
        odin_lance_camera_point = &odin_lance_camera_eye;
        odin_lance_camera_other_point = &odin_lance_camera_aim;
        for (i = 0; i < 2; i++) {
            switch (odin_lance_camera_point->mode) {
            case STAY:
                break;
            case SPEED_UP:
                odin_lance_camera_point->step.vx += odin_lance_camera_point->second.vx;
                odin_lance_camera_point->step.vy += odin_lance_camera_point->second.vy;
                odin_lance_camera_point->step.vz += odin_lance_camera_point->second.vz;
            case MOVE_STRAIGHT:
                odin_lance_camera_point->place.vx += odin_lance_camera_point->step.vx;
                odin_lance_camera_point->place.vy += odin_lance_camera_point->step.vy;
                odin_lance_camera_point->place.vz += odin_lance_camera_point->step.vz;
                break;
            case KEEP_DISTANCE:
                odin_lance_camera_point->second.vx += odin_lance_camera_point->step.vx;
                odin_lance_camera_point->second.vy += odin_lance_camera_point->step.vy;
                odin_lance_camera_point->second.vz += odin_lance_camera_point->step.vz;
                odin_lance_camera_point->distance += odin_lance_camera_point->distanceStep;
                wide->vx = odin_lance_camera_other_point->place.vx - odin_lance_camera_point->second.vx;
                wide->vy = odin_lance_camera_other_point->place.vy - odin_lance_camera_point->second.vy;
                wide->vz = odin_lance_camera_other_point->place.vz - odin_lance_camera_point->second.vz;
                VectorNormalS(wide, way);
                odin_lance_camera_point->place.vx = odin_lance_camera_other_point->place.vx - (way->vx * odin_lance_camera_point->distance >> 12);
                odin_lance_camera_point->place.vy = odin_lance_camera_other_point->place.vy - (way->vy * odin_lance_camera_point->distance >> 12);
                odin_lance_camera_point->place.vz = odin_lance_camera_other_point->place.vz - (way->vz * odin_lance_camera_point->distance >> 12);
                break;
            case MOVE_SOFTLY:
                odin_lance_camera_point->distance += odin_lance_camera_point->distanceStep;
                part = odin_lance_camera_point->distance;
                part = EaseOdinLanceMove(part, odin_lance_camera_point->curve);
                odin_lance_camera_point->place.vx = odin_lance_camera_point->second.vx + (odin_lance_camera_point->step.vx * part >> 12);
                odin_lance_camera_point->place.vy = odin_lance_camera_point->second.vy + (odin_lance_camera_point->step.vy * part >> 12);
                odin_lance_camera_point->place.vz = odin_lance_camera_point->second.vz + (odin_lance_camera_point->step.vz * part >> 12);
            }
            odin_lance_camera_point->framesLeft--;
            odin_lance_camera_point = &odin_lance_camera_aim;
            odin_lance_camera_other_point = &odin_lance_camera_eye;
        }
    }
    if (!battle_paused) {
        if (task->parentMatrix) {
            if (odin_lance_camera_eye.mode != LEAVE_ALONE) {
                SetRotMatrix(task->parentMatrix);
                SetTransMatrix(task->parentMatrix);
                if (odin_lance_camera_eye.actor == -1) {
                    RotTrans(&odin_lance_camera_eye.place, wide, &flag);
                    camera_eye.vx = wide->vx;
                    camera_eye.vy = wide->vy;
                    camera_eye.vz = wide->vz;
                } else {
                    ApplyRotMatrix(&odin_lance_camera_eye.place, wide);
                    if (odin_lance_camera_eye.bone != -1) {
                        GetActorBonePosition(odin_lance_camera_eye.actor, odin_lance_camera_eye.bone, way);
                    } else {
                        way->vx = battleModels[odin_lance_camera_eye.actor].x;
                        way->vy = battleModels[odin_lance_camera_eye.actor].y;
                        way->vz = battleModels[odin_lance_camera_eye.actor].z;
                    }
                    camera_eye.vx = wide->vx + way->vx;
                    camera_eye.vy = wide->vy + way->vy;
                    camera_eye.vz = wide->vz + way->vz;
                    SetRotMatrix(task->parentMatrix);
                    SetTransMatrix(task->parentMatrix);
                }
            }
            if (odin_lance_camera_aim.mode != LEAVE_ALONE) {
                if (odin_lance_camera_aim.actor == -1) {
                    RotTrans(&odin_lance_camera_aim.place, wide, &flag);
                    camera_target.vx = wide->vx;
                    camera_target.vy = wide->vy;
                    camera_target.vz = wide->vz;
                } else {
                    ApplyRotMatrix(&odin_lance_camera_aim.place, wide);
                    if (odin_lance_camera_aim.bone != -1) {
                        GetActorBonePosition(odin_lance_camera_aim.actor, odin_lance_camera_aim.bone, way);
                    } else {
                        way->vx = battleModels[odin_lance_camera_aim.actor].x;
                        way->vy = battleModels[odin_lance_camera_aim.actor].y;
                        way->vz = battleModels[odin_lance_camera_aim.actor].z;
                    }
                    camera_target.vx = wide->vx + way->vx;
                    camera_target.vy = wide->vy + way->vy;
                    camera_target.vz = wide->vz + way->vz;
                }
            }
        } else {
            if (odin_lance_camera_eye.mode != LEAVE_ALONE) {
                camera_eye = odin_lance_camera_eye.place;
            }
            if (odin_lance_camera_aim.mode != LEAVE_ALONE) {
                camera_target = odin_lance_camera_aim.place;
            }
        }
    }
}
