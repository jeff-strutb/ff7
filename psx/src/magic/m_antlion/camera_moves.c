/* The camera of the effect: a task that reads a script of small numbers, with softer moves than the one of the summons. */
/* @build new early */
#include "ff7.h"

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
    s16 softness;               /* 28: of a soft move, see EaseWhirlsandShare */
    u8 unk2A[2];                /* 2A */
} CameraPoint;

/* Everything that shows one actor in the battle. */
typedef struct {
    u8 unk000[0x168];
    s16 x, y, z;                /* 168 */
    u8 unk16E[0xA2E];
} ActorState;

extern s16 current_effect_task;
extern volatile u8 battle_paused;
extern s16 battleViewDistance;
extern ActorState battleModels[];
extern SVECTOR camera_eye;
extern SVECTOR camera_target;
extern ScriptedEffectTask effect_tasks[];
extern CameraPoint whirlsand_eye;
extern CameraPoint whirlsand_aim;
extern CameraPoint *whirlsand_point;
extern CameraPoint *whirlsand_other_point;

extern s32 rsin(s32 angle);
extern s32 SquareRoot0(s32 n);
extern s32 VectorNormalS(VECTOR *v, SVECTOR *unit);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern void RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);
extern MATRIX *TransposeMatrix(MATRIX *m, MATRIX *result);
extern SVECTOR *ApplyMatrixSV(MATRIX *m, SVECTOR *v, SVECTOR *result);
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern s32 ReadWhirlsandCameraFrames(s16 **script);

/*
 * @routine m_antlion 801B0D60 EaseWhirlsandShare
 * WHAT IT DOES: Bends an even move so that it ends softly, or begins softly when the amount is below zero.
 * HOW: The upper bits of the amount tell how often the part goes through a sine. Its low eight bits then mix the result with the part as it came.
 * Entry: the part done, 0x1000 for all; the amount. Exit: the part to use.
 */
s32 EaseWhirlsandShare(s32 part, s32 amount)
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
 * @routine m_antlion 801B0E58 GetWhirlsandActorPlace
 * WHAT IT DOES: Tells where an actor or one of its bones is, as seen from a matrix.
 * HOW: Takes the matrix's place away and turns the rest by the opposite of its turn.
 * Entry: the actor, the bone or -1 for the actor's own place, the matrix, room for the place. Exit: the place.
 */
void GetWhirlsandActorPlace(s32 actor, s32 bone, MATRIX *base, SVECTOR *place)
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
 * @routine m_antlion 801B0F48 RunWhirlsandCamera
 * WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at, and sets how wide it sees.
 * HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the
 *      point looked at and sets its mode, its frames and what the mode needs. Then both points make one step: straight,
 *      with a growing speed, softly along a sine by a given amount, or at a changing distance from the other point. A point that is tied to an actor
 *      keeps its place relative to that actor, so its place is changed over when the tie begins and ends. The places go out through the parent
 *      matrix; without one they go out as they are. An unknown command ends the task at once. 256 bytes of its stack are never used.
 * Entry: nothing; the running task holds the script. Exit: the camera's two places.
 */
