/* The same code as magic/m_antlion/camera_moves.c, with the addresses of m_sting (tools/clone.py). */
/* @build new early */
#include "ff7.h"
extern s32 rsin(s32 angle);
typedef struct {
    u8 unk000[0x168];
    s16 x, y, z;                /* 168 */
    u8 unk16E[0xA2E];
} ActorState;
extern ActorState battleModels[];
extern MATRIX *TransposeMatrix(MATRIX *m, MATRIX *result);
extern SVECTOR *ApplyMatrixSV(MATRIX *m, SVECTOR *v, SVECTOR *result);
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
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
    s16 softness;               /* 28: of a soft move, see EaseWhirlsandShare */
    u8 unk2A[2];                /* 2A */
} CameraPoint;
extern s16 current_effect_task;
extern volatile u8 battle_paused;
extern s16 battleViewDistance;
extern SVECTOR camera_eye;
extern SVECTOR camera_target;
extern ScriptedEffectTask effect_tasks[];
extern CameraPoint ruby_tentacle_camera_eye;
extern CameraPoint ruby_tentacle_camera_aim;
extern CameraPoint *ruby_tentacle_camera_point;
extern CameraPoint *ruby_tentacle_camera_other_point;
extern s32 SquareRoot0(s32 n);
extern s32 VectorNormalS(VECTOR *v, SVECTOR *unit);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern void RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);
extern s32 ReadRubyTentacleCameraFrames(s16 **script);
s32 EaseRubyTentacleProgress(s32 part, s32 amount);
void GetRubyTentacleScenePlace(s32 actor, s32 bone, MATRIX *base, SVECTOR *place);

/*
 * @routine m_sting 801B2040 EaseRubyTentacleProgress
 * WHAT IT DOES: Bends an even move so that it ends softly, or begins softly when the amount is below zero.
 * HOW: The upper bits of the amount tell how often the part goes through a sine. Its low eight bits then mix the result with the part as it came.
 * Entry: the part done, 0x1000 for all; the amount. Exit: the part to use.
 */
s32 EaseRubyTentacleProgress(s32 part, s32 amount)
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
    } else if (amount < 0) {
        amount = -amount;
        n = amount >> 8;
        part = 0x1000 - part;
        for (i = 0; i < n; i++) {
            part = rsin(part / 4);
        }
        part = 0x1000 - part;
    } else {
        return part;
    }
    n = (amount & 0xFF) + 1;
    part = part * n + even * (256 - n) >> 8;
    return part;
}

/*
 * @routine m_sting 801B2138 GetRubyTentacleScenePlace
 * WHAT IT DOES: Tells where an actor or one of its bones is, as seen from a matrix.
 * HOW: Takes the matrix's place away and turns the rest by the opposite of its turn.
 * Entry: the actor, the bone or -1 for the actor's own place, the matrix, room for the place. Exit: the place.
 */
void GetRubyTentacleScenePlace(s32 actor, s32 bone, MATRIX *base, SVECTOR *place)
{
    MATRIX inverse;

    if (bone != -1) {
        GetActorBonePosition(actor, bone, place);
    } else {
        place->vx = battleModels[actor].x;
        place->vy = battleModels[actor].y;
        place->vz = battleModels[actor].z;
    }
    place->vx -= base->t[0];
    place->vy -= base->t[1];
    place->vz -= base->t[2];
    TransposeMatrix(base, &inverse);
    ApplyMatrixSV(&inverse, place, place);
}

/*
 * @routine m_sting 801B2228 RunRubyTentacleCameraScript
 * WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at, and sets how wide it sees.
 * HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the
 *      point looked at and sets its mode, its frames and what the mode needs. Then both points make one step: straight,
 *      with a growing speed, softly along a sine by a given amount, or at a changing distance from the other point. A point that is tied to an actor
 *      keeps its place relative to that actor, so its place is changed over when the tie begins and ends. The places go out through the parent
 *      matrix; without one they go out as they are. An unknown command ends the task at once. 256 bytes of its stack are never used.
 * Entry: nothing; the running task holds the script. Exit: the camera's two places.
 */
