/* @flags /Od /Ob1 /GX */
#include "game.h"

/* The object that draws the coaster: 0xD8 bytes, made by 005EF440 and taken down by 005EF698. */
class CoasterDrawing {
public:
    CoasterDrawing(void);
    ~CoasterDrawing(void);
    int parts[54];
};

/* An offset of the table coasterBlockOffsets as an address, or 0 when it lies past the end. */
inline int EntryAddress(int i)
{
    int offset = coasterBlockOffsets[i];
    int entry;

    if (offset >= coasterDataSize) {
        entry = 0;
    } else {
        entry = coasterBlocks + offset;
    }
    return entry;
}

/* WHAT IT DOES: Sets up the coaster game: its folder, its drawing object, its tables and its
 *      first model.
 * HOW: Goes to the folder of the minigame and keeps the old one, loads the files, makes the
 *      drawing object with new, and finds the angles of the track and its two edges in the
 *      data. Then it starts the music and makes the place for the model that turns beside the
 *      points of a hit. The clean-up code at 007AB430 belongs to the new.
 * Entry: none.
 * Exit: nothing; the drawing object, the addresses of the track and the shown model are set. */
/* @implements 0x005E9850 ff7 StartCoaster */
void StartCoaster(void)
{
    ChangeDiskDirectory((s8 *)GetCoasterPath(), (u8 *)folderBeforeCoaster);
    SetUpCoasterGame();
    coasterDrawing = (int)(new CoasterDrawing);
    trackAngles = EntryAddress(7);
    SelectTrackPath(0);
    trackFirstEdge = trackPathPoints;
    SelectTrackPath(1);
    trackSecondEdge = trackPathPoints;
    StartCoasterSounds();
    hitModelInstance = (int *)CreateCoasterInstance(30, (CoasterInstance *)coasterScene, 1200, 50, 3000, 0, 1000, 0);
}

/* WHAT IT DOES: Draws a target or an effect and finds out whether the shot hits it.
 * HOW: Puts the matrix of the model through that of its parent, when it has one, and through
 *      the view. The middle points of the six sides of its box are brought to the screen, and
 *      the smallest rectangle around them is taken. The target is hit when it lies between the
 *      sides of the view, the sight is inside the rectangle and a shot was fired in this step.
 * Entry: the model as it stands in the scene, and the target.
 * Exit: nothing; the mark for a hit is set or cleared. */
/* @implements 0x005E996B ff7 DrawCoasterTarget */
void DrawCoasterTarget(CoasterTargetInstance *instance, CoasterTarget *target)
{
    s16 thisLowestY;
    int isInViewNow;
    s16 left;
    s16 screenYHeld[8];
    int drawnTrianglesSpace[3];
    CoasterModel *drawnModel;
    s16 screenX[8];
    int sceneMatrix[8];
    int viewMatrixBuffer[4];
    int viewShift[4];
    s16 highestY;
    s16 side;
    s16 right;

    coasterViewShiftZ = 0;
    coasterViewShiftY = coasterViewShiftZ;
    coasterViewShiftX = coasterViewShiftY;
    if (instance->parent != (int)coasterScene) {
        PsxCompMatrix((PsxMatrix *)(instance->parent + 4), (char *)((int)instance + 4), (PsxMatrixNode *)sceneMatrix);
        PsxCompMatrix((PsxMatrix *)sceneMatrix, coasterViewMatrix, (PsxMatrixNode *)viewMatrixBuffer);
    } else {
        PsxCompMatrix((PsxMatrix *)((int)instance + 4), coasterViewMatrix, (PsxMatrixNode *)viewMatrixBuffer);
    }
    drawnTrianglesSpace[0] = instance->model->triangles;
    drawnModel = instance->model;
    ((Object *)coasterDrawing)->SetCoasterModelMatrix((PsxMatrix *)viewMatrixBuffer);
    if (coasterStepIsDrawn) {
        ((Object *)coasterDrawing)->DrawCoasterModel((CoasterDrawnModel *)drawnTrianglesSpace);
    }
    ((Object *)coasterDrawing)->ProjectCoasterBox((int)target + 220, (int *)((int)target + 284));
    screenYHeld[0] = (u32)(target->screenPoints & ~0xffff) >> 16;
    screenX[0] = target->screenPoints & 0xffff;
    left = screenX[0];
    right = screenX[0];
    thisLowestY = screenYHeld[0];
    highestY = screenYHeld[0];
    for (side = 1; side < 6; side++) {
        screenYHeld[side] = (u32)(*(int *)((char *)target + side * 4 + 284) & ~0xffff) >> 16;
        screenX[side] = *(int *)((char *)target + side * 4 + 284) & 0xffff;
        if (left > screenX[side]) {
            left = screenX[side];
        }
        if (right < screenX[side]) {
            right = screenX[side];
        }
        if (thisLowestY > screenYHeld[side]) {
            thisLowestY = screenYHeld[side];
        }
        if (highestY < screenYHeld[side]) {
            highestY = screenYHeld[side];
        }
    }
    isInViewNow = IsPointInCoasterView((CoasterViewPoint *)((char *)viewShift + 2));
    if (isInViewNow) {
        target->isHit = 0;
        if (right > sightX * coasterScaleX + coasterViewLeft && (left < sightX * coasterScaleX + coasterViewLeft && (highestY > sightY * coasterScaleY + coasterViewTop && (thisLowestY < sightY * coasterScaleY + coasterViewTop && shotFired == 1)))) {
            target->isHit = 1;
        }
    }
}

