#include "game.h"

/* WHAT IT DOES: Adds one part of a field model to the list of its parts.
 * HOW: ForEachSkeletonPart calls it for every polygon set. It notes two sizes of the part's
 *      polygon data and marks the part as shown.
 * Entry: the list, the part.
 * Exit: nothing; the list is one longer. */
/* @implements 0x0064AB60 ff7 ListModelPart */
void ListModelPart(ModelPartListStart *listStart, ListedPolygonSet *part)
{
    ModelPartListStart *list;

    list = listStart;
    *(int *)((char *)list + list->count * 12 + 12) = part->polygonData->firstSize;
    *(int *)((char *)list + list->count * 12 + 16) = part->polygonData->secondSize;
    *(int *)((char *)list + list->count * 12 + 8) = 1;
    list->count++;
}

/* WHAT IT DOES: Shows or hides one part of a field model as the list of its parts says.
 * HOW: ForEachSkeletonPart calls it for every polygon set; it counts the parts itself and
 *      starts again when the list asks for it.
 * Entry: the list, the part.
 * Exit: nothing; the first number of the part is 1 or 0. */
/* @implements 0x0064ABBE ff7 ShowListedModelPart */
void ShowListedModelPart(ShownPartList *listStart, int *partShown)
{
    ShownPartList *list;

    list = listStart;
    if (list->restart) {
        listedPartNumber = 0;
        list->restart = 0;
    }
    if (list[listedPartNumber].shown) {
        *partShown = 1;
    } else {
        *partShown = 0;
    }
    listedPartNumber++;
}

/* WHAT IT DOES: Shows one part of a field model.
 * HOW: Sets the first number of the part to 1.
 * Entry: a value that is not used, the part.
 * Exit: nothing. */
/* @implements 0x0064AC1E ff7 ShowModelPart */
void ShowModelPart(int unusedList, int *partShown)
{
    *partShown = 1;
}

/* WHAT IT DOES: Hides one part of a field model.
 * HOW: Sets the first number of the part to 0.
 * Entry: a value that is not used, the part.
 * Exit: nothing. */
/* @implements 0x0064AC2C ff7 HideModelPart */
void HideModelPart(int unusedList, int *partShown)
{
    *partShown = 0;
}

/* WHAT IT DOES: Lights the vertices of a part of a field model with an even light and one point
 *      light.
 * HOW: For every vertex it takes the normal and the place through the model's matrix, makes the
 *      normal's length 1, multiplies the vertex's colour by the even light's colour, and adds
 *      the point light's part, which falls with the square of the distance. The vertex's own
 *      colour is multiplied in twice. The point light's colour is read and then replaced by
 *      full blue and green and no red. The result is stored with full opacity. Nothing calls
 *      it.
 * Entry: the light, the polygon set.
 * Exit: nothing; the drawn colours are changed. */
