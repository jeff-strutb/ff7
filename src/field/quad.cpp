#include "game.h"

/* WHAT IT DOES: Prepares the rain of the fields.
 * HOW: Spreads the 64 drops over the frames of a fall and over the table of random numbers, so
 *      that they do not fall together. The lines are drawn with blend mode 0.
 * Entry: the graphics, a record for the load options.
 * Exit: nothing; the drawing list of the rain is made. */
/* @implements 0x00644730 ff7 InitFieldRain */
void InitFieldRain(GraphicsState *graphics, GraphicsLoadOptions *options)
{
    int drop;
    int blendMode;

    for (drop = 0; drop < 64; drop++) {
        fieldRainDrops[drop].isFalling = 0;
        fieldRainDrops[drop].randomPlace = drop * 4;
        fieldRainDrops[drop].framesLeft = drop % 8;
    }
    fieldRainReady = 1;
    fieldRainRed = 32;
    fieldRainGreen = 32;
    fieldRainBlue = 32;
    isRainDrawn = 0;
    blendMode = 0;
    InitBlendLoadOptions(blendMode, options);
    fieldRainSprite = (int)CreateSprite(1, 8, options, 0, (SoftwareRenderer *)graphics->spriteKit);
}

/* WHAT IT DOES: Gives back the drawing list of the rain.
 * HOW: Does so only when there is one, and forgets it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006447F3 ff7 FreeFieldRain */
void FreeFieldRain(void)
{
    if (fieldRainSprite) {
        FreeSprite((DrawingList *)fieldRainSprite);
        fieldRainSprite = 0;
    }
}

/* WHAT IT DOES: Adds the line of one rain drop to the drawing list.
 * HOW: Makes a thin quad that is one pixel wide on the screen, half see-through and grey, at
 *      depth 0.01. The first and the third corner lie at the first end of the line, the other
 *      two at the second end.
 * Entry: the line, with its drawing list and both ends in field pixels.
 * Exit: nothing; the rain is marked as having something to draw. */
/* @implements 0x00644819 ff7 AddFieldRainLine */
void AddFieldRainLine(FieldRainLine *line)
{
    ScreenVertex *endRight;
    ScreenVertex *startRight;
    ScreenVertex *endLeft;
    ScreenVertex *cornerA;

    if (ReserveSpritePrimitives(1, line->drawingList)) {
        cornerA = line->drawingList->currentVertices;
        cornerA->x = (float)(line->startX * fieldPixelScale);
        cornerA->y = (float)(line->startY * fieldPixelScale);
        cornerA->z = 0x3c23d70a;
        cornerA->colour = -0x7fbfbfc0;
        endLeft = line->drawingList->currentVertices + 1;
        endLeft->x = (float)(line->endX * fieldPixelScale);
        endLeft->y = (float)(line->endY * fieldPixelScale);
        endLeft->z = 0x3c23d70a;
        endLeft->colour = -0x7fbfbfc0;
        startRight = line->drawingList->currentVertices + 2;
        startRight->x = (float)(line->startX * fieldPixelScale + 1);
        startRight->y = (float)(line->startY * fieldPixelScale);
        startRight->z = 0x3c23d70a;
        startRight->colour = -0x7fbfbfc0;
        endRight = line->drawingList->currentVertices + 3;
        endRight->x = (float)(line->endX * fieldPixelScale + 1);
        endRight->y = (float)(line->endY * fieldPixelScale);
        endRight->z = 0x3c23d70a;
        endRight->colour = -0x7fbfbfc0;
        isRainDrawn = 1;
    }
}

/* WHAT IT DOES: Makes the lines of the rain for this frame.
 * HOW: Turns both ends of every falling drop into places on the screen, adds the shake of the
 *      screen and hands the line on. The middle of the projection is set to the field's own
 *      middle for this and put back at the end.
 * Entry: matrix of the camera.
 * Exit: nothing. */
