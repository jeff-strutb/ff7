/* The same code as magic/m_gospel/camera.c, with the addresses of m_odin2 (tools/clone.py). */
#include "ff7.h"
#define STAY 0
#define SET_PLACE 1
#define MOVE_STRAIGHT 2
#define KEEP_DISTANCE 3
#define SPEED_UP 4
#define MOVE_SOFTLY 5
#define SET_ACTOR 6
#define CLEAR_ACTOR 7
#define LEAVE_ALONE 8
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
    s16 softness;               /* 28: how often a soft move takes the sine */
    u8 unk2A[2];                /* 2A */
} CameraPoint;
typedef struct {
    u8 unk000[0x168];
    s16 x, y, z;                /* 168 */
    u8 unk16E[0xA2E];
} ActorState;
extern s16 current_effect_task;
extern volatile u8 battle_paused;
extern ActorState battleModels[];
extern SVECTOR camera_eye;
extern SVECTOR camera_target;
extern ScriptedEffectTask effect_tasks[];
extern CameraPoint odin_sword_camera_eye;
extern CameraPoint odin_sword_camera_look_at;
extern CameraPoint *odin_sword_camera_point;
extern CameraPoint *odin_sword_camera_other_point;
extern s32 rsin(s32 angle);
extern s32 SquareRoot0(s32 n);
extern s32 VectorNormalS(VECTOR *v, SVECTOR *unit);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern void RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);
extern void ApplyRotMatrix(SVECTOR *v, VECTOR *result);
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern s32 ReadOdinSwordCameraFrames(s16 **script);

/*
 * @routine m_odin2 801B00A4 RunOdinSwordCamera
 * WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at.
 * HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the point looked at and
 *      sets its mode, its frames and what the mode needs. Then both points make one step: straight, with a growing speed, along a sine, or at a
 *      changing distance from the other point. A soft move takes the sine as often as its script says. The places go out through the parent
 *      matrix and may be added to an actor's place or bone. Without a parent matrix they go out as they are. An unknown command ends the task at
 *      once. 256 bytes of its stack are never used.
 * Entry: nothing; the running task holds the script. Exit: the camera's two places.
 */
