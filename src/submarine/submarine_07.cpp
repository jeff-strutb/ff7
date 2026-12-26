#include "game.h"

/* WHAT IT DOES: Draws one model of the submarine game at the place and the angles that were set
 *      before.
 * HOW: Makes the turn of the model, first the tilt, then the roll, then the turn from side to
 *      side, and joins it with the camera. Each triangle has the numbers of its three points in
 *      one word and three colours, whose red and blue are exchanged. It is projected and added
 *      to the list of models when all three points lie in front of the camera; otherwise its
 *      colours are stepped over.
 * Entry: the model.
 * Exit: nothing; the list of models is filled. */
/* @implements 0x00795CD0 ff7 DrawSubModel */
void DrawSubModel(SubModelShape *model)
{
    s16 curTurnStart[2];
    s16 turnSecond[2];
    s16 turnMiddle[2];
    s16 matrixFourth[2];
    s16 matrixEndValue;
    int theSpare[3];
    ScreenVertex *vertexThreeNow;
    float myThirdInverse;
    ScreenVertex *secondVertex;
    float secondInverseNow;
    ScreenVertex *theVertexOne;
    float firstInverseNow;
    int firstPoint;
    int oneCorners;
    int thirdPoint;
    int thisSecondPoint;
    PsxTurnMatrix *presentMatrixPtr;
    int thisScreenMatrix[16];
    int *theFaces;
    int oneFace;
    SubModelPoint *my_points;
    int modelMatrixNow[8];
    int flagBits;
    int *face_colours_at;
    float clipOneXCur;
    float firstClipYWord;
    float oneFirstClipZ;
    float firstClipWWord;
    float ownClipTwoX;
    float myClipTwoY;
    float secondClipZ;
    float clipTwoW;
    float thirdClipXUsed;
    float thirdClipY;
    float thirdClipZNow;
    float thirdClipW;
    int curAdded;
    int floatMatrix[16];
    float oneFirstX;
    float cornerOneY;
    float firstZHere;
    float curSecondX;
    float secondY;
    float ownSecondZ;
    float thirdX;
    float oneThirdY;
    float thirdZNow;
    int seenX;
    int placeY;
    int placeZValue;
    int unusedKept;
    u8 colourHere[4];
    int faceCount;

    my_points = model->points;
    theFaces = model->faces;
    face_colours_at = model->colours;
    faceCount = model->faceCount;
    colourHere[3] = 255;
    matrixEndValue = 0x1000;
    turnMiddle[0] = matrixEndValue;
    curTurnStart[0] = turnMiddle[0];
    matrixFourth[1] = 0;
    matrixFourth[0] = matrixFourth[1];
    turnMiddle[1] = matrixFourth[0];
    turnSecond[1] = turnMiddle[1];
    turnSecond[0] = turnSecond[1];
    curTurnStart[1] = turnSecond[0];
    PsxRotMatrixX(subModelPitch, (PsxMatrix *)curTurnStart);
    PsxRotMatrixZ(subModelRoll, (PsxMatrix *)curTurnStart);
    PsxRotMatrixY(subModelYaw, (PsxMatrix *)curTurnStart);
    PsxSetRotMatrix((PsxTurnMatrix *)subCameraMatrix);
    PsxMulMatrix0((PsxMatrix *)subCameraMatrix, (PsxMatrix *)curTurnStart, (PsxTurnMatrix *)modelMatrixNow);
    PsxSetTransMatrix((PsxMatrixNode *)subCameraMatrix);
    PsxRotTrans((EffectScratchVector *)&subModelX, (EffectScratchWork *)&seenX, &flagBits);
    PsxSetRotMatrix((PsxTurnMatrix *)modelMatrixNow);
    presentMatrixPtr = PsxGetMatrix();
    presentMatrixPtr->transX = seenX;
    presentMatrixPtr->transY = placeY;
    presentMatrixPtr->transZ = placeZValue;
    PsxMatrixToTransposedFloat(PsxGetMatrix(), (Matrix4 *)floatMatrix);
    MakePointToScreenMatrix((int)floatMatrix, (int)thisScreenMatrix);
    for (oneFace = 0; oneFace < faceCount; oneFace++) {
        oneCorners = theFaces[oneFace];
        firstPoint = oneCorners & 0xff;
        thisSecondPoint = (u8)(oneCorners >> 8);
        thirdPoint = (u8)(oneCorners >> 16);
        curAdded = 0;
        oneFirstX = (float)my_points[firstPoint].x;
        cornerOneY = (float)my_points[firstPoint].y;
        firstZHere = (float)my_points[firstPoint].z;
        curSecondX = (float)my_points[thisSecondPoint].x;
        secondY = (float)my_points[thisSecondPoint].y;
        ownSecondZ = (float)my_points[thisSecondPoint].z;
        thirdX = (float)my_points[thirdPoint].x;
        oneThirdY = (float)my_points[thirdPoint].y;
        thirdZNow = (float)my_points[thirdPoint].z;
        TransformPointToClip((int)thisScreenMatrix, (int)&oneFirstX, (int)&clipOneXCur);
        if (firstClipWWord > 0.0) {
            TransformPointToClip((int)thisScreenMatrix, (int)&curSecondX, (int)&ownClipTwoX);
            if (clipTwoW > 0.0) {
                TransformPointToClip((int)thisScreenMatrix, (int)&thirdX, (int)&thirdClipXUsed);
                if (thirdClipW > 0.0) {
                    curAdded = ReserveSpritePrimitives(1, subModelList);
                    if (curAdded) {
                        colourHere[2] = (u32)(*face_colours_at << 24) >> 24;
                        colourHere[1] = (u32)(*face_colours_at << 16) >> 24;
                        colourHere[0] = (u32)(*face_colours_at * 256) >> 24;
                        face_colours_at++;
                        firstInverseNow = 1.0f / firstClipWWord;
                        theVertexOne = subModelList->currentVertices;
                        theVertexOne->x = clipOneXCur * firstInverseNow;
                        theVertexOne->y = firstClipYWord * firstInverseNow;
                        *(float *)&theVertexOne->z = oneFirstClipZ * firstInverseNow;
                        theVertexOne->rhw = *(int *)&firstInverseNow;
                        theVertexOne->colour = *(int *)colourHere;
                        colourHere[2] = (u32)(*face_colours_at << 24) >> 24;
                        colourHere[1] = (u32)(*face_colours_at << 16) >> 24;
                        colourHere[0] = (u32)(*face_colours_at * 256) >> 24;
                        face_colours_at++;
                        secondInverseNow = 1.0f / clipTwoW;
                        secondVertex = subModelList->currentVertices + 1;
                        secondVertex->x = ownClipTwoX * secondInverseNow;
                        secondVertex->y = myClipTwoY * secondInverseNow;
                        *(float *)&secondVertex->z = secondClipZ * secondInverseNow;
                        secondVertex->rhw = *(int *)&secondInverseNow;
                        secondVertex->colour = *(int *)colourHere;
                        colourHere[2] = (u32)(*face_colours_at << 24) >> 24;
                        colourHere[1] = (u32)(*face_colours_at << 16) >> 24;
                        colourHere[0] = (u32)(*face_colours_at * 256) >> 24;
                        face_colours_at++;
                        myThirdInverse = 1.0f / thirdClipW;
                        vertexThreeNow = subModelList->currentVertices + 2;
                        vertexThreeNow->x = thirdClipXUsed * myThirdInverse;
                        vertexThreeNow->y = thirdClipY * myThirdInverse;
                        *(float *)&vertexThreeNow->z = thirdClipZNow * myThirdInverse;
                        vertexThreeNow->rhw = *(int *)&myThirdInverse;
                        vertexThreeNow->colour = *(int *)colourHere;
                    }
                }
            }
        }
        if (!curAdded) {
            face_colours_at += 3;
        }
    }
}

/* WHAT IT DOES: Sends the models of the submarines to the screen.
 * HOW: Starts the solid pass and draws the one list all models were put into.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x00796318 ff7 FlushSubModels */
void FlushSubModels(GraphicsState *graphics)
{
    StartDrawPass(0, graphics);
    DrawSpriteBlocks(subModelList, graphics);
}