/* @implements 0x0064499C ff7 BuildFieldRain */
void BuildFieldRain(PsxTurnMatrix *cameraMatrix)
{
    int flagBits;
    s16 screenPlace[4];
    int dropIndex;
    int depthCue;

    PsxPushMatrix();
    PsxSetRotMatrix(cameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)cameraMatrix);
    PsxSetGeomOffset(fieldOriginX, fieldOriginY);
    for (dropIndex = 0; dropIndex < 64; dropIndex++) {
        if (fieldRainDrops[dropIndex].isFalling == 1) {
            PsxRotTransPers((EffectScratchVector *)(dropIndex * 24 + (int)&fieldRainDrops[0].topX), (EffectScratchVector *)screenPlace, &depthCue, &flagBits);
            rainLineStartX = screenPlace[0] * fieldPixelScale + screenShiftX * fieldPixelScale + projectionCentreX - fieldOriginX;
            rainLineStartY = screenPlace[1] * fieldPixelScale + screenShiftY * fieldPixelScale + projectionCentreY - fieldOriginY;
            PsxRotTransPers((EffectScratchVector *)(dropIndex * 24 + (int)&fieldRainDrops[0].bottomX), (EffectScratchVector *)screenPlace, &depthCue, &flagBits);
            rainLineEndX = screenPlace[0] * fieldPixelScale + screenShiftX * fieldPixelScale + projectionCentreX - fieldOriginX;
            rainLineEndY = screenPlace[1] * fieldPixelScale + screenShiftY * fieldPixelScale + projectionCentreY - fieldOriginY;
            isRainDrawn = 1;
            AddFieldRainLine((FieldRainLine *)&fieldRainSprite);
        }
    }
    PsxPopMatrix();
    PsxSetGeomOffset(projectionCentreX, projectionCentreY);
}

/* WHAT IT DOES: Draws the lines of the rain.
 * HOW: Does so only when a line was added in this frame.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00644B40 ff7 DrawFieldRain */
void DrawFieldRain(void)
{
    if (isRainDrawn) {
        DrawSpriteBlocks((DrawingList *)fieldRainSprite, GetGraphicsState());
    }
}

/* WHAT IT DOES: Empties the drawing list of the rain for the next frame.
 * HOW: Does so only when something was added, and clears that mark.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00644B62 ff7 ResetFieldRain */
void ResetFieldRain(void)
{
    if (isRainDrawn) {
        isRainDrawn = 0;
        ForgetSpriteBlocks((DrawingList *)fieldRainSprite);
        ResetSprite((DrawingList *)fieldRainSprite);
    }
}

/* WHAT IT DOES: Lets the rain grow or fade and moves the drops.
 * HOW: The strength moves by 1 each frame up to 255 while it rains, else down to 0. A quarter
 *      of it is the number of drops that fall. A drop falls for seven frames, 128 a frame, and
 *      then starts anew at a random place around the player, up to 1536 away on each side. Its
 *      line is 256 long, and at the end of the fall its lower end is 640 below the player's
 *      feet. A drop that is not needed waits one frame and is asked again.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00644B97 ff7 UpdateFieldRain */