/* WHAT IT DOES: Draws the player's car and finds the places on the screen where the two beams
 *      start.
 * HOW: Turns the matrix of the model into view space, through its parent's when it has one, and
 *      gives it to the drawing object. Then it projects the corners of the first two triangles
 *      of model 79 and splits each result: the low half is x and the high half is y. The second
 *      and the third corner of each are kept, but the beams use only the second.
 * Entry: the car as it stands in the scene.
 * Exit: nothing; the start places of the beams are set. */
/* @implements 0x005E9C25 ff7 DrawCoasterCar */
void DrawCoasterCar(CoasterTargetInstance *instance)
{
    int beamTriangle;
    int triangles[3];
    CoasterModel *theModel;
    int theCorners[6];
    int sceneMatrix[8];
    int viewMatrix[8];

    coasterViewShiftZ = 0;
    coasterViewShiftY = coasterViewShiftZ;
    coasterViewShiftX = coasterViewShiftY;
    if (instance->parent != (int)coasterScene) {
        PsxCompMatrix((PsxMatrix *)(instance->parent + 4), (char *)((int)instance + 4), (PsxMatrixNode *)sceneMatrix);
        PsxCompMatrix((PsxMatrix *)sceneMatrix, coasterViewMatrix, (PsxMatrixNode *)viewMatrix);
    } else {
        PsxCompMatrix((PsxMatrix *)((int)instance + 4), coasterViewMatrix, (PsxMatrixNode *)viewMatrix);
    }
    triangles[0] = instance->model->triangles;
    theModel = instance->model;
    ((Object *)coasterDrawing)->SetCoasterModelMatrix((PsxMatrix *)viewMatrix);
    if (coasterStepIsDrawn) {
        ((Object *)coasterDrawing)->DrawCoasterModel((CoasterDrawnModel *)triangles);
    }
    beamTriangle = beamStartModel->triangles;
    ((Object *)coasterDrawing)->ProjectCoasterTriangle(beamTriangle, theCorners);
    firstBeamY = (u32)(theCorners[1] & ~0xffff) >> 16;
    firstBeamX = theCorners[1] & 0xffff;
    firstBeamEndY = (u32)(theCorners[2] & ~0xffff) >> 16;
    firstBeamEndX = theCorners[2] & 0xffff;
    beamTriangle = beamStartModel->triangles + 36;
    ((Object *)coasterDrawing)->ProjectCoasterTriangle(beamTriangle, theCorners);
    secondBeamY = (u32)(theCorners[1] & ~0xffff) >> 16;
    secondBeamX = theCorners[1] & 0xffff;
    secondBeamEndY = (u32)(theCorners[2] & ~0xffff) >> 16;
    secondBeamEndX = theCorners[2] & 0xffff;
}

/* WHAT IT DOES: Draws the small model of the target that was hit last.
 * HOW: Its matrix is used as it is, so it stays at one place of the picture.
 * Entry: the model as it stands in the picture.
 * Exit: nothing. */
/* @implements 0x005E9DA7 ff7 DrawCoasterHitModel */
void DrawCoasterHitModel(int *instance)
{
    int triangles[3];
    CoasterModelHeader *model;

    triangles[0] = *(int *)((char *)*instance + 12);
    model = (CoasterModelHeader *)*instance;
    ((Object *)coasterDrawing)->SetCoasterModelMatrix((PsxMatrix *)((int)instance + 4));
    if (coasterStepIsDrawn) {
        ((Object *)coasterDrawing)->DrawCoasterStillModel((CoasterDrawnStill *)triangles);
    }
}

