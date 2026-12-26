/* The movements of the battle camera from one place to another, and the places beside a unit that it moves to. */
#include "battle_effects.h"

#define OWN_SCALE 0x1000                /* a unit drawn at its model's size */
#define NEAREST 0x100                   /* the camera's scale for a small unit is never below this */

/* An end of the camera on its way. */
typedef struct {
    s16 state;                          /* 0x00  -1 ends the task */
    s16 phase;                          /* 0x02 */
    s16 framesLeft;                     /* 0x04 */
    s16 toX, toY, toZ;                  /* 0x06 */
    s16 fromX, fromY, fromZ;            /* 0x0C */
    s16 script;                         /* 0x12  which of the three pairs of scripts it belongs to */
    s16 stepX, stepY, stepZ;            /* 0x14  16 times the way of one picture */
    s16 frames;                         /* 0x1A */
    s16 unk1C;                          /* 0x1C */
    s16 frame;                          /* 0x1E */
    u8 unk20[8];                        /* 0x20 */
} CameraMove;                           /* 0x28 bytes */

extern s16 currentCameraTask;
extern u8 cameraGlideOn;
extern u8 fixedCameraNumber;
extern SVECTOR camera_eye;
extern SVECTOR camera_target;
extern CameraMove cameraTasks[];
extern CameraEnd camera_eye_ends[];
extern CameraEnd camera_target_ends[];
extern CameraEnd glide_camera_eye[];
extern CameraEnd glide_camera_target[];
extern CameraShot formationCameras[];

s32 AddActorCameraLift(s32 height, u8 unit);
s16 GetCameraAxisDistance(s16 a, s16 b);
s32 GiveCameraStepSign(s32 way, s32 length);
void BeginEyeMove(s16 task);
void StepEyeMove(s16 task);
void BeginTargetMove(s16 task);
void StepTargetMove(s16 task);
void FitCameraOffsetToActor(s16 unit, u8 slot, u8 forTarget);
s32 EaseCameraValue(s32 from, s32 to, s32 frames, s32 frame);

/*
 * @routine battle 800BFF88 PutEyeAtActor
 * WHAT IT DOES: Puts the camera's eye beside a part of a unit, or beside the middle of everybody aimed at.
 * HOW: The distance stands in the first three words of fast RAM; beside a unit it is fitted to the unit first.
 * Entry: the unit or 15, the part, the eye, whether the unit is the one aimed at. Exit: camera_eye_ends[].
 */
void PutEyeAtActor(s16 unit, s16 bone, s16 slot, u8 forTarget)
{
    SVECTOR place;

    if (unit == ALL_TARGETS) {
        GetTargetsCentre(actionTargets, &place);
    } else {
        GetActorBonePosition(unit, bone, &place);
        FitCameraOffsetToActor(unit, slot, forTarget);
    }
    camera_eye_ends[slot].x = place.vx + WORK_A;
    camera_eye_ends[slot].y = place.vy + WORK_B;
    camera_eye_ends[slot].z = place.vz + WORK_C;
}

/*
 * @routine battle 800C0088 PutTargetAtActor
 * WHAT IT DOES: Aims the camera beside a part of a unit, or beside the middle of everybody aimed at.
 * HOW: The distance stands in the first three words of fast RAM; the unit's own lift is added to its height.
 * Entry: the unit or 15, the part, the target. Exit: camera_target_ends[].
 */
void PutTargetAtActor(s16 unit, s16 bone, s16 slot)
{
    SVECTOR place;

    if (unit == ALL_TARGETS) {
        GetTargetsCentre(actionTargets, &place);
    } else {
        GetActorBonePosition(unit, bone, &place);
        WORK_B = AddActorCameraLift(WORK_B, unit);
    }
    camera_target_ends[slot].x = place.vx + WORK_A;
    camera_target_ends[slot].y = place.vy + WORK_B;
    camera_target_ends[slot].z = place.vz + WORK_C;
}

/*
 * @routine battle 800C018C FindEyePlaceAtActor
 * WHAT IT DOES: Finds the place for the camera's eye beside a part of a unit without going there.
 * HOW: As PutEyeAtActor, but the place goes back to fast RAM.
 * Entry: the unit or 15, the part, the eye, whether the unit is the one aimed at. Exit: the first three words of fast RAM.
 */
void FindEyePlaceAtActor(s16 unit, s16 bone, u8 slot, u8 forTarget)
{
    SVECTOR place;

    if (unit == ALL_TARGETS) {
        GetTargetsCentre(actionTargets, &place);
    } else {
        GetActorBonePosition(unit, bone, &place);
        FitCameraOffsetToActor(unit, slot, forTarget);
    }
    WORK_A = place.vx + WORK_A;
    WORK_B = place.vy + WORK_B;
    WORK_C = place.vz + WORK_C;
}