/* @implements 0x0064AC3A ff7 LightPolygonSetFromPoint */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void LightPolygonSetFromPoint(SquareFalloffLight *lightArg, DrawnPolygonSet *polygonSet)
{
    float lengthNow;
    int wholeZ;
    int wholeY;
    int oneLightAcross;
    int packed[1];
    float sumBlue;
    float greenSum;
    float redSum;
    int oneSpare;
    float lengthInverseUsed;
    float distanceY;
    float theTurnedX;
    float turnedY;
    float thisTurnedZ;
    float distanceX;
    float evenBlueShare;
    float greenEven;
    float even_red_share_kept;
    int unusedWord;
    int verticesLeftHere;
    float myFalloff;
    float thisPointBlueShare;
    float greenPoint;
    float pointRedShareNow;
    int notUsed;
    ScreenVertex *drawnHere;
    float slope;
    float curVertexBlue;
    float vertexGreen;
    float vertexRedWord;
    int ownOpacity;
    float curNormalX;
    float normalY;
    float normalZHeld;
    int thisVertexX;
    int oneVertexY;
    u8 *vertexZ;
    float distanceSquareNow;
    LitVertex *source;
    float theAwayZ;
    int own_part;
    float lightX;
    float lightYHeld;
    float lightZKept;
    float myLightViewX;
    float thisTurnedLightY;
    float turnedLightZ;
    float thisPointBlue;
    float point_green_used;
    float onePointRed;
    int unused;
    s16 rangeHeld;
    SquareFalloffLight *light;
    GraphicsState *graphicsHere;
    int worldMatrixValue;
    LockedVertices *ownLockedPart;
    float curEvenBlue;
    float theEvenGreen;
    float evenRed;
    int unusedNow;

    light = lightArg;
    rangeHeld = light->range;
    worldMatrixValue = polygonSet->matrixSet->worldMatrix;
    oneLightAcross = light->x;
    lightX = (float)oneLightAcross;
    wholeY = light->y;
    lightYHeld = (float)wholeY;
    wholeZ = light->z;
    lightZKept = (float)wholeZ;
    ColourToFloats(light->evenColour, (FloatColour *)&curEvenBlue);
    ScaleColourToUnit((FloatColour *)&curEvenBlue);
    ColourToFloats(light->lightColour, (FloatColour *)&thisPointBlue);
    ScaleColourToUnit((FloatColour *)&thisPointBlue);
    onePointRed = 0.0f;
    point_green_used = 1.0f;
    thisPointBlue = 1.0f;
    TransformPoint(worldMatrixValue, (int)&lightX, (int)&myLightViewX);
    if (polygonSet && polygonSet->shown) {
        graphicsHere = GetGraphicsState();
        for (own_part = 0; own_part < polygonSet->numParts; own_part++) {
            ownLockedPart = LockVertexBuffer(own_part, polygonSet, graphicsHere);
            if (ownLockedPart) {
                source = ownLockedPart->litVertices;
                if (source) {
                    drawnHere = ownLockedPart->vertices;
                    for (verticesLeftHere = ownLockedPart->numVertices; verticesLeftHere > 0; verticesLeftHere--) {
                        *(Block16 *)&curVertexBlue = *(Block16 *)((char *)source + 4);
                        ScaleColourToUnit((FloatColour *)&curVertexBlue);
                        even_red_share_kept = vertexRedWord * evenRed;
                        greenEven = vertexGreen * theEvenGreen;
                        evenBlueShare = curVertexBlue * curEvenBlue;
                        pointRedShareNow = vertexRedWord * onePointRed;
                        greenPoint = vertexGreen * point_green_used;
                        thisPointBlueShare = curVertexBlue * thisPointBlue;
                        thisVertexX = *(int *)drawnHere;
                        oneVertexY = *(int *)((char *)drawnHere + 4);
                        vertexZ = (u8 *)*(int *)((char *)drawnHere + 8);
                        TransformPoint(worldMatrixValue, (int)&thisVertexX, (int)&theTurnedX);
                        TransformPoint(worldMatrixValue, source->normal, (int)&curNormalX);
                        lengthInverseUsed = 1.0f / (lengthNow = pow(curNormalX * curNormalX + normalY * normalY + normalZHeld * normalZHeld, 0.5));
                        curNormalX *= lengthInverseUsed;
                        normalY *= lengthInverseUsed;
                        normalZHeld *= lengthInverseUsed;
                        distanceX = theTurnedX - myLightViewX;
                        distanceY = turnedY - thisTurnedLightY;
                        theAwayZ = thisTurnedZ - turnedLightZ;
                        distanceSquareNow = distanceX * distanceX + distanceY * distanceY + theAwayZ * theAwayZ;
                        myFalloff = 1.0f / distanceSquareNow;
                        slope = distanceX * curNormalX + distanceY * normalY + theAwayZ * normalZHeld;
                        redSum = even_red_share_kept * vertexRedWord + myFalloff * pointRedShareNow * vertexRedWord * slope;
                        greenSum = greenEven * vertexGreen + myFalloff * greenPoint * vertexGreen * slope;
                        sumBlue = evenBlueShare * curVertexBlue + myFalloff * thisPointBlueShare * curVertexBlue * slope;
                        UnitFloatsToColour((ByteColour *)packed, (UnitColour *)&sumBlue);
                        *(u8 *)((char *)packed + 3) = 255;
                        drawnHere->colour = packed[0];
                        drawnHere++;
                        source++;
                    }
                    UnlockVertexBuffer(own_part, polygonSet, graphicsHere);
                }
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Lights one part of a field model.
 * HOW: ForEachSkeletonPart calls it for every polygon set; it hands the call on with the values
 *      the other way round.
 * Entry: the lights, the polygon set.
 * Exit: nothing. */
/* @implements 0x0064B033 ff7 LightModelPart */
void LightModelPart(ModelLights *lightsArg, int polygonSet)
{
    ModelLights *lights;

    lights = lightsArg;
    LightVertexColours((DrawnPolygonSet *)polygonSet, lights);
}

/* WHAT IT DOES: Adds a packed colour to all parts of a field model.
 * HOW: Goes through the bones and the polygon sets of each bone. Nothing calls it.
 * Entry: address of the colour, skeleton of the model.
 * Exit: nothing. */
/* @implements 0x0064B051 ff7 BrightenModel */
void BrightenModel(int addedColour, BrightenSkeleton *skeleton)
{
    int ownPolygonSet;
    int setIndex;
    BrightenBoneModel *boneModel;
    int boneIndex;
    BrightenBone *bone;

    if (skeleton) {
        bone = skeleton->bones;
        for (boneIndex = 0; boneIndex < skeleton->boneCount; boneIndex++) {
            if (bone->modelCount > 0 && (boneModel = bone->models) != 0) {
                for (setIndex = 0; setIndex < bone->modelCount; setIndex++) {
                    if (boneModel->holder) {
                        ownPolygonSet = boneModel->holder->polygonSet;
                        BrightenPolygonSet(addedColour, (DrawnPolygonSet *)ownPolygonSet);
                    }
                    boneModel++;
                }
            }
            bone++;
        }
    }
}

/* WHAT IT DOES: Adds a packed colour to every vertex of a polygon set.
 * HOW: The drawn colours are changed themselves, so that the change adds up when it is done
 *      again.
 * Entry: address of the colour, the polygon set.
 * Exit: nothing. */
/* @implements 0x0064B0FE ff7 BrightenPolygonSet */
void BrightenPolygonSet(int addedColour, DrawnPolygonSet *polygonSet)
{
    int vertexIndex;
    ScreenVertex *vertex;
    int partIndex;
    LockedVertices *lockedPartKept;
    GraphicsState *graphics;

    if (polygonSet) {
        graphics = GetGraphicsState();
        for (partIndex = 0; partIndex < *(int *)((char *)polygonSet + 16); partIndex++) {
            lockedPartKept = LockVertexBuffer(partIndex, polygonSet, graphics);
            if (lockedPartKept) {
                vertex = lockedPartKept->vertices;
                for (vertexIndex = 0; vertexIndex < lockedPartKept->numVertices; vertexIndex++) {
                    AddToColourBytes(addedColour, (int)vertex + 16);
                    vertex++;
                }
                UnlockVertexBuffer(partIndex, polygonSet, graphics);
            }
        }
    }
}

/* WHAT IT DOES: Adds one colour to another.
 * HOW: The bytes 2, 1 and 0 are added one by one and stop at 255. Byte 3 is not touched. It is
 *      hand-written assembly in the original, which tests the carry of each addition.
 * Entry: address of the colour to add, address of the colour that is changed.
 * Exit: nothing. */
/* @behaves 0x0064B1B1 ff7 AddToColourBytes */
void AddToColourBytes(int addedColour, int changedColour)
{
    u8 *add;
    u8 *colour;
    int k;
    int sum;

    add = (u8 *)addedColour;
    colour = (u8 *)changedColour;
    for (k = 2; k >= 0; k--) {
        sum = colour[k] + add[k];
        if (sum > 255) {
            sum = 255;
        }
        colour[k] = sum;
    }
}

/* WHAT IT DOES: Adds red, green and blue, which may be negative, to all parts of a field model.
 * HOW: Goes through the bones and the polygon sets of each bone. Nothing calls it.
 * Entry: red, green, blue, skeleton of the model.
 * Exit: nothing. */
/* @implements 0x0064B1E9 ff7 ShiftModelColours */
void ShiftModelColours(s16 red, s16 green, s16 blue, ShiftSkeleton *skeleton)
{
    int ownPolygonSet;
    int setIndex;
    ShiftBoneModel *boneModel;
    int boneIndex;
    ShiftBone *bone;

    if (skeleton) {
        bone = skeleton->bones;
        for (boneIndex = 0; boneIndex < skeleton->boneCount; boneIndex++) {
            if (bone->modelCount > 0 && (boneModel = bone->models) != 0) {
                for (setIndex = 0; setIndex < bone->modelCount; setIndex++) {
                    if (boneModel->holder) {
                        ownPolygonSet = boneModel->holder->polygonSet;
                        ShiftPolygonSetColours(red, green, blue, (DrawnPolygonSet *)ownPolygonSet);
                    }
                    boneModel++;
                }
            }
            bone++;
        }
    }
}

/* WHAT IT DOES: Adds red, green and blue, which may be negative, to every vertex of a polygon
 *      set.
 * HOW: The drawn colours are changed themselves, so that the change adds up when it is done
 *      again.
 * Entry: red, green, blue, the polygon set.
 * Exit: nothing. */
/* @implements 0x0064B2A1 ff7 ShiftPolygonSetColours */
void ShiftPolygonSetColours(s16 red, s16 green, s16 blue, DrawnPolygonSet *polygonSet)
{
    int vertexIndex;
    ScreenVertex *vertex;
    int partIndex;
    LockedVertices *lockedPartKept;
    GraphicsState *graphics;

    if (polygonSet) {
        graphics = GetGraphicsState();
        for (partIndex = 0; partIndex < *(int *)((char *)polygonSet + 16); partIndex++) {
            lockedPartKept = LockVertexBuffer(partIndex, polygonSet, graphics);
            if (lockedPartKept) {
                vertex = lockedPartKept->vertices;
                for (vertexIndex = 0; vertexIndex < lockedPartKept->numVertices; vertexIndex++) {
                    ShiftVertexColour(red, green, blue, (ShiftedColour *)((int)vertex + 16));
                    vertex++;
                }
                UnlockVertexBuffer(partIndex, polygonSet, graphics);
            }
        }
    }
}

/* WHAT IT DOES: Adds red, green and blue to the colour of a vertex.
 * HOW: Each sum is held between 0 and 255; the opacity stays as it is.
 * Entry: red, green, blue, the colour.
 * Exit: nothing; the colour is changed. */
/* @implements 0x0064B363 ff7 ShiftVertexColour */
void ShiftVertexColour(s16 red, s16 green, s16 blue, ShiftedColour *colour)
{
    s16 redSum;
    s16 greenSum;
    s16 blueSum;

    redSum = colour->red + red;
    greenSum = colour->green + green;
    blueSum = colour->blue + blue;
    if (redSum < 0) {
        colour->red = 0;
    } else if (redSum > 255) {
        colour->red = 255;
    } else {
        colour->red = redSum;
    }
    if (greenSum < 0) {
        colour->green = 0;
    } else if (greenSum > 255) {
        colour->green = 255;
    } else {
        colour->green = greenSum;
    }
    if (blueSum < 0) {
        colour->blue = 0;
    } else if (blueSum > 255) {
        colour->blue = 255;
    } else {
        colour->blue = blueSum;
    }
}

/* WHAT IT DOES: Makes a field model that is drawn late see-through.
 * HOW: Goes through the bones and the polygon sets of each bone.
 * Entry: skeleton of the model, a value that is not used.
 * Exit: nothing. */
/* @implements 0x0064B42C ff7 MakeModelSeeThrough */
void MakeModelSeeThrough(int skeleton, int unusedGraphics)
{
    int ownPolygonSet;
    int setIndex;
    int boneModel;
    int boneIndex;
    int bone;

    if (skeleton) {
        bone = *(int *)((char *)skeleton + 20);
        for (boneIndex = 0; boneIndex < *(int *)((char *)skeleton + 16); boneIndex++) {
            if (*(int *)((char *)bone + 16) > 0 && (boneModel = *(int *)((char *)bone + 24)) != 0) {
                for (setIndex = 0; setIndex < *(int *)((char *)bone + 16); setIndex++) {
                    if (*(int *)((char *)boneModel + 4)) {
                        ownPolygonSet = *(int *)((char *)*(int *)((char *)boneModel + 4) + 4);
                        MakePolygonSetSeeThrough((DrawnPolygonSet *)ownPolygonSet);
                    }
                    *(&boneModel) += 8;
                }
            }
            *(&bone) += 28;
        }
    }
}

/* WHAT IT DOES: Gives every vertex of a polygon set an opacity of three quarters.
 * HOW: Keeps the lower three bytes of the drawn colour and sets the upper one to 0xC0.
 * Entry: the polygon set.
 * Exit: nothing. */
/* @implements 0x0064B4D2 ff7 MakePolygonSetSeeThrough */
void MakePolygonSetSeeThrough(DrawnPolygonSet *polygonSet)
{
    int vertexIndex;
    ScreenVertex *vertex;
    int partIndex;
    LockedVertices *lockedPartKept;
    GraphicsState *graphics;

    if (polygonSet) {
        graphics = GetGraphicsState();
        for (partIndex = 0; partIndex < *(int *)((char *)polygonSet + 16); partIndex++) {
            lockedPartKept = LockVertexBuffer(partIndex, polygonSet, graphics);
            if (lockedPartKept) {
                vertex = lockedPartKept->vertices;
                for (vertexIndex = 0; vertexIndex < lockedPartKept->numVertices; vertexIndex++) {
                    vertex->colour = (u32)(vertex->colour * 256) >> 8 | ~0x3fffffff;
                    vertex++;
                }
                UnlockVertexBuffer(partIndex, polygonSet, graphics);
            }
        }
    }
}

/* WHAT IT DOES: Tints the vertices of a field model that lie below the water line.
 * HOW: Every vertex first gets back its colour from before lighting. Its place in the view is
 *      worked out, and its height is compared with a line that depends on the kind of water in
 *      the field: 1 works the line out of the eight numbers of a table, 2 to 6 of fixed numbers
 *      that fit one field each. For most kinds the first vertex of the model sets the base of
 *      the line. Flag 4 takes the height from the second number of the place in place of the
 *      third. Below the line the colour is added. For kind 6 the scale is always 1, and blue
 *      grows by 30 with every vertex.
 * Entry: the model, red, green, blue, scale of the water line, flags.
 * Exit: nothing; the drawn colours are changed. */
/* @implements 0x0064B589 ff7 TintModelBelowWater */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void TintModelBelowWater(ModelScene *model, s16 red, s16 green, s16 blue, s16 heightScale, int flags)
{
    int ownPartMatrix;
    DrawnPolygonSet *ownPolygonSet;
    int setIndex;
    int boneModel;
    int i;
    int bonePlace;
    int part;
    int thisGreenShare;
    int oneVertexIndex;
    int bones;
    float waterLine;
    ScreenVertex *theDrawnVertex;
    float vertexHeight;
    int curViewMatrix[16];
    int lineIsSetUsed;
    int curIsFarOff;
    GraphicsState *oneGraphics;
    LitVertex *curLitVertex;
    LockedVertices *locked;
    int blueTimes16Var;
    int placeXNow;
    float placeY;
    float placeZValue;
    int curRedShare;
    int nearHeightWord;
    int theFarHeight;
    int tableScale;
    float baseLineHeld;
    float nearSlopeHeld;
    int lowestLine;
    float myScaleShare;
    float farSlopeHeld;
    int theViewX;
    float viewYHere;
    int thisViewZ;

    bones = (int)model->skeleton;
    oneGraphics = GetGraphicsState();
    lineIsSetUsed = 0;
    curIsFarOff = 0;
    curRedShare = red * 16;
    thisGreenShare = green * 16;
    blueTimes16Var = blue * 16;
    if (splashFieldKind) {
        memcpy(&nearHeightWord, (const void *)((splashFieldKind - 1) * 32 + (int)splashHeightTables), 32);
    }
    if (bones) {
        bonePlace = *(int *)((char *)bones + 20);
        for (i = 0; i < *(int *)((char *)bones + 16); i++) {
            if (*(int *)((char *)bonePlace + 16) > 0 && (boneModel = *(int *)((char *)bonePlace + 24)) != 0) {
                for (setIndex = 0; setIndex < *(int *)((char *)bonePlace + 16); setIndex++) {
                    if (*(int *)((char *)boneModel + 4) && (ownPolygonSet = (DrawnPolygonSet *)*(int *)((char *)*(int *)((char *)boneModel + 4) + 4)) != 0) {
                        for (part = 0; part < *(int *)((char *)ownPolygonSet + 16); part++) {
                            locked = LockVertexBuffer(part, ownPolygonSet, oneGraphics);
                            if (locked) {
                                ownPartMatrix = *(int *)((char *)ownPolygonSet->matrixSet + 20);
                                theDrawnVertex = locked->vertices;
                                curLitVertex = locked->litVertices;
                                for (oneVertexIndex = 0; oneVertexIndex < locked->numVertices; oneVertexIndex++) {
                                    theDrawnVertex->colour = curLitVertex->colour;
                                    if (splashFieldKind) {
                                        switch ((u32)splashFieldKind) {
                                        case 1:
                                            placeXNow = *(int *)theDrawnVertex;
                                            placeY = theDrawnVertex->y;
                                            placeZValue = *(float *)&theDrawnVertex->z / 4.0f;
                                            MultiplyMatrix(ownPartMatrix, (int)axisSwapMatrix, (int)curViewMatrix);
                                            TransformPoint((int)curViewMatrix, (int)&placeXNow, (int)&theViewX);
                                            if (flags & 4) {
                                                vertexHeight = viewYHere;
                                            } else {
                                                *(int *)&vertexHeight = thisViewZ;
                                            }
                                            if (!lineIsSetUsed) {
                                                lineIsSetUsed = 1;
                                                if ((float)nearHeightWord > vertexHeight) {
                                                    tintBaseLine = baseLineHeld;
                                                } else {
                                                    tintBaseLine = (vertexHeight - (float)nearHeightWord) * nearSlopeHeld + baseLineHeld;
                                                }
                                            }
                                            if ((float)theFarHeight > vertexHeight) {
                                                *(int *)&waterLine = lowestLine;
                                            } else {
                                                waterLine = (vertexHeight - (float)theFarHeight) * farSlopeHeld + tintBaseLine;
                                            }
                                            waterLine = (float)tableScale * waterLine / (float)abs(heightScale) + (float)(heightScale + tableScale) * myScaleShare;
                                            break;
                                        case 2:
                                            placeXNow = *(int *)theDrawnVertex;
                                            placeY = theDrawnVertex->y;
                                            placeZValue = *(float *)&theDrawnVertex->z / 4.0f;
                                            MultiplyMatrix(ownPartMatrix, (int)axisSwapMatrix, (int)curViewMatrix);
                                            TransformPoint((int)curViewMatrix, (int)&placeXNow, (int)&theViewX);
                                            if (flags & 4) {
                                                vertexHeight = viewYHere;
                                            } else {
                                                *(int *)&vertexHeight = thisViewZ;
                                            }
                                            if (!lineIsSetUsed) {
                                                lineIsSetUsed = 1;
                                                if (vertexHeight < 140.0f) {
                                                    lowestLine = 0x3fea233a;
                                                    *(int *)&waterLine = lowestLine;
                                                } else {
                                                    waterLine = (vertexHeight - 140.0f) * 0.0122589f + 1.8292f;
                                                }
                                                tintWaterLine = waterLine;
                                            }
                                            waterLine = tintWaterLine - 0.2786f;
                                            break;
                                        case 3:
                                            placeXNow = *(int *)theDrawnVertex;
                                            placeY = theDrawnVertex->y;
                                            placeZValue = *(float *)&theDrawnVertex->z / 4.0f;
                                            MultiplyMatrix(ownPartMatrix, (int)axisSwapMatrix, (int)curViewMatrix);
                                            TransformPoint((int)curViewMatrix, (int)&placeXNow, (int)&theViewX);
                                            if (flags & 4) {
                                                vertexHeight = viewYHere;
                                            } else {
                                                *(int *)&vertexHeight = thisViewZ;
                                            }
                                            if (!lineIsSetUsed) {
                                                lineIsSetUsed = 1;
                                                if (vertexHeight > -165.0f) {
                                                    tintBaseLine = 70.0f;
                                                } else {
                                                    tintBaseLine = (vertexHeight + 286.0f) * 0.84f + -60.0f;
                                                }
                                            }
                                            waterLine = tintBaseLine * 0.11f + -32.0f;
                                            waterLine = 7.0f * waterLine / (float)abs(heightScale);
                                            break;
                                        case 4:
                                            placeXNow = *(int *)theDrawnVertex;
                                            placeY = theDrawnVertex->y;
                                            placeZValue = *(float *)&theDrawnVertex->z / 4.0f;
                                            MultiplyMatrix(ownPartMatrix, (int)axisSwapMatrix, (int)curViewMatrix);
                                            TransformPoint((int)curViewMatrix, (int)&placeXNow, (int)&theViewX);
                                            if (flags & 4) {
                                                vertexHeight = viewYHere;
                                            } else {
                                                *(int *)&vertexHeight = thisViewZ;
                                            }
                                            if (!lineIsSetUsed) {
                                                lineIsSetUsed = 1;
                                                if (viewYHere > -1350.0f) {
                                                    curIsFarOff = 1;
                                                }
                                                if (vertexHeight < 0.0f) {
                                                    if (vertexHeight <= -229.0f) {
                                                        tintBaseLine = 33.0f;
                                                    } else {
                                                        tintBaseLine = (vertexHeight + 229.0f) * -1.121f + 33.0f;
                                                    }
                                                } else {
                                                    tintBaseLine = vertexHeight * -1.11f;
                                                }
                                            }
                                            waterLine = 200.0f + tintBaseLine;
                                            if (heightScale != 1 && !curIsFarOff) {
                                                waterLine = 1000.0f;
                                            }
                                            break;
                                        case 5:
                                            placeXNow = *(int *)theDrawnVertex;
                                            placeY = theDrawnVertex->y;
                                            placeZValue = *(float *)&theDrawnVertex->z / 4.0f;
                                            MultiplyMatrix(ownPartMatrix, (int)axisSwapMatrix, (int)curViewMatrix);
                                            TransformPoint((int)curViewMatrix, (int)&placeXNow, (int)&theViewX);
                                            if (flags & 4) {
                                                vertexHeight = viewYHere;
                                            } else {
                                                *(int *)&vertexHeight = thisViewZ;
                                            }
                                            waterLine = 9.55f;
                                            waterLine = 16.0f * waterLine / (float)abs(heightScale);
                                            break;
                                        case 6:
                                            placeXNow = *(int *)theDrawnVertex;
                                            placeY = theDrawnVertex->y / 4.0f;
                                            placeZValue = *(float *)&theDrawnVertex->z / 4.0f;
                                            MultiplyMatrix(ownPartMatrix, (int)axisSwapMatrix, (int)curViewMatrix);
                                            TransformPoint((int)curViewMatrix, (int)&placeXNow, (int)&theViewX);
                                            *(int *)&vertexHeight = thisViewZ;
                                            waterLine = -543.0f;
                                            heightScale = 1;
                                            blue += 30;
                                        }
                                        if (-vertexHeight < (float)heightScale * waterLine && !curIsFarOff) {
                                            AddToPackedColour(red << 16, green * 256, blue, (int *)((int)curLitVertex + 20), (int *)((int)theDrawnVertex + 16));
                                        }
                                    }
                                    theDrawnVertex++;
                                    curLitVertex++;
                                }
                                UnlockVertexBuffer(part, ownPolygonSet, oneGraphics);
                            }
                        }
                    }
                    *(&boneModel) += 8;
                }
            }
            *(&bonePlace) += 28;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Lights one part of a field model from its first colours, if it was not tinted.
 * HOW: ForEachSkeletonPart calls it for every polygon set; it hands the call on with the values
 *      the other way round.
 * Entry: the lights, the polygon set.
 * Exit: nothing. */
/* @implements 0x0064BE34 ff7 LightUntintedModelPart */
void LightUntintedModelPart(ModelLights *lightsArg, int polygonSet)
{
    ModelLights *lights;

    lights = lightsArg;
    LightUntintedPolygonSet((DrawnPolygonSet *)polygonSet, lights);
}

/* WHAT IT DOES: Lights those parts of a polygon set whose drawn colour is still the first one,
 *      and mixes in the fog.
 * HOW: Flag 1 of the lights stands for light and flag 2 for fog. For light only the first
 *      vertex of each part is compared; when its colour was changed the whole part is left as
 *      it is. Flag 8 keeps the light from falling below the even light, and flag 4 multiplies
 *      it with a tint. The fog is mixed in by one of a list of routines.
 * Entry: the polygon set, the lights.
 * Exit: nothing; the drawn colours are changed. */
/* @implements 0x0064BE52 ff7 LightUntintedPolygonSet */
void LightUntintedPolygonSet(DrawnPolygonSet *polygonSet, ModelLights *lights)
{
    int fogTintLowStore[4];
    int fogTintHigh[4];
    int myLitFogLeft;
    ScreenVertex *bothDrawn;
    LitVertex *litFogSource;
    int fogCount;
    ScreenVertex *fogDrawn;
    LitVertex *ownFogSource;
    int tint_floats_b[4];
    int tintHighNow[4];
    int verticesLeft;
    ScreenVertex *drawn;
    LitVertex *source;
    int lightAndFog;
    int thePart;
    ScreenVertex *curFogTarget;
    int myFogRoutine;
    LockedVertices *locked;
    GraphicsState *graphics_held;

    if (polygonSet && lights) {
        graphics_held = GetGraphicsState();
        lightAndFog = lights->flags & 3;
        switch (lightAndFog) {
        case 0:
            break;
        case 1:
            for (thePart = 0; thePart < *(int *)((char *)polygonSet + 16); thePart++) {
                locked = LockVertexBuffer(thePart, polygonSet, graphics_held);
                if (locked) {
                    source = locked->litVertices;
                    if (source && (drawn = locked->vertices, drawn->colour == source->colour)) {
                        if (lights->flags & 8) {
                            if (lights->flags & 4) {
                                ColourToFloats(lights->tintColour, (FloatColour *)tintHighNow);
                                ScaleColourToUnit((FloatColour *)tintHighNow);
                                for (verticesLeft = locked->numVertices; verticesLeft > 0; verticesLeft--) {
                                    LightColouredVertexAboveAmbient(lights->tintColour, (int)tintHighNow, (int)lights + 248, source->normal, (int)source + 4, (int)source + 20, (int)drawn + 16);
                                    drawn++;
                                    source++;
                                }
                            } else {
                                for (verticesLeft = locked->numVertices; verticesLeft > 0; verticesLeft--) {
                                    LightVertexAboveAmbient((int)lights + 248, source->normal, (int)source + 4, (int)source + 20, (int)drawn + 16);
                                    drawn++;
                                    source++;
                                }
                            }
                        } else if (lights->flags & 4) {
                            ColourToFloats(lights->tintColour, (FloatColour *)tint_floats_b);
                            ScaleColourToUnit((FloatColour *)tint_floats_b);
                            for (verticesLeft = locked->numVertices; verticesLeft > 0; verticesLeft--) {
                                LightColouredVertex(lights->tintColour, (int)tint_floats_b, (int)lights + 248, source->normal, (int)source + 4, (int)source + 20, (int)drawn + 16);
                                drawn++;
                                source++;
                            }
                        } else {
                            for (verticesLeft = locked->numVertices; verticesLeft > 0; verticesLeft--) {
                                LightVertex((int)lights + 248, source->normal, (int)source + 4, (int)source + 20, (int)drawn + 16);
                                drawn++;
                                source++;
                            }
                        }
                    }
                    UnlockVertexBuffer(thePart, polygonSet, graphics_held);
                }
            }
            break;
        case 2:
            UpdateFogColour((int)lights);
            myFogRoutine = fieldFogRoutines[lights->fogKind];
            for (thePart = 0; thePart < *(int *)((char *)polygonSet + 16); thePart++) {
                locked = LockVertexBuffer(thePart, polygonSet, graphics_held);
                if (locked) {
                    ownFogSource = locked->litVertices;
                    if (ownFogSource) {
                        fogDrawn = locked->vertices;
                        for (fogCount = locked->numVertices; fogCount > 0; fogCount--) {
                            curFogTarget = fogDrawn;
                            ((int (*)(int, int))myFogRoutine)((int)curFogTarget, (int)lights);
                            fogDrawn++;
                            ownFogSource++;
                        }
                    }
                    UnlockVertexBuffer(thePart, polygonSet, graphics_held);
                }
            }
            break;
        case 3:
            UpdateFogColour((int)lights);
            myFogRoutine = fieldFogRoutines[lights->fogKind];
            for (thePart = 0; thePart < *(int *)((char *)polygonSet + 16); thePart++) {
                locked = LockVertexBuffer(thePart, polygonSet, graphics_held);
                if (locked) {
                    litFogSource = locked->litVertices;
                    if (litFogSource && (bothDrawn = locked->vertices, bothDrawn->colour == litFogSource->colour)) {
                        if (lights->flags & 8) {
                            if (lights->flags & 4) {
                                ColourToFloats(lights->tintColour, (FloatColour *)fogTintHigh);
                                ScaleColourToUnit((FloatColour *)fogTintHigh);
                                for (myLitFogLeft = locked->numVertices; myLitFogLeft > 0; myLitFogLeft--) {
                                    LightColouredVertexAboveAmbient(lights->tintColour, (int)fogTintHigh, (int)lights + 248, litFogSource->normal, (int)litFogSource + 4, (int)litFogSource + 20, (int)bothDrawn + 16);
                                    curFogTarget = bothDrawn;
                                    ((int (*)(int, int))myFogRoutine)((int)curFogTarget, (int)lights);
                                    bothDrawn++;
                                    litFogSource++;
                                }
                            } else {
                                for (myLitFogLeft = locked->numVertices; myLitFogLeft > 0; myLitFogLeft--) {
                                    LightVertexAboveAmbient((int)lights + 248, litFogSource->normal, (int)litFogSource + 4, (int)litFogSource + 20, (int)bothDrawn + 16);
                                    curFogTarget = bothDrawn;
                                    ((int (*)(int, int))myFogRoutine)((int)curFogTarget, (int)lights);
                                    bothDrawn++;
                                    litFogSource++;
                                }
                            }
                        } else if (lights->flags & 4) {
                            ColourToFloats(lights->tintColour, (FloatColour *)fogTintLowStore);
                            ScaleColourToUnit((FloatColour *)fogTintLowStore);
                            for (myLitFogLeft = locked->numVertices; myLitFogLeft > 0; myLitFogLeft--) {
                                LightColouredVertex(lights->tintColour, (int)fogTintLowStore, (int)lights + 248, litFogSource->normal, (int)litFogSource + 4, (int)litFogSource + 20, (int)bothDrawn + 16);
                                curFogTarget = bothDrawn;
                                ((int (*)(int, int))myFogRoutine)((int)curFogTarget, (int)lights);
                                bothDrawn++;
                                litFogSource++;
                            }
                        } else {
                            for (myLitFogLeft = locked->numVertices; myLitFogLeft > 0; myLitFogLeft--) {
                                LightVertex((int)lights + 248, litFogSource->normal, (int)litFogSource + 4, (int)litFogSource + 20, (int)bothDrawn + 16);
                                curFogTarget = bothDrawn;
                                ((int (*)(int, int))myFogRoutine)((int)curFogTarget, (int)lights);
                                bothDrawn++;
                                litFogSource++;
                            }
                        }
                    }
                    UnlockVertexBuffer(thePart, polygonSet, graphics_held);
                }
            }
        }
    }
}

/* WHAT IT DOES: Lights one part of a field model from the colours that are drawn now.
 * HOW: ForEachSkeletonPart calls it for every polygon set; it hands the call on with the values
 *      the other way round.
 * Entry: the lights, the polygon set.
 * Exit: nothing. */
/* @implements 0x0064C517 ff7 LightTintedModelPart */
void LightTintedModelPart(ModelLights *lightsArg, int polygonSet)
{
    ModelLights *lights;

    lights = lightsArg;
    LightTintedPolygonSet((DrawnPolygonSet *)polygonSet, lights);
}

/* WHAT IT DOES: Lights a polygon set from the colours it is drawn with now, such as an effect
 *      has left them, and mixes in the fog.
 * HOW: Works like LightUntintedPolygonSet but takes the drawn colour of every vertex, and not
 *      the one from before lighting, as the colour that the light falls on.
 * Entry: the polygon set, the lights.
 * Exit: nothing; the drawn colours are changed. */
/* @implements 0x0064C535 ff7 LightTintedPolygonSet */
void LightTintedPolygonSet(DrawnPolygonSet *polygonSet, ModelLights *lights)
{
    int fogColourDNow;
    int thisFogFloatsD[4];
    int oneFogColourC;
    int theFogFloatsC[4];
    int fogTintLowStore[4];
    int foggedColourB;
    int myFoggedFloatsB[4];
    int theFogColourA;
    int fogFloatsAUsed[4];
    int fogTintHigh[4];
    int myLitFogLeft;
    ScreenVertex *bothDrawn;
    LitVertex *litFogSource;
    int fogCount;
    ScreenVertex *fogDrawn;
    LitVertex *ownFogSource;
    int ownColourD;
    int floats_d_here[4];
    int colourC;
    int floatsC[4];
    int tintLow[4];
    int ownColourB;
    int limitedFloatsRoom[4];
    int colourA;
    int floatsA[4];
    int thisTintHigh[4];
    int thisVerticesLeft;
    ScreenVertex *theDrawnVertex;
    LitVertex *source;
    int lightAndFog;
    int thePart;
    ScreenVertex *curFogTarget;
    int myFogRoutine;
    LockedVertices *locked;
    GraphicsState *graphics_held;

    if (polygonSet && lights) {
        graphics_held = GetGraphicsState();
        lightAndFog = lights->flags & 3;
        switch (lightAndFog) {
        case 0:
            break;
        case 1:
            for (thePart = 0; thePart < *(int *)((char *)polygonSet + 16); thePart++) {
                locked = LockVertexBuffer(thePart, polygonSet, graphics_held);
                if (locked) {
                    source = locked->litVertices;
                    if (source) {
                        theDrawnVertex = locked->vertices;
                        if (lights->flags & 8) {
                            if (lights->flags & 4) {
                                ColourToFloats(lights->tintColour, (FloatColour *)thisTintHigh);
                                ScaleColourToUnit((FloatColour *)thisTintHigh);
                                for (thisVerticesLeft = locked->numVertices; thisVerticesLeft > 0; thisVerticesLeft--) {
                                    colourA = theDrawnVertex->colour;
                                    ColourToFloats(colourA, (FloatColour *)floatsA);
                                    LightColouredVertexAboveAmbient(lights->tintColour, (int)thisTintHigh, (int)lights + 248, source->normal, (int)floatsA, (int)&colourA, (int)theDrawnVertex + 16);
                                    theDrawnVertex++;
                                    source++;
                                }
                            } else {
                                for (thisVerticesLeft = locked->numVertices; thisVerticesLeft > 0; thisVerticesLeft--) {
                                    ownColourB = theDrawnVertex->colour;
                                    ColourToFloats(ownColourB, (FloatColour *)limitedFloatsRoom);
                                    LightVertexAboveAmbient((int)lights + 248, source->normal, (int)limitedFloatsRoom, (int)&ownColourB, (int)theDrawnVertex + 16);
                                    theDrawnVertex++;
                                    source++;
                                }
                            }
                        } else if (lights->flags & 4) {
                            ColourToFloats(lights->tintColour, (FloatColour *)tintLow);
                            ScaleColourToUnit((FloatColour *)tintLow);
                            for (thisVerticesLeft = locked->numVertices; thisVerticesLeft > 0; thisVerticesLeft--) {
                                colourC = theDrawnVertex->colour;
                                ColourToFloats(colourC, (FloatColour *)floatsC);
                                LightColouredVertex(lights->tintColour, (int)tintLow, (int)lights + 248, source->normal, (int)floatsC, (int)&colourC, (int)theDrawnVertex + 16);
                                theDrawnVertex++;
                                source++;
                            }
                        } else {
                            for (thisVerticesLeft = locked->numVertices; thisVerticesLeft > 0; thisVerticesLeft--) {
                                ownColourD = theDrawnVertex->colour;
                                ColourToFloats(ownColourD, (FloatColour *)floats_d_here);
                                LightVertex((int)lights + 248, source->normal, (int)floats_d_here, (int)&ownColourD, (int)theDrawnVertex + 16);
                                theDrawnVertex++;
                                source++;
                            }
                        }
                    }
                    UnlockVertexBuffer(thePart, polygonSet, graphics_held);
                }
            }
            break;
        case 2:
            UpdateFogColour((int)lights);
            myFogRoutine = fieldFogRoutines[lights->fogKind];
            for (thePart = 0; thePart < *(int *)((char *)polygonSet + 16); thePart++) {
                locked = LockVertexBuffer(thePart, polygonSet, graphics_held);
                if (locked) {
                    ownFogSource = locked->litVertices;
                    if (ownFogSource) {
                        fogDrawn = locked->vertices;
                        for (fogCount = locked->numVertices; fogCount > 0; fogCount--) {
                            curFogTarget = fogDrawn;
                            ((int (*)(int, int))myFogRoutine)((int)curFogTarget, (int)lights);
                            fogDrawn++;
                            ownFogSource++;
                        }
                    }
                    UnlockVertexBuffer(thePart, polygonSet, graphics_held);
                }
            }
            break;
        case 3:
            UpdateFogColour((int)lights);
            myFogRoutine = fieldFogRoutines[lights->fogKind];
            for (thePart = 0; thePart < *(int *)((char *)polygonSet + 16); thePart++) {
                locked = LockVertexBuffer(thePart, polygonSet, graphics_held);
                if (locked) {
                    litFogSource = locked->litVertices;
                    if (litFogSource) {
                        bothDrawn = locked->vertices;
                        if (lights->flags & 8) {
                            if (lights->flags & 4) {
                                ColourToFloats(lights->tintColour, (FloatColour *)fogTintHigh);
                                ScaleColourToUnit((FloatColour *)fogTintHigh);
                                for (myLitFogLeft = locked->numVertices; myLitFogLeft > 0; myLitFogLeft--) {
                                    theFogColourA = bothDrawn->colour;
                                    ColourToFloats(theFogColourA, (FloatColour *)fogFloatsAUsed);
                                    LightColouredVertexAboveAmbient(lights->tintColour, (int)fogTintHigh, (int)lights + 248, litFogSource->normal, (int)fogFloatsAUsed, (int)&theFogColourA, (int)bothDrawn + 16);
                                    curFogTarget = bothDrawn;
                                    ((int (*)(int, int))myFogRoutine)((int)curFogTarget, (int)lights);
                                    bothDrawn++;
                                    litFogSource++;
                                }
                            } else {
                                for (myLitFogLeft = locked->numVertices; myLitFogLeft > 0; myLitFogLeft--) {
                                    foggedColourB = bothDrawn->colour;
                                    ColourToFloats(foggedColourB, (FloatColour *)myFoggedFloatsB);
                                    LightVertexAboveAmbient((int)lights + 248, litFogSource->normal, (int)myFoggedFloatsB, (int)&foggedColourB, (int)bothDrawn + 16);
                                    curFogTarget = bothDrawn;
                                    ((int (*)(int, int))myFogRoutine)((int)curFogTarget, (int)lights);
                                    bothDrawn++;
                                    litFogSource++;
                                }
                            }
                        } else if (lights->flags & 4) {
                            ColourToFloats(lights->tintColour, (FloatColour *)fogTintLowStore);
                            ScaleColourToUnit((FloatColour *)fogTintLowStore);
                            for (myLitFogLeft = locked->numVertices; myLitFogLeft > 0; myLitFogLeft--) {
                                oneFogColourC = bothDrawn->colour;
                                ColourToFloats(oneFogColourC, (FloatColour *)theFogFloatsC);
                                LightColouredVertex(lights->tintColour, (int)fogTintLowStore, (int)lights + 248, litFogSource->normal, (int)theFogFloatsC, (int)&oneFogColourC, (int)bothDrawn + 16);
                                curFogTarget = bothDrawn;
                                ((int (*)(int, int))myFogRoutine)((int)curFogTarget, (int)lights);
                                bothDrawn++;
                                litFogSource++;
                            }
                        } else {
                            for (myLitFogLeft = locked->numVertices; myLitFogLeft > 0; myLitFogLeft--) {
                                fogColourDNow = bothDrawn->colour;
                                ColourToFloats(fogColourDNow, (FloatColour *)thisFogFloatsD);
                                LightVertex((int)lights + 248, litFogSource->normal, (int)thisFogFloatsD, (int)&fogColourDNow, (int)bothDrawn + 16);
                                curFogTarget = bothDrawn;
                                ((int (*)(int, int))myFogRoutine)((int)curFogTarget, (int)lights);
                                bothDrawn++;
                                litFogSource++;
                            }
                        }
                    }
                    UnlockVertexBuffer(thePart, polygonSet, graphics_held);
                }
            }
        }
    }
}

/* WHAT IT DOES: Loads the four face pictures of a character.
 * HOW: A picture without a name is left out. When one that has a name cannot be loaded, the
 *      ones before it are freed again.
 * Entry: the names of the pictures, the model of the field.
 * Exit: 1, or 0 when the character has no pictures or one is missing. */
/* @implements 0x0064CDB6 ff7 LoadModelEyeTextures */
int LoadModelEyeTextures(EyeTextureNames *names, FieldModelSlot *model)
{
    int myOptions[9];
    int pictureFolder;
    int notUsed[7];
    int fromArchive;
    int theArchiveKind;
    int theArchiveValue;
    int unused[9];
    GraphicsState *oneGraphics;

    oneGraphics = GetGraphicsState();
    InitLoadOptions((GraphicsLoadOptions *)myOptions);
    pictureFolder = (int)eyeTexturePath;
    if (fieldUsesArchives) {
        fromArchive = 1;
        theArchiveKind = 1;
        theArchiveValue = 0;
    }
    model->firstEyeOpenPicture = 0;
    model->firstEyeShutPicture = 0;
    model->secondEyeOpenPicture = 0;
    model->secondEyeShutPicture = 0;
    if (names->hasPictures) {
        if (names->firstEyeOpenName) {
            model->firstEyeOpenPicture = LoadTexturedRenderState(0, 0, names->firstEyeOpenName, (GraphicsLoadOptions *)myOptions, oneGraphics);
        } else {
            model->firstEyeOpenPicture = 0;
        }
        if (model->firstEyeOpenPicture || !names->firstEyeOpenName) {
            if (names->firstEyeShutName) {
                model->firstEyeShutPicture = LoadTexturedRenderState(0, 0, names->firstEyeShutName, (GraphicsLoadOptions *)myOptions, oneGraphics);
            } else {
                model->firstEyeShutPicture = 0;
            }
            if (model->firstEyeShutPicture || !names->firstEyeShutName) {
                if (names->secondEyeOpenName) {
                    model->secondEyeOpenPicture = LoadTexturedRenderState(0, 0, names->secondEyeOpenName, (GraphicsLoadOptions *)myOptions, oneGraphics);
                } else {
                    model->secondEyeOpenPicture = 0;
                }
                if (model->secondEyeOpenPicture || !names->secondEyeOpenName) {
                    if (names->secondEyeShutName) {
                        model->secondEyeShutPicture = LoadTexturedRenderState(0, 0, names->secondEyeShutName, (GraphicsLoadOptions *)myOptions, oneGraphics);
                    } else {
                        model->secondEyeShutPicture = 0;
                    }
                    if (model->secondEyeShutPicture || !names->secondEyeShutName) {
                        return 1;
                    }
                    FreeTexturedRenderState(model->secondEyeOpenPicture);
                }
                FreeTexturedRenderState(model->firstEyeShutPicture);
            }
            FreeTexturedRenderState(model->firstEyeOpenPicture);
        }
    }
    return 0;
}

/* WHAT IT DOES: Frees the face pictures of a model.
 * HOW: Frees those that were loaded, then gives the head its own render states again.
 * Entry: the model of the field.
 * Exit: nothing. */
/* @implements 0x0064CFC6 ff7 FreeModelEyeTextures */
void FreeModelEyeTextures(EyeTextureModel *model)
{
    if (model->firstEyeOpenPicture) {
        FreeTexturedRenderState(model->firstEyeOpenPicture);
        model->firstEyeOpenPicture = 0;
    }
    if (model->firstEyeShutPicture) {
        FreeTexturedRenderState(model->firstEyeShutPicture);
        model->firstEyeShutPicture = 0;
    }
    if (model->secondEyeOpenPicture) {
        FreeTexturedRenderState(model->secondEyeOpenPicture);
        model->secondEyeOpenPicture = 0;
    }
    if (model->secondEyeShutPicture) {
        FreeTexturedRenderState(model->secondEyeShutPicture);
        model->secondEyeShutPicture = 0;
    }
    RestoreModelFace(model);
}

/* WHAT IT DOES: Gives the head of a field model its own pictures again.
 * HOW: Looks for the bone with the name head and resets the render states of its polygon set.
 * Entry: the model of the field.
 * Exit: nothing. */
/* @implements 0x0064D083 ff7 RestoreModelFace */
void RestoreModelFace(EyeTextureModel *model)
{
    int boneIndex;
    FaceBone *bone;
    PolygonSetStates *headSet;
    FaceSkeleton *curSkeleton;
    FaceScene *thisScene;

    thisScene = model->scene;
    if (thisScene) {
        curSkeleton = thisScene->skeleton;
        if (curSkeleton) {
            boneIndex = 0;
            bone = thisScene->skeleton->bones;
            while (boneIndex < curSkeleton->boneCount && _strcmpi(bone->name, (int)"head")) {
                boneIndex++;
                bone++;
            }
            if (boneIndex == curSkeleton->boneCount) {
                return;
            }
            headSet = bone->models->holder->polygonSet;
            ResetPartRenderStates(headSet);
            headSet->useStateList = 0;
        }
    }
}
