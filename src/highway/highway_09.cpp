/* @flags /Od /Ob1 */
#include "game.h"

/* WHAT IT DOES: Makes the camera of the chase and sets the view.
 * HOW: Puts the camera to its start, moves it to its place, and sets a view angle of 56.15
 *      degrees with planes at 50 and 40000. The depth of the display is set very close to 0.
 * Entry: nothing.
 * Exit: returns this. */
/* @implements 0x00659E70 ff7 Object::MakeHighwayCamera */
HighwayCameraStart *Object::MakeHighwayCamera(void)
{
    int cameraMatrix[16];
    float cameraMove;
    float moveY;
    float ownMoveZ;
    int view[16];

    ((HighwayCameraStart *)this)->graphics = GetGraphicsState();
    this->ResetHighwayCamera();
    cameraMove = (float)-((HighwayCameraStart *)this)->eyeX * 1.0f;
    moveY = (float)-((HighwayCameraStart *)this)->eyeY * 1.0f;
    ownMoveZ = (float)-((HighwayCameraStart *)this)->eyeZ * 1.0f;
    MakeIdentityMatrix((Matrix4 *)cameraMatrix);
    MakeMoveMatrix((MoveVector *)&cameraMove, (Matrix4 *)cameraMatrix);
    SetCameraMatrix((int)cameraMatrix, ((HighwayCameraStart *)this)->graphics);
    MakeIdentityMatrix((Matrix4 *)view);
    SetViewMatrix((int)view, ((HighwayCameraStart *)this)->graphics);
    SetSnowboardView(((HighwayCameraStart *)this)->graphics);
    ((HighwayCameraStart *)this)->viewWidth = (float)((HighwayCameraStart *)this)->graphics->viewportWidth;
    ((HighwayCameraStart *)this)->viewHeight = (float)((HighwayCameraStart *)this)->graphics->viewportHeight;
    ((HighwayCameraStart *)this)->viewLeft = (float)((HighwayCameraStart *)this)->graphics->viewportX;
    ((HighwayCameraStart *)this)->viewTop = (float)((HighwayCameraStart *)this)->graphics->viewportY;
    ((int (*)(int, int, int, int, int, int, int, int))SetProjection)(0x4260999a, 0x42480000, 0x471c4000, 0, 0, *(int *)((char *)this + 176), *(int *)((char *)this + 176), (int)((HighwayCameraStart *)this)->graphics);
    ((HighwayCameraStart *)this)->depthRange = 0x471c0e00;
    ((HighwayCameraStart *)this)->flatDepth = 0x38000000;
    return (HighwayCameraStart *)this;
}

/* WHAT IT DOES: Puts the camera back to its start.
 * HOW: Finds blocks 32 and 33 of the game file, takes camera kind 7, 6 or 1 from the low bits
 *      of the view flags and clears the places.
 * Entry: this = the camera
 * Exit: nothing */
/* @implements 0x0065A033 ff7 Object::ResetHighwayCamera */
void Object::ResetHighwayCamera(void)
{
    ((HighwayCameraReset *)this)->pathLengths = HighwayBlock(32);
    ((HighwayCameraReset *)this)->pathStarts = HighwayBlock(33);
    if (highwayViewFlags & 1) {
        ((HighwayCameraReset *)this)->kind = 7;
    } else if (highwayViewFlags & 2) {
        ((HighwayCameraReset *)this)->kind = 6;
    } else {
        ((HighwayCameraReset *)this)->kind = 1;
    }
    ((HighwayCameraReset *)this)->eyeX = 0;
    ((HighwayCameraReset *)this)->eyeY = 0;
    ((HighwayCameraReset *)this)->eyeZ = -0x7d0;
    ((HighwayCameraReset *)this)->originX = 0;
    ((HighwayCameraReset *)this)->originY = 0;
    ((HighwayCameraReset *)this)->originZ = 0;
    ((HighwayCameraReset *)this)->targetX = 0;
    ((HighwayCameraReset *)this)->targetY = 0;
    ((HighwayCameraReset *)this)->targetZ = 0;
    ((HighwayCameraReset *)this)->targetSide = 0;
    ((HighwayCameraReset *)this)->targetHeight = 0;
    ((HighwayCameraReset *)this)->targetForward = 0;
    ((HighwayCameraReset *)this)->eyeSide = 0;
    ((HighwayCameraReset *)this)->eyeHeight = 0;
    ((HighwayCameraReset *)this)->eyeForward = -500;
    ((HighwayCameraReset *)this)->lift = 0;
    ((HighwayCameraReset *)this)->roadsideDistance = 0;
    ((HighwayCameraReset *)this)->roadsideSide = 0;
    ((HighwayCameraReset *)this)->roadsideHeight = 0;
    ((HighwayCameraReset *)this)->spareZero = 0;
}

