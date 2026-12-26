/* The camera of a summon: a task that reads a script of small numbers. */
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
} CameraPoint;

/* Everything that shows one actor in the battle. */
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
extern u8 alexander_data[];
extern CameraPoint script_eye;
extern CameraPoint script_aim;
extern CameraPoint *script_point;
extern CameraPoint *script_other_point;
extern s16 camera_script_variables[];
extern s32 rsin(s32 angle);
extern s32 SquareRoot0(s32 n);
extern s32 VectorNormalS(VECTOR *v, SVECTOR *unit);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern void RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);
extern void ApplyRotMatrix(SVECTOR *v, VECTOR *result);
extern s32 StartEffectTask(void (*task)(void));
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern void StartAlexanderScene(void);

/*
 * @routine m_alex 801B0040 AlexanderEntry
 * WHAT IT DOES: The way into the summon.
 * HOW: Starts it and hands its data back to the battle.
 * Entry: nothing. Exit: the address of the data.
 */
u8 *AlexanderEntry(void)
{
    StartAlexanderScene();
    return alexander_data;
}

/*
 * @routine m_alex 801B0068 ReadAlexanderCameraFrames
 * WHAT IT DOES: Reads the next number of a script.
 * HOW: A number below zero stands for a variable, whose value is given in its place.
 * Entry: where the script's place is kept. Exit: the number; the place moves on.
 */
s32 ReadAlexanderCameraFrames(s16 **script)
{
    s32 n;

    n = *(*script)++;
    if (n < 0) {
        n = camera_script_variables[-n];
    }
    return n;
}

/*
 * @routine m_alex 801B00A4 RunAlexanderCamera
 * WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at.
 * HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the
 *      point looked at and sets its mode, its frames and what the mode needs. Then both points make one step: straight,
 *      with a growing speed, along a sine, or at a changing distance from the other point. The places
 *      go out through the parent matrix and may be added to an actor's place or bone. Without a parent
 *      matrix they go out as they are. An unknown command ends the task at once. 256 bytes of its stack are never used.
 * Entry: nothing; the running task holds the script. Exit: the camera's two places.
 */
