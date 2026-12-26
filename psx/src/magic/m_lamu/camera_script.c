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
extern CameraPoint ramuh_camera_eye;
extern CameraPoint ramuh_camera_aim;
extern CameraPoint *ramuh_camera_current;
extern CameraPoint *ramuh_camera_other;
extern s32 rsin(s32 angle);
extern s32 SquareRoot0(s32 n);
extern s32 VectorNormalS(VECTOR *v, SVECTOR *unit);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern void RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);
extern void ApplyRotMatrix(SVECTOR *v, VECTOR *result);
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern s32 ReadRamuhCameraFrames(s16 **script);

/*
 * @routine m_lamu 801B009C RunRamuhCamera
 * WHAT IT DOES: Runs a camera script: moves the camera's eye and the point it looks at.
 * HOW: While either point has no frames left, the script's next command is read. A command is for the eye or for the
 *      point looked at and sets its mode, its frames and what the mode needs. Then both points make one step: straight,
 *      with a growing speed, along a sine, or at a changing distance from the other point. The places
 *      go out through the parent matrix and may be added to an actor's place or bone. Without a parent
 *      matrix they go out as they are. An unknown command ends the task at once. 256 bytes of its stack are never used.
 * Entry: nothing; the running task holds the script. Exit: the camera's two places.
 */