void RunOdinSwordCamera(void)
{
    s32 unused[64];
    s32 flag;
    ScriptedEffectTask *task;
    SVECTOR *way;
    SVECTOR *place;
    VECTOR *wide;
    s16 command;
    s32 i;
    s32 n;
    s32 part;

    task = &effect_tasks[current_effect_task];
    way = (SVECTOR *)0x1F800000;
    place = way + 1;
    wide = (VECTOR *)(place + 1);
    if (!battle_paused) {
        if (!task->frame) {
            odin_sword_camera_eye.actor = -1;
            odin_sword_camera_look_at.actor = -1;
            odin_sword_camera_eye.framesLeft = 0;
            odin_sword_camera_look_at.framesLeft = 0;
            task->frame = 1;
        }
        while (!odin_sword_camera_eye.framesLeft || !odin_sword_camera_look_at.framesLeft) {
            command = *task->script++;
            if (command & OF_EYE) {
                odin_sword_camera_point = &odin_sword_camera_eye;
                odin_sword_camera_other_point = &odin_sword_camera_look_at;
            } else {
                odin_sword_camera_point = &odin_sword_camera_look_at;
                odin_sword_camera_other_point = &odin_sword_camera_eye;
            }
            odin_sword_camera_point->mode = command & ~OF_EITHER;
            switch (odin_sword_camera_point->mode) {
            case SET_PLACE:
                odin_sword_camera_point->place.vx = *task->script++;
                odin_sword_camera_point->place.vy = *task->script++;
                odin_sword_camera_point->place.vz = *task->script++;
                break;
            case MOVE_STRAIGHT:
                odin_sword_camera_point->framesLeft = ReadOdinSwordCameraFrames(&task->script);
                odin_sword_camera_point->step.vx = (*task->script++ - odin_sword_camera_point->place.vx) / odin_sword_camera_point->framesLeft;
                odin_sword_camera_point->step.vy = (*task->script++ - odin_sword_camera_point->place.vy) / odin_sword_camera_point->framesLeft;
                odin_sword_camera_point->step.vz = (*task->script++ - odin_sword_camera_point->place.vz) / odin_sword_camera_point->framesLeft;
                break;
            case KEEP_DISTANCE:
                way->vx = odin_sword_camera_other_point->place.vx - odin_sword_camera_point->place.vx;
                way->vy = odin_sword_camera_other_point->place.vy - odin_sword_camera_point->place.vy;
                way->vz = odin_sword_camera_other_point->place.vz - odin_sword_camera_point->place.vz;
                odin_sword_camera_point->distance = SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz);
                odin_sword_camera_point->second = odin_sword_camera_point->place;
                odin_sword_camera_point->framesLeft = ReadOdinSwordCameraFrames(&task->script);
                way->vx = *task->script++;
                way->vy = *task->script++;
                way->vz = *task->script++;
                odin_sword_camera_point->step.vx = (way->vx - odin_sword_camera_point->place.vx) / odin_sword_camera_point->framesLeft;
                odin_sword_camera_point->step.vy = (way->vy - odin_sword_camera_point->place.vy) / odin_sword_camera_point->framesLeft;
                odin_sword_camera_point->step.vz = (way->vz - odin_sword_camera_point->place.vz) / odin_sword_camera_point->framesLeft;
                switch (odin_sword_camera_other_point->mode) {
                case MOVE_STRAIGHT:
                    place->vx = odin_sword_camera_other_point->place.vx + odin_sword_camera_other_point->step.vx * odin_sword_camera_other_point->framesLeft;
                    place->vy = odin_sword_camera_other_point->place.vy + odin_sword_camera_other_point->step.vy * odin_sword_camera_other_point->framesLeft;
                    place->vz = odin_sword_camera_other_point->place.vz + odin_sword_camera_other_point->step.vz * odin_sword_camera_other_point->framesLeft;
                    break;
                default:
                    place->vx = odin_sword_camera_other_point->place.vx;
                    place->vy = odin_sword_camera_other_point->place.vy;
                    place->vz = odin_sword_camera_other_point->place.vz;
                }
                way->vx -= place->vx;
                way->vy -= place->vy;
                way->vz -= place->vz;
                odin_sword_camera_point->distanceStep = (SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz) - odin_sword_camera_point->distance) / odin_sword_camera_point->framesLeft;
                break;
            case SPEED_UP:
                odin_sword_camera_point->framesLeft = ReadOdinSwordCameraFrames(&task->script);
                way->vx = *task->script++ - odin_sword_camera_point->place.vx;
                way->vy = *task->script++ - odin_sword_camera_point->place.vy;
                way->vz = *task->script++ - odin_sword_camera_point->place.vz;
                odin_sword_camera_point->second.vx = (way->vx - odin_sword_camera_point->step.vx * odin_sword_camera_point->framesLeft) * 2 / (odin_sword_camera_point->framesLeft * odin_sword_camera_point->framesLeft);
                odin_sword_camera_point->second.vy = (way->vy - odin_sword_camera_point->step.vy * odin_sword_camera_point->framesLeft) * 2 / (odin_sword_camera_point->framesLeft * odin_sword_camera_point->framesLeft);
                odin_sword_camera_point->second.vz = (way->vz - odin_sword_camera_point->step.vz * odin_sword_camera_point->framesLeft) * 2 / (odin_sword_camera_point->framesLeft * odin_sword_camera_point->framesLeft);
                break;
            case MOVE_SOFTLY:
                odin_sword_camera_point->framesLeft = ReadOdinSwordCameraFrames(&task->script);
                odin_sword_camera_point->softness = *task->script++;
                odin_sword_camera_point->distance = 0;
                odin_sword_camera_point->distanceStep = 0x1000 / odin_sword_camera_point->framesLeft;
                odin_sword_camera_point->second.vx = odin_sword_camera_point->place.vx;
                odin_sword_camera_point->second.vy = odin_sword_camera_point->place.vy;
                odin_sword_camera_point->second.vz = odin_sword_camera_point->place.vz;
                odin_sword_camera_point->step.vx = *task->script++ - odin_sword_camera_point->place.vx;
                odin_sword_camera_point->step.vy = *task->script++ - odin_sword_camera_point->place.vy;
                odin_sword_camera_point->step.vz = *task->script++ - odin_sword_camera_point->place.vz;
                break;
            case SET_ACTOR:
                if (!(odin_sword_camera_point->actor = *task->script++)) {
                    odin_sword_camera_point->actor = task->actor;
                }
                odin_sword_camera_point->bone = *task->script++;
                break;
            case CLEAR_ACTOR:
                odin_sword_camera_point->actor = -1;
                break;
            case STAY:
            case LEAVE_ALONE:
                odin_sword_camera_point->framesLeft = ReadOdinSwordCameraFrames(&task->script);
                break;
            default:
                task->state = -1;
                return;
            }
        }
        odin_sword_camera_point = &odin_sword_camera_eye;
        odin_sword_camera_other_point = &odin_sword_camera_look_at;
        for (i = 0; i < 2; i++) {
            switch (odin_sword_camera_point->mode) {
            case STAY:
                break;
            case SPEED_UP:
                odin_sword_camera_point->step.vx += odin_sword_camera_point->second.vx;
                odin_sword_camera_point->step.vy += odin_sword_camera_point->second.vy;
                odin_sword_camera_point->step.vz += odin_sword_camera_point->second.vz;
            case MOVE_STRAIGHT:
                odin_sword_camera_point->place.vx += odin_sword_camera_point->step.vx;
                odin_sword_camera_point->place.vy += odin_sword_camera_point->step.vy;
                odin_sword_camera_point->place.vz += odin_sword_camera_point->step.vz;
                break;
            case KEEP_DISTANCE:
                odin_sword_camera_point->second.vx += odin_sword_camera_point->step.vx;
                odin_sword_camera_point->second.vy += odin_sword_camera_point->step.vy;
                odin_sword_camera_point->second.vz += odin_sword_camera_point->step.vz;
                odin_sword_camera_point->distance += odin_sword_camera_point->distanceStep;
                wide->vx = odin_sword_camera_other_point->place.vx - odin_sword_camera_point->second.vx;
                wide->vy = odin_sword_camera_other_point->place.vy - odin_sword_camera_point->second.vy;
                wide->vz = odin_sword_camera_other_point->place.vz - odin_sword_camera_point->second.vz;
                VectorNormalS(wide, way);
                odin_sword_camera_point->place.vx = odin_sword_camera_other_point->place.vx - (way->vx * odin_sword_camera_point->distance >> 12);
                odin_sword_camera_point->place.vy = odin_sword_camera_other_point->place.vy - (way->vy * odin_sword_camera_point->distance >> 12);
                odin_sword_camera_point->place.vz = odin_sword_camera_other_point->place.vz - (way->vz * odin_sword_camera_point->distance >> 12);
                break;
            case MOVE_SOFTLY:
                odin_sword_camera_point->distance += odin_sword_camera_point->distanceStep;
                part = odin_sword_camera_point->distance;
                for (n = 0; n < odin_sword_camera_point->softness; n++) {
                    part = rsin(part / 4);
                }
                odin_sword_camera_point->place.vx = odin_sword_camera_point->second.vx + (odin_sword_camera_point->step.vx * part >> 12);
                odin_sword_camera_point->place.vy = odin_sword_camera_point->second.vy + (odin_sword_camera_point->step.vy * part >> 12);
                odin_sword_camera_point->place.vz = odin_sword_camera_point->second.vz + (odin_sword_camera_point->step.vz * part >> 12);
            }
            odin_sword_camera_point->framesLeft--;
            odin_sword_camera_point = &odin_sword_camera_look_at;
            odin_sword_camera_other_point = &odin_sword_camera_eye;
        }
    }
    if (task->parentMatrix) {
        if (odin_sword_camera_eye.mode != LEAVE_ALONE) {
            SetRotMatrix(task->parentMatrix);
            SetTransMatrix(task->parentMatrix);
            if (odin_sword_camera_eye.actor == -1) {
                RotTrans(&odin_sword_camera_eye.place, wide, &flag);
                camera_eye.vx = wide->vx;
                camera_eye.vy = wide->vy;
                camera_eye.vz = wide->vz;
            } else {
                ApplyRotMatrix(&odin_sword_camera_eye.place, wide);
                if (odin_sword_camera_eye.bone != -1) {
                    GetActorBonePosition(odin_sword_camera_eye.actor, odin_sword_camera_eye.bone, way);
                } else {
                    way->vx = battleModels[odin_sword_camera_eye.actor].x;
                    way->vy = battleModels[odin_sword_camera_eye.actor].y;
                    way->vz = battleModels[odin_sword_camera_eye.actor].z;
                }
                camera_eye.vx = wide->vx + way->vx;
                camera_eye.vy = wide->vy + way->vy;
                camera_eye.vz = wide->vz + way->vz;
                SetRotMatrix(task->parentMatrix);
                SetTransMatrix(task->parentMatrix);
            }
        }
        if (odin_sword_camera_look_at.mode != LEAVE_ALONE) {
            if (odin_sword_camera_look_at.actor == -1) {
                RotTrans(&odin_sword_camera_look_at.place, wide, &flag);
                camera_target.vx = wide->vx;
                camera_target.vy = wide->vy;
                camera_target.vz = wide->vz;
            } else {
                ApplyRotMatrix(&odin_sword_camera_look_at.place, wide);
                if (odin_sword_camera_look_at.bone != -1) {
                    GetActorBonePosition(odin_sword_camera_look_at.actor, odin_sword_camera_look_at.bone, way);
                } else {
                    way->vx = battleModels[odin_sword_camera_look_at.actor].x;
                    way->vy = battleModels[odin_sword_camera_look_at.actor].y;
                    way->vz = battleModels[odin_sword_camera_look_at.actor].z;
                }
                camera_target.vx = wide->vx + way->vx;
                camera_target.vy = wide->vy + way->vy;
                camera_target.vz = wide->vz + way->vz;
            }
        }
    } else {
        if (odin_sword_camera_eye.mode != LEAVE_ALONE) {
            camera_eye = odin_sword_camera_eye.place;
        }
        if (odin_sword_camera_look_at.mode != LEAVE_ALONE) {
            camera_target = odin_sword_camera_look_at.place;
        }
    }
}