void UpdateFieldRain(void)
{
    int drop;

    if (!(rainSetting & 0x80)) {
        if (rainAmount) {
            rainAmount--;
        }
    } else if (rainAmount != 255) {
        rainAmount++;
    }
    for (drop = 0; drop < 64; drop++) {
        if (!fieldRainDrops[drop].framesLeft) {
            if (drop < rainAmount >> 2) {
                fieldRainDrops[drop].isFalling = 1;
                fieldRainDrops[drop].randomPlace++;
                fieldRainDrops[drop].framesLeft = 7;
                fieldRainDrops[drop].bottomX = (fieldModelStates[playerModelSlot].x >> 12) + (s16)(fieldRandomTable[*(u8 *)((char *)fieldRainDrops + drop * 24 + 18)] * 12) + (-0x600);
                fieldRainDrops[drop].bottomY = (fieldModelStates[playerModelSlot].y >> 12) + (s16)(fieldRandomTable[(u8)(fieldRainDrops[drop].randomPlace * 3)] * 12) + (-0x600);
                fieldRainDrops[drop].topX = fieldRainDrops[drop].bottomX;
                fieldRainDrops[drop].topY = fieldRainDrops[drop].bottomY;
                fieldRainDrops[drop].groundHeight = (fieldModelStates[playerModelSlot].z >> 12) - 768;
            } else {
                fieldRainDrops[drop].framesLeft = 1;
                fieldRainDrops[drop].isFalling = 0;
            }
        }
        fieldRainDrops[drop].bottomZ = fieldRainDrops[drop].groundHeight + (fieldRainDrops[drop].framesLeft & 7) * 128;
        fieldRainDrops[drop].topZ = fieldRainDrops[drop].groundHeight + (fieldRainDrops[drop].framesLeft & 7) * 128 + 256;
        fieldRainDrops[drop].framesLeft--;
    }
}

/* WHAT IT DOES: Model effect that stands a model in water: tints what is below the water line
 *      and draws a splash wherever a limb goes through the surface.
 * HOW: Mode 0 only stores the values in the model's effect state. Mode 1 tints the model and
 *      then goes through its bones, but only while it does not play animation 0. For each bone
 *      that carries a part both ends are worked out in view space and on the screen. The height
 *      of the water line depends on the kind of field, 1 to 5, and is worked out with fixed
 *      numbers for each kind from the place of the bone in view space; the base of it is taken
 *      from the first bone only. Kind 6 has no case, so it goes on with whatever line is left.
 *      When the line lies between the ends of the bone, a square splash is put at the crossing:
 *      48 wide, or 20 for kind 2, never under 16, and half as wide when the screen is not in
 *      its full size. For kind 2 the square hangs below the crossing at depth 0, else it is
 *      centred on it. The four drawing lists of splashes are used in turn. A counter of three
 *      frames moves the step of the splash on, 0 to 3. Kind 4 draws no splash when the first
 *      bone is past a fixed height in the view.
 * Entry: the model's scene, the values of the effect: mode, model, scale, three colours and
 *        flags.
 * Exit: always 0. */
