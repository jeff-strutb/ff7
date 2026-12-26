#include "game.h"

/* WHAT IT DOES: Draws one triangle whose three corners are already in screen coordinates.
 * HOW: Asks the Direct3D 5 device for a triangle list of three corners without updating the
 *      drawn area. The error 0x8876021C, the device is still busy, makes it try again; any
 *      other error is reported through CheckDirectXResult and ends the loop.
 * Entry: vertices the three corners of 32 bytes; device the Direct3D 5 device; graphics is not
 *        used.
 * Exit: nothing. */
/* @implements 0x006AB580 ff7 DrawScreenTriangle */
void DrawScreenTriangle(int vertices, int *device, int graphicsArg)
{
    int result;

    do {
        result = ((Com29_5 *)device)->m29(4, 3, vertices, 3, 8);
        switch (result) {
        case 0:
            break;
        case -0x7789fde4:
            break;
        default:
            CheckDirectXResult(result, "C:\\lib\\src\\graphics\\dx_mesh.cpp", 43);
            result = 0;
        }
    } while (result);
}

/* WHAT IT DOES: Draws an indexed batch whose vertices are already in screen coordinates.
 * HOW: Hands the vertices and the corner numbers of the batch to the Direct3D 5 device as
 *      screen vertices, whatever kind the batch itself names. A draw answered with 0x8876021C
 *      is counted by CountBusyDraw and tried again; any other error is reported and ends the
 *      loop.
 * Entry: batch the batch of one part; device the Direct3D 5 device; graphics the graphics
 *        record.
 * Exit: nothing. */
/* @implements 0x006AB5E0 ff7 DrawScreenBatch */
void DrawScreenBatch(void *batch, int *device, GraphicsState *graphicsArg)
{
    int result;

    do {
        result = ((Com30_7 *)device)->m30(*(int *)((char *)batch + 8), 3, *(int *)((char *)batch + 16), *(int *)((char *)batch + 20), *(int *)((char *)batch + 24), *(int *)((char *)batch + 28), 8);
        switch (result) {
        case 0:
            break;
        case -0x7789fde4:
            CountBusyDraw(1, (int)graphicsArg);
            break;
        default:
            CheckDirectXResult(result, "C:\\lib\\src\\graphics\\dx_mesh.cpp", 88);
            result = 0;
        }
    } while (result);
}

/* WHAT IT DOES: Draws one part of a polygon set whose points are moved, or whose depth is
 *      changed, by the effect of its instance.
 * HOW: The points of the part are taken from the polygon file, moved when the effect says so,
 *      and turned into screen coordinates by the program itself with the world matrix and the
 *      screen matrix of the graphics record. They are written over the places of the batch and
 *      the batch is drawn as screen vertices. The effect may add a value to the depth of each
 *      point (depthMode 1) or give all points one depth (2). A point behind the eye gets -1 in
 *      all four numbers. The branch behind if (0) is an older way that is switched off: it drew
 *      each triangle on its own from the untouched places and left out those that face away.
 * Entry: worldMatrix the matrix of the instance; batch the batch of the part; polygonSet the
 *        polygon set; group the group of the part or 0 when the set has only one; effect the
 *        shift and the depth change; graphics the graphics record. renderState is not used.
 * Exit: the places in the batch hold screen coordinates afterwards. Nothing happens without a
 *        Direct3D 5 device or a matrix. */
