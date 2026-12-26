/* The camera of the summon Hades: a task that reads a script of small numbers. */
#include "hades.h"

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

extern CameraPoint hades_camera_eye;
extern CameraPoint camera_aim;
extern CameraPoint *camera_moved_point;
extern CameraPoint *camera_other_point;
extern s16 battleViewDistance;
extern s32 VectorNormalS(VECTOR *v, SVECTOR *unit);
extern void RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);
extern void ApplyRotMatrix(SVECTOR *v, VECTOR *result);
extern s32 ReadHadesCameraLength(s16 **script);
extern s32 EaseHadesCamera(s32 part, s32 softness);

/*
 * @routine m_hades 801B1AE8 RunHadesCameraScript
 * WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at.
 * HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the
 *      point looked at and sets its mode, its frames and what the mode needs. Then both points make one step: straight,
 *      with a growing speed, softly, or at a changing distance from the other point. The places go out through the parent
 *      matrix and may be added to an actor's place or bone. Without a parent matrix they go out as they are. A script may
 *      also set how far away the screen is. An unknown command ends the task at once. 256 bytes of its stack are never used.
 * Entry: nothing; the running task holds the script. Exit: the camera's two places.
 */
void RunHadesCameraScript(void)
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
            hades_camera_eye.actor = -1;
            camera_aim.actor = -1;
            hades_camera_eye.framesLeft = 0;
            camera_aim.framesLeft = 0;
            task->frame = 1;
        }
        while (!hades_camera_eye.framesLeft || !camera_aim.framesLeft) {
            command = *task->script++;
            if (command & OF_EYE) {
                camera_moved_point = &hades_camera_eye;
                camera_other_point = &camera_aim;
            } else {
                camera_moved_point = &camera_aim;
                camera_other_point = &hades_camera_eye;
            }
            camera_moved_point->mode = command & ~OF_EITHER;
            switch (camera_moved_point->mode) {
            case SET_PLACE:
                camera_moved_point->place.vx = *task->script++;
                camera_moved_point->place.vy = *task->script++;
                camera_moved_point->place.vz = *task->script++;
                break;
            case MOVE_STRAIGHT:
                camera_moved_point->framesLeft = ReadHadesCameraLength(&task->script);
                camera_moved_point->step.vx = (*task->script++ - camera_moved_point->place.vx) / camera_moved_point->framesLeft;
                camera_moved_point->step.vy = (*task->script++ - camera_moved_point->place.vy) / camera_moved_point->framesLeft;
                camera_moved_point->step.vz = (*task->script++ - camera_moved_point->place.vz) / camera_moved_point->framesLeft;
                break;
            case KEEP_DISTANCE:
                way->vx = camera_other_point->place.vx - camera_moved_point->place.vx;
                way->vy = camera_other_point->place.vy - camera_moved_point->place.vy;
                way->vz = camera_other_point->place.vz - camera_moved_point->place.vz;
                camera_moved_point->distance = SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz);
                camera_moved_point->second = camera_moved_point->place;
                camera_moved_point->framesLeft = ReadHadesCameraLength(&task->script);
                way->vx = *task->script++;
                way->vy = *task->script++;
                way->vz = *task->script++;
                camera_moved_point->step.vx = (way->vx - camera_moved_point->place.vx) / camera_moved_point->framesLeft;
                camera_moved_point->step.vy = (way->vy - camera_moved_point->place.vy) / camera_moved_point->framesLeft;
                camera_moved_point->step.vz = (way->vz - camera_moved_point->place.vz) / camera_moved_point->framesLeft;
                switch (camera_other_point->mode) {
                case MOVE_STRAIGHT:
                    place->vx = camera_other_point->place.vx + camera_other_point->step.vx * camera_moved_point->framesLeft;
                    place->vy = camera_other_point->place.vy + camera_other_point->step.vy * camera_moved_point->framesLeft;
                    place->vz = camera_other_point->place.vz + camera_other_point->step.vz * camera_moved_point->framesLeft;
                    break;
                default:
                    place->vx = camera_other_point->place.vx;
                    place->vy = camera_other_point->place.vy;
                    place->vz = camera_other_point->place.vz;
                }
                way->vx -= place->vx;
                way->vy -= place->vy;
                way->vz -= place->vz;
                camera_moved_point->distanceStep = (SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz) - camera_moved_point->distance) / camera_moved_point->framesLeft;
                break;
            case SPEED_UP:
                camera_moved_point->framesLeft = ReadHadesCameraLength(&task->script);
                way->vx = *task->script++ - camera_moved_point->place.vx;
                way->vy = *task->script++ - camera_moved_point->place.vy;
                way->vz = *task->script++ - camera_moved_point->place.vz;
                camera_moved_point->second.vx = (way->vx - camera_moved_point->step.vx * camera_moved_point->framesLeft) * 2 / (camera_moved_point->framesLeft * camera_moved_point->framesLeft);
                camera_moved_point->second.vy = (way->vy - camera_moved_point->step.vy * camera_moved_point->framesLeft) * 2 / (camera_moved_point->framesLeft * camera_moved_point->framesLeft);
                camera_moved_point->second.vz = (way->vz - camera_moved_point->step.vz * camera_moved_point->framesLeft) * 2 / (camera_moved_point->framesLeft * camera_moved_point->framesLeft);
                break;
            case MOVE_SOFTLY:
                camera_moved_point->framesLeft = ReadHadesCameraLength(&task->script);
                camera_moved_point->softness = *task->script++;
                camera_moved_point->distance = 0;
                camera_moved_point->distanceStep = 0x1000 / camera_moved_point->framesLeft;
                camera_moved_point->second.vx = camera_moved_point->place.vx;
                camera_moved_point->second.vy = camera_moved_point->place.vy;
                camera_moved_point->second.vz = camera_moved_point->place.vz;
                camera_moved_point->step.vx = *task->script++ - camera_moved_point->place.vx;
                camera_moved_point->step.vy = *task->script++ - camera_moved_point->place.vy;
                camera_moved_point->step.vz = *task->script++ - camera_moved_point->place.vz;
                break;
            case SET_ACTOR:
                if (!(camera_moved_point->actor = *task->script++)) {
                    camera_moved_point->actor = task->actor;
                }
                camera_moved_point->bone = *task->script++;
                break;
            case CLEAR_ACTOR:
                camera_moved_point->actor = -1;
                break;
            case STAY:
            case LEAVE_ALONE:
                camera_moved_point->framesLeft = ReadHadesCameraLength(&task->script);
                break;
            case SET_VIEW_DISTANCE:
                battleViewDistance = *task->script++;
                break;
            default:
                task->state = -1;
                return;
            }
        }
        camera_moved_point = &hades_camera_eye;
        camera_other_point = &camera_aim;
        for (i = 0; i < 2; i++) {
            switch (camera_moved_point->mode) {
            case STAY:
                break;
            case SPEED_UP:
                camera_moved_point->step.vx += camera_moved_point->second.vx;
                camera_moved_point->step.vy += camera_moved_point->second.vy;
                camera_moved_point->step.vz += camera_moved_point->second.vz;
            case MOVE_STRAIGHT:
                camera_moved_point->place.vx += camera_moved_point->step.vx;
                camera_moved_point->place.vy += camera_moved_point->step.vy;
                camera_moved_point->place.vz += camera_moved_point->step.vz;
                break;
            case KEEP_DISTANCE:
                camera_moved_point->second.vx += camera_moved_point->step.vx;
                camera_moved_point->second.vy += camera_moved_point->step.vy;
                camera_moved_point->second.vz += camera_moved_point->step.vz;
                camera_moved_point->distance += camera_moved_point->distanceStep;
                wide->vx = camera_other_point->place.vx - camera_moved_point->second.vx;
                wide->vy = camera_other_point->place.vy - camera_moved_point->second.vy;
                wide->vz = camera_other_point->place.vz - camera_moved_point->second.vz;
                VectorNormalS(wide, way);
                camera_moved_point->place.vx = camera_other_point->place.vx - (way->vx * camera_moved_point->distance >> 12);
                camera_moved_point->place.vy = camera_other_point->place.vy - (way->vy * camera_moved_point->distance >> 12);
                camera_moved_point->place.vz = camera_other_point->place.vz - (way->vz * camera_moved_point->distance >> 12);
                break;
            case MOVE_SOFTLY:
                camera_moved_point->distance += camera_moved_point->distanceStep;
                part = EaseHadesCamera(camera_moved_point->distance, camera_moved_point->softness);
                camera_moved_point->place.vx = camera_moved_point->second.vx + (camera_moved_point->step.vx * part >> 12);
                camera_moved_point->place.vy = camera_moved_point->second.vy + (camera_moved_point->step.vy * part >> 12);
                camera_moved_point->place.vz = camera_moved_point->second.vz + (camera_moved_point->step.vz * part >> 12);
            }
            camera_moved_point->framesLeft--;
            camera_moved_point = &camera_aim;
            camera_other_point = &hades_camera_eye;
        }
    }
    if (task->parentMatrix) {
        if (hades_camera_eye.mode != LEAVE_ALONE) {
            SetRotMatrix(task->parentMatrix);
            SetTransMatrix(task->parentMatrix);
            if (hades_camera_eye.actor == -1) {
                RotTrans(&hades_camera_eye.place, wide, &flag);
                camera_eye.vx = wide->vx;
                camera_eye.vy = wide->vy;
                camera_eye.vz = wide->vz;
            } else {
                ApplyRotMatrix(&hades_camera_eye.place, wide);
                if (hades_camera_eye.bone != -1) {
                    GetActorBonePosition(hades_camera_eye.actor, hades_camera_eye.bone, way);
                } else {
                    way->vx = battleModels[hades_camera_eye.actor].x;
                    way->vy = battleModels[hades_camera_eye.actor].y;
                    way->vz = battleModels[hades_camera_eye.actor].z;
                }
                camera_eye.vx = wide->vx + way->vx;
                camera_eye.vy = wide->vy + way->vy;
                camera_eye.vz = wide->vz + way->vz;
                SetRotMatrix(task->parentMatrix);
                SetTransMatrix(task->parentMatrix);
            }
        }
        if (camera_aim.mode != LEAVE_ALONE) {
            if (camera_aim.actor == -1) {
                RotTrans(&camera_aim.place, wide, &flag);
                camera_target.vx = wide->vx;
                camera_target.vy = wide->vy;
                camera_target.vz = wide->vz;
            } else {
                ApplyRotMatrix(&camera_aim.place, wide);
                if (camera_aim.bone != -1) {
                    GetActorBonePosition(camera_aim.actor, camera_aim.bone, way);
                } else {
                    way->vx = battleModels[camera_aim.actor].x;
                    way->vy = battleModels[camera_aim.actor].y;
                    way->vz = battleModels[camera_aim.actor].z;
                }
                camera_target.vx = wide->vx + way->vx;
                camera_target.vy = wide->vy + way->vy;
                camera_target.vz = wide->vz + way->vz;
            }
        }
    } else {
        if (hades_camera_eye.mode != LEAVE_ALONE) {
            camera_eye = hades_camera_eye.place;
        }
        if (camera_aim.mode != LEAVE_ALONE) {
            camera_target = camera_aim.place;
        }
    }
}