void RunAlexanderCamera(void)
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
            script_eye.actor = -1;
            script_aim.actor = -1;
            script_eye.framesLeft = 0;
            script_aim.framesLeft = 0;
            task->frame = 1;
        }
        while (!script_eye.framesLeft || !script_aim.framesLeft) {
            command = *task->script++;
            if (command & OF_EYE) {
                script_point = &script_eye;
                script_other_point = &script_aim;
            } else {
                script_point = &script_aim;
                script_other_point = &script_eye;
            }
            script_point->mode = command & ~OF_EITHER;
            switch (script_point->mode) {
            case SET_PLACE:
                script_point->place.vx = *task->script++;
                script_point->place.vy = *task->script++;
                script_point->place.vz = *task->script++;
                break;
            case MOVE_STRAIGHT:
                script_point->framesLeft = ReadAlexanderCameraFrames(&task->script);
                script_point->step.vx = (*task->script++ - script_point->place.vx) / script_point->framesLeft;
                script_point->step.vy = (*task->script++ - script_point->place.vy) / script_point->framesLeft;
                script_point->step.vz = (*task->script++ - script_point->place.vz) / script_point->framesLeft;
                break;
            case KEEP_DISTANCE:
                way->vx = script_other_point->place.vx - script_point->place.vx;
                way->vy = script_other_point->place.vy - script_point->place.vy;
                way->vz = script_other_point->place.vz - script_point->place.vz;
                script_point->distance = SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz);
                script_point->second = script_point->place;
                script_point->framesLeft = ReadAlexanderCameraFrames(&task->script);
                way->vx = *task->script++;
                way->vy = *task->script++;
                way->vz = *task->script++;
                script_point->step.vx = (way->vx - script_point->place.vx) / script_point->framesLeft;
                script_point->step.vy = (way->vy - script_point->place.vy) / script_point->framesLeft;
                script_point->step.vz = (way->vz - script_point->place.vz) / script_point->framesLeft;
                switch (script_other_point->mode) {
                case MOVE_STRAIGHT:
                    place->vx = script_other_point->place.vx + script_other_point->step.vx * script_other_point->framesLeft;
                    place->vy = script_other_point->place.vy + script_other_point->step.vy * script_other_point->framesLeft;
                    place->vz = script_other_point->place.vz + script_other_point->step.vz * script_other_point->framesLeft;
                    break;
                default:
                    place->vx = script_other_point->place.vx;
                    place->vy = script_other_point->place.vy;
                    place->vz = script_other_point->place.vz;
                }
                way->vx -= place->vx;
                way->vy -= place->vy;
                way->vz -= place->vz;
                script_point->distanceStep = (SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz) - script_point->distance) / script_point->framesLeft;
                break;
            case SPEED_UP:
                script_point->framesLeft = ReadAlexanderCameraFrames(&task->script);
                way->vx = *task->script++ - script_point->place.vx;
                way->vy = *task->script++ - script_point->place.vy;
                way->vz = *task->script++ - script_point->place.vz;
                script_point->second.vx = (way->vx - script_point->step.vx * script_point->framesLeft) * 2 / (script_point->framesLeft * script_point->framesLeft);
                script_point->second.vy = (way->vy - script_point->step.vy * script_point->framesLeft) * 2 / (script_point->framesLeft * script_point->framesLeft);
                script_point->second.vz = (way->vz - script_point->step.vz * script_point->framesLeft) * 2 / (script_point->framesLeft * script_point->framesLeft);
                break;
            case MOVE_SOFTLY:
                script_point->framesLeft = ReadAlexanderCameraFrames(&task->script);
                script_point->distance = 0;
                script_point->distanceStep = 0x1000 / script_point->framesLeft;
                script_point->second.vx = script_point->place.vx;
                script_point->second.vy = script_point->place.vy;
                script_point->second.vz = script_point->place.vz;
                script_point->step.vx = *task->script++ - script_point->place.vx;
                script_point->step.vy = *task->script++ - script_point->place.vy;
                script_point->step.vz = *task->script++ - script_point->place.vz;
                break;
            case SET_ACTOR:
                if (!(script_point->actor = *task->script++)) {
                    script_point->actor = task->actor;
                }
                script_point->bone = *task->script++;
                break;
            case CLEAR_ACTOR:
                script_point->actor = -1;
                break;
            case STAY:
            case LEAVE_ALONE:
                script_point->framesLeft = ReadAlexanderCameraFrames(&task->script);
                break;
            default:
                task->state = -1;
                return;
            }
        }
        script_point = &script_eye;
        script_other_point = &script_aim;
        for (i = 0; i < 2; i++) {
            switch (script_point->mode) {
            case STAY:
                break;
            case SPEED_UP:
                script_point->step.vx += script_point->second.vx;
                script_point->step.vy += script_point->second.vy;
                script_point->step.vz += script_point->second.vz;
            case MOVE_STRAIGHT:
                script_point->place.vx += script_point->step.vx;
                script_point->place.vy += script_point->step.vy;
                script_point->place.vz += script_point->step.vz;
                break;
            case KEEP_DISTANCE:
                script_point->second.vx += script_point->step.vx;
                script_point->second.vy += script_point->step.vy;
                script_point->second.vz += script_point->step.vz;
                script_point->distance += script_point->distanceStep;
                wide->vx = script_other_point->place.vx - script_point->second.vx;
                wide->vy = script_other_point->place.vy - script_point->second.vy;
                wide->vz = script_other_point->place.vz - script_point->second.vz;
                VectorNormalS(wide, way);
                script_point->place.vx = script_other_point->place.vx - (way->vx * script_point->distance >> 12);
                script_point->place.vy = script_other_point->place.vy - (way->vy * script_point->distance >> 12);
                script_point->place.vz = script_other_point->place.vz - (way->vz * script_point->distance >> 12);
                break;
            case MOVE_SOFTLY:
                script_point->distance += script_point->distanceStep;
                part = script_point->distance;
                part = rsin(rsin(part / 4) / 4);
                script_point->place.vx = script_point->second.vx + (script_point->step.vx * part >> 12);
                script_point->place.vy = script_point->second.vy + (script_point->step.vy * part >> 12);
                script_point->place.vz = script_point->second.vz + (script_point->step.vz * part >> 12);
            }
            script_point->framesLeft--;
            script_point = &script_aim;
            script_other_point = &script_eye;
        }
    }
    if (task->parentMatrix) {
        if (script_eye.mode != LEAVE_ALONE) {
            SetRotMatrix(task->parentMatrix);
            SetTransMatrix(task->parentMatrix);
            if (script_eye.actor == -1) {
                RotTrans(&script_eye.place, wide, &flag);
                camera_eye.vx = wide->vx;
                camera_eye.vy = wide->vy;
                camera_eye.vz = wide->vz;
            } else {
                ApplyRotMatrix(&script_eye.place, wide);
                if (script_eye.bone != -1) {
                    GetActorBonePosition(script_eye.actor, script_eye.bone, way);
                } else {
                    way->vx = battleModels[script_eye.actor].x;
                    way->vy = battleModels[script_eye.actor].y;
                    way->vz = battleModels[script_eye.actor].z;
                }
                camera_eye.vx = wide->vx + way->vx;
                camera_eye.vy = wide->vy + way->vy;
                camera_eye.vz = wide->vz + way->vz;
                SetRotMatrix(task->parentMatrix);
                SetTransMatrix(task->parentMatrix);
            }
        }
        if (script_aim.mode != LEAVE_ALONE) {
            if (script_aim.actor == -1) {
                RotTrans(&script_aim.place, wide, &flag);
                camera_target.vx = wide->vx;
                camera_target.vy = wide->vy;
                camera_target.vz = wide->vz;
            } else {
                ApplyRotMatrix(&script_aim.place, wide);
                if (script_aim.bone != -1) {
                    GetActorBonePosition(script_aim.actor, script_aim.bone, way);
                } else {
                    way->vx = battleModels[script_aim.actor].x;
                    way->vy = battleModels[script_aim.actor].y;
                    way->vz = battleModels[script_aim.actor].z;
                }
                camera_target.vx = wide->vx + way->vx;
                camera_target.vy = wide->vy + way->vy;
                camera_target.vz = wide->vz + way->vz;
            }
        }
    } else {
        if (script_eye.mode != LEAVE_ALONE) {
            camera_eye = script_eye.place;
        }
        if (script_aim.mode != LEAVE_ALONE) {
            camera_target = script_aim.place;
        }
    }
}

/*
 * @routine m_alex 801B10C0 CameraScriptStart
 * WHAT IT DOES: Starts the task that runs a camera script.
 * HOW: Takes a free task and gives it what the script needs.
 * Entry: the script, the matrix its places are measured in, the actor it means by 0. Exit: nothing.
 */
void CameraScriptStart(s16 *script, MATRIX *parentMatrix, s32 actor)
{
    ScriptedEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunAlexanderCamera)];
    task->script = script;
    task->parentMatrix = parentMatrix;
    task->actor = actor;
}