/* WHAT IT DOES: Draws the triangles of the scenery that are in view.
 * HOW: Goes along the chain of shown triangles, which lie in block 10 of the data with 36 bytes
 *      each.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005E9DEE ff7 DrawCoasterScenery */
void DrawCoasterScenery(void)
{
    int offset;
    u16 triangleNumber;
    int triangleData;
    CoasterTriangle *theTriangle;

    offset = CoasterBlockOffset(10);
    if (offset >= coasterDataSize) {
        triangleData = 0;
    } else {
        triangleData = coasterBlocks + offset;
    }
    if (shownTriangleCount) {
        triangleNumber = firstSceneryTriangle;
        ((Object *)coasterDrawing)->SetCoasterModelMatrix((PsxMatrix *)coasterViewMatrix);
        do {
            theTriangle = (CoasterTriangle *)(triangleData + triangleNumber * 36);
            if (coasterStepIsDrawn) {
                ((Object *)coasterDrawing)->DrawSceneryTriangle(theTriangle);
            }
            triangleNumber = sceneryChain[triangleNumber].next;
        } while (triangleNumber != 0xffff);
    }
}

/* WHAT IT DOES: Draws the pieces of the track that are in view.
 * HOW: Goes along the chain of shown pieces. A piece has the number of the point where it
 *      starts on both edges of the track.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005E9EA3 ff7 DrawCoasterTrack */
void DrawCoasterTrack(void)
{
    u16 point;

    point = firstTrackPiece;
    ((Object *)coasterDrawing)->SetCoasterModelMatrix((PsxMatrix *)coasterViewMatrix);
    do {
        if (coasterStepIsDrawn) {
            ((Object *)coasterDrawing)->DrawCoasterTrackPiece((CoasterTriangle *)(trackFirstEdge + point * 8), trackSecondEdge + point * 8);
        }
        point = trackChain[point].next;
    } while (point != 0xffff);
}

/* WHAT IT DOES: Starts the view matrix of the coaster anew with the place of the camera.
 * HOW: Sets the identity and the camera's place with the signs turned over.
 * Entry: the view matrix.
 * Exit: nothing. */
/* @implements 0x005E9F23 ff7 SetCoasterViewShift */
void SetCoasterViewShift(PsxTurnMatrix *matrix)
{
    PsxSetIdentityMatrix(matrix);
    matrix->transX = -coasterCameraX;
    matrix->transY = -coasterCameraY;
    matrix->transZ = -coasterCameraZ;
}

/* WHAT IT DOES: Joins a turn with a matrix so that the shift is turned in floating point
 *      numbers.
 * HOW: Joins both as PSX matrices, then works the shift out anew: it goes through the joined
 *      turn as floats, which keeps it exact for large places, and the shift of the turn is
 *      added.
 * Entry: the turn, the matrix, and the place for the result, which may be the matrix itself.
 * Exit: nothing. */
/* @implements 0x005E9F5D ff7 JoinCoasterMatrices */
void JoinCoasterMatrices(PsxMatrix *turn, PsxMatrix *matrix, PsxMatrix *result)
{
    float myOldX;
    float oldYHere;
    float shiftZVal;
    float turnedX;
    float newY;
    float turnedZ;
    int notUsed;
    int floatMatrix[12];
    int myClearedX;
    int clearedY;
    int clearedZ;
    int unused;

    myOldX = (float)matrix->transX;
    oldYHere = (float)matrix->transY;
    shiftZVal = (float)matrix->transZ;
    PsxCompMatrix(turn, (char *)matrix, (PsxMatrixNode *)result);
    PsxMatrixToFloat(result, (Matrix4 *)floatMatrix);
    clearedZ = 0;
    clearedY = clearedZ;
    myClearedX = clearedY;
    TransformPointToClip((int)floatMatrix, (int)&myOldX, (int)&turnedX);
    result->transX = (int)turnedX + turn->transX;
    result->transY = (int)newY + turn->transY;
    result->transZ = (int)turnedZ + turn->transZ;
}

/* WHAT IT DOES: Turns three angles into the turn of a matrix.
 * HOW: Makes a turn around each axis in floating point numbers, 4096 being a full turn, and
 *      joins them in the order z, x, y. The shift of the matrix is read but not used.
 * Entry: the angles and the matrix.
 * Exit: the matrix. */