/*
 * @routine battle 800C0254 FindTargetPlaceAtActor
 * WHAT IT DOES: Finds the place to aim the camera at beside a part of a unit without turning there.
 * HOW: As PutTargetAtActor, but the place goes back to fast RAM.
 * Entry: the unit or 15, the part. Exit: the first three words of fast RAM.
 */
void FindTargetPlaceAtActor(s16 unit, s16 bone)
{
    SVECTOR place;

    if (unit == ALL_TARGETS) {
        GetTargetsCentre(actionTargets, &place);
    } else {
        GetActorBonePosition(unit, bone, &place);
        WORK_B = AddActorCameraLift(WORK_B, unit);
    }
    WORK_A = place.vx + WORK_A;
    WORK_B = place.vy + WORK_B;
    WORK_C = place.vz + WORK_C;
}

/*
 * @routine battle 800C0314 AddActorCameraLift
 * WHAT IT DOES: Adds a unit's own lift to a height the camera aims at.
 * HOW: Script 1 leaves out a lift above 0.
 * Entry: the height, the unit. Exit: the height.
 */
s32 AddActorCameraLift(s32 height, u8 unit)
{
    if (battleModels[unit].actionScript == 1 && actorLooks[unit].cameraLift > 0) {
        return height;
    }
    return height + actorLooks[unit].cameraLift;
}

/*
 * @routine battle 800C03B8 GetCameraAxisDistance
 * WHAT IT DOES: Gives the distance between two places on one axis.
 * HOW: The root of the square, which takes the sign away.
 * Entry: the two places. Exit: the distance.
 */
s16 GetCameraAxisDistance(s16 a, s16 b)
{
    s32 way;

    way = a - b;
    return SquareRoot0(way * way);
}

/*
 * @routine battle 800C03FC GiveCameraStepSign
 * WHAT IT DOES: Gives a length the direction of a way.
 * HOW: A way below 0 turns the length round.
 * Entry: the way, the length. Exit: the length with its sign.
 */
s32 GiveCameraStepSign(s32 way, s32 length)
{
    if (way >= 0) {
        return length;
    }
    return -length;
}

/*
 * @routine battle 800C0410 MoveEyeTask
 * WHAT IT DOES: Task: moves the camera's eye from one place to another.
 * HOW: The first picture works out the steps, each picture goes one.
 * Entry: nothing. Exit: nothing.
 */
void MoveEyeTask(void)
{
    switch (cameraTasks[currentCameraTask].phase) {
    case 0:
        BeginEyeMove(currentCameraTask);
        StepEyeMove(currentCameraTask);
        break;
    case 1:
        StepEyeMove(currentCameraTask);
        break;
    }
}

/*
 * @routine battle 800C0480 BeginEyeMove
 * WHAT IT DOES: Prepares the way of the camera's eye.
 * HOW: A steady way gets an even step for each axis, in sixteenths. Otherwise the pictures are counted, for
 *      EaseCameraValue.
 * Entry: the task. Exit: nothing.
 */
void BeginEyeMove(s16 task)
{
    CameraMove *move;
    s16 length;
    s32 way;

    move = &cameraTasks[task];
    move->phase++;
    if (camera_eye_ends[move->script].steady == 0) {
        move->frame = 0;
        move->frames = move->framesLeft;
    } else {
        length = GetCameraAxisDistance(move->toX, move->fromX);
        way = GiveCameraStepSign(move->toX - move->fromX, length);
        move->stepX = (way + 1) * 16 / move->framesLeft;
        length = GetCameraAxisDistance(move->toY, move->fromY);
        way = GiveCameraStepSign(move->toY - move->fromY, length);
        move->stepY = (way + 1) * 16 / move->framesLeft;
        length = GetCameraAxisDistance(move->toZ, move->fromZ);
        way = GiveCameraStepSign(move->toZ - move->fromZ, length);
        move->stepZ = (way + 1) * 16 / move->framesLeft;
    }
}

/*
 * @routine battle 800C0630 StepEyeMove
 * WHAT IT DOES: Moves the camera's eye on by one picture.
 * HOW: The last picture sets the end itself and ends the task.
 * Entry: the task. Exit: camera_eye_ends[].
 */