void RunRubyTentacleCameraScript(void)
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

    task = &effect_tasks[current_effect_task];
    way = (SVECTOR *)0x1F800000;
    place = way + 1;
    wide = (VECTOR *)(place + 1);
    if (!battle_paused) {
        if (!task->frame) {
            ruby_tentacle_camera_eye.actor = -1;
            ruby_tentacle_camera_aim.actor = -1;
            ruby_tentacle_camera_eye.framesLeft = 0;
            ruby_tentacle_camera_aim.framesLeft = 0;
            task->frame = 1;
        }
        while (!ruby_tentacle_camera_eye.framesLeft || !ruby_tentacle_camera_aim.framesLeft) {
            command = *task->script++;
            if (command & OF_EYE) {
                ruby_tentacle_camera_point = &ruby_tentacle_camera_eye;
                ruby_tentacle_camera_other_point = &ruby_tentacle_camera_aim;
            } else {
                ruby_tentacle_camera_point = &ruby_tentacle_camera_aim;
                ruby_tentacle_camera_other_point = &ruby_tentacle_camera_eye;
            }
            ruby_tentacle_camera_point->mode = command & ~OF_EITHER;
            switch (ruby_tentacle_camera_point->mode) {
            case SET_PLACE:
                ruby_tentacle_camera_point->place.vx = *task->script++;
                ruby_tentacle_camera_point->place.vy = *task->script++;
                ruby_tentacle_camera_point->place.vz = *task->script++;
                break;
            case MOVE_STRAIGHT:
                ruby_tentacle_camera_point->framesLeft = ReadRubyTentacleCameraFrames(&task->script);
                ruby_tentacle_camera_point->step.vx = (*task->script++ - ruby_tentacle_camera_point->place.vx) / ruby_tentacle_camera_point->framesLeft;
                ruby_tentacle_camera_point->step.vy = (*task->script++ - ruby_tentacle_camera_point->place.vy) / ruby_tentacle_camera_point->framesLeft;
                ruby_tentacle_camera_point->step.vz = (*task->script++ - ruby_tentacle_camera_point->place.vz) / ruby_tentacle_camera_point->framesLeft;
                break;
            case KEEP_DISTANCE:
                way->vx = ruby_tentacle_camera_other_point->place.vx - ruby_tentacle_camera_point->place.vx;
                way->vy = ruby_tentacle_camera_other_point->place.vy - ruby_tentacle_camera_point->place.vy;
                way->vz = ruby_tentacle_camera_other_point->place.vz - ruby_tentacle_camera_point->place.vz;
                ruby_tentacle_camera_point->distance = SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz);
                ruby_tentacle_camera_point->second = ruby_tentacle_camera_point->place;
                ruby_tentacle_camera_point->framesLeft = ReadRubyTentacleCameraFrames(&task->script);
                way->vx = *task->script++;
                way->vy = *task->script++;
                way->vz = *task->script++;
                ruby_tentacle_camera_point->step.vx = (way->vx - ruby_tentacle_camera_point->place.vx) / ruby_tentacle_camera_point->framesLeft;
                ruby_tentacle_camera_point->step.vy = (way->vy - ruby_tentacle_camera_point->place.vy) / ruby_tentacle_camera_point->framesLeft;
                ruby_tentacle_camera_point->step.vz = (way->vz - ruby_tentacle_camera_point->place.vz) / ruby_tentacle_camera_point->framesLeft;
                switch (ruby_tentacle_camera_other_point->mode) {
                case MOVE_STRAIGHT:
                    place->vx = ruby_tentacle_camera_other_point->place.vx + ruby_tentacle_camera_other_point->step.vx * ruby_tentacle_camera_point->framesLeft;
                    place->vy = ruby_tentacle_camera_other_point->place.vy + ruby_tentacle_camera_other_point->step.vy * ruby_tentacle_camera_point->framesLeft;
                    place->vz = ruby_tentacle_camera_other_point->place.vz + ruby_tentacle_camera_other_point->step.vz * ruby_tentacle_camera_point->framesLeft;
                    break;
                default:
                    place->vx = ruby_tentacle_camera_other_point->place.vx;
                    place->vy = ruby_tentacle_camera_other_point->place.vy;
                    place->vz = ruby_tentacle_camera_other_point->place.vz;
                }
                way->vx -= place->vx;
                way->vy -= place->vy;
                way->vz -= place->vz;
                ruby_tentacle_camera_point->distanceStep = (SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz) - ruby_tentacle_camera_point->distance) / ruby_tentacle_camera_point->framesLeft;
                break;
            case SPEED_UP:
                ruby_tentacle_camera_point->framesLeft = ReadRubyTentacleCameraFrames(&task->script);
                way->vx = *task->script++ - ruby_tentacle_camera_point->place.vx;
                way->vy = *task->script++ - ruby_tentacle_camera_point->place.vy;
                way->vz = *task->script++ - ruby_tentacle_camera_point->place.vz;
                ruby_tentacle_camera_point->second.vx = (way->vx - ruby_tentacle_camera_point->step.vx * ruby_tentacle_camera_point->framesLeft) * 2 / (ruby_tentacle_camera_point->framesLeft * ruby_tentacle_camera_point->framesLeft);
                ruby_tentacle_camera_point->second.vy = (way->vy - ruby_tentacle_camera_point->step.vy * ruby_tentacle_camera_point->framesLeft) * 2 / (ruby_tentacle_camera_point->framesLeft * ruby_tentacle_camera_point->framesLeft);
                ruby_tentacle_camera_point->second.vz = (way->vz - ruby_tentacle_camera_point->step.vz * ruby_tentacle_camera_point->framesLeft) * 2 / (ruby_tentacle_camera_point->framesLeft * ruby_tentacle_camera_point->framesLeft);
                break;
            case MOVE_SOFTLY:
                ruby_tentacle_camera_point->framesLeft = ReadRubyTentacleCameraFrames(&task->script);
                ruby_tentacle_camera_point->softness = *task->script++;
                ruby_tentacle_camera_point->distance = 0;
                ruby_tentacle_camera_point->distanceStep = 0x1000 / ruby_tentacle_camera_point->framesLeft;
                ruby_tentacle_camera_point->second.vx = ruby_tentacle_camera_point->place.vx;
                ruby_tentacle_camera_point->second.vy = ruby_tentacle_camera_point->place.vy;
                ruby_tentacle_camera_point->second.vz = ruby_tentacle_camera_point->place.vz;
                ruby_tentacle_camera_point->step.vx = *task->script++ - ruby_tentacle_camera_point->place.vx;
                ruby_tentacle_camera_point->step.vy = *task->script++ - ruby_tentacle_camera_point->place.vy;
                ruby_tentacle_camera_point->step.vz = *task->script++ - ruby_tentacle_camera_point->place.vz;
                break;
            case SET_ACTOR:
                if (!(ruby_tentacle_camera_point->actor = *task->script++)) {
                    ruby_tentacle_camera_point->actor = task->actor;
                }
                ruby_tentacle_camera_point->bone = *task->script++;
                GetRubyTentacleScenePlace(ruby_tentacle_camera_point->actor, ruby_tentacle_camera_point->bone, task->parentMatrix, way);
                ruby_tentacle_camera_point->place.vx -= way->vx;
                ruby_tentacle_camera_point->place.vy -= way->vy;
                ruby_tentacle_camera_point->place.vz -= way->vz;
                break;
            case CLEAR_ACTOR:
                GetRubyTentacleScenePlace(ruby_tentacle_camera_point->actor, ruby_tentacle_camera_point->bone, task->parentMatrix, way);
                ruby_tentacle_camera_point->place.vx += way->vx;
                ruby_tentacle_camera_point->place.vy += way->vy;
                ruby_tentacle_camera_point->place.vz += way->vz;
                ruby_tentacle_camera_point->actor = -1;
                break;
            case STAY:
            case LEAVE_ALONE:
                ruby_tentacle_camera_point->framesLeft = ReadRubyTentacleCameraFrames(&task->script);
                break;
            case SET_VIEW_DISTANCE:
                battleViewDistance = *task->script++;
                break;
            default:
                task->state = -1;
                return;
            }
        }
        ruby_tentacle_camera_point = &ruby_tentacle_camera_eye;
        ruby_tentacle_camera_other_point = &ruby_tentacle_camera_aim;
        for (i = 0; i < 2; i++) {
            switch (ruby_tentacle_camera_point->mode) {
            case STAY:
                break;
            case SPEED_UP:
                ruby_tentacle_camera_point->step.vx += ruby_tentacle_camera_point->second.vx;
                ruby_tentacle_camera_point->step.vy += ruby_tentacle_camera_point->second.vy;
                ruby_tentacle_camera_point->step.vz += ruby_tentacle_camera_point->second.vz;
            case MOVE_STRAIGHT:
                ruby_tentacle_camera_point->place.vx += ruby_tentacle_camera_point->step.vx;
                ruby_tentacle_camera_point->place.vy += ruby_tentacle_camera_point->step.vy;
                ruby_tentacle_camera_point->place.vz += ruby_tentacle_camera_point->step.vz;
                break;
            case KEEP_DISTANCE:
                ruby_tentacle_camera_point->second.vx += ruby_tentacle_camera_point->step.vx;
                ruby_tentacle_camera_point->second.vy += ruby_tentacle_camera_point->step.vy;
                ruby_tentacle_camera_point->second.vz += ruby_tentacle_camera_point->step.vz;
                ruby_tentacle_camera_point->distance += ruby_tentacle_camera_point->distanceStep;
                wide->vx = ruby_tentacle_camera_other_point->place.vx - ruby_tentacle_camera_point->second.vx;
                wide->vy = ruby_tentacle_camera_other_point->place.vy - ruby_tentacle_camera_point->second.vy;
                wide->vz = ruby_tentacle_camera_other_point->place.vz - ruby_tentacle_camera_point->second.vz;
                VectorNormalS(wide, way);
                ruby_tentacle_camera_point->place.vx = ruby_tentacle_camera_other_point->place.vx - (way->vx * ruby_tentacle_camera_point->distance >> 12);
                ruby_tentacle_camera_point->place.vy = ruby_tentacle_camera_other_point->place.vy - (way->vy * ruby_tentacle_camera_point->distance >> 12);
                ruby_tentacle_camera_point->place.vz = ruby_tentacle_camera_other_point->place.vz - (way->vz * ruby_tentacle_camera_point->distance >> 12);
                break;
            case MOVE_SOFTLY:
                ruby_tentacle_camera_point->distance += ruby_tentacle_camera_point->distanceStep;
                part = ruby_tentacle_camera_point->distance;
                part = EaseRubyTentacleProgress(part, ruby_tentacle_camera_point->softness);
                ruby_tentacle_camera_point->place.vx = ruby_tentacle_camera_point->second.vx + (ruby_tentacle_camera_point->step.vx * part >> 12);
                ruby_tentacle_camera_point->place.vy = ruby_tentacle_camera_point->second.vy + (ruby_tentacle_camera_point->step.vy * part >> 12);
                ruby_tentacle_camera_point->place.vz = ruby_tentacle_camera_point->second.vz + (ruby_tentacle_camera_point->step.vz * part >> 12);
            }
            ruby_tentacle_camera_point->framesLeft--;
            ruby_tentacle_camera_point = &ruby_tentacle_camera_aim;
            ruby_tentacle_camera_other_point = &ruby_tentacle_camera_eye;
        }
    }
    if (task->parentMatrix) {
        if (ruby_tentacle_camera_eye.mode != LEAVE_ALONE) {
            SetRotMatrix(task->parentMatrix);
            SetTransMatrix(task->parentMatrix);
            if (ruby_tentacle_camera_eye.actor == -1) {
                RotTrans(&ruby_tentacle_camera_eye.place, wide, &flag);
            } else {
                GetRubyTentacleScenePlace(ruby_tentacle_camera_eye.actor, ruby_tentacle_camera_eye.bone, task->parentMatrix, way);
                way->vx += ruby_tentacle_camera_eye.place.vx;
                way->vy += ruby_tentacle_camera_eye.place.vy;
                way->vz += ruby_tentacle_camera_eye.place.vz;
                SetRotMatrix(task->parentMatrix);
                SetTransMatrix(task->parentMatrix);
                RotTrans(way, wide, &flag);
            }
            camera_eye.vx = wide->vx;
            camera_eye.vy = wide->vy;
            camera_eye.vz = wide->vz;
        }
        if (ruby_tentacle_camera_aim.mode != LEAVE_ALONE) {
            if (ruby_tentacle_camera_aim.actor == -1) {
                RotTrans(&ruby_tentacle_camera_aim.place, wide, &flag);
            } else {
                GetRubyTentacleScenePlace(ruby_tentacle_camera_aim.actor, ruby_tentacle_camera_aim.bone, task->parentMatrix, way);
                way->vx += ruby_tentacle_camera_aim.place.vx;
                way->vy += ruby_tentacle_camera_aim.place.vy;
                way->vz += ruby_tentacle_camera_aim.place.vz;
                SetRotMatrix(task->parentMatrix);
                SetTransMatrix(task->parentMatrix);
                RotTrans(way, wide, &flag);
            }
            camera_target.vx = wide->vx;
            camera_target.vy = wide->vy;
            camera_target.vz = wide->vz;
        }
    } else {
        if (ruby_tentacle_camera_eye.mode != LEAVE_ALONE) {
            camera_eye = ruby_tentacle_camera_eye.place;
        }
        if (ruby_tentacle_camera_aim.mode != LEAVE_ALONE) {
            camera_target = ruby_tentacle_camera_aim.place;
        }
    }
}
