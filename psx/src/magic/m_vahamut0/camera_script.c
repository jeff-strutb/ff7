/* The camera of the summon Bahamut ZERO: a task that reads a script of small numbers. */
#include "bahamut_zero.h"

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
    s16 curve;                  /* 28: how soft a soft move is, see EaseBahamutZeroProgress */
    s16 unk2A;                  /* 2A */
} CameraPoint;

extern s16 battleViewDistance;
extern CameraPoint bahamut_zero_camera_eye;
extern CameraPoint bahamut_zero_camera_aim;
extern CameraPoint *camera_point;
extern CameraPoint *bahamut_zero_camera_other_point;

extern s32 VectorNormalS(VECTOR *v, SVECTOR *unit);
extern void ApplyRotMatrix(SVECTOR *v, VECTOR *result);
extern s32 ReadBahamutZeroCameraFrames(s16 **script);

/*
 * @routine m_vahamut0 801B03D4 RunBahamutZeroCameraScript
 * WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at.
 * HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the
 *      point looked at and sets its mode, its frames and what the mode needs. Then both points make one step: straight,
 *      with a growing speed, along a curve the script names, or at a changing distance from the other point. A point that is tied
 *      to an actor keeps where it is: the actor's place is taken off it. One command sets the distance from the eye to the
 *      screen. The places go out through the parent matrix; without one they go out as they are. An unknown command ends the
 *      task at once. 256 bytes of its stack are never used.
 * Entry: nothing; the running task holds the script. Exit: the camera's two places.
 */