/* @implements 0x005EA009 ff7 BuildCoasterTurn */
PsxMatrixNode *BuildCoasterTurn(PsxShortVector *angles, PsxMatrixNode *matrix)
{
    int joinedZX[16];
    int matrixX[16];
    int turnZ[16];
    int wholeTurn[12];
    float theShiftX;
    float thisShiftY;
    float curShiftZ;
    int unused;
    int turnY[16];

    MakeRotationMatrixX((float)angles->x * 0.087890625f, (Matrix4 *)matrixX);
    MakeRotationMatrixY((float)angles->y * 0.087890625f, (Matrix4 *)turnY);
    MakeRotationMatrixZ((float)angles->z * 0.087890625f, (Matrix4 *)turnZ);
    MultiplyRotation((int)turnZ, (int)matrixX, (int)joinedZX);
    MultiplyRotation((int)joinedZX, (int)turnY, (int)wholeTurn);
    KeepMatrixRotation((Matrix4 *)wholeTurn);
    theShiftX = (float)matrix->transX;
    thisShiftY = (float)matrix->transY;
    curShiftZ = (float)matrix->transZ;
    FloatMatrixToPsx(matrix, (Matrix4 *)wholeTurn);
    return matrix;
}

/* WHAT IT DOES: Gives a place on or above the track of the coaster and the angles of the track
 *      there.
 * HOW: The upper half of the position is a point of the track, the lower half the share of the
 *      way to the next point. Both edges of the track are worked out for that share, and their
 *      middle is taken. The place is then moved at a right angle to the track by the height; as
 *      y grows downward, a negative height lies above it. The angles take the shorter way
 *      round. The step of the angle around y is divided by 32, so that angle hardly changes
 *      between two points. The angle around y is given back with its sign turned over.
 * Entry: the position, the height, and the records for the place and the angles.
 * Exit: nothing. */
