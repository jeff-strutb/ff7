#include "game.h"

/* WHAT IT DOES: Puts the wanted eye pictures on the face of a model, so that it blinks.
 * HOW: Looks for the bone called "head" and takes the first part of it that has a texture as
 *      the first eye and the next part as the second. 1 gives an eye its own picture back, 2
 *      the picture of a shut eye. Any other wish, or a missing picture, ends the work with the
 *      own pictures. Models whose face kind is 33 or more are left as they are.
 * Entry: the model, the command with the wanted pictures.
 * Exit: 1, or 0 when there is no head, no eye or no picture. */
/* @implements 0x00649620 ff7 SetModelEyes */
int SetModelEyes(EyeModel *model, EyeCommand *command)
{
    int theBoneIndex;
    EyeBone *ownBone;
    int curPart;
    PolygonSetStates *thisFaceParts;
    EyeSkeleton *skeleton;
    int oneCommandModel;
    int wantedPicture;
    EyeModelScene *theScene;

    oneCommandModel = command->model;
    theScene = model->scene;
    if (theScene && (skeleton = theScene->skeleton) != 0) {
        theBoneIndex = 0;
        ownBone = theScene->skeleton->bones;
        if (model->faceKind >= 33) {
            return 1;
        }
        while (theBoneIndex < skeleton->boneCount && _strcmpi(ownBone->name, (int)"head")) {
            theBoneIndex++;
            ownBone++;
        }
        if (theBoneIndex == skeleton->boneCount) {
            return 0;
        }
        thisFaceParts = ownBone->shape->model->polygonSet;
        ResetPartRenderStates(thisFaceParts);
        wantedPicture = command->firstEye;
        curPart = 0;
        while (curPart < thisFaceParts->numParts && !((EyePartState *)thisFaceParts->ownStates)[curPart].texture) {
            curPart++;
        }
        if (curPart == thisFaceParts->numParts) {
            return 0;
        }
        switch (wantedPicture) {
        case 1:
            SetPartRenderState(curPart, thisFaceParts->ownStates + curPart * 100, thisFaceParts);
            break;
        case 2:
            thisFaceParts->useStateList = 1;
            if (model->firstEyeShutPicture) {
                SetPartRenderState(curPart, model->firstEyeShutPicture, thisFaceParts);
            } else {
                SetPartRenderState(curPart, thisFaceParts->ownStates + curPart * 100, thisFaceParts);
                return 0;
            }
            break;
        default:
            thisFaceParts->useStateList = 0;
            return 0;
        }
        wantedPicture = command->secondEye;
        curPart++;
        if (curPart == thisFaceParts->numParts) {
            return 0;
        }
        switch (wantedPicture) {
        case 1:
            SetPartRenderState(curPart, thisFaceParts->ownStates + curPart * 100, thisFaceParts);
            break;
        case 2:
            thisFaceParts->useStateList = 1;
            if (*(int *)((char *)model + wantedPicture * 4 + 388)) {
                SetPartRenderState(curPart, model->secondEyeShutPicture, thisFaceParts);
            } else {
                SetPartRenderState(curPart, thisFaceParts->ownStates + curPart * 100, thisFaceParts);
                return 0;
            }
            break;
        default:
            thisFaceParts->useStateList = 0;
            return 0;
        }
        return 1;
    }
    return 0;
}