void RunWhirlsandCamera(void)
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
            whirlsand_eye.actor = -1;
            whirlsand_aim.actor = -1;
            whirlsand_eye.framesLeft = 0;
            whirlsand_aim.framesLeft = 0;
            task->frame = 1;
        }
        while (!whirlsand_eye.framesLeft || !whirlsand_aim.framesLeft) {
            command = *task->script++;
            if (command & OF_EYE) {
                whirlsand_point = &whirlsand_eye;
                whirlsand_other_point = &whirlsand_aim;
            } else {
                whirlsand_point = &whirlsand_aim;
                whirlsand_other_point = &whirlsand_eye;
            }
            whirlsand_point->mode = command & ~OF_EITHER;
            switch (whirlsand_point->mode) {
            case SET_PLACE:
                whirlsand_point->place.vx = *task->script++;
                whirlsand_point->place.vy = *task->script++;
                whirlsand_point->place.vz = *task->script++;
                break;
            case MOVE_STRAIGHT:
                whirlsand_point->framesLeft = ReadWhirlsandCameraFrames(&task->script);
                whirlsand_point->step.vx = (*task->script++ - whirlsand_point->place.vx) / whirlsand_point->framesLeft;
                whirlsand_point->step.vy = (*task->script++ - whirlsand_point->place.vy) / whirlsand_point->framesLeft;
                whirlsand_point->step.vz = (*task->script++ - whirlsand_point->place.vz) / whirlsand_point->framesLeft;
                break;
            case KEEP_DISTANCE:
                way->vx = whirlsand_other_point->place.vx - whirlsand_point->place.vx;
                way->vy = whirlsand_other_point->place.vy - whirlsand_point->place.vy;
                way->vz = whirlsand_other_point->place.vz - whirlsand_point->place.vz;
                whirlsand_point->distance = SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz);
                whirlsand_point->second = whirlsand_point->place;
                whirlsand_point->framesLeft = ReadWhirlsandCameraFrames(&task->script);
                way->vx = *task->script++;
                way->vy = *task->script++;
                way->vz = *task->script++;
                whirlsand_point->step.vx = (way->vx - whirlsand_point->place.vx) / whirlsand_point->framesLeft;
                whirlsand_point->step.vy = (way->vy - whirlsand_point->place.vy) / whirlsand_point->framesLeft;
                whirlsand_point->step.vz = (way->vz - whirlsand_point->place.vz) / whirlsand_point->framesLeft;
                switch (whirlsand_other_point->mode) {
                case MOVE_STRAIGHT:
                    place->vx = whirlsand_other_point->place.vx + whirlsand_other_point->step.vx * whirlsand_point->framesLeft;
                    place->vy = whirlsand_other_point->place.vy + whirlsand_other_point->step.vy * whirlsand_point->framesLeft;
                    place->vz = whirlsand_other_point->place.vz + whirlsand_other_point->step.vz * whirlsand_point->framesLeft;
                    break;
                default:
                    place->vx = whirlsand_other_point->place.vx;
                    place->vy = whirlsand_other_point->place.vy;
                    place->vz = whirlsand_other_point->place.vz;
                }
                way->vx -= place->vx;
                way->vy -= place->vy;
                way->vz -= place->vz;
                whirlsand_point->distanceStep = (SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz) - whirlsand_point->distance) / whirlsand_point->framesLeft;
                break;
            case SPEED_UP:
                whirlsand_point->framesLeft = ReadWhirlsandCameraFrames(&task->script);
                way->vx = *task->script++ - whirlsand_point->place.vx;
                way->vy = *task->script++ - whirlsand_point->place.vy;
                way->vz = *task->script++ - whirlsand_point->place.vz;
                whirlsand_point->second.vx = (way->vx - whirlsand_point->step.vx * whirlsand_point->framesLeft) * 2 / (whirlsand_point->framesLeft * whirlsand_point->framesLeft);
                whirlsand_point->second.vy = (way->vy - whirlsand_point->step.vy * whirlsand_point->framesLeft) * 2 / (whirlsand_point->framesLeft * whirlsand_point->framesLeft);
                whirlsand_point->second.vz = (way->vz - whirlsand_point->step.vz * whirlsand_point->framesLeft) * 2 / (whirlsand_point->framesLeft * whirlsand_point->framesLeft);
                break;
            case MOVE_SOFTLY:
                whirlsand_point->framesLeft = ReadWhirlsandCameraFrames(&task->script);
                whirlsand_point->softness = *task->script++;
                whirlsand_point->distance = 0;
                whirlsand_point->distanceStep = 0x1000 / whirlsand_point->framesLeft;
                whirlsand_point->second.vx = whirlsand_point->place.vx;
                whirlsand_point->second.vy = whirlsand_point->place.vy;
                whirlsand_point->second.vz = whirlsand_point->place.vz;
                whirlsand_point->step.vx = *task->script++ - whirlsand_point->place.vx;
                whirlsand_point->step.vy = *task->script++ - whirlsand_point->place.vy;
                whirlsand_point->step.vz = *task->script++ - whirlsand_point->place.vz;
                break;
            case SET_ACTOR:
                if (!(whirlsand_point->actor = *task->script++)) {
                    whirlsand_point->actor = task->actor;
                }
                whirlsand_point->bone = *task->script++;
                GetWhirlsandActorPlace(whirlsand_point->actor, whirlsand_point->bone, task->parentMatrix, way);
                whirlsand_point->place.vx -= way->vx;
                whirlsand_point->place.vy -= way->vy;
                whirlsand_point->place.vz -= way->vz;
                break;
            case CLEAR_ACTOR:
                GetWhirlsandActorPlace(whirlsand_point->actor, whirlsand_point->bone, task->parentMatrix, way);
                whirlsand_point->place.vx += way->vx;
                whirlsand_point->place.vy += way->vy;
                whirlsand_point->place.vz += way->vz;
                whirlsand_point->actor = -1;
                break;
            case STAY:
            case LEAVE_ALONE:
                whirlsand_point->framesLeft = ReadWhirlsandCameraFrames(&task->script);
                break;
            case SET_VIEW_DISTANCE:
                battleViewDistance = *task->script++;
                break;
            default:
                task->state = -1;
                return;
            }
        }
        whirlsand_point = &whirlsand_eye;
        whirlsand_other_point = &whirlsand_aim;
        for (i = 0; i < 2; i++) {
            switch (whirlsand_point->mode) {
            case STAY:
                break;
            case SPEED_UP:
                whirlsand_point->step.vx += whirlsand_point->second.vx;
                whirlsand_point->step.vy += whirlsand_point->second.vy;
                whirlsand_point->step.vz += whirlsand_point->second.vz;
            case MOVE_STRAIGHT:
                whirlsand_point->place.vx += whirlsand_point->step.vx;
                whirlsand_point->place.vy += whirlsand_point->step.vy;
                whirlsand_point->place.vz += whirlsand_point->step.vz;
                break;
            case KEEP_DISTANCE:
                whirlsand_point->second.vx += whirlsand_point->step.vx;
                whirlsand_point->second.vy += whirlsand_point->step.vy;
                whirlsand_point->second.vz += whirlsand_point->step.vz;
                whirlsand_point->distance += whirlsand_point->distanceStep;
                wide->vx = whirlsand_other_point->place.vx - whirlsand_point->second.vx;
                wide->vy = whirlsand_other_point->place.vy - whirlsand_point->second.vy;
                wide->vz = whirlsand_other_point->place.vz - whirlsand_point->second.vz;
                VectorNormalS(wide, way);
                whirlsand_point->place.vx = whirlsand_other_point->place.vx - (way->vx * whirlsand_point->distance >> 12);
                whirlsand_point->place.vy = whirlsand_other_point->place.vy - (way->vy * whirlsand_point->distance >> 12);
                whirlsand_point->place.vz = whirlsand_other_point->place.vz - (way->vz * whirlsand_point->distance >> 12);
                break;
            case MOVE_SOFTLY:
                whirlsand_point->distance += whirlsand_point->distanceStep;
                part = whirlsand_point->distance;
                part = EaseWhirlsandShare(part, whirlsand_point->softness);
                whirlsand_point->place.vx = whirlsand_point->second.vx + (whirlsand_point->step.vx * part >> 12);
                whirlsand_point->place.vy = whirlsand_point->second.vy + (whirlsand_point->step.vy * part >> 12);
                whirlsand_point->place.vz = whirlsand_point->second.vz + (whirlsand_point->step.vz * part >> 12);
            }
            whirlsand_point->framesLeft--;
            whirlsand_point = &whirlsand_aim;
            whirlsand_other_point = &whirlsand_eye;
        }
    }
    if (task->parentMatrix) {
        if (whirlsand_eye.mode != LEAVE_ALONE) {
            SetRotMatrix(task->parentMatrix);
            SetTransMatrix(task->parentMatrix);
            if (whirlsand_eye.actor == -1) {
                RotTrans(&whirlsand_eye.place, wide, &flag);
            } else {
                GetWhirlsandActorPlace(whirlsand_eye.actor, whirlsand_eye.bone, task->parentMatrix, way);
                way->vx += whirlsand_eye.place.vx;
                way->vy += whirlsand_eye.place.vy;
                way->vz += whirlsand_eye.place.vz;
                SetRotMatrix(task->parentMatrix);
                SetTransMatrix(task->parentMatrix);
                RotTrans(way, wide, &flag);
            }
            camera_eye.vx = wide->vx;
            camera_eye.vy = wide->vy;
            camera_eye.vz = wide->vz;
        }
        if (whirlsand_aim.mode != LEAVE_ALONE) {
            if (whirlsand_aim.actor == -1) {
                RotTrans(&whirlsand_aim.place, wide, &flag);
            } else {
                GetWhirlsandActorPlace(whirlsand_aim.actor, whirlsand_aim.bone, task->parentMatrix, way);
                way->vx += whirlsand_aim.place.vx;
                way->vy += whirlsand_aim.place.vy;
                way->vz += whirlsand_aim.place.vz;
                SetRotMatrix(task->parentMatrix);
                SetTransMatrix(task->parentMatrix);
                RotTrans(way, wide, &flag);
            }
            camera_target.vx = wide->vx;
            camera_target.vy = wide->vy;
            camera_target.vz = wide->vz;
        }
    } else {
        if (whirlsand_eye.mode != LEAVE_ALONE) {
            camera_eye = whirlsand_eye.place;
        }
        if (whirlsand_aim.mode != LEAVE_ALONE) {
            camera_target = whirlsand_aim.place;
        }
    }
}