void RunBahamutZeroCameraScript(void)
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
            bahamut_zero_camera_eye.actor = -1;
            bahamut_zero_camera_aim.actor = -1;
            bahamut_zero_camera_eye.framesLeft = 0;
            bahamut_zero_camera_aim.framesLeft = 0;
            task->frame = 1;
        }
        while (!bahamut_zero_camera_eye.framesLeft || !bahamut_zero_camera_aim.framesLeft) {
            command = *task->script++;
            if (command & OF_EYE) {
                camera_point = &bahamut_zero_camera_eye;
                bahamut_zero_camera_other_point = &bahamut_zero_camera_aim;
            } else {
                camera_point = &bahamut_zero_camera_aim;
                bahamut_zero_camera_other_point = &bahamut_zero_camera_eye;
            }
            camera_point->mode = command & ~OF_EITHER;
            switch (camera_point->mode) {
            case SET_PLACE:
                camera_point->place.vx = *task->script++;
                camera_point->place.vy = *task->script++;
                camera_point->place.vz = *task->script++;
                break;
            case MOVE_STRAIGHT:
                camera_point->framesLeft = ReadBahamutZeroCameraFrames(&task->script);
                camera_point->step.vx = (*task->script++ - camera_point->place.vx) / camera_point->framesLeft;
                camera_point->step.vy = (*task->script++ - camera_point->place.vy) / camera_point->framesLeft;
                camera_point->step.vz = (*task->script++ - camera_point->place.vz) / camera_point->framesLeft;
                break;
            case KEEP_DISTANCE:
                way->vx = bahamut_zero_camera_other_point->place.vx - camera_point->place.vx;
                way->vy = bahamut_zero_camera_other_point->place.vy - camera_point->place.vy;
                way->vz = bahamut_zero_camera_other_point->place.vz - camera_point->place.vz;
                camera_point->distance = SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz);
                camera_point->second = camera_point->place;
                camera_point->framesLeft = ReadBahamutZeroCameraFrames(&task->script);
                way->vx = *task->script++;
                way->vy = *task->script++;
                way->vz = *task->script++;
                camera_point->step.vx = (way->vx - camera_point->place.vx) / camera_point->framesLeft;
                camera_point->step.vy = (way->vy - camera_point->place.vy) / camera_point->framesLeft;
                camera_point->step.vz = (way->vz - camera_point->place.vz) / camera_point->framesLeft;
                switch (bahamut_zero_camera_other_point->mode) {
                case MOVE_STRAIGHT:
                    place->vx = bahamut_zero_camera_other_point->place.vx + bahamut_zero_camera_other_point->step.vx * camera_point->framesLeft;
                    place->vy = bahamut_zero_camera_other_point->place.vy + bahamut_zero_camera_other_point->step.vy * camera_point->framesLeft;
                    place->vz = bahamut_zero_camera_other_point->place.vz + bahamut_zero_camera_other_point->step.vz * camera_point->framesLeft;
                    break;
                default:
                    place->vx = bahamut_zero_camera_other_point->place.vx;
                    place->vy = bahamut_zero_camera_other_point->place.vy;
                    place->vz = bahamut_zero_camera_other_point->place.vz;
                }
                way->vx -= place->vx;
                way->vy -= place->vy;
                way->vz -= place->vz;
                camera_point->distanceStep = (SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz) - camera_point->distance) / camera_point->framesLeft;
                break;
            case SPEED_UP:
                camera_point->framesLeft = ReadBahamutZeroCameraFrames(&task->script);
                way->vx = *task->script++ - camera_point->place.vx;
                way->vy = *task->script++ - camera_point->place.vy;
                way->vz = *task->script++ - camera_point->place.vz;
                camera_point->second.vx = (way->vx - camera_point->step.vx * camera_point->framesLeft) * 2 / (camera_point->framesLeft * camera_point->framesLeft);
                camera_point->second.vy = (way->vy - camera_point->step.vy * camera_point->framesLeft) * 2 / (camera_point->framesLeft * camera_point->framesLeft);
                camera_point->second.vz = (way->vz - camera_point->step.vz * camera_point->framesLeft) * 2 / (camera_point->framesLeft * camera_point->framesLeft);
                break;
            case MOVE_SOFTLY:
                camera_point->framesLeft = ReadBahamutZeroCameraFrames(&task->script);
                camera_point->curve = *task->script++;
                camera_point->distance = 0;
                camera_point->distanceStep = 0x1000 / camera_point->framesLeft;
                camera_point->second.vx = camera_point->place.vx;
                camera_point->second.vy = camera_point->place.vy;
                camera_point->second.vz = camera_point->place.vz;
                camera_point->step.vx = *task->script++ - camera_point->place.vx;
                camera_point->step.vy = *task->script++ - camera_point->place.vy;
                camera_point->step.vz = *task->script++ - camera_point->place.vz;
                break;
            case SET_ACTOR:
                if (!(camera_point->actor = *task->script++)) {
                    camera_point->actor = task->actor;
                }
                camera_point->bone = *task->script++;
                GetBahamutZeroScenePlace(camera_point->actor, camera_point->bone, task->parentMatrix, way);
                camera_point->place.vx -= way->vx;
                camera_point->place.vy -= way->vy;
                camera_point->place.vz -= way->vz;
                break;
            case CLEAR_ACTOR:
                camera_point->actor = -1;
                break;
            case STAY:
            case LEAVE_ALONE:
                camera_point->framesLeft = ReadBahamutZeroCameraFrames(&task->script);
                break;
            case SET_VIEW_DISTANCE:
                battleViewDistance = *task->script++;
                break;
            default:
                task->state = -1;
                return;
            }
        }
        camera_point = &bahamut_zero_camera_eye;
        bahamut_zero_camera_other_point = &bahamut_zero_camera_aim;
        for (i = 0; i < 2; i++) {
            switch (camera_point->mode) {
            case STAY:
                break;
            case SPEED_UP:
                camera_point->step.vx += camera_point->second.vx;
                camera_point->step.vy += camera_point->second.vy;
                camera_point->step.vz += camera_point->second.vz;
            case MOVE_STRAIGHT:
                camera_point->place.vx += camera_point->step.vx;
                camera_point->place.vy += camera_point->step.vy;
                camera_point->place.vz += camera_point->step.vz;
                break;
            case KEEP_DISTANCE:
                camera_point->second.vx += camera_point->step.vx;
                camera_point->second.vy += camera_point->step.vy;
                camera_point->second.vz += camera_point->step.vz;
                camera_point->distance += camera_point->distanceStep;
                wide->vx = bahamut_zero_camera_other_point->place.vx - camera_point->second.vx;
                wide->vy = bahamut_zero_camera_other_point->place.vy - camera_point->second.vy;
                wide->vz = bahamut_zero_camera_other_point->place.vz - camera_point->second.vz;
                VectorNormalS(wide, way);
                camera_point->place.vx = bahamut_zero_camera_other_point->place.vx - (way->vx * camera_point->distance >> 12);
                camera_point->place.vy = bahamut_zero_camera_other_point->place.vy - (way->vy * camera_point->distance >> 12);
                camera_point->place.vz = bahamut_zero_camera_other_point->place.vz - (way->vz * camera_point->distance >> 12);
                break;
            case MOVE_SOFTLY:
                camera_point->distance += camera_point->distanceStep;
                part = camera_point->distance;
                part = EaseBahamutZeroProgress(part, camera_point->curve);
                camera_point->place.vx = camera_point->second.vx + (camera_point->step.vx * part >> 12);
                camera_point->place.vy = camera_point->second.vy + (camera_point->step.vy * part >> 12);
                camera_point->place.vz = camera_point->second.vz + (camera_point->step.vz * part >> 12);
            }
            camera_point->framesLeft--;
            camera_point = &bahamut_zero_camera_aim;
            bahamut_zero_camera_other_point = &bahamut_zero_camera_eye;
        }
    }
    if (task->parentMatrix) {
        if (bahamut_zero_camera_eye.mode != LEAVE_ALONE) {
            SetRotMatrix(task->parentMatrix);
            SetTransMatrix(task->parentMatrix);
            if (bahamut_zero_camera_eye.actor == -1) {
                RotTrans(&bahamut_zero_camera_eye.place, wide, &flag);
                camera_eye.vx = wide->vx;
                camera_eye.vy = wide->vy;
                camera_eye.vz = wide->vz;
            } else {
                ApplyRotMatrix(&bahamut_zero_camera_eye.place, wide);
                if (bahamut_zero_camera_eye.bone != -1) {
                    GetActorBonePosition(bahamut_zero_camera_eye.actor, bahamut_zero_camera_eye.bone, way);
                } else {
                    way->vx = battleModels[bahamut_zero_camera_eye.actor].x;
                    way->vy = battleModels[bahamut_zero_camera_eye.actor].y;
                    way->vz = battleModels[bahamut_zero_camera_eye.actor].z;
                }
                camera_eye.vx = wide->vx + way->vx;
                camera_eye.vy = wide->vy + way->vy;
                camera_eye.vz = wide->vz + way->vz;
                SetRotMatrix(task->parentMatrix);
                SetTransMatrix(task->parentMatrix);
            }
        }
        if (bahamut_zero_camera_aim.mode != LEAVE_ALONE) {
            if (bahamut_zero_camera_aim.actor == -1) {
                RotTrans(&bahamut_zero_camera_aim.place, wide, &flag);
                camera_target.vx = wide->vx;
                camera_target.vy = wide->vy;
                camera_target.vz = wide->vz;
            } else {
                GetBahamutZeroScenePlace(bahamut_zero_camera_aim.actor, bahamut_zero_camera_aim.bone, task->parentMatrix, way);
                way->vx += bahamut_zero_camera_aim.place.vx;
                way->vy += bahamut_zero_camera_aim.place.vy;
                way->vz += bahamut_zero_camera_aim.place.vz;
                SetRotMatrix(task->parentMatrix);
                SetTransMatrix(task->parentMatrix);
                RotTrans(way, wide, &flag);
                camera_target.vx = wide->vx;
                camera_target.vy = wide->vy;
                camera_target.vz = wide->vz;
            }
        }
    } else {
        if (bahamut_zero_camera_eye.mode != LEAVE_ALONE) {
            camera_eye = bahamut_zero_camera_eye.place;
        }
        if (bahamut_zero_camera_aim.mode != LEAVE_ALONE) {
            camera_target = bahamut_zero_camera_aim.place;
        }
    }
}