/* WHAT IT DOES: Moves the camera by a step.
 * HOW: Multiplies the camera matrix by the matrix of the move. Nothing calls it.
 * Entry: the step x, y, z, floats handed on as whole words.
 * Exit: nothing. */
/* @implements 0x0065A1CA ff7 Object::ShiftHighwayCamera */
void Object::ShiftHighwayCamera(int stepX, int stepY, int stepZ)
{
    int step;
    int moveY;
    int thisStepZ;
    int ownMoveMatrix[16];

    step = stepX;
    moveY = stepY;
    thisStepZ = stepZ;
    MakeMoveMatrix((MoveVector *)&step, (Matrix4 *)ownMoveMatrix);
    MultiplyCameraMatrix((int)ownMoveMatrix, (ViewOwner *)*(int *)this);
}

/* WHAT IT DOES: Sets the place in the camera matrix.
 * HOW: Writes the three values into the fourth row. Nothing calls it.
 * Entry: x, y, z, floats handed on as whole words.
 * Exit: nothing. */
/* @implements 0x0065A20D ff7 Object::SetHighwayCameraShift */
void Object::SetHighwayCameraShift(int shiftX, int shiftY, int shiftZ)
{
    Matrix4 *matrix;

    matrix = highwayMatrices->cameraMatrix;
    *(int *)((char *)matrix + 48) = shiftX;
    *(int *)((char *)matrix + 52) = shiftY;
    *(int *)((char *)matrix + 56) = shiftZ;
}

/* WHAT IT DOES: Turns the camera about one axis.
 * HOW: Multiplies the camera matrix by the matrix of the turn. Nothing calls it.
 * Entry: the axis, 0 for x, 1 for y, 2 for z; the angle in degrees, a float handed on as a
 *        whole word.
 * Exit: nothing. */
/* @implements 0x0065A241 ff7 Object::TurnHighwayCamera */
void Object::TurnHighwayCamera(int axis, int angle)
{
    int turnMatrix[16];

    if (!axis) {
        ((int (*)(int, int))MakeRotationMatrixX)(angle, (int)turnMatrix);
    } else if (axis == 1) {
        ((int (*)(int, int))MakeRotationMatrixY)(angle, (int)turnMatrix);
    } else if (axis == 2) {
        ((int (*)(int, int))MakeRotationMatrixZ)(angle, (int)turnMatrix);
    }
    MultiplyCameraMatrix((int)turnMatrix, (ViewOwner *)*(int *)this);
}

/* WHAT IT DOES: Moves the camera in the way that is chosen.
 * HOW: Kind 7 rides on the middle of the road, 180 above it, and looks along it. Kind 6 leaves
 *      the camera where it is. All others are worked out by AimHighwayCamera.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0065A2A8 ff7 Object::RunHighwayCamera */
void Object::RunHighwayCamera(void)
{
    int eyePlace;
    int eyePlaceY;
    int theEyePlaceZ;
    int unusedHeld;
    int turnMatrix[8];
    int viewMatrix[16];
    float eyeMove;
    float ownEyeMoveY;
    float eyeMoveZ;
    int turned;
    int thisTurnedMoveY;
    int theTurnedMoveZ;
    int angles[2];

    if (((HighwayCameraKind *)this)->kind == 7) {
        ((Object *)highwayRoad)->HighwayPlaceAt(highwayDistance + 0x2300, 0, (HighwayEffect *)&eyePlace, (EffectScratchVector *)angles);
        PsxRotMatrix((EffectScratchVector *)angles, (PsxTurnMatrix *)turnMatrix);
        PsxMatrixToFloat((PsxMatrix *)turnMatrix, (Matrix4 *)viewMatrix);
        KeepMatrixRotation((Matrix4 *)viewMatrix);
        eyeMove = (float)-eyePlace * 1.0f;
        ownEyeMoveY = (float)-(eyePlaceY - 180) * 1.0f;
        eyeMoveZ = (float)-theEyePlaceZ * 1.0f;
        TransformPoint((int)viewMatrix, (int)&eyeMove, (int)&turned);
        *(Block64 *)highwayMatrices->cameraMatrix = *(Block64 *)viewMatrix;
        *(int *)((char *)highwayMatrices->cameraMatrix + 48) = turned;
        *(int *)((char *)highwayMatrices->cameraMatrix + 52) = thisTurnedMoveY;
        *(int *)((char *)highwayMatrices->cameraMatrix + 56) = theTurnedMoveZ;
    } else if (((HighwayCameraKind *)this)->kind == 6) {
    } else {
        this->AimHighwayCamera(highwayViewDistance);
    }
}