/* @implements 0x005EA104 ff7 GetTrackPlace */
void GetTrackPlace(int position, int height, CoasterTarget *place, PsxShortVector *angles)
{
    PsxShortVector *curFirstNext;
    int thisStartX;
    int startY;
    int hereMiddleZ;
    int oneSpare;
    int alongX;
    int oneForwardY;
    int oneForwardZ;
    int oneUnused;
    int ownSecondStepX;
    int secondStepY;
    int stepSecondZ;
    int curUnused;
    PsxShortVector *secondNextNow;
    int middleX;
    int middleY;
    int centreZLocal;
    int unusedVar;
    int pointValue;
    int thisNormal[4];
    PsxShortVector *curAnglesNext;
    int secondXUsed;
    int ownSecondEdgeY;
    int secondZ;
    int theSpare;
    int angleStepZ;
    int angleStepY;
    PsxShortVector *curFirstEdge;
    int nextMiddleX;
    int nextMiddleY;
    int curEndZ;
    int unusedHere;
    int angleStepX;
    int oneAcrossX;
    int sideY;
    int acrossZUsed;
    int not_used_word;
    PsxShortVector *curSecondEdge;
    int oneUpX;
    int upYWord;
    int ownUpZ;
    int oneNotUsed;
    PsxShortVector *hereAnglesHeld;
    int share;
    int firstXHere;
    int firstYVar;
    int firstZHere;
    int spare;
    int stepFirstXKept;
    int stepFirstY;
    int stepFirstZ;
    int unused;

    pointValue = (u32)(position & ~0xffff) >> 16;
    share = position & 0xffff;
    hereAnglesHeld = (PsxShortVector *)(trackAngles + pointValue * 8);
    curAnglesNext = (PsxShortVector *)(trackAngles + pointValue * 8 + 8);
    angleStepX = curAnglesNext->x - hereAnglesHeld->x;
    angleStepY = (curAnglesNext->y - hereAnglesHeld->y) / 32;
    angleStepZ = curAnglesNext->z - hereAnglesHeld->z;
    if (angleStepX > 0x800) {
        angleStepX -= 0x1000;
    }
    if (angleStepY > 0x800) {
        angleStepY -= 0x1000;
    }
    if (angleStepZ > 0x800) {
        angleStepZ -= 0x1000;
    }
    if (angleStepX < -0x800) {
        angleStepX += 0x1000;
    }
    if (angleStepY < -0x800) {
        angleStepY += 0x1000;
    }
    if (angleStepZ < -0x800) {
        angleStepZ += 0x1000;
    }
    angleStepX = share * angleStepX;
    angleStepY = share * angleStepY;
    angleStepZ = share * angleStepZ;
    angleStepX >>= 16;
    angleStepY >>= 16;
    angleStepZ >>= 16;
    curFirstEdge = (PsxShortVector *)(trackFirstEdge + pointValue * 8);
    curFirstNext = (PsxShortVector *)(trackFirstEdge + pointValue * 8 + 8);
    stepFirstXKept = (curFirstNext->x - curFirstEdge->x) * share;
    stepFirstY = (curFirstNext->y - curFirstEdge->y) * share;
    stepFirstZ = (curFirstNext->z - curFirstEdge->z) * share;
    firstXHere = curFirstEdge->x + (s16)(stepFirstXKept >> 16);
    firstYVar = curFirstEdge->y + (s16)(stepFirstY >> 16);
    firstZHere = curFirstEdge->z + (s16)(stepFirstZ >> 16);
    curSecondEdge = (PsxShortVector *)(trackSecondEdge + pointValue * 8);
    secondNextNow = (PsxShortVector *)(trackSecondEdge + pointValue * 8 + 8);
    ownSecondStepX = (secondNextNow->x - curSecondEdge->x) * share;
    secondStepY = (secondNextNow->y - curSecondEdge->y) * share;
    stepSecondZ = (secondNextNow->z - curSecondEdge->z) * share;
    secondXUsed = curSecondEdge->x + (s16)(ownSecondStepX >> 16);
    ownSecondEdgeY = curSecondEdge->y + (s16)(secondStepY >> 16);
    secondZ = curSecondEdge->z + (s16)(stepSecondZ >> 16);
    middleX = secondXUsed + firstXHere >> 1;
    middleY = ownSecondEdgeY + firstYVar >> 1;
    centreZLocal = secondZ + firstZHere >> 1;
    thisStartX = curSecondEdge->x + curFirstEdge->x >> 1;
    startY = curSecondEdge->y + curFirstEdge->y >> 1;
    hereMiddleZ = curSecondEdge->z + curFirstEdge->z >> 1;
    nextMiddleX = secondNextNow->x + curFirstNext->x >> 1;
    nextMiddleY = secondNextNow->y + curFirstNext->y >> 1;
    curEndZ = secondNextNow->z + curFirstNext->z >> 1;
    alongX = nextMiddleX - thisStartX;
    oneForwardY = nextMiddleY - startY;
    oneForwardZ = curEndZ - hereMiddleZ;
    oneAcrossX = secondXUsed - firstXHere;
    sideY = ownSecondEdgeY - firstYVar;
    acrossZUsed = secondZ - firstZHere;
    PsxOuterProduct0((EffectScratchWork *)&alongX, (EffectScratchWork *)&oneAcrossX, (EffectScratchWork *)thisNormal);
    PsxVectorNormal((EffectScratchWork *)thisNormal, (EffectScratchWork *)&oneUpX);
    place->x = *(s16 *)&middleX + (oneUpX * height >> 12);
    place->y = *(s16 *)&middleY + (upYWord * height >> 12);
    place->z = *(s16 *)&centreZLocal + (ownUpZ * height >> 12);
    angles->x = hereAnglesHeld->x + angleStepX;
    angles->y = -hereAnglesHeld->y + angleStepY;
    angles->z = hereAnglesHeld->z + angleStepZ;
}

/* WHAT IT DOES: Shows the target that was hit last: a small turning model and its points.
 * HOW: The model is shown at an eighth of its size, 130 to the right and 400 deep. It turns by
 *      the given steps. The counter runs from 100; for its last half the picture is switched on
 *      and off at every step. Model 91 is never shown.
 * Entry: the number of the model, 0 for none, and the steps of the three angles.
 * Exit: nothing; the counter and the angles go on, and the shown model is cleared at the end. */