/* @implements 0x006AB669 ff7 DrawMeshWithShift */
void DrawMeshWithShift(int worldMatrix, PolygonBatch *batch, DrawnPolygonSet *polygonSet, int renderState, int group, MeshShiftEffect *effect, GraphicsState *graphics)
{
    float inverse_w_local;
    float rhwCur;
    float rhwHere;
    float thisRhw;
    float inverseWHere;
    float oneOverW;
    FloatVector *thisPoint;
    int thePointsLeft;
    float theShiftedX;
    float theMovedY;
    float shiftedZHeld;
    float clipXUsed;
    float clip_y_used;
    float theClipZ;
    float oneClipW;
    MeshScreenPlace *theScreenPlace;
    float thirdInverseW;
    float secondInverseW;
    float firstInverseWWord;
    SecondMeshScreenCorner *curSecondCorner;
    ClipPoint *second_clip_kept;
    float firstX;
    float myFirstY;
    float theFirstZ;
    FirstMeshScreenCorner *firstCorner;
    ClipPoint *firstClipPointer;
    float secondXHeld;
    float oneSecondY;
    float secondZWord;
    float myThirdX;
    float third_y_now;
    float thisThirdZ;
    u16 *cornerNumbersUsed;
    ThirdMeshScreenCorner *ownThirdCorner;
    int mySecondIndex;
    FloatVector *thirdPointHeld;
    FirstMeshCorner *firstSource;
    int thirdIndexLocal;
    FloatVector *ownSecondPoint;
    int theSecondClipStore[4];
    int firstIndex;
    int thisThirdClipStore[4];
    int firstClipStoreKept[4];
    FloatVector *firstPoint;
    ThirdMeshCorner *thirdSource;
    int firstVertex[4];
    int firstColour;
    int unusedHere;
    int theFirstU;
    int firstV;
    int ownSecondVertex[4];
    int secondColour;
    int theUnused;
    int theSecondU;
    int secondV;
    int myThirdVertex[4];
    int myThirdColour;
    int unused;
    int theThirdU;
    int thirdVWord;
    SecondMeshCorner *secondSource;
    ClipPoint *curThirdClip;
    int trianglesLeft;
    int screenMatrix[16];
    int *device;
    int point_count_used;
    FloatVector *myPoints;
    int triangleCount;
    int normalsHere;
    MeshScreenPlace *thisBatchPlaces;
    WholeSetCounts *polygonFileAt;

    device = graphics->d3dDevice2;
    if (device && worldMatrix) {
        polygonFileAt = polygonSet->polygonFile;
        if (group) {
            triangleCount = *(int *)((char *)group + 8);
            point_count_used = *(int *)((char *)group + 16);
            myPoints = (FloatVector *)(polygonFileAt->points + *(int *)((char *)group + 12) * 12);
            normalsHere = polygonFileAt->normalNumbers + *(int *)((char *)group + 12) * 4;
        } else {
            triangleCount = polygonSet->polygonFile->triangleCount;
            point_count_used = polygonSet->polygonFile->vertexCount;
            myPoints = (FloatVector *)polygonFileAt->points;
            normalsHere = polygonFileAt->normalNumbers;
        }
        thisBatchPlaces = (MeshScreenPlace *)*(int *)((char *)batch + 16);
        MultiplyByTransposedMatrix(worldMatrix, (int)graphics + 0x8d0, (int)screenMatrix);
        if (0) {
            firstClipPointer = (ClipPoint *)firstClipStoreKept;
            second_clip_kept = (ClipPoint *)theSecondClipStore;
            curThirdClip = (ClipPoint *)thisThirdClipStore;
            firstCorner = (FirstMeshScreenCorner *)firstVertex;
            curSecondCorner = (SecondMeshScreenCorner *)ownSecondVertex;
            ownThirdCorner = (ThirdMeshScreenCorner *)myThirdVertex;
            cornerNumbersUsed = (u16 *)*(int *)((char *)batch + 24);
            for (trianglesLeft = triangleCount; trianglesLeft > 0; (*(&trianglesLeft))--) {
                firstIndex = *cornerNumbersUsed;
                cornerNumbersUsed++;
                mySecondIndex = *cornerNumbersUsed;
                cornerNumbersUsed++;
                thirdIndexLocal = *cornerNumbersUsed;
                cornerNumbersUsed++;
                firstPoint = (FloatVector *)((int)thisBatchPlaces + firstIndex * 32);
                ownSecondPoint = (FloatVector *)((int)thisBatchPlaces + mySecondIndex * 32);
                thirdPointHeld = (FloatVector *)((int)thisBatchPlaces + thirdIndexLocal * 32);
                if (effect->shiftOn) {
                    firstX = firstPoint->x + effect->shiftX;
                    myFirstY = firstPoint->y + effect->shiftY;
                    theFirstZ = firstPoint->z + effect->shiftZ;
                    secondXHeld = ownSecondPoint->x + effect->shiftX;
                    oneSecondY = ownSecondPoint->y + effect->shiftY;
                    secondZWord = ownSecondPoint->z + effect->shiftZ;
                    myThirdX = thirdPointHeld->x + effect->shiftX;
                    third_y_now = thirdPointHeld->y + effect->shiftY;
                    thisThirdZ = thirdPointHeld->z + effect->shiftZ;
                    TransformPointToClip((int)screenMatrix, (int)&firstX, (int)firstClipPointer);
                    TransformPointToClip((int)screenMatrix, (int)&secondXHeld, (int)second_clip_kept);
                    TransformPointToClip((int)screenMatrix, (int)&myThirdX, (int)curThirdClip);
                } else {
                    TransformPointToClip((int)screenMatrix, (int)firstPoint, (int)firstClipPointer);
                    TransformPointToClip((int)screenMatrix, (int)ownSecondPoint, (int)second_clip_kept);
                    TransformPointToClip((int)screenMatrix, (int)thirdPointHeld, (int)curThirdClip);
                }
                if (firstClipPointer->w > 0.0 && (second_clip_kept->w > 0.0 && curThirdClip->w > 0.0)) {
                    firstInverseWWord = 1.0f / firstClipPointer->w;
                    secondInverseW = 1.0f / second_clip_kept->w;
                    thirdInverseW = 1.0f / curThirdClip->w;
                    firstCorner->x = firstClipPointer->x * firstInverseWWord;
                    firstCorner->y = firstClipPointer->y * firstInverseWWord;
                    firstCorner->z = firstClipPointer->z * firstInverseWWord;
                    firstCorner->rhw = *(int *)&firstInverseWWord;
                    curSecondCorner->x = second_clip_kept->x * secondInverseW;
                    curSecondCorner->y = second_clip_kept->y * secondInverseW;
                    curSecondCorner->z = second_clip_kept->z * secondInverseW;
                    curSecondCorner->rhw = *(int *)&secondInverseW;
                    ownThirdCorner->x = curThirdClip->x * thirdInverseW;
                    ownThirdCorner->y = curThirdClip->y * thirdInverseW;
                    ownThirdCorner->z = curThirdClip->z * thirdInverseW;
                    ownThirdCorner->rhw = *(int *)&thirdInverseW;
                    switch (effect->depthMode) {
                    case 0:
                        break;
                    case 1:
                        firstCorner->z += effect->depthValue;
                        curSecondCorner->z += effect->depthValue;
                        ownThirdCorner->z += effect->depthValue;
                        break;
                    case 2:
                        firstCorner->z = effect->depthValue;
                        curSecondCorner->z = effect->depthValue;
                        ownThirdCorner->z = effect->depthValue;
                    }
                    if ((firstCorner->x - curSecondCorner->x) * (ownThirdCorner->y - curSecondCorner->y) <= (firstCorner->y - curSecondCorner->y) * (ownThirdCorner->x - curSecondCorner->x)) {
                        firstSource = (FirstMeshCorner *)((int)thisBatchPlaces + firstIndex * 32);
                        secondSource = (SecondMeshCorner *)((int)thisBatchPlaces + mySecondIndex * 32);
                        thirdSource = (ThirdMeshCorner *)((int)thisBatchPlaces + thirdIndexLocal * 32);
                        firstColour = firstSource->colour;
                        theFirstU = firstSource->textureU;
                        firstV = firstSource->textureV;
                        secondColour = secondSource->colour;
                        theSecondU = secondSource->textureU;
                        secondV = secondSource->textureV;
                        myThirdColour = thirdSource->colour;
                        theThirdU = thirdSource->textureU;
                        thirdVWord = thirdSource->textureV;
                        DrawScreenTriangle((int)firstVertex, device, (int)graphics);
                    }
                }
            }
        } else {
            thisPoint = myPoints;
            theScreenPlace = thisBatchPlaces;
            switch (effect->depthMode) {
            case 0:
                if (effect->shiftOn) {
                    for (thePointsLeft = point_count_used; thePointsLeft > 0; (*(&thePointsLeft))--) {
                        theShiftedX = thisPoint->x + effect->shiftX;
                        theMovedY = thisPoint->y + effect->shiftY;
                        shiftedZHeld = thisPoint->z + effect->shiftZ;
                        TransformPointToClip((int)screenMatrix, (int)&theShiftedX, (int)&clipXUsed);
                        if (oneClipW > 0.0f) {
                            oneOverW = 1.0f / oneClipW;
                            theScreenPlace->x = clipXUsed * oneOverW;
                            theScreenPlace->y = clip_y_used * oneOverW;
                            theScreenPlace->z = theClipZ * oneOverW;
                            theScreenPlace->rhw = *(int *)&oneOverW;
                        } else {
                            theScreenPlace->x = -1.0f;
                            theScreenPlace->y = -1.0f;
                            theScreenPlace->z = -1.0f;
                            theScreenPlace->rhw = -0x40800000;
                        }
                        theScreenPlace += 2;
                        thisPoint++;
                    }
                } else {
                    for (thePointsLeft = point_count_used; thePointsLeft > 0; (*(&thePointsLeft))--) {
                        TransformPointToClip((int)screenMatrix, (int)thisPoint, (int)&clipXUsed);
                        if (oneClipW > 0.0f) {
                            inverseWHere = 1.0f / oneClipW;
                            theScreenPlace->x = clipXUsed * inverseWHere;
                            theScreenPlace->y = clip_y_used * inverseWHere;
                            theScreenPlace->z = theClipZ * inverseWHere;
                            theScreenPlace->rhw = *(int *)&inverseWHere;
                        } else {
                            theScreenPlace->x = -1.0f;
                            theScreenPlace->y = -1.0f;
                            theScreenPlace->z = -1.0f;
                            theScreenPlace->rhw = -0x40800000;
                        }
                        theScreenPlace += 2;
                        thisPoint++;
                    }
                }
                break;
            case 1:
                if (effect->shiftOn) {
                    for (thePointsLeft = point_count_used; thePointsLeft > 0; (*(&thePointsLeft))--) {
                        theShiftedX = thisPoint->x + effect->shiftX;
                        theMovedY = thisPoint->y + effect->shiftY;
                        shiftedZHeld = thisPoint->z + effect->shiftZ;
                        TransformPointToClip((int)screenMatrix, (int)&theShiftedX, (int)&clipXUsed);
                        if (oneClipW > 0.0f) {
                            thisRhw = 1.0f / oneClipW;
                            theScreenPlace->x = clipXUsed * thisRhw;
                            theScreenPlace->y = clip_y_used * thisRhw;
                            theScreenPlace->z = theClipZ * thisRhw + effect->depthValue;
                            theScreenPlace->rhw = *(int *)&thisRhw;
                        } else {
                            theScreenPlace->x = -1.0f;
                            theScreenPlace->y = -1.0f;
                            theScreenPlace->z = -1.0f;
                            theScreenPlace->rhw = -0x40800000;
                        }
                        theScreenPlace += 2;
                        thisPoint++;
                    }
                } else {
                    for (thePointsLeft = point_count_used; thePointsLeft > 0; (*(&thePointsLeft))--) {
                        TransformPointToClip((int)screenMatrix, (int)thisPoint, (int)&clipXUsed);
                        if (oneClipW > 0.0f) {
                            rhwHere = 1.0f / oneClipW;
                            theScreenPlace->x = clipXUsed * rhwHere;
                            theScreenPlace->y = clip_y_used * rhwHere;
                            theScreenPlace->z = theClipZ * rhwHere + effect->depthValue;
                            theScreenPlace->rhw = *(int *)&rhwHere;
                        } else {
                            theScreenPlace->x = -1.0f;
                            theScreenPlace->y = -1.0f;
                            theScreenPlace->z = -1.0f;
                            theScreenPlace->rhw = -0x40800000;
                        }
                        theScreenPlace += 2;
                        thisPoint++;
                    }
                }
                break;
            case 2:
                if (effect->shiftOn) {
                    for (thePointsLeft = point_count_used; thePointsLeft > 0; (*(&thePointsLeft))--) {
                        theShiftedX = thisPoint->x + effect->shiftX;
                        theMovedY = thisPoint->y + effect->shiftY;
                        shiftedZHeld = thisPoint->z + effect->shiftZ;
                        TransformPointToClip((int)screenMatrix, (int)&theShiftedX, (int)&clipXUsed);
                        if (oneClipW > 0.0f) {
                            rhwCur = 1.0f / oneClipW;
                            theScreenPlace->x = clipXUsed * rhwCur;
                            theScreenPlace->y = clip_y_used * rhwCur;
                            theScreenPlace->z = effect->depthValue;
                            theScreenPlace->rhw = *(int *)&rhwCur;
                        } else {
                            theScreenPlace->x = -1.0f;
                            theScreenPlace->y = -1.0f;
                            theScreenPlace->z = -1.0f;
                            theScreenPlace->rhw = -0x40800000;
                        }
                        theScreenPlace += 2;
                        thisPoint++;
                    }
                } else {
                    for (thePointsLeft = point_count_used; thePointsLeft > 0; (*(&thePointsLeft))--) {
                        TransformPointToClip((int)screenMatrix, (int)thisPoint, (int)&clipXUsed);
                        if (oneClipW > 0.0f) {
                            inverse_w_local = 1.0f / oneClipW;
                            theScreenPlace->x = clipXUsed * inverse_w_local;
                            theScreenPlace->y = clip_y_used * inverse_w_local;
                            theScreenPlace->z = effect->depthValue;
                            theScreenPlace->rhw = *(int *)&inverse_w_local;
                        } else {
                            theScreenPlace->x = -1.0f;
                            theScreenPlace->y = -1.0f;
                            theScreenPlace->z = -1.0f;
                            theScreenPlace->rhw = -0x40800000;
                        }
                        theScreenPlace += 2;
                        thisPoint++;
                    }
                }
            }
            DrawScreenBatch(batch, device, graphics);
        }
    }
}