/* WHAT IT DOES: Moves the camera, and sets how loud and from which side the others are heard.
 * HOW: For each of the actors on the road it works out the way to the camera and its length.
 *      Cloud and the nearest of the others set volume and side of their sounds; the volume is
 *      127 less a thirty-second part of the distance, 37 at least. Then the place and the
 *      target of the camera are set by its kind, the camera is lifted when an actor is closer
 *      than 800 or Cloud is far ahead, and the angles come from the line between the two
 *      points. Kind 1 stands behind Cloud and moves against him to the side, kind 4 adds a path
 *      to that and ends as kind 1, kind 5 stands beside the road, kind 0 has fixed steps. The
 *      roll of the road is taken over. Everything is drawn around the target.
 * Entry: this = the camera; viewDistance = the place along the road
 * Exit: the camera and the matrices made from it are set */
/* @implements 0x0065A3EC ff7 Object::AimHighwayCamera */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void Object::AimHighwayCamera(int viewDistance)
{
    u8 myRolls;
    HighwayBackdropFlags *ownBackdrop;
    int moveMatrix[4];
    int theMoveShift[2];
    int shiftZArea[2];
    int theWayX;
    int myWayY;
    int wayZSpace[78];
    HighwayFilmedActor *theState;
    int thisQuietness[20];
    int rolledMatrixStore[8];
    int myDirection[2];
    int ownDirectionZ[78];
    int theFrontLift;
    int i;
    PsxMatrix *root;
    int distancesNow[20];
    int levelMatrixSpace[8];
    int mySide;
    int roll[8];
    s16 rollTurnSpace[4] = {0, 0, 0};
    int toTarget[4] = {0, 0, 0};
    int unit_line_kept[4] = {0, 0, 0};
    s16 cameraAnglesHeld[4] = {0, 0, 0};
    s16 roadAngles[4] = {0, 0, 0};
    s16 eyeShift[4] = {0, 0, 0};
    s16 curTargetStep[4] = {0, 0, 0};
    int turn_matrix_cur[8];

    theState = 0;
    root = 0;
    i = 0;
    theState = (HighwayFilmedActor *)(i * 424 + (int)&highwayActors[0].mode);
    root = highwayActors[i].rootPart;
    *(int *)((char *)&theWayX + i * 16) = root->transX - ((HighwayCameraWork *)this)->eyeX;
    *(int *)((char *)&myWayY + i * 16) = root->transY - ((HighwayCameraWork *)this)->eyeY;
    *(int *)((char *)wayZSpace + i * 16) = root->transZ - ((HighwayCameraWork *)this)->eyeZ;
    distancesNow[i] = HighwayRoot(*(int *)((char *)&theWayX + i * 16) * *(int *)((char *)&theWayX + i * 16) + *(int *)((char *)&myWayY + i * 16) * *(int *)((char *)&myWayY + i * 16) + *(int *)((char *)wayZSpace + i * 16) * *(int *)((char *)wayZSpace + i * 16));
    thisQuietness[i] = distancesNow[i] >> 5;
    PsxVectorNormal((EffectScratchWork *)((int)&theWayX + i * 16), (EffectScratchWork *)((int)myDirection + i * 16));
    mySide = highwayCameraHeading - (PsxArcTan(*(int *)((char *)ownDirectionZ + i * 16), *(int *)((char *)myDirection + i * 16)) - 0x400);
    if (mySide > 0x800) {
        mySide -= 0x1000;
    }
    if (mySide < -0x800) {
        mySide += 0x1000;
    }
    mySide >>= 2;
    mySide += 64;
    if (mySide > 127) {
        mySide = 127;
    }
    if (mySide < 0) {
        mySide = 0;
    }
    if (thisQuietness[i] > 90) {
        thisQuietness[i] = 90;
    }
    if (thisQuietness[i] < 0) {
        thisQuietness[i] = 0;
    }
    cloudLoudness = 127 - thisQuietness[i];
    cloudLoudnessCopy = 127 - thisQuietness[i];
    SetHighwaySoundSide(mySide, 2);
    SetHighwaySoundSide(mySide, 4);
    SetHighwaySoundVolume(cloudLoudness, 1);
    SetHighwaySoundVolume(cloudLoudness, 4);
    ((HighwayCameraWork *)this)->nearestDistance = distancesNow[0];
    ((HighwayCameraWork *)this)->nearestEnemyDistance = 0x7fffffff;
    ((HighwayCameraWork *)this)->nearestEnemy = 0;
    for (i = 1; i <= 5; i++) {
        theState = (HighwayFilmedActor *)(i * 424 + (int)&highwayActors[0].mode);
        if (!highwayActors[i].rootPart) {
            continue;
        }
        root = highwayActors[i].rootPart;
        *(int *)((char *)&theWayX + i * 16) = root->transX - ((HighwayCameraWork *)this)->eyeX;
        *(int *)((char *)&myWayY + i * 16) = root->transY - ((HighwayCameraWork *)this)->eyeY;
        *(int *)((char *)wayZSpace + i * 16) = root->transZ - ((HighwayCameraWork *)this)->eyeZ;
        distancesNow[i] = HighwayRoot(*(int *)((char *)&theWayX + i * 16) * *(int *)((char *)&theWayX + i * 16) + *(int *)((char *)&myWayY + i * 16) * *(int *)((char *)&myWayY + i * 16) + *(int *)((char *)wayZSpace + i * 16) * *(int *)((char *)wayZSpace + i * 16));
        thisQuietness[i] = distancesNow[i] >> 5;
        if (distancesNow[i] < ((HighwayCameraWork *)this)->nearestDistance && (i >= 1 && theState->mode != 5)) {
            ((HighwayCameraWork *)this)->nearestDistance = distancesNow[i];
        }
        if (distancesNow[i] < ((HighwayCameraWork *)this)->nearestEnemyDistance && (i >= 2 && theState->mode != 5)) {
            ((HighwayCameraWork *)this)->nearestEnemy = i;
            ((HighwayCameraWork *)this)->nearestEnemyDistance = distancesNow[i];
        }
    }
    if (((HighwayCameraWork *)this)->nearestEnemy) {
        PsxVectorNormal((EffectScratchWork *)((int)&theWayX + ((HighwayCameraWork *)this)->nearestEnemy * 16), (EffectScratchWork *)((int)myDirection + ((HighwayCameraWork *)this)->nearestEnemy * 16));
        mySide = highwayCameraHeading - (PsxArcTan(*(int *)((char *)ownDirectionZ + ((HighwayCameraWork *)this)->nearestEnemy * 16), *(int *)((char *)myDirection + ((HighwayCameraWork *)this)->nearestEnemy * 16)) - 0x400);
        if (mySide > 0x800) {
            mySide -= 0x1000;
        }
        if (mySide < -0x800) {
            mySide += 0x1000;
        }
        mySide >>= 2;
        mySide += 64;
        if (mySide > 127) {
            mySide = 127;
        }
        if (mySide < 0) {
            mySide = 0;
        }
        if (thisQuietness[((HighwayCameraWork *)this)->nearestEnemy] > 90) {
            thisQuietness[((HighwayCameraWork *)this)->nearestEnemy] = 90;
        }
        if (thisQuietness[((HighwayCameraWork *)this)->nearestEnemy] < 0) {
            thisQuietness[((HighwayCameraWork *)this)->nearestEnemy] = 0;
        }
        nearestEnemyLoudness = 127 - thisQuietness[((HighwayCameraWork *)this)->nearestEnemy];
        SetHighwaySoundSide(mySide, 3);
        SetHighwaySoundVolume(nearestEnemyLoudness, 3);
    } else {
        SetHighwaySoundVolume(0, 3);
    }
    theState = (HighwayFilmedActor *)&highwayActors[0].mode;
    ((HighwayCameraWork *)this)->lift = 0;
    if (((HighwayCameraWork *)this)->nearestDistance < 800) {
        ((HighwayCameraWork *)this)->lift = (800 - ((HighwayCameraWork *)this)->nearestDistance) / 4;
    }
    theFrontLift = (theState->forward - 0x55730) / 0x800;
    if (theFrontLift < 0) {
        theFrontLift = 0;
    }
    if (theFrontLift > ((HighwayCameraWork *)this)->lift) {
        ((HighwayCameraWork *)this)->lift = theFrontLift;
    }
    switch ((u32)((HighwayCameraWork *)this)->kind) {
    case 1:
        eyeShift[0] = -(theState->sideways >> 9) * 4 / 3;
        eyeShift[1] = 85;
        eyeShift[2] = theState->forward >> 9;
        curTargetStep[0] = theState->sideways >> 8;
        curTargetStep[1] = 120;
        curTargetStep[2] = theState->forward >> 8;
        ((Object *)highwayRoad)->HighwayPlaceAt(viewDistance + eyeShift[2], eyeShift[0], (HighwayEffect *)((int)this + 24), (EffectScratchVector *)roadAngles);
        ((Object *)highwayRoad)->HighwayPointAt(viewDistance + curTargetStep[2], curTargetStep[0], (HighwayPoint *)((int)this + 40));
        ((HighwayCameraWork *)this)->eyeY -= eyeShift[1];
        ((HighwayCameraWork *)this)->targetY -= curTargetStep[1];
        ((HighwayCameraWork *)this)->targetY += theFrontLift * 2;
        break;
    case 4:
        this->HighwayPathPoint(((HighwayCameraWork *)this)->pathPosition, (void *)((HighwayCameraWork *)this)->path, (HighwayPathPlace *)((int)this + 116), 1);
        eyeShift[0] = -(theState->sideways >> 9) * 4 / 3 + ((HighwayCameraWork *)this)->pathSide;
        eyeShift[1] = 85;
        eyeShift[2] = (theState->forward >> 9) + ((HighwayCameraWork *)this)->pathForward;
        curTargetStep[0] = theState->sideways >> 8;
        curTargetStep[1] = 120;
        curTargetStep[2] = theState->forward >> 8;
        ((Object *)highwayRoad)->HighwayPlaceAt(viewDistance + eyeShift[2], eyeShift[0], (HighwayEffect *)((int)this + 24), (EffectScratchVector *)roadAngles);
        ((Object *)highwayRoad)->HighwayPointAt(viewDistance + curTargetStep[2], curTargetStep[0], (HighwayPoint *)((int)this + 40));
        ((HighwayCameraWork *)this)->eyeY -= eyeShift[1];
        ((HighwayCameraWork *)this)->eyeY -= ((HighwayCameraWork *)this)->pathHeight;
        ((HighwayCameraWork *)this)->targetY -= curTargetStep[1];
        ((HighwayCameraWork *)this)->targetY += theFrontLift * 2;
        ((HighwayCameraWork *)this)->pathPosition += ((HighwayCameraWork *)this)->pathStep;
        if (((HighwayCameraWork *)this)->pathPosition > ((HighwayCameraWork *)this)->pathEnd) {
            ((HighwayCameraWork *)this)->kind = 1;
        }
        break;
    case 5:
        ((Object *)highwayRoad)->HighwayPlaceAt(((HighwayCameraWork *)this)->roadsideDistance, ((HighwayCameraWork *)this)->eyeSide + ((HighwayCameraWork *)this)->roadsideSide, (HighwayEffect *)((int)this + 24), (EffectScratchVector *)roadAngles);
        ((Object *)highwayRoad)->HighwayPointAt(viewDistance + (theState->forward >> 8), theState->sideways >> 8, (HighwayPoint *)((int)this + 40));
        ((HighwayCameraWork *)this)->eyeY -= ((HighwayCameraWork *)this)->roadsideHeight;
        ((HighwayCameraWork *)this)->pathSide = ((HighwayCameraWork *)this)->eyeSide;
        ((HighwayCameraWork *)this)->pathHeight = ((HighwayCameraWork *)this)->eyeHeight;
        ((HighwayCameraWork *)this)->pathForward = ((HighwayCameraWork *)this)->eyeForward;
        break;
    case 0:
        ((Object *)highwayRoad)->HighwayPlaceAt(viewDistance + ((HighwayCameraWork *)this)->eyeForward, ((HighwayCameraWork *)this)->eyeSide, (HighwayEffect *)((int)this + 24), (EffectScratchVector *)roadAngles);
        ((Object *)highwayRoad)->HighwayPointAt(viewDistance + ((HighwayCameraWork *)this)->targetForward + (theState->forward >> 8), ((HighwayCameraWork *)this)->targetSide, (HighwayPoint *)((int)this + 40));
        ((HighwayCameraWork *)this)->targetY += ((HighwayCameraWork *)this)->targetHeight;
        ((HighwayCameraWork *)this)->eyeY += ((HighwayCameraWork *)this)->eyeHeight;
        ((HighwayCameraWork *)this)->pathSide = ((HighwayCameraWork *)this)->eyeSide;
        ((HighwayCameraWork *)this)->pathHeight = ((HighwayCameraWork *)this)->eyeHeight;
        ((HighwayCameraWork *)this)->pathForward = ((HighwayCameraWork *)this)->eyeForward;
    }
    toTarget[0] = ((HighwayCameraWork *)this)->targetX - ((HighwayCameraWork *)this)->eyeX;
    toTarget[1] = ((HighwayCameraWork *)this)->targetY - (((HighwayCameraWork *)this)->eyeY - ((HighwayCameraWork *)this)->lift);
    toTarget[2] = ((HighwayCameraWork *)this)->targetZ - ((HighwayCameraWork *)this)->eyeZ;
    ((HighwayCameraWork *)this)->originX = ((HighwayCameraWork *)this)->targetX;
    ((HighwayCameraWork *)this)->originY = ((HighwayCameraWork *)this)->targetY - (((HighwayCameraWork *)this)->lift >> 1);
    ((HighwayCameraWork *)this)->originZ = ((HighwayCameraWork *)this)->targetZ;
    if (HighwayRoot(toTarget[0] * toTarget[0] + toTarget[1] * toTarget[1] + toTarget[2] * toTarget[2]) > 0x1000) {
        PsxVectorNormal((EffectScratchWork *)toTarget, (EffectScratchWork *)unit_line_kept);
        cameraAnglesHeld[0] = HighwayArcTan(unit_line_kept[1], HighwayRoot(unit_line_kept[0] * unit_line_kept[0] + unit_line_kept[2] * unit_line_kept[2]));
        cameraAnglesHeld[1] = HighwayArcTan(unit_line_kept[2], unit_line_kept[0]) - 0x400;
        cameraAnglesHeld[2] = 0;
    } else {
        cameraAnglesHeld[0] = HighwayArcTan(toTarget[1], HighwayRoot(toTarget[0] * toTarget[0] + toTarget[2] * toTarget[2]));
        cameraAnglesHeld[1] = HighwayArcTan(toTarget[2], toTarget[0]) - 0x400;
        cameraAnglesHeld[2] = 0;
    }
    PsxSetIdentityMatrix((PsxTurnMatrix *)rolledMatrixStore);
    PsxSetIdentityMatrix((PsxTurnMatrix *)moveMatrix);
    PsxSetIdentityMatrix((PsxTurnMatrix *)turn_matrix_cur);
    PsxSetIdentityMatrix((PsxTurnMatrix *)roll);
    PsxSetIdentityMatrix((PsxTurnMatrix *)levelMatrixSpace);
    *(int *)((char *)theMoveShift + 2) = toTarget[0];
    *(int *)((char *)theMoveShift + 6) = toTarget[1];
    *(int *)((char *)shiftZArea + 2) = toTarget[2];
    rollTurnSpace[2] = roadAngles[2];
    myRolls = rollTurnSpace[2] ? 1 : 0;
    ownBackdrop = highwayBackdrop;
    ownBackdrop->roadRolls = myRolls;
    PsxMakeTurnZ(rollTurnSpace[2], (PsxTurnMatrix *)roll);
    PsxMakeTurnXYZ((PsxShortVector *)cameraAnglesHeld, (s16 *)turn_matrix_cur);
    PsxJoinMatrices((PsxTurnMatrix *)turn_matrix_cur, (PsxSecondMatrix *)moveMatrix, (PsxTurnMatrix *)rolledMatrixStore);
    PsxJoinMatrices((PsxTurnMatrix *)turn_matrix_cur, (PsxSecondMatrix *)moveMatrix, (PsxTurnMatrix *)levelMatrixSpace);
    PsxJoinMatrices((PsxTurnMatrix *)roll, (PsxSecondMatrix *)rolledMatrixStore, (PsxTurnMatrix *)rolledMatrixStore);
    PsxMatrixToTransposedFloat((PsxTurnMatrix *)rolledMatrixStore, highwayMatrices->cameraMatrix);
    PsxMatrixToTransposedFloat((PsxTurnMatrix *)moveMatrix, highwayMatrices->moveMatrix);
    PsxMatrixToTransposedFloat((PsxTurnMatrix *)turn_matrix_cur, highwayMatrices->turnMatrix);
    PsxMatrixToTransposedFloat((PsxTurnMatrix *)roll, highwayMatrices->rollMatrix);
    PsxMatrixToTransposedFloat((PsxTurnMatrix *)levelMatrixSpace, highwayMatrices->levelMatrix);
    highwayCameraHeading = cameraAnglesHeld[1];
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Gives the angle of a direction.
 * HOW: Takes the arc tangent in floating point; 4096 is a full turn.
 * Entry: the two parts of the direction, the opposite one first.
 * Exit: returns the angle. */
/* @implements 0x0065B3E8 ff7 HighwayArcTan */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int HighwayArcTan(int opposite, int adjacent)
{
    return (int)(atan2((float)opposite, (float)adjacent) * 4096.0 / 6.28318530718);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Gives the square root of a whole number.
 * HOW: Works in floating point and cuts the fraction off. The number is taken as one without a
 *      sign.
 * Entry: the number.
 * Exit: returns the root. */
/* @implements 0x0065B409 ff7 HighwayRoot */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int HighwayRoot(int value)
{
    return (int)sqrt((float)(u32)value);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Lets the camera follow a path.
 * HOW: Sets the kind of the camera, finds the path and starts at its beginning. The path ends
 *      just before its last point.
 * Entry: the number of the path; the kind, always 4; the step for each frame, 0x10000 being one
 *        point.
 * Exit: nothing. */
/* @implements 0x0065B42D ff7 Object::StartHighwayCameraPath */
void Object::StartHighwayCameraPath(u8 pathNumber, int kind, int step)
{
    ((HighwayCameraPath *)this)->kind = kind;
    this->FindHighwayPath(pathNumber);
    ((HighwayCameraPath *)this)->path = ((HighwayCameraPath *)this)->foundPath;
    ((HighwayCameraPath *)this)->pathPosition = 0;
    ((HighwayCameraPath *)this)->pathEnd = (((HighwayCameraPath *)this)->foundLength - 1 << 16) - 1;
    ((HighwayCameraPath *)this)->pathStep = step;
}

/* WHAT IT DOES: Finds one of the paths of the game file, for the camera or for an actor.
 * HOW: Block 32 gives the length and block 33 the start inside block 34.
 * Entry: this = the camera; pathNumber = the number of the path
 * Exit: the camera holds the length and the first entry */
/* @implements 0x0065B486 ff7 Object::FindHighwayPath */
void Object::FindHighwayPath(s8 pathNumber)
{
    int *lengths;
    int *starts;
    int theStart;

    lengths = (int *)HighwayBlock(32);
    starts = (int *)HighwayBlock(33);
    ((HighwayFoundPath *)this)->foundLength = lengths[pathNumber];
    theStart = starts[pathNumber];
    ((HighwayFoundPath *)this)->foundPath = HighwayBlock(34) + theStart;
}

/* WHAT IT DOES: Finds the point of a path for a position.
 * HOW: The upper half of the position is the number of the point, the lower half lies between
 *      it and the next. The points have 8 bytes, three short numbers and an empty one. The side
 *      is turned round; without the mark height and depth are turned round as well.
 * Entry: the position; the path; the place for the point; the mark that only the side is turned
 *        round.
 * Exit: the point is set. */
/* @implements 0x0065B556 ff7 Object::HighwayPathPoint */
void Object::HighwayPathPoint(int position, void *path, HighwayPathPlace *result, s8 onlySide)
{
    s16 next[2];
    s16 nextZ;
    int theFraction;
    s16 thisPointNow[2];
    s16 thisZNow;
    int stepX;
    int changeY;
    int changeZ;
    int theUnused;
    int pointNumber;

    pointNumber = (u32)(position & ~0xffff) >> 16;
    theFraction = position & 0xffff;
    thisPointNow[0] = *(s16 *)((char *)path + pointNumber * 8);
    thisPointNow[1] = *(s16 *)((char *)path + pointNumber * 8 + 2);
    thisZNow = *(s16 *)((char *)path + pointNumber * 8 + 4);
    next[0] = *(s16 *)((char *)path + pointNumber * 8 + 8);
    next[1] = *(s16 *)((char *)path + pointNumber * 8 + 10);
    nextZ = *(s16 *)((char *)path + pointNumber * 8 + 12);
    stepX = next[0] - thisPointNow[0];
    changeY = next[1] - thisPointNow[1];
    changeZ = nextZ - thisZNow;
    stepX *= theFraction;
    changeY *= theFraction;
    changeZ *= theFraction;
    stepX >>= 16;
    changeY >>= 16;
    changeZ >>= 16;
    if (!onlySide) {
        result->side = -*(s16 *)((char *)path + pointNumber * 8) - stepX;
        result->height = -*(s16 *)((char *)path + pointNumber * 8 + 2) - changeY;
        result->forward = -*(s16 *)((char *)path + pointNumber * 8 + 4) - changeZ;
    } else {
        result->side = -*(s16 *)((char *)path + pointNumber * 8) - stepX;
        result->height = *(s16 *)((char *)path + pointNumber * 8 + 2) + changeY;
        result->forward = *(s16 *)((char *)path + pointNumber * 8 + 4) + changeZ;
    }
}

/* WHAT IT DOES: Puts the camera beside the road, far ahead.
 * HOW: It stands 0x29E0 ahead of the actors, 90 to the side and 180 up, and turns after Cloud
 *      as he passes.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0065B6BE ff7 Object::SetHighwayFarRoadsideCamera */
void Object::SetHighwayFarRoadsideCamera(void)
{
    ((HighwayFarCamera *)this)->roadsideSide = 90;
    ((HighwayFarCamera *)this)->roadsideHeight = 180;
    ((HighwayFarCamera *)this)->roadsideDistance = highwayViewDistance + 0x29e0;
    ((HighwayFarCamera *)this)->kind = 5;
}

/* WHAT IT DOES: Puts the camera beside the road, not so far ahead.
 * HOW: It stands 0x14F0 ahead of the actors, 90 to the side and 180 up, and turns after Cloud
 *      as he passes.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0065B700 ff7 Object::SetHighwayNearRoadsideCamera */
void Object::SetHighwayNearRoadsideCamera(void)
{
    ((HighwayNearCamera *)this)->roadsideSide = 90;
    ((HighwayNearCamera *)this)->roadsideHeight = 180;
    ((HighwayNearCamera *)this)->roadsideDistance = highwayViewDistance + 0x14f0;
    ((HighwayNearCamera *)this)->kind = 5;
}

/* WHAT IT DOES: Lets an actor follow a path.
 * HOW: Finds the path in the same way as for the camera and starts the actor at its beginning.
 *      The camera keeps what it needs of its own path elsewhere, so it is not disturbed.
 * Entry: the number of the actor; the number of the path.
 * Exit: nothing. */
/* @implements 0x0065B742 ff7 Object::LeadHighwayActor */
void Object::LeadHighwayActor(int actorNumber, u8 pathNumber)
{
    HighwayLedActor *actor;

    actor = (HighwayLedActor *)(actorNumber * 424 + (int)&highwayActors[0].mode);
    this->FindHighwayPath(pathNumber);
    actor->pathState = 1;
    actor->path = ((HighwayPathSource *)this)->foundPath;
    actor->pathPosition = 0;
    actor->pathEnd = (((HighwayPathSource *)this)->foundLength - 1 << 16) - 1;
}