void StepEyeMove(s16 task)
{
    CameraMove *move;

    move = &cameraTasks[task];
    if (move->framesLeft == 1) {
        move->state = -1;
        camera_eye_ends[move->script].x = move->toX;
        camera_eye_ends[move->script].y = move->toY;
        camera_eye_ends[move->script].z = move->toZ;
    } else {
        if (camera_eye_ends[move->script].steady == 0) {
            camera_eye_ends[move->script].x = EaseCameraValue(move->fromX, move->toX, move->frames, move->frame);
            camera_eye_ends[move->script].y = EaseCameraValue(move->fromY, move->toY, move->frames, move->frame);
            camera_eye_ends[move->script].z = EaseCameraValue(move->fromZ, move->toZ, move->frames, move->frame);
            move->frame++;
        } else {
            WORK_A = camera_eye_ends[move->script].x * 16;
            WORK_B = camera_eye_ends[move->script].y * 16;
            WORK_C = camera_eye_ends[move->script].z * 16;
            camera_eye_ends[move->script].x = (move->stepX + WORK_A) >> 4;
            camera_eye_ends[move->script].y = (move->stepY + WORK_B) >> 4;
            camera_eye_ends[move->script].z = (move->stepZ + WORK_C) >> 4;
        }
        move->framesLeft--;
    }
}

/*
 * @routine battle 800C0900 MoveTargetTask
 * WHAT IT DOES: Task: moves what the camera aims at from one place to another.
 * HOW: The first picture works out the steps, each picture goes one.
 * Entry: nothing. Exit: nothing.
 */
void MoveTargetTask(void)
{
    switch (cameraTasks[currentCameraTask].phase) {
    case 0:
        BeginTargetMove(currentCameraTask);
        StepTargetMove(currentCameraTask);
        break;
    case 1:
        StepTargetMove(currentCameraTask);
        break;
    }
}

/*
 * @routine battle 800C0970 BeginTargetMove
 * WHAT IT DOES: Prepares the way of what the camera aims at.
 * HOW: As BeginEyeMove. Here the byte before is the one that asks for a steady way.
 * Entry: the task. Exit: nothing.
 */
void BeginTargetMove(s16 task)
{
    CameraMove *move;
    s16 length;
    s32 way;

    move = &cameraTasks[task];
    move->phase++;
    if (camera_target_ends[move->script].smooth == 0) {
        move->frame = 0;
        move->frames = move->framesLeft;
    } else {
        length = GetCameraAxisDistance(move->toX, move->fromX);
        way = GiveCameraStepSign(move->toX - move->fromX, length);
        move->stepX = (way + 1) * 16 / move->framesLeft;
        length = GetCameraAxisDistance(move->toY, move->fromY);
        way = GiveCameraStepSign(move->toY - move->fromY, length);
        move->stepY = (way + 1) * 16 / move->framesLeft;
        length = GetCameraAxisDistance(move->toZ, move->fromZ);
        way = GiveCameraStepSign(move->toZ - move->fromZ, length);
        move->stepZ = (way + 1) * 16 / move->framesLeft;
    }
}

/*
 * @routine battle 800C0B20 StepTargetMove
 * WHAT IT DOES: Moves what the camera aims at on by one picture.
 * HOW: The last picture sets the end itself and ends the task.
 * Entry: the task. Exit: camera_target_ends[].
 */
void StepTargetMove(s16 task)
{
    CameraMove *move;

    move = &cameraTasks[task];
    if (move->framesLeft == 1) {
        move->state = -1;
        camera_target_ends[move->script].x = move->toX;
        camera_target_ends[move->script].y = move->toY;
        camera_target_ends[move->script].z = move->toZ;
    } else {
        if (camera_target_ends[move->script].smooth == 0) {
            camera_target_ends[move->script].x = EaseCameraValue(move->fromX, move->toX, move->frames, move->frame);
            camera_target_ends[move->script].y = EaseCameraValue(move->fromY, move->toY, move->frames, move->frame);
            camera_target_ends[move->script].z = EaseCameraValue(move->fromZ, move->toZ, move->frames, move->frame);
        } else {
            WORK_A = camera_target_ends[move->script].x * 16;
            WORK_B = camera_target_ends[move->script].y * 16;
            WORK_C = camera_target_ends[move->script].z * 16;
            camera_target_ends[move->script].x = (move->stepX + WORK_A) >> 4;
            camera_target_ends[move->script].y = (move->stepY + WORK_B) >> 4;
            camera_target_ends[move->script].z = (move->stepZ + WORK_C) >> 4;
        }
        move->frame++;
        move->framesLeft--;
    }
}

/*
 * @routine battle 800C0DD8 FitCameraOffsetToActor
 * WHAT IT DOES: Fits the distance between the camera and a unit to that unit.
 * HOW: Each axis has a scale of its own. A unit that is drawn small gets half of it, but 0x100 at least. When the eye asks
 *      for it, the distance is turned the way the unit looks: the way it rests for the one aimed at.
 * Entry: the unit, the eye, whether the unit is the one aimed at; the distance in the first three words of fast RAM.
 * Exit: the distance, in the same place.
 */