/* @implements 0x00644E00 ff7 RunModelSplash */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int RunModelSplash(ModelScene *scene, ModelEffectBytes *values)
{
    ScreenVertex *rightBottomKept;
    ScreenVertex *ownCornerRightTop;
    ScreenVertex *theLeftBottom;
    ScreenVertex *myLeftTop;
    ScreenVertex *hangRightBottomUsed;
    ScreenVertex *thisHangRightTop;
    ScreenVertex *hangLeftBottom;
    ScreenVertex *hangLeftTop;
    float theCrossDepth;
    s16 splashPointStore[2];
    int oneSpare;
    float crossingNow;
    float thisSplashSize;
    s16 theHalfSize;
    int myLocalX;
    int pointY;
    float localZ;
    float endScreenXValue;
    float ownEndY;
    float endDepthUsed;
    float ownEndShare;
    float startScreenX;
    float startY;
    float curStartDepth;
    float startShareHeld;
    int endInView[2];
    float endHeightWord;
    int unusedVar;
    int ownStartInView[2];
    float startHeight;
    int theSpare;
    int boneNumberUsed;
    int boneToScreenNow[16];
    int boneMatrixNow;
    SplashBone *boneHere;
    int viewMatrix[16];
    ModelEffectBytes *tintValuesKept;
    int theMode;
    int modelSlot;
    ModelSplashState *state;
    int bones;
    float waterLine;
    float distanceHere;
    int curRootMatrix[16];
    int thisLineIsKnown;
    s16 waterScaleUsed;
    int noSplash;
    int originX;
    int curOriginY;
    int originZWord;
    int firstHeight;
    int farHeightUsed;
    int normalScale;
    float curBaseLine;
    float nearSlopeValue;
    int thisLineAtFar;
    float scaleFactor;
    float oneFarSlope;
    int theViewX;
    float viewYHere;
    int thisViewZ;

    thisLineIsKnown = 0;
    noSplash = 0;
    bones = (int)scene->skeleton;
    theMode = values->value0;
    modelSlot = values->value1;
    state = (ModelSplashState *)(modelSlot * 60 + (int)modelEffectStates);
    waterScaleUsed = state->waterScale;
    if (splashFieldKind) {
        memcpy(&firstHeight, (const void *)((splashFieldKind - 1) * 32 + (int)splashHeightTables), 32);
    }
    switch (theMode) {
    case 0:
        state->waterScale = values->value3 * 256 & 0xff00 | values->value2 & 0xff;
        state->tintRed = values->value5 * 256 & 0xff00 | values->value4 & 0xff;
        state->tintGreen = values->value7 * 256 & 0xff00 | values->value6 & 0xff;
        state->tintBlue = values->value9 * 256 & 0xff00 | values->value8 & 0xff;
        state->splashStep = 0;
        state->stepFrames = 0;
        state->tintFlags = values->value10;
        break;
    case 1:
        tintValuesKept = (ModelEffectBytes *)modelEffectBytes;
        tintValuesKept->value0 = state->tintRed & 0xff;
        tintValuesKept->value1 = state->tintRed >> 8 & 0xff;
        tintValuesKept->value2 = state->tintGreen & 0xff;
        tintValuesKept->value3 = state->tintGreen >> 8 & 0xff;
        tintValuesKept->value4 = state->tintBlue & 0xff;
        tintValuesKept->value5 = state->tintBlue >> 8 & 0xff;
        tintValuesKept->value6 = state->waterScale & 0xff;
        tintValuesKept->value7 = state->waterScale >> 8 & 0xff;
        tintValuesKept->value8 = state->tintFlags;
        TintModelByHeight(scene, tintValuesKept);
        if (!fieldModelStates[modelSlot].anim) {
        } else if (bones && (boneHere = (SplashBone *)*(int *)((char *)bones + 20)) != 0) {
            for (boneNumberUsed = 0; boneNumberUsed < *(int *)((char *)bones + 16); boneNumberUsed++) {
                if (*(int *)((char *)boneHere + 24)) {
                    boneMatrixNow = *(int *)((char *)*(int *)*(int *)((char *)*(int *)((char *)boneHere + 24) + 4) + 20);
                    MultiplyMatrix(boneMatrixNow, (int)axisSwapMatrix, (int)viewMatrix);
                    MakePointToScreenMatrix(boneMatrixNow, (int)boneToScreenNow);
                    myLocalX = 0;
                    pointY = 0;
                    localZ = 0.0f;
                    TransformPointToClip((int)viewMatrix, (int)&myLocalX, (int)ownStartInView);
                    TransformPointToClip((int)boneToScreenNow, (int)&myLocalX, (int)&startScreenX);
                    startShareHeld = 1.0f / startShareHeld;
                    startScreenX *= startShareHeld;
                    startY *= startShareHeld;
                    curStartDepth *= startShareHeld;
                    myLocalX = 0;
                    pointY = 0;
                    localZ = -(boneHere->length + 1.0f);
                    TransformPointToClip((int)viewMatrix, (int)&myLocalX, (int)endInView);
                    TransformPointToClip((int)boneToScreenNow, (int)&myLocalX, (int)&endScreenXValue);
                    ownEndShare = 1.0f / ownEndShare;
                    endScreenXValue *= ownEndShare;
                    ownEndY *= ownEndShare;
                    endDepthUsed *= ownEndShare;
                    if (splashFieldKind) {
                        thisSplashSize = 48.0f;
                        switch ((u32)splashFieldKind) {
                        case 1:
                            originX = 0;
                            curOriginY = 0;
                            originZWord = 0;
                            MultiplyMatrix(boneMatrixNow, (int)axisSwapMatrix, (int)curRootMatrix);
                            TransformPoint((int)curRootMatrix, (int)&originX, (int)&theViewX);
                            *(int *)&distanceHere = thisViewZ;
                            if (!thisLineIsKnown) {
                                thisLineIsKnown = 1;
                                if ((float)firstHeight > distanceHere) {
                                    splashBaseLine = curBaseLine;
                                } else {
                                    splashBaseLine = (distanceHere - (float)firstHeight) * nearSlopeValue + curBaseLine;
                                }
                            }
                            if ((float)farHeightUsed > distanceHere) {
                                *(int *)&waterLine = thisLineAtFar;
                            } else {
                                waterLine = (distanceHere - (float)farHeightUsed) * oneFarSlope + splashBaseLine;
                            }
                            waterLine = (float)normalScale * waterLine / (float)abs(waterScaleUsed) + (float)(waterScaleUsed + normalScale) * scaleFactor;
                            break;
                        case 2:
                            originX = 0;
                            curOriginY = 0;
                            originZWord = 0;
                            MultiplyMatrix(boneMatrixNow, (int)axisSwapMatrix, (int)curRootMatrix);
                            TransformPoint((int)curRootMatrix, (int)&originX, (int)&theViewX);
                            *(int *)&distanceHere = thisViewZ;
                            if (!thisLineIsKnown) {
                                thisLineIsKnown = 1;
                                if (distanceHere < 140.0f) {
                                    thisLineAtFar = 0x3fea233a;
                                    *(int *)&waterLine = thisLineAtFar;
                                } else {
                                    waterLine = (distanceHere - 140.0f) * 0.0122589f + 1.8292f;
                                }
                                deepWaterLine = waterLine;
                            }
                            waterLine = deepWaterLine - 0.2786f;
                            thisSplashSize = 20.0f;
                            break;
                        case 3:
                            originX = 0;
                            curOriginY = 0;
                            originZWord = 0;
                            MultiplyMatrix(boneMatrixNow, (int)axisSwapMatrix, (int)curRootMatrix);
                            TransformPoint((int)curRootMatrix, (int)&originX, (int)&theViewX);
                            *(int *)&distanceHere = thisViewZ;
                            if (!thisLineIsKnown) {
                                thisLineIsKnown = 1;
                                if (distanceHere > -165.0f) {
                                    splashBaseLine = 70.0f;
                                } else {
                                    splashBaseLine = (distanceHere + 286.0f) * 0.84f + -60.0f;
                                }
                            }
                            waterLine = splashBaseLine * 0.11f + -32.0f;
                            waterLine = 7.0f * waterLine / (float)abs(waterScaleUsed);
                            break;
                        case 4:
                            originX = 0;
                            curOriginY = 0;
                            originZWord = 0;
                            MultiplyMatrix(boneMatrixNow, (int)axisSwapMatrix, (int)curRootMatrix);
                            TransformPoint((int)curRootMatrix, (int)&originX, (int)&theViewX);
                            *(int *)&distanceHere = thisViewZ;
                            if (!thisLineIsKnown) {
                                thisLineIsKnown = 1;
                                if (viewYHere > -1350.0f) {
                                    noSplash = 1;
                                }
                                if (distanceHere < 0.0f) {
                                    if (distanceHere <= -229.0f) {
                                        splashBaseLine = 33.0f;
                                    } else {
                                        splashBaseLine = (distanceHere + 229.0f) * -1.121f + 33.0f;
                                    }
                                } else {
                                    splashBaseLine = distanceHere * -1.11f;
                                }
                            }
                            waterLine = 200.0f + splashBaseLine + (float)splashHeightShift * 1.0f;
                            if (waterScaleUsed != 1 && !noSplash) {
                                waterLine = 1000.0f;
                            }
                            break;
                        case 5:
                            originX = 0;
                            curOriginY = 0;
                            originZWord = 0;
                            MultiplyMatrix(boneMatrixNow, (int)axisSwapMatrix, (int)curRootMatrix);
                            TransformPoint((int)curRootMatrix, (int)&originX, (int)&theViewX);
                            *(int *)&distanceHere = thisViewZ;
                            waterLine = 9.55f;
                            waterLine = 16.0f * waterLine / (float)abs(waterScaleUsed);
                        }
                        if (-distanceHere < (float)waterScaleUsed * waterLine && (!noSplash && endHeightWord - startHeight != 0.0f)) {
                            crossingNow = (-((float)waterScaleUsed * waterLine) - startHeight) / (endHeightWord - startHeight);
                            if (crossingNow >= 0.0f && crossingNow <= 1.0f) {
                                splashPointStore[0] = (int)((endScreenXValue - startScreenX) * crossingNow + startScreenX);
                                splashPointStore[1] = (int)((ownEndY - startY) * crossingNow + startY);
                                theCrossDepth = (endDepthUsed - curStartDepth) * crossingNow + curStartDepth;
                                if (ReserveSpritePrimitives(1, (DrawingList *)splashQuads[nextSplashQuad])) {
                                    if (thisSplashSize < 16.0f) {
                                        thisSplashSize = 16.0f;
                                    }
                                    thisSplashSize *= 0.5;
                                    theHalfSize = (int)thisSplashSize;
                                    if (ReadScreenSizeMode() != 2) {
                                        theHalfSize >>= 1;
                                    }
                                    if (splashFieldKind == 2) {
                                        hangLeftTop = (ScreenVertex *)*(int *)((char *)splashQuads[nextSplashQuad] + 112);
                                        hangLeftTop->x = (float)splashPointStore[0] - (float)theHalfSize;
                                        hangLeftTop->y = (float)splashPointStore[1];
                                        *(float *)&hangLeftTop->z = 0.0f;
                                        *(float *)&hangLeftTop->rhw = 1.0f;
                                        hangLeftTop->colour = 0x80ffffff;
                                        *(float *)&hangLeftTop->specular = -1.7014118e+38f;
                                        *(float *)&hangLeftTop->u = 0.0f;
                                        *(float *)&hangLeftTop->v = 0.0f;
                                        hangLeftBottom = (ScreenVertex *)(*(int *)((char *)splashQuads[nextSplashQuad] + 112) + 32);
                                        hangLeftBottom->x = (float)splashPointStore[0] - (float)theHalfSize;
                                        hangLeftBottom->y = (float)splashPointStore[1] + (float)theHalfSize + (float)theHalfSize;
                                        hangLeftBottom->z = 0;
                                        hangLeftBottom->rhw = 0x3f800000;
                                        hangLeftBottom->colour = -0x7f000001;
                                        hangLeftBottom->specular = -0x1000000;
                                        hangLeftBottom->u = 0;
                                        hangLeftBottom->v = 0x3f800000;
                                        thisHangRightTop = (ScreenVertex *)(*(int *)((char *)splashQuads[nextSplashQuad] + 112) + 64);
                                        thisHangRightTop->x = (float)splashPointStore[0] + (float)theHalfSize;
                                        thisHangRightTop->y = (float)splashPointStore[1];
                                        thisHangRightTop->z = 0;
                                        thisHangRightTop->rhw = 0x3f800000;
                                        thisHangRightTop->colour = -0x7f000001;
                                        thisHangRightTop->specular = -0x1000000;
                                        thisHangRightTop->u = 0x3f800000;
                                        thisHangRightTop->v = 0;
                                        hangRightBottomUsed = (ScreenVertex *)(*(int *)((char *)splashQuads[nextSplashQuad] + 112) + 96);
                                        hangRightBottomUsed->x = (float)splashPointStore[0] + (float)theHalfSize;
                                        hangRightBottomUsed->y = (float)splashPointStore[1] + (float)theHalfSize + (float)theHalfSize;
                                        hangRightBottomUsed->z = 0;
                                        hangRightBottomUsed->rhw = 0x3f800000;
                                        hangRightBottomUsed->colour = -0x7f000001;
                                        hangRightBottomUsed->specular = -0x1000000;
                                        hangRightBottomUsed->u = 0x3f800000;
                                        hangRightBottomUsed->v = 0x3f800000;
                                    } else {
                                        myLeftTop = (ScreenVertex *)*(int *)((char *)splashQuads[nextSplashQuad] + 112);
                                        myLeftTop->x = (float)splashPointStore[0] - (float)theHalfSize;
                                        myLeftTop->y = (float)splashPointStore[1] - (float)theHalfSize;
                                        *(float *)&myLeftTop->z = 1.0f - theCrossDepth;
                                        *(float *)&myLeftTop->rhw = 1.0f;
                                        myLeftTop->colour = 0x80ffffff;
                                        *(float *)&myLeftTop->specular = -1.7014118e+38f;
                                        *(float *)&myLeftTop->u = 0.0f;
                                        *(float *)&myLeftTop->v = 0.0f;
                                        theLeftBottom = (ScreenVertex *)(*(int *)((char *)splashQuads[nextSplashQuad] + 112) + 32);
                                        theLeftBottom->x = (float)splashPointStore[0] - (float)theHalfSize;
                                        theLeftBottom->y = (float)splashPointStore[1] + (float)theHalfSize;
                                        *(float *)&theLeftBottom->z = 1.0f - theCrossDepth;
                                        theLeftBottom->rhw = 0x3f800000;
                                        theLeftBottom->colour = -0x7f000001;
                                        theLeftBottom->specular = -0x1000000;
                                        theLeftBottom->u = 0;
                                        theLeftBottom->v = 0x3f800000;
                                        ownCornerRightTop = (ScreenVertex *)(*(int *)((char *)splashQuads[nextSplashQuad] + 112) + 64);
                                        ownCornerRightTop->x = (float)splashPointStore[0] + (float)theHalfSize;
                                        ownCornerRightTop->y = (float)splashPointStore[1] - (float)theHalfSize;
                                        *(float *)&ownCornerRightTop->z = 1.0f - theCrossDepth;
                                        ownCornerRightTop->rhw = 0x3f800000;
                                        ownCornerRightTop->colour = -0x7f000001;
                                        ownCornerRightTop->specular = -0x1000000;
                                        ownCornerRightTop->u = 0x3f800000;
                                        ownCornerRightTop->v = 0;
                                        rightBottomKept = (ScreenVertex *)(*(int *)((char *)splashQuads[nextSplashQuad] + 112) + 96);
                                        rightBottomKept->x = (float)splashPointStore[0] + (float)theHalfSize;
                                        rightBottomKept->y = (float)splashPointStore[1] + (float)theHalfSize;
                                        *(float *)&rightBottomKept->z = 1.0f - theCrossDepth;
                                        rightBottomKept->rhw = 0x3f800000;
                                        rightBottomKept->colour = -0x7f000001;
                                        rightBottomKept->specular = -0x1000000;
                                        rightBottomKept->u = 0x3f800000;
                                        rightBottomKept->v = 0x3f800000;
                                    }
                                    nextSplashQuad = (nextSplashQuad + 1) % 4;
                                }
                            }
                        }
                    }
                }
                *(int *)&boneHere += 28;
            }
        }
    }
    state->stepFrames++;
    if (state->stepFrames >= 3) {
        state->stepFrames = 0;
        state->splashStep++;
        if (state->splashStep >= 4) {
            state->splashStep = 0;
        }
    }
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
