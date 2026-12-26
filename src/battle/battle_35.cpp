#include "game.h"

/* WHAT IT DOES: Gives the place of an actor's bone in the battle.
 * HOW: Reads the three floats of the body part out of the actor's record and makes whole
 *      numbers of them.
 * Entry: the actor, the body part, and the point to fill.
 * Exit: nothing; the point is written. */
/* @implements 0x005D2D70 ff7 GetActorBonePosition */
void GetActorBonePosition(int actor, int bone, PointWork *point)
{
    point->x = (int)*(float *)((char *)battleActorStates + actor * 6892 + bone * 12 + 0xbac);
    point->y = (int)*(float *)((char *)battleActorStates + actor * 6892 + bone * 12 + 0xbb0);
    point->z = (int)*(float *)((char *)battleActorStates + actor * 6892 + bone * 12 + 0xbb4);
}

/* WHAT IT DOES: Turns the place in a camera matrix back into a place in the battle.
 * HOW: Takes the shift of the camera off and multiplies by the transposed camera matrix. The
 *      code is the same as that of the next routine.
 * Entry: the matrix and the point to fill.
 * Exit: nothing; the point is written. */
/* @implements 0x005D2DDA ff7 TurnCameraMatrixPlaceBack */
void TurnCameraMatrixPlaceBack(CameraMatrixPlace *matrix, PointWork *point)
{
    int inverse[8];

    point->x = matrix->transX - battleCameraTransX;
    point->y = matrix->transY - battleCameraTransY;
    point->z = matrix->transZ - battleCameraTransZ;
    PsxTransposeMatrix((int)battleCameraMatrix, (PsxTurnMatrix *)inverse);
    PsxApplyMatrixSV((PsxMatrix *)inverse, (EffectScratchVector *)point, point);
}

/* WHAT IT DOES: Turns the place in a camera matrix back into a place in the battle.
 * HOW: Takes the shift of the camera off and multiplies by the transposed camera matrix.
 * Entry: the matrix and the point to fill.
 * Exit: nothing; the point is written. */
/* @implements 0x005D2E41 ff7 ViewMatrixToWorldPos */
void ViewMatrixToWorldPos(PsxTurnMatrix *matrix, PointWork *point)
{
    int inverse[8];

    point->x = matrix->transX - battleCameraTransX;
    point->y = matrix->transY - battleCameraTransY;
    point->z = matrix->transZ - battleCameraTransZ;
    PsxTransposeMatrix((int)battleCameraMatrix, (PsxTurnMatrix *)inverse);
    PsxApplyMatrixSV((PsxMatrix *)inverse, (EffectScratchVector *)point, point);
}