void FitCameraOffsetToActor(s16 unit, u8 slot, u8 forTarget)
{
    s32 scale;
    s32 product;
    s32 length;
    s32 angle;

    scale = actorLooks[unit].cameraScaleX;
    if (battleModels[unit].scale < OWN_SCALE) {
        scale = actorLooks[unit].cameraScaleX / 2;
        if (scale < NEAREST) {
            scale = NEAREST;
        }
    }
    product = scale * WORK_A;
    WORK_A = product >> 8;
    scale = actorLooks[unit].cameraScaleY;
    if (battleModels[unit].scale < OWN_SCALE) {
        scale = actorLooks[unit].cameraScaleY / 2;
        if (scale < NEAREST) {
            scale = NEAREST;
        }
    }
    product = scale * WORK_B;
    WORK_B = product >> 8;
    scale = actorLooks[unit].cameraScaleZ;
    if (battleModels[unit].scale < OWN_SCALE) {
        scale = actorLooks[unit].cameraScaleZ / 2;
        if (scale < NEAREST) {
            scale = NEAREST;
        }
    }
    product = scale * WORK_C;
    WORK_C = product >> 8;
    if (camera_eye_ends[slot].smooth != 0) {
        length = SquareRoot0(WORK_A * WORK_A + WORK_C * WORK_C);
        if (forTarget != 0) {
            angle = ratan2(WORK_A, WORK_C) + actorLooks[unit].restTurn;
        } else {
            angle = ratan2(WORK_A, WORK_C) + battleModels[unit].root.turn.vy;
        }
        WORK_A = rsin(angle) * length >> 12;
        WORK_C = rcos(angle) * length >> 12;
    }
}

/*
 * @routine battle 800C1104 GlideCameraTowardsFixed
 * WHAT IT DOES: Glides the camera back to the fixed camera of the formation.
 * HOW: The fourth pair of ends starts where the camera is now and goes half of the way on each axis. When no axis moves any
 *      more, cameraGlideOn says that it is there.
 * Entry: nothing. Exit: camera_eye_ends[3], camera_target_ends[3].
 */
void GlideCameraTowardsFixed(void)
{
    s32 eyeX, eyeY, eyeZ;
    s32 targetX, targetY, targetZ;

    glide_camera_eye[0].x = camera_eye.vx;
    glide_camera_eye[0].y = camera_eye.vy;
    glide_camera_eye[0].z = camera_eye.vz;
    glide_camera_target[0].x = camera_target.vx;
    glide_camera_target[0].y = camera_target.vy;
    glide_camera_target[0].z = camera_target.vz;
    if (cameraGlideOn != 0) {
        eyeX = formationCameras[fixedCameraNumber].eyeX - glide_camera_eye[0].x;
        eyeX /= 2;
        glide_camera_eye[0].x += eyeX;
        eyeY = formationCameras[fixedCameraNumber].eyeY - glide_camera_eye[0].y;
        eyeY /= 2;
        glide_camera_eye[0].y += eyeY;
        eyeZ = formationCameras[fixedCameraNumber].eyeZ - glide_camera_eye[0].z;
        eyeZ /= 2;
        glide_camera_eye[0].z += eyeZ;
        targetX = formationCameras[fixedCameraNumber].targetX - glide_camera_target[0].x;
        targetX /= 2;
        glide_camera_target[0].x += targetX;
        targetY = formationCameras[fixedCameraNumber].targetY - glide_camera_target[0].y;
        targetY /= 2;
        glide_camera_target[0].y += targetY;
        targetZ = formationCameras[fixedCameraNumber].targetZ - glide_camera_target[0].z;
        targetZ /= 2;
        glide_camera_target[0].z += targetZ;
        if (eyeX == 0 && eyeY == 0 && eyeZ == 0 && targetX == 0 && targetY == 0 && targetZ == 0) {
            cameraGlideOn = 0;
        }
    }
}

/*
 * @routine battle 800C1304 EaseCameraValue
 * WHAT IT DOES: Gives a value on its way between two others, slow at both ends.
 * HOW: The way follows half a turn of the cosine.
 * Entry: the start, the end, the number of pictures, the picture. Exit: the value.
 */
s32 EaseCameraValue(s32 from, s32 to, s32 frames, s32 frame)
{
    s32 way;

    way = to - from;
    return from + (rcos((s16)((frame << 11) / frames + 0x800)) + 0x1000) * way / 0x2000;
}
