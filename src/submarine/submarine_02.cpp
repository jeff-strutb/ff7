#include "game.h"

/* WHAT IT DOES: Works out the matrix of the camera that follows the player's submarine.
 * HOW: The angles are the opposite of the chosen view, of the camera's own angles and of the
 *      lean from the steering; a view that keeps level leaves the camera's own tilt out. The
 *      shift is the player's place turned by the matrix and taken off, with the distance of the
 *      camera added.
 * Entry: nothing.
 * Exit: nothing; the matrix of the camera is set. */
/* @implements 0x0078E310 ff7 UpdateSubCamera */
void UpdateSubCamera(void)
{
    int playerX;
    int thisPlaceY;
    int placeZ;
    int unused;
    EffectScratchVector *work;

    work = (EffectScratchVector *)GetScratchpad(0);
    work->x = -subViewPitch - cameraLeanPitch;
    if (!viewKeepsLevel) {
        work->x -= subCameraPitch;
    }
    work->y = -subCameraYaw - subViewYaw - cameraLeanYaw;
    work->z = -subCameraRoll - subViewRoll - cameraLeanRoll;
    MakeSubCameraTurn(work, (PsxMatrix *)subCameraMatrix);
    playerX = playerSubX >> 12;
    thisPlaceY = playerSubY >> 12;
    placeZ = playerSubZ >> 12;
    PsxSetRotMatrix((PsxTurnMatrix *)subCameraMatrix);
    PsxApplyMatrixLV((PsxMatrix *)subCameraMatrix, (EffectScratchWork *)&playerX, (EffectScratchWork *)((int)work + 8));
    subCameraShiftX = -work->scaleX;
    subCameraShiftY = -work->scaleY;
    subCameraShiftZ = -work->scaleZ + subCameraOffset;
    PsxSetTransMatrix((PsxMatrixNode *)subCameraMatrix);
}

/* WHAT IT DOES: Makes the turn of the camera's matrix from three angles.
 * HOW: The matrix for the tilt is made first. The three columns of the turn from side to side
 *      are sent through it, and the results through the matrix for the roll. The matrix itself
 *      serves as work space and holds the result at the end.
 * Entry: the angles; the matrix.
 * Exit: nothing; the turn of the matrix is set. */
/* @implements 0x0078E434 ff7 MakeSubCameraTurn */
void MakeSubCameraTurn(EffectScratchVector *angles, PsxMatrix *matrix)
{
    s16 cosineZNow;
    int sineZ;
    s16 myCosineY;
    int sineY;
    s16 cosineXHere;
    int sineX;
    int firstXNow;
    int theFirstY;
    int firstZ;
    int oneUnused;
    int aheadX;
    int thirdYWord;
    int thirdZ;
    int curUnused;
    int middleX;
    int middleY;
    int secondZ;
    int notUsed;
    int resultX;
    int myTurnedY;
    int resultZ;
    int unused;

    *(int *)&cosineXHere = PsxCos(angles->x + 0x1000 & 0xfff);
    sineX = PsxSin(angles->x + 0x1000 & 0xfff);
    matrix->m00 = 0x1000;
    matrix->m01 = 0;
    matrix->m02 = 0;
    matrix->m10 = 0;
    matrix->m11 = cosineXHere;
    matrix->m12 = -sineX;
    matrix->m20 = 0;
    matrix->m21 = sineX;
    matrix->m22 = cosineXHere;
    *(int *)&myCosineY = PsxCos(angles->y + 0x1000 & 0xfff);
    sineY = PsxSin(angles->y + 0x1000 & 0xfff);
    firstXNow = myCosineY;
    theFirstY = 0;
    firstZ = (s16)-sineY;
    middleX = 0;
    middleY = 0x1000;
    secondZ = 0;
    aheadX = *(s16 *)&sineY;
    thirdYWord = 0;
    thirdZ = myCosineY;
    PsxApplyMatrixLV(matrix, (EffectScratchWork *)&firstXNow, (EffectScratchWork *)&resultX);
    firstXNow = resultX;
    theFirstY = myTurnedY;
    firstZ = resultZ;
    PsxApplyMatrixLV(matrix, (EffectScratchWork *)&middleX, (EffectScratchWork *)&resultX);
    middleX = resultX;
    middleY = myTurnedY;
    secondZ = resultZ;
    PsxApplyMatrixLV(matrix, (EffectScratchWork *)&aheadX, (EffectScratchWork *)&resultX);
    aheadX = resultX;
    thirdYWord = myTurnedY;
    thirdZ = resultZ;
    *(int *)&cosineZNow = PsxCos(angles->z + 0x1000 & 0xfff);
    sineZ = PsxSin(angles->z + 0x1000 & 0xfff);
    matrix->m00 = cosineZNow;
    matrix->m01 = -sineZ;
    matrix->m02 = 0;
    matrix->m10 = sineZ;
    matrix->m11 = cosineZNow;
    matrix->m12 = 0;
    matrix->m20 = 0;
    matrix->m21 = 0;
    matrix->m22 = 0x1000;
    PsxApplyMatrixLV(matrix, (EffectScratchWork *)&firstXNow, (EffectScratchWork *)&resultX);
    firstXNow = resultX;
    theFirstY = myTurnedY;
    firstZ = resultZ;
    PsxApplyMatrixLV(matrix, (EffectScratchWork *)&middleX, (EffectScratchWork *)&resultX);
    middleX = resultX;
    middleY = myTurnedY;
    secondZ = resultZ;
    PsxApplyMatrixLV(matrix, (EffectScratchWork *)&aheadX, (EffectScratchWork *)&resultX);
    aheadX = resultX;
    thirdYWord = myTurnedY;
    thirdZ = resultZ;
    matrix->m00 = firstXNow;
    matrix->m10 = theFirstY;
    matrix->m20 = firstZ;
    matrix->m01 = middleX;
    matrix->m11 = middleY;
    matrix->m21 = secondZ;
    matrix->m02 = aheadX;
    matrix->m12 = thirdYWord;
    matrix->m22 = thirdZ;
}