/* @implements 0x005EA56D ff7 ShowCoasterHit */
void ShowCoasterHit(s16 model, s16 stepX, s16 stepY, s16 stepZ)
{
    s16 smallMatrix[2];
    s16 ownSmallSecond[2];
    s16 smallThirdKept[2];
    s16 smallFourth[2];
    s16 smallFifth[4];
    int theSmallShift[2];

    s16 turnMatrix[15] = {0};
    smallMatrix[0] = 512;
    smallMatrix[1] = 0;
    ownSmallSecond[0] = 0;
    ownSmallSecond[1] = 0;
    smallThirdKept[0] = 512;
    smallThirdKept[1] = 0;
    smallFourth[0] = 0;
    smallFourth[1] = 0;
    smallFifth[0] = 512;
    *(int *)((char *)smallFifth + 2) = 130;
    *(int *)((char *)smallFifth + 6) = 0;
    *(int *)((char *)theSmallShift + 2) = 400;
    if (model && model != 91) {
        *hitModelInstance = coasterModels[model];
        hitModelAngleX += stepX;
        hitModelAngleY += stepY;
        hitModelAngleZ += stepZ;
        if (hitIsVisible == 1) {
            PsxRotMatrixYXZ((EffectScratchVector *)&hitModelAngleX, (PsxMatrix *)turnMatrix);
            PsxCompMatrix((PsxMatrix *)turnMatrix, (char *)smallMatrix, (PsxMatrixNode *)((int)hitModelInstance + 4));
            DrawCoasterHitModel(hitModelInstance);
            if (coasterStepIsDrawn) {
                ((Object *)coasterDrawing)->DrawCoasterNumber(shownHitPoints, 440, 320, 0);
            }
        }
        hitShowTime--;
        if (hitShowTime < 50) {
            if (!hitIsVisible) {
                hitIsVisible = 1;
            } else {
                hitIsVisible = 0;
            }
        }
        if (!hitShowTime) {
            shownHitModel = 0;
        }
    }
}

/* WHAT IT DOES: Draws the fade of the coaster when the step is drawn.
 * HOW: Hands the darkness on.
 * Entry: the darkness, 255 for black.
 * Exit: nothing. */
/* @implements 0x005EA6EE ff7 ShowCoasterFade */
void ShowCoasterFade(u8 darkness)
{
    if (coasterStepIsDrawn) {
        ((Object *)coasterDrawing)->DrawCoasterFade(darkness);
    }
}

/* WHAT IT DOES: Draws the sight when the step is drawn.
 * HOW: Hands the work on.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005EA70B ff7 ShowCoasterSight */
void ShowCoasterSight(void)
{
    if (coasterStepIsDrawn) {
        ((Object *)coasterDrawing)->DrawCoasterSight();
    }
}

/* WHAT IT DOES: Draws the beams when a shot was fired in this step.
 * HOW: Does not ask whether the step is drawn; the beams stay in their lists until the next
 *      drawing.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005EA724 ff7 ShowCoasterBeams */
void ShowCoasterBeams(void)
{
    if (shotFired == 1) {
        ((Object *)coasterDrawing)->DrawCoasterBeams();
    }
}

/* WHAT IT DOES: Draws the display of the coaster when the step is drawn.
 * HOW: Draws the bar of the beam's power, its frame, the board for the points and the points.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005EA740 ff7 ShowCoasterDisplay */
void ShowCoasterDisplay(void)
{
    if (coasterStepIsDrawn) {
        ((Object *)coasterDrawing)->DrawCoasterPowerBar();
        ((Object *)coasterDrawing)->DrawCoasterPowerFrame();
        ((Object *)coasterDrawing)->DrawCoasterPointsBoard();
        ((Object *)coasterDrawing)->DrawCoasterPoints();
    }
}

/* WHAT IT DOES: Draws the pause sign when the step is drawn.
 * HOW: Draws the board for the points and the sign over it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005EA77A ff7 ShowCoasterPause */
void ShowCoasterPause(void)
{
    if (coasterStepIsDrawn) {
        ((Object *)coasterDrawing)->DrawCoasterPointsBoard();
        ((Object *)coasterDrawing)->DrawCoasterPauseSign();
    }
}

/* WHAT IT DOES: Hands everything that was collected to the driver when the step is drawn.
 * HOW: Hands the work on.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005EA79E ff7 ShowCoasterPicture */
void ShowCoasterPicture(void)
{
    if (coasterStepIsDrawn) {
        ((Object *)coasterDrawing)->DrawCoasterLists();
    }
}

/* WHAT IT DOES: Ends the coaster game: frees the drawing object and leaves the folder.
 * HOW: Deletes the drawing object, closes archive 9, frees the sounds and the data, and goes
 *      back to the folder that was kept.
 * Entry: none.
 * Exit: nothing. */
/* @implements 0x005EA7B7 ff7 CloseCoaster */
void CloseCoaster(void)
{
    delete (CoasterDrawing *)coasterDrawing;
    CloseArchive(9);
    UnloadCoasterFiles();
    ChangeDiskDirectory((s8 *)folderBeforeCoaster, 0);
}

/* WHAT IT DOES: Frees the memory of a new in StartCoaster when the constructor throws.
 * HOW: The compiler makes it from that new; it has no source of its own. */
/* @made 0x007AB430 ff7 by StartCoaster */