void RunRamuhCamera(void)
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
            ramuh_camera_eye.actor = -1;
            ramuh_camera_aim.actor = -1;
            ramuh_camera_eye.framesLeft = 0;
            ramuh_camera_aim.framesLeft = 0;
            task->frame = 1;
        }
        while (!ramuh_camera_eye.framesLeft || !ramuh_camera_aim.framesLeft) {
            command = *task->script++;
            if (command & OF_EYE) {
                ramuh_camera_current = &ramuh_camera_eye;
                ramuh_camera_other = &ramuh_camera_aim;
            } else {
                ramuh_camera_current = &ramuh_camera_aim;
                ramuh_camera_other = &ramuh_camera_eye;
            }
            ramuh_camera_current->mode = command & ~OF_EITHER;
            switch (ramuh_camera_current->mode) {
            case STAY:
                ramuh_camera_current->framesLeft = ReadRamuhCameraFrames(&task->script);
                break;
            case SET_PLACE:
                ramuh_camera_current->place.vx = *task->script++;
                ramuh_camera_current->place.vy = *task->script++;
                ramuh_camera_current->place.vz = *task->script++;
                break;
            case MOVE_STRAIGHT:
                ramuh_camera_current->framesLeft = ReadRamuhCameraFrames(&task->script);
                ramuh_camera_current->step.vx = (*task->script++ - ramuh_camera_current->place.vx) / ramuh_camera_current->framesLeft;
                ramuh_camera_current->step.vy = (*task->script++ - ramuh_camera_current->place.vy) / ramuh_camera_current->framesLeft;
                ramuh_camera_current->step.vz = (*task->script++ - ramuh_camera_current->place.vz) / ramuh_camera_current->framesLeft;
                break;
            case KEEP_DISTANCE:
                way->vx = ramuh_camera_other->place.vx - ramuh_camera_current->place.vx;
                way->vy = ramuh_camera_other->place.vy - ramuh_camera_current->place.vy;
                way->vz = ramuh_camera_other->place.vz - ramuh_camera_current->place.vz;
                ramuh_camera_current->distance = SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz);
                ramuh_camera_current->second = ramuh_camera_current->place;
                ramuh_camera_current->framesLeft = ReadRamuhCameraFrames(&task->script);
                way->vx = *task->script++;
                way->vy = *task->script++;
                way->vz = *task->script++;
                ramuh_camera_current->step.vx = (way->vx - ramuh_camera_current->place.vx) / ramuh_camera_current->framesLeft;
                ramuh_camera_current->step.vy = (way->vy - ramuh_camera_current->place.vy) / ramuh_camera_current->framesLeft;
                ramuh_camera_current->step.vz = (way->vz - ramuh_camera_current->place.vz) / ramuh_camera_current->framesLeft;
                switch (ramuh_camera_other->mode) {
                case MOVE_STRAIGHT:
                    place->vx = ramuh_camera_other->place.vx + ramuh_camera_other->step.vx * ramuh_camera_other->framesLeft;
                    place->vy = ramuh_camera_other->place.vy + ramuh_camera_other->step.vy * ramuh_camera_other->framesLeft;
                    place->vz = ramuh_camera_other->place.vz + ramuh_camera_other->step.vz * ramuh_camera_other->framesLeft;
                    break;
                default:
                    place->vx = ramuh_camera_other->place.vx;
                    place->vy = ramuh_camera_other->place.vy;
                    place->vz = ramuh_camera_other->place.vz;
                }
                way->vx -= place->vx;
                way->vy -= place->vy;
                way->vz -= place->vz;
                ramuh_camera_current->distanceStep = (SquareRoot0(way->vx * way->vx + way->vy * way->vy + way->vz * way->vz) - ramuh_camera_current->distance) / ramuh_camera_current->framesLeft;
                break;
            case SPEED_UP:
                ramuh_camera_current->framesLeft = ReadRamuhCameraFrames(&task->script);
                way->vx = *task->script++ - ramuh_camera_current->place.vx;
                way->vy = *task->script++ - ramuh_camera_current->place.vy;
                way->vz = *task->script++ - ramuh_camera_current->place.vz;
                ramuh_camera_current->second.vx = (way->vx - ramuh_camera_current->step.vx * ramuh_camera_current->framesLeft) * 2 / (ramuh_camera_current->framesLeft * ramuh_camera_current->framesLeft);
                ramuh_camera_current->second.vy = (way->vy - ramuh_camera_current->step.vy * ramuh_camera_current->framesLeft) * 2 / (ramuh_camera_current->framesLeft * ramuh_camera_current->framesLeft);
                ramuh_camera_current->second.vz = (way->vz - ramuh_camera_current->step.vz * ramuh_camera_current->framesLeft) * 2 / (ramuh_camera_current->framesLeft * ramuh_camera_current->framesLeft);
                break;
            case MOVE_SOFTLY:
                ramuh_camera_current->framesLeft = ReadRamuhCameraFrames(&task->script);
                ramuh_camera_current->distance = 0;
                ramuh_camera_current->distanceStep = 0x1000 / ramuh_camera_current->framesLeft;
                ramuh_camera_current->second.vx = ramuh_camera_current->place.vx;
                ramuh_camera_current->second.vy = ramuh_camera_current->place.vy;
                ramuh_camera_current->second.vz = ramuh_camera_current->place.vz;
                ramuh_camera_current->step.vx = *task->script++ - ramuh_camera_current->place.vx;
                ramuh_camera_current->step.vy = *task->script++ - ramuh_camera_current->place.vy;
                ramuh_camera_current->step.vz = *task->script++ - ramuh_camera_current->place.vz;
                break;
            case SET_ACTOR:
                if (!(ramuh_camera_current->actor = *task->script++)) {
                    ramuh_camera_current->actor = task->actor;
                }
                ramuh_camera_current->bone = *task->script++;
                break;
            case CLEAR_ACTOR:
                ramuh_camera_current->actor = -1;
                break;
            default:
                task->state = -1;
                return;
            }
        }
        ramuh_camera_current = &ramuh_camera_eye;
        ramuh_camera_other = &ramuh_camera_aim;
        for (i = 0; i < 2; i++) {
            switch (ramuh_camera_current->mode) {
            case STAY:
                break;
            case SPEED_UP:
                ramuh_camera_current->step.vx += ramuh_camera_current->second.vx;
                ramuh_camera_current->step.vy += ramuh_camera_current->second.vy;
                ramuh_camera_current->step.vz += ramuh_camera_current->second.vz;
            case MOVE_STRAIGHT:
                ramuh_camera_current->place.vx += ramuh_camera_current->step.vx;
                ramuh_camera_current->place.vy += ramuh_camera_current->step.vy;
                ramuh_camera_current->place.vz += ramuh_camera_current->step.vz;
                break;
            case KEEP_DISTANCE:
                ramuh_camera_current->second.vx += ramuh_camera_current->step.vx;
                ramuh_camera_current->second.vy += ramuh_camera_current->step.vy;
                ramuh_camera_current->second.vz += ramuh_camera_current->step.vz;
                ramuh_camera_current->distance += ramuh_camera_current->distanceStep;
                wide->vx = ramuh_camera_other->place.vx - ramuh_camera_current->second.vx;
                wide->vy = ramuh_camera_other->place.vy - ramuh_camera_current->second.vy;
                wide->vz = ramuh_camera_other->place.vz - ramuh_camera_current->second.vz;
                VectorNormalS(wide, way);
                ramuh_camera_current->place.vx = ramuh_camera_other->place.vx - (way->vx * ramuh_camera_current->distance >> 12);
                ramuh_camera_current->place.vy = ramuh_camera_other->place.vy - (way->vy * ramuh_camera_current->distance >> 12);
                ramuh_camera_current->place.vz = ramuh_camera_other->place.vz - (way->vz * ramuh_camera_current->distance >> 12);
                break;
            case MOVE_SOFTLY:
                ramuh_camera_current->distance += ramuh_camera_current->distanceStep;
                part = ramuh_camera_current->distance;
                part = rsin(rsin(part / 4) / 4);
                ramuh_camera_current->place.vx = ramuh_camera_current->second.vx + (ramuh_camera_current->step.vx * part >> 12);
                ramuh_camera_current->place.vy = ramuh_camera_current->second.vy + (ramuh_camera_current->step.vy * part >> 12);
                ramuh_camera_current->place.vz = ramuh_camera_current->second.vz + (ramuh_camera_current->step.vz * part >> 12);
            }
            ramuh_camera_current->framesLeft--;
            ramuh_camera_current = &ramuh_camera_aim;
            ramuh_camera_other = &ramuh_camera_eye;
        }
    } else {
        return;
    }
    if (task->parentMatrix) {
        SetRotMatrix(task->parentMatrix);
        SetTransMatrix(task->parentMatrix);
        if (ramuh_camera_eye.actor == -1) {
            RotTrans(&ramuh_camera_eye.place, wide, &flag);
            camera_eye.vx = wide->vx;
            camera_eye.vy = wide->vy;
            camera_eye.vz = wide->vz;
        } else {
            ApplyRotMatrix(&ramuh_camera_eye.place, wide);
            if (ramuh_camera_eye.bone != -1) {
                GetActorBonePosition(ramuh_camera_eye.actor, ramuh_camera_eye.bone, way);
            } else {
                way->vx = battleModels[ramuh_camera_eye.actor].x;
                way->vy = battleModels[ramuh_camera_eye.actor].y;
                way->vz = battleModels[ramuh_camera_eye.actor].z;
            }
            camera_eye.vx = wide->vx + way->vx;
            camera_eye.vy = wide->vy + way->vy;
            camera_eye.vz = wide->vz + way->vz;
            SetRotMatrix(task->parentMatrix);
            SetTransMatrix(task->parentMatrix);
        }
        if (ramuh_camera_aim.actor == -1) {
            RotTrans(&ramuh_camera_aim.place, wide, &flag);
            camera_target.vx = wide->vx;
            camera_target.vy = wide->vy;
            camera_target.vz = wide->vz;
        } else {
            ApplyRotMatrix(&ramuh_camera_aim.place, wide);
            if (ramuh_camera_aim.bone != -1) {
                GetActorBonePosition(ramuh_camera_aim.actor, ramuh_camera_aim.bone, way);
            } else {
                way->vx = battleModels[ramuh_camera_aim.actor].x;
                way->vy = battleModels[ramuh_camera_aim.actor].y;
                way->vz = battleModels[ramuh_camera_aim.actor].z;
            }
            camera_target.vx = wide->vx + way->vx;
            camera_target.vy = wide->vy + way->vy;
            camera_target.vz = wide->vz + way->vz;
        }
    } else {
        camera_eye = ramuh_camera_eye.place;
        camera_target = ramuh_camera_aim.place;
    }
}
