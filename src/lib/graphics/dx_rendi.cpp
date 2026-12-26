#include "game.h"

/* WHAT IT DOES: Frees the kit of polygon sets that switch single settings of the device.
 * HOW: Goes through the 22 sets that switch a setting on and the 22 that switch it off and
 *      frees each with its render state; then the flat and the smooth render state and the kit.
 * Entry: kit the kit or 0; graphics is not used.
 * Exit: nothing. */
/* @implements 0x006892B0 ff7 FreeFeatureStates */
void FreeFeatureStates(SoftwareRenderState *kit, int graphics)
{
    PolygonSet *switchSet;
    int theFeature;

    if (kit) {
        for (theFeature = 0; theFeature < 22; theFeature++) {
            switchSet = (PolygonSet *)*(int *)((char *)kit + theFeature * 4 + 44);
            if (switchSet) {
                FreeRenderState((int)switchSet->ownStates);
                FreePolygonSet(switchSet);
            }
            switchSet = (PolygonSet *)*(int *)((char *)kit + theFeature * 4 + 132);
            if (switchSet) {
                FreeRenderState((int)switchSet->ownStates);
                FreePolygonSet(switchSet);
            }
        }
        FreeRenderState(kit->flatStateBlock);
        FreeRenderState(kit->smoothStateBlock);
        FreeMemory((int)kit, featureSourceName, 45);
    }
}

/* WHAT IT DOES: Makes the kit of polygon sets that switch single settings of the device.
 * HOW: With the first Direct3D interface a setting changes only when something is drawn, so
 *      each setting gets two polygon sets without polygons, one with its flag on and one with
 *      it off; both change nothing but this setting. Of the 22 settings those in the mask
 *      0x25F77D get such sets. Two plain render states, one flat and one smooth, complete the
 *      kit.
 * Entry: graphics the graphics record.
 * Exit: the kit, or 0 without memory. */
/* @implements 0x00689374 ff7 CreateFeatureStates */
SoftwareRenderState *CreateFeatureStates(GraphicsState *graphicsArg)
{
    GraphicsLoadOptions *stateOptions;
    int plainOptionStoreRoom[29];
    RenderStateForm *onState;
    int loadOptions[29];
    int offSet;
    RenderStateForm *offState;
    int onSet;
    int theFeature;
    int featureMask;
    int curBit;
    SoftwareRenderState *kit;

    featureMask = 0x25f77d;
    kit = (SoftwareRenderState *)AllocateClearedMemory(1, 228, "C:\\lib\\src\\graphics\\dx_rendi.cpp", 58);
    if (kit) {
        InitLoadOptions((GraphicsLoadOptions *)loadOptions);
        onSet = 0;
        offSet = 0;
        curBit = 1;
        for (theFeature = 0; theFeature < 22; theFeature++) {
            if (curBit & featureMask) {
                onState = NewRenderState();
                offState = NewRenderState();
                *(int *)((char *)onState + 8) = curBit;
                *(int *)((char *)onState + 12) = curBit;
                offState->flags = 0.0f;
                *(int *)((char *)offState + 12) = curBit;
                onSet = (int)PreparePolygonSet(0, onState, 0, (GraphicsLoadOptions *)loadOptions, graphicsArg);
                offSet = (int)PreparePolygonSet(0, offState, 0, (GraphicsLoadOptions *)loadOptions, graphicsArg);
                *(int *)((char *)kit + theFeature * 4 + 44) = onSet;
                *(int *)((char *)kit + theFeature * 4 + 132) = offSet;
            }
            curBit *= 2;
        }
        stateOptions = (GraphicsLoadOptions *)plainOptionStoreRoom;
        InitLoadOptions(stateOptions);
        kit->flatStateBlock = NewPlainRenderState(0, stateOptions, (int)graphicsArg);
        kit->smoothStateBlock = NewPlainRenderState(1, stateOptions, (int)graphicsArg);
    }
    return kit;
}

/* WHAT IT DOES: Answers 0; nothing calls it.
 * HOW: Sets a local to 0 and gives it back.
 * Entry: nothing.
 * Exit: 0. */
/* @implements 0x006894FA ff7 GiveNoFeature */
int GiveNoFeature(void)
{
    int answer;

    answer = 0;
    return answer;
}

/* WHAT IT DOES: Switches one setting of the Direct3D device on or off.
 * HOW: With Direct3D 5 the matching states of the device are set at once: fill mode, texture
 *      filter, perspective, repeating of the texture in both directions, colour key, dithering,
 *      blending (off also puts the factors back to 1 and 0), edge smoothing, culling, depth
 *      test and writing, specular light and texture addressing. With the first interface the
 *      polygon set of the kit that does the switching is drawn. The test which settings are
 *      allowed is written without brackets and always holds, so an unknown number simply finds
 *      no case.
 * Entry: feature the number of the setting; switchOn 1 or 0; graphics the graphics record.
 * Exit: nothing. */
/* @implements 0x0068950C ff7 SetDirect3dFeature */
void SetDirect3dFeature(int feature, int switchOn, GraphicsState *graphics)
{
    SoftwareRenderState *theKit;
    int switchSet;
    int setting;
    int *device;
    int thisIsOn;
    int myFeatureBit;

    myFeatureBit = 1 << feature;
    if (myFeatureBit & 1 | 4 | 8 | 0x10 | 0x20 | 0x40 | 0x100 | 0x200 | 0x400 | 0x1000 | 0x2000 | 0x4000 | 0x8000 | 0x10000 | 0x40000 | 0x200000) {
        device = graphics->d3dDevice2;
        if (device) {
            switch (feature) {
            case 0:
                if (switchOn) {
                    setting = 2;
                } else {
                    setting = 3;
                }
                ((Com23_2 *)device)->m23(8, setting);
                break;
            case 2:
                if (switchOn) {
                    if (graphics) {
                        if (graphics->useSoftware3d) {
                            setting = 1;
                        } else {
                            setting = 2;
                        }
                    } else {
                        setting = 1;
                    }
                } else {
                    setting = 1;
                }
                ((Com23_2 *)device)->m23(17, setting);
                ((Com23_2 *)device)->m23(18, setting);
                break;
            case 3:
                if (switchOn) {
                    thisIsOn = 1;
                } else {
                    thisIsOn = 0;
                }
                ((Com23_2 *)device)->m23(4, thisIsOn);
                break;
            case 5:
                if (switchOn) {
                    ((Com23_2 *)device)->m23(5, 1);
                } else {
                    ((Com23_2 *)device)->m23(5, 0);
                }
                break;
            case 6:
                if (switchOn) {
                    ((Com23_2 *)device)->m23(6, 1);
                } else {
                    ((Com23_2 *)device)->m23(6, 0);
                }
                break;
            case 8:
                if (switchOn) {
                    thisIsOn = 1;
                } else {
                    thisIsOn = 0;
                }
                ((Com23_2 *)device)->m23(41, thisIsOn);
                break;
            case 9:
                if (switchOn) {
                    thisIsOn = 1;
                } else {
                    thisIsOn = 0;
                }
                ((Com23_2 *)device)->m23(26, thisIsOn);
                break;
            case 10:
                if (switchOn) {
                    thisIsOn = 1;
                } else {
                    thisIsOn = 0;
                    setting = 2;
                    ((Com23_2 *)device)->m23(19, setting);
                    setting = 1;
                    ((Com23_2 *)device)->m23(20, setting);
                }
                if (graphics->blendOption) {
                    ((Com23_2 *)device)->m23(27, thisIsOn);
                } else {
                    ((Com23_2 *)device)->m23(27, thisIsOn);
                }
                break;
            case 12:
                if (switchOn) {
                    thisIsOn = 1;
                } else {
                    thisIsOn = 0;
                }
                ((Com23_2 *)device)->m23(2, thisIsOn);
                break;
            case 13:
                if (switchOn) {
                    setting = 2;
                } else {
                    setting = 3;
                }
                ((Com23_2 *)device)->m23(22, setting);
                break;
            case 14:
                if (switchOn) {
                    setting = 1;
                    ((Com23_2 *)device)->m23(22, setting);
                } else {
                    setting = 3;
                    ((Com23_2 *)device)->m23(22, setting);
                }
                break;
            case 15:
                if (switchOn) {
                    thisIsOn = 1;
                } else {
                    thisIsOn = 0;
                }
                ((Com23_2 *)device)->m23(7, thisIsOn);
                ((Com23_2 *)device)->m23(23, 4);
                break;
            case 16:
                if (switchOn) {
                    thisIsOn = 1;
                } else {
                    thisIsOn = 0;
                }
                ((Com23_2 *)device)->m23(14, thisIsOn);
                break;
            case 18:
                if (switchOn) {
                    thisIsOn = 1;
                } else {
                    thisIsOn = 0;
                }
                ((Com23_2 *)device)->m23(29, thisIsOn);
                break;
            case 21:
                if (switchOn) {
                    ((Com23_2 *)device)->m23(3, 1);
                } else {
                    ((Com23_2 *)device)->m23(3, 3);
                }
            }
        } else {
            theKit = graphics->featureStates;
            if (theKit) {
                if (switchOn) {
                    switchSet = *(int *)((char *)theKit + feature * 4 + 44);
                } else {
                    switchSet = *(int *)((char *)theKit + feature * 4 + 132);
                }
                DrawPolygonSetAnyTime((DrawnPolygonSet *)switchSet, graphics);
            }
        }
    }
}

/* WHAT IT DOES: Applies a render state without looking at its texture.
 * HOW: Hands it to BindRenderState, but only with Direct3D 5.
 * Entry: renderState the render state; graphics the graphics record.
 * Exit: nothing. */
/* @implements 0x00689977 ff7 ApplyPlainDeviceState */
void ApplyPlainDeviceState(int renderState, GraphicsState *graphics)
{
    if (graphics->useDirect3d2) {
        BindRenderState(renderState, graphics);
    }
}

/* WHAT IT DOES: Applies a render state and restores its texture when it was lost.
 * HOW: Only with Direct3D 5 and only when the state has a texture with a surface. When the
 *      restore fails the state is not applied.
 * Entry: renderState the render state or 0; graphics the graphics record.
 * Exit: nothing. */
/* @implements 0x00689998 ff7 ApplyTexturedDeviceState */
void ApplyTexturedDeviceState(RenderStateForm *renderState, GraphicsState *graphics)
{
    int surfaceState;
    TextureOrDeviceCaps *oneTexture;

    if (graphics->useDirect3d2 && renderState) {
        oneTexture = *(TextureOrDeviceCaps **)&renderState->texture;
        if (oneTexture && *(int *)((char *)oneTexture + 8)) {
            surfaceState = ((Com24_0 *)*(int *)((char *)oneTexture + 8))->m24();
            if (surfaceState == -0x7789fe3e) {
                *(void **)&renderState->texture = RestoreLostTexture(oneTexture);
                if (!*(void **)&renderState->texture) {
                } else {
                    BindRenderState((int)renderState, graphics);
                }
            } else {
                BindRenderState((int)renderState, graphics);
            }
        }
    }
}

/* WHAT IT DOES: Makes a texture show one of its palettes.
 * HOW: A number that is too high becomes 0. The colours of the palette are sent to the device
 *      through the driver, only when the number has changed; then the colour key is switched as
 *      the palette, or else the image, asks for. A texture without a palette record can have a
 *      list of handles instead, one texture for each palette, and the matching one is chosen on
 *      the device. That branch reads the number of palettes from the palette record it has just
 *      found missing, so it would fail.
 * Entry: paletteNumber the number of the palette; renderState the render state with the
 *        texture.
 * Exit: the texture keeps the number. */
/* @implements 0x00689A29 ff7 SelectTexturePalette */
void SelectTexturePalette(int paletteNumber, RenderStateForm *renderState)
{
    int textureHandle;
    int handleNumber;
    DriverTable *driver;
    int numberHere;
    int colourCount;
    ShownPaletteTexture *texturePointer;
    GraphicsState *oneGraphics;
    PaletteKeys *palette;

    if (renderState) {
        oneGraphics = GetGraphicsState();
        texturePointer = (ShownPaletteTexture *)*(int *)((char *)renderState + 20);
        if (texturePointer) {
            palette = texturePointer->palette;
            if (palette) {
                if (texturePointer->shownPalette != paletteNumber) {
                    texturePointer->shownPalette = paletteNumber;
                    driver = GetDriverTable(oneGraphics);
                    numberHere = paletteNumber;
                    if (numberHere >= *(int *)((char *)palette + 12)) {
                        numberHere = 0;
                        texturePointer->shownPalette = numberHere;
                    }
                    colourCount = *(int *)((char *)palette + 16);
                    ((int (*)(int, int, int, int, int))driver->paletteChanged)(numberHere * colourCount, colourCount, 0, (int)palette, (int)texturePointer);
                }
                if (texturePointer->shownPalette >= 0) {
                    if (*(int *)((char *)palette + 28)) {
                        if (*(u8 *)((char *)palette->keyList + texturePointer->shownPalette) & 1) {
                            SetRenderFeature(8, 1, oneGraphics);
                        } else {
                            SetRenderFeature(8, 0, oneGraphics);
                        }
                    } else if (*(int *)((char *)texturePointer->image + 8)) {
                        SetRenderFeature(8, 1, oneGraphics);
                    } else {
                        SetRenderFeature(8, 0, oneGraphics);
                    }
                }
            } else if (renderState->hasPaletteHandles && (texturePointer->shownPalette != paletteNumber || oneGraphics->useDirect3d2)) {
                texturePointer->shownPalette = paletteNumber;
                handleNumber = paletteNumber;
                if (handleNumber >= *(int *)((char *)palette + 12)) {
                    handleNumber = 0;
                    texturePointer->shownPalette = handleNumber;
                }
                textureHandle = 0;
                textureHandle = texturePointer->handleList[handleNumber];
                if (oneGraphics->useDirect3d2) {
                    if (oneGraphics->d3dDevice2) {
                        ((Com23_2 *)oneGraphics->d3dDevice2)->m23(1, textureHandle);
                    }
                } else if (renderState->handleTarget) {
                    *(int *)renderState->handleTarget = textureHandle;
                }
            }
        }
    }
}

/* WHAT IT DOES: Frees the five blend states.
 * HOW: They stand at 0x820 of the graphics record; each entry is cleared.
 * Entry: graphics the graphics record.
 * Exit: nothing. */
/* @implements 0x00689C2D ff7 FreeBlendStates */
void FreeBlendStates(GraphicsState *graphics)
{
    int i;
    RenderStateForm *state;

    for (i = 0; i < 5; i++) {
        state = (RenderStateForm *)*(int *)((char *)graphics + i * 4 + 0x820);
        FreeRenderState((int)state);
        *(int *)((char *)graphics + i * 4 + 0x820) = 0;
    }
}

/* WHAT IT DOES: Makes the five blend states.
 * HOW: Each is a render state that changes nothing but the blending. Number 4 switches the
 *      blending off.
 * Entry: graphics the graphics record; the states go to 0x820.
 * Exit: nothing. */
/* @implements 0x00689C7E ff7 CreateBlendStates */
void CreateBlendStates(GraphicsState *graphics)
{
    int i;
    RenderStateForm *state;

    for (i = 0; i < 5; i++) {
        state = NewRenderState();
        if (state) {
            *(float *)&state->changedMask = 0.0f;
            state->flags = 0.0f;
            SetStateBlendMode(1, i, state);
            if (i == 4) {
                *(int *)((char *)state + 12) |= 0x400;
                *(int *)((char *)state + 8) &= ~0x400;
            }
            *(int *)((char *)graphics + i * 4 + 0x820) = (int)state;
        }
    }
}

/* WHAT IT DOES: Applies one of the five blend states.
 * HOW: Only with Direct3D 5.
 * Entry: blendMode 0 to 4, only numbers above that are refused; graphics the graphics record.
 * Exit: nothing. */
/* @implements 0x00689D0A ff7 ApplyBlendState */
void ApplyBlendState(int blendMode, GraphicsState *graphics)
{
    RenderStateForm *blendState;

    if (graphics->useDirect3d2 && blendMode < 5) {
        blendState = (RenderStateForm *)*(int *)((char *)graphics + blendMode * 4 + 0x820);
        BindRenderState((int)blendState, graphics);
    }
}

/* WHAT IT DOES: Draws one polygon set through the execute buffers of the device.
 * HOW: For each part the number of the present pass decides what is drawn. In pass 0 the parts
 *      whose flags have one of the bits 0x410 are not drawn but noted, with their matrix, in
 *      the list of drawings that wait for a later pass. A texture whose surface reports itself
 *      lost is restored through RestoreLostTexture first. It returns at once when the restore
 *      fails. A set with a list of instances is drawn or noted once for each of them, with the
 *      matrix of the instance; an instance of a sprite, kind 2, writes its corners into the
 *      buffer and is always drawn at once.
 * Entry: polygonSet the polygon set; graphics the graphics record with the first Direct3D
 *        device and its viewport.
 * Exit: the parts are drawn or noted. */
/* @implements 0x00689D44 ff7 DrawPolygonSetByBuffer */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void DrawPolygonSetByBuffer(DrawnPolygonSet *polygonSet, GraphicsState *graphicsArg)
{
    int theClipMode;
    Matrix4 *worldMatrix;
    DeferredDrawing *curDrawing;
    int clipChoiceNow;
    int matrixVar;
    int clipMode;
    int matrixWord;
    DeferredDrawing *noted;
    Matrix4 *instanceHeld;
    int lostCheck;
    int myTexture;
    int thisMustWait;
    int thisDrawsNow;
    int groupKept;
    int part;
    BufferSetInstances *instanceList;
    int theIsCurrent;
    int renderState;
    int curHasInstances;
    MemoryBlock *ownMatrixSet;
    int *viewportNow;
    int theExecuteBuffer;
    int *device;
    int notUsedHeld;

    notUsedHeld = 0;
    device = graphicsArg->d3dDevice;
    viewportNow = graphicsArg->viewport;
    if (device && (viewportNow && (polygonSet && polygonSet->shown))) {
        ownMatrixSet = polygonSet->matrixSet;
        instanceList = (BufferSetInstances *)((int)polygonSet + 20);
        curHasInstances = 0;
        if (instanceList->inUse) {
            curHasInstances = 1;
            if (*instanceList->roundNow == instanceList->round) {
                theIsCurrent = 1;
            } else {
                theIsCurrent = 0;
            }
        }
        renderState = (int)polygonSet->ownStates;
        groupKept = 0;
        if (polygonSet->polygonFile) {
            groupKept = polygonSet->polygonFile->partRecords;
        }
        for (part = 0; part < polygonSet->numParts; part++) {
            thisMustWait = 0;
            if (renderState) {
                switch (graphicsArg->drawPass) {
                case 0:
                    thisDrawsNow = !(*(int *)((char *)renderState + 8) & 0x410);
                    thisMustWait = !thisDrawsNow;
                    thisDrawsNow = 1;
                    break;
                case 1:
                    thisDrawsNow = 1;
                    break;
                case 3:
                    thisDrawsNow = 1;
                    break;
                default:
                    thisDrawsNow = 0;
                }
            } else {
                thisDrawsNow = 1;
            }
            if (thisDrawsNow) {
                if (renderState) {
                    myTexture = *(int *)((char *)renderState + 20);
                    if (myTexture && *(int *)((char *)myTexture + 8)) {
                        lostCheck = ((Com24_0 *)*(int *)((char *)myTexture + 8))->m24();
                        if (lostCheck == -0x7789fe3e) {
                            *(int *)((char *)renderState + 20) = (int)RestoreLostTexture((TextureOrDeviceCaps *)myTexture);
                            if (!*(int *)((char *)renderState + 20)) {
                                return;
                            }
                        }
                    }
                }
                if (curHasInstances) {
                    if (theIsCurrent) {
                        instanceHeld = instanceList->first;
                        if (instanceHeld) {
                            switch (*(int *)&instanceHeld->m01) {
                            case 0:
                                do {
                                    if (thisMustWait) {
                                        noted = AddDeferredDrawing(graphicsArg->deferredDrawings);
                                        if (noted) {
                                            noted->partNumber = part;
                                            noted->polygonSet = polygonSet;
                                            noted->renderState = (RenderStateForm *)renderState;
                                            switch (instanceList->matrixUse) {
                                            case 0:
                                                noted->hasOwnMatrix = 0;
                                                noted->hasMatrixAddress = 0;
                                                break;
                                            case 1:
                                                noted->hasOwnMatrix = 0;
                                                noted->hasMatrixAddress = 1;
                                                noted->matrixAddress = (int)instanceHeld + 12;
                                                break;
                                            case 2:
                                                noted->hasOwnMatrix = 1;
                                                MultiplyMoveMatrix((int)instanceHeld + 12, (int)graphicsArg->cameraMatrix, (int)noted + 20);
                                                ClearMatrixLastColumn((Matrix4 *)((int)noted + 20));
                                                noted->hasMatrixAddress = 0;
                                                break;
                                            default:
                                                noted->hasOwnMatrix = 0;
                                                noted->hasMatrixAddress = 0;
                                            }
                                        }
                                    } else {
                                        switch (instanceList->matrixUse) {
                                        case 0:
                                            matrixWord = 0;
                                            break;
                                        case 1:
                                            matrixWord = (int)instanceHeld + 12;
                                            break;
                                        case 2:
                                            MultiplyMoveMatrix((int)instanceHeld + 12, (int)graphicsArg->cameraMatrix, (int)setInstanceMatrix);
                                            matrixWord = (int)setInstanceMatrix;
                                            break;
                                        default:
                                            matrixWord = 0;
                                        }
                                        if (matrixWord && ownMatrixSet) {
                                            SetTransformMatrix(0, matrixWord, (int)ownMatrixSet, graphicsArg);
                                        }
                                        theExecuteBuffer = polygonSet->executeBuffers[part];
                                        if (theExecuteBuffer) {
                                            if (polygonSet->clipOn) {
                                                clipMode = 1;
                                            } else {
                                                clipMode = 2;
                                            }
                                            CheckDirectXResult(((Com8_3 *)device)->m8(theExecuteBuffer, (int)viewportNow, clipMode), "C:\\lib\\src\\graphics\\dx_rendi.cpp", 934);
                                        }
                                    }
                                } while ((instanceHeld = *(Matrix4 **)&instanceHeld->m00) != 0);
                                break;
                            case 2:
                                do {
                                    FillSpriteVertices(0, (RenderStateForm *)renderState, *(SpriteInstance **)&instanceHeld->m02);
                                    switch (instanceList->matrixUse) {
                                    case 0:
                                        matrixVar = 0;
                                        break;
                                    case 1:
                                        matrixVar = (int)instanceHeld + 12;
                                        break;
                                    case 2:
                                        MultiplyMoveMatrix((int)instanceHeld + 12, (int)graphicsArg->cameraMatrix, (int)setInstanceMatrix);
                                        matrixVar = (int)setInstanceMatrix;
                                        break;
                                    default:
                                        matrixVar = 0;
                                    }
                                    if (matrixVar && ownMatrixSet) {
                                        SetTransformMatrix(0, matrixVar, (int)ownMatrixSet, graphicsArg);
                                    }
                                    theExecuteBuffer = polygonSet->executeBuffers[part];
                                    if (theExecuteBuffer) {
                                        if (polygonSet->clipOn) {
                                            clipChoiceNow = 1;
                                        } else {
                                            clipChoiceNow = 2;
                                        }
                                        CheckDirectXResult(((Com8_3 *)device)->m8(theExecuteBuffer, (int)viewportNow, clipChoiceNow), "C:\\lib\\src\\graphics\\dx_rendi.cpp", 0x401);
                                    }
                                    instanceHeld = *(Matrix4 **)&instanceHeld->m00;
                                } while (instanceHeld);
                            }
                        }
                    }
                } else if (thisMustWait) {
                    curDrawing = AddDeferredDrawing(graphicsArg->deferredDrawings);
                    if (curDrawing) {
                        curDrawing->partNumber = part;
                        curDrawing->polygonSet = polygonSet;
                        curDrawing->renderState = (RenderStateForm *)renderState;
                        worldMatrix = GetMatrixOfKind(0, ownMatrixSet);
                        if (worldMatrix) {
                            curDrawing->hasOwnMatrix = 1;
                            *(Block64 *)((char *)curDrawing + 20) = *(Block64 *)worldMatrix;
                            curDrawing->hasMatrixAddress = 0;
                        } else {
                            curDrawing->hasOwnMatrix = 0;
                            curDrawing->hasMatrixAddress = 0;
                        }
                    }
                } else {
                    theExecuteBuffer = polygonSet->executeBuffers[part];
                    if (theExecuteBuffer) {
                        if (polygonSet->clipOn) {
                            theClipMode = 1;
                        } else {
                            theClipMode = 2;
                        }
                        CheckDirectXResult(((Com8_3 *)device)->m8(theExecuteBuffer, (int)viewportNow, theClipMode), "C:\\lib\\src\\graphics\\dx_rendi.cpp", 0x46e);
                    }
                }
            }
            if (renderState) {
                *(&renderState) += 100;
            }
            if (groupKept) {
                *(&groupKept) += 56;
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Draws one polygon set from its vertices and corner numbers with the Direct3D 5
 *      device.
 * HOW: For each part the number of the present pass decides what is drawn. In pass 0 the parts
 *      whose flags have one of the bits 0x410 are noted with their matrix, and with the effect
 *      of the set, in the list of drawings that wait for a later pass, unless the render state
 *      asks for sorting and sorting is on; then AddMeshToDepthList and AddSpriteToDepthList put
 *      the triangles in the list sorted by depth. A texture whose surface reports itself lost
 *      is restored through RestoreLostTexture first. The view and projection matrices are set,
 *      then the part is drawn, once for each instance in the list when the set has one. An
 *      instance may bring an effect (kind 1), which changes the vertices first and, when it
 *      moves the points or changes their depth, sends the part to DrawMeshWithShift. Or it is a
 *      shape of a sprite (kind 2) with vertices of its own or with changes for
 *      FillSpriteVertices. A draw answered with 0x8876021C is counted by CountBusyDraw and
 *      tried again; any other error is reported through CheckDirectXResult and ends the loop.
 *      The line that writes the count of the repeats is switched off.
 * Entry: polygonSet the polygon set; graphics the graphics record.
 * Exit: the parts are drawn, noted or put in the sorted list. */
/* @implements 0x0068A349 ff7 DrawPolygonSetByBatch */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void DrawPolygonSetByBatch(DrawnPolygonSet *polygonSet, GraphicsState *graphicsArg)
{
    int curLogLine[50];
    int resultKept;
    Matrix4 *setMatrixUsed;
    DeferredDrawing *drawingNow;
    int curResult;
    SpriteInstance *spriteNow;
    int thisMatrixVal;
    int verticesHeld;
    int theResultHere;
    int oneWorldMatrixHeld;
    DeferredDrawing *notedNow;
    int result_value;
    int matrix;
    DeferredDrawing *noted;
    Matrix4 *instanceHeld;
    int oneSurfaceState;
    int thisTexture;
    int isSorted;
    int myWaits;
    int drawsNow;
    int groupUsed;
    int part;
    BatchSetInstances *instanceList;
    int theIsCurrent;
    RenderStateForm *renderState;
    int curHasInstances;
    MemoryBlock *ownMatrixSet;
    int *deviceLocal;
    PolygonBatch *batch;
    int spare;

    spare = 0;
    deviceLocal = graphicsArg->d3dDevice2;
    if (deviceLocal && (polygonSet && polygonSet->shown)) {
        ownMatrixSet = polygonSet->matrixSet;
        instanceList = (BatchSetInstances *)((int)polygonSet + 20);
        curHasInstances = 0;
        if (instanceList->inUse) {
            curHasInstances = 1;
            if (*instanceList->roundNow == instanceList->round) {
                theIsCurrent = 1;
            } else {
                theIsCurrent = 0;
            }
        }
        renderState = 0;
        if (polygonSet->usesStates) {
            renderState = polygonSet->ownStates;
        }
        groupUsed = 0;
        if (polygonSet->polygonFile) {
            groupUsed = polygonSet->polygonFile->partRecords;
        }
        for (part = 0; part < polygonSet->numParts; part++) {
            myWaits = 0;
            if (polygonSet->usesStateList) {
                renderState = (RenderStateForm *)polygonSet->stateList[part];
            }
            if (graphicsArg->depthSortOn && (renderState && renderState->sortsByDepth)) {
                isSorted = 1;
            } else {
                isSorted = 0;
            }
            if (renderState) {
                switch (graphicsArg->drawPass) {
                case 0:
                    drawsNow = !(*(int *)((char *)renderState + 8) & 0x410);
                    if (isSorted) {
                    } else {
                        myWaits = !drawsNow;
                    }
                    drawsNow = 1;
                    break;
                case 1:
                    drawsNow = 1;
                    break;
                case 3:
                    drawsNow = 1;
                    break;
                default:
                    drawsNow = 0;
                }
            } else {
                drawsNow = 1;
            }
            if (drawsNow) {
                if (renderState) {
                    thisTexture = *(int *)((char *)renderState + 20);
                    if (thisTexture && *(int *)((char *)thisTexture + 8)) {
                        oneSurfaceState = ((Com24_0 *)*(int *)((char *)thisTexture + 8))->m24();
                        if (oneSurfaceState == -0x7789fe3e) {
                            *(int *)((char *)renderState + 20) = (int)RestoreLostTexture((TextureOrDeviceCaps *)thisTexture);
                            if (!*(int *)((char *)renderState + 20)) {
                                break;
                            }
                        }
                    }
                }
                if (myWaits) {
                } else {
                    BindRenderState((int)renderState, graphicsArg);
                }
                if (ownMatrixSet) {
                    if (ownMatrixSet->viewMatrixOn) {
                        ((Com26_2 *)deviceLocal)->m26(2, *(int *)&ownMatrixSet->viewMatrix);
                    }
                    if (ownMatrixSet->projectionMatrixOn) {
                        ((Com26_2 *)deviceLocal)->m26(3, ownMatrixSet->projectionMatrix);
                    }
                }
                if (curHasInstances) {
                    if (theIsCurrent) {
                        instanceHeld = instanceList->first;
                        if (instanceHeld) {
                            switch (*(int *)&instanceHeld->m01) {
                            case 0:
                                do {
                                    if (myWaits) {
                                        noted = AddDeferredDrawing(graphicsArg->deferredDrawings);
                                        if (noted) {
                                            noted->partNumber = part;
                                            noted->polygonSet = polygonSet;
                                            noted->renderState = renderState;
                                            if (polygonSet->effectOn) {
                                                memcpy((void *)((int)noted + 92), (const void *)polygonSet->effect, 68);
                                            }
                                            switch (instanceList->matrixUse) {
                                            case 0:
                                                noted->hasOwnMatrix = 0;
                                                noted->hasMatrixAddress = 0;
                                                break;
                                            case 1:
                                                noted->hasOwnMatrix = 0;
                                                noted->hasMatrixAddress = 1;
                                                noted->matrixAddress = (int)instanceHeld + 12;
                                                break;
                                            case 2:
                                                noted->hasOwnMatrix = 1;
                                                MultiplyMoveMatrix((int)instanceHeld + 12, (int)graphicsArg->cameraMatrix, (int)noted + 20);
                                                ClearMatrixLastColumn((Matrix4 *)((int)noted + 20));
                                                noted->hasMatrixAddress = 0;
                                                break;
                                            default:
                                                noted->hasOwnMatrix = 0;
                                                noted->hasMatrixAddress = 0;
                                            }
                                        }
                                    } else {
                                        switch (instanceList->matrixUse) {
                                        case 0:
                                            matrix = 0;
                                            break;
                                        case 1:
                                            matrix = (int)instanceHeld + 12;
                                            break;
                                        case 2:
                                            MultiplyMoveMatrix((int)instanceHeld + 12, (int)graphicsArg->cameraMatrix, (int)setInstanceMatrix);
                                            matrix = (int)setInstanceMatrix;
                                            break;
                                        default:
                                            matrix = 0;
                                        }
                                        if (polygonSet->batches) {
                                            batch = (PolygonBatch *)polygonSet->batches[part];
                                            if (batch) {
                                                if (isSorted) {
                                                    AddMeshToDepthList(matrix, 0, batch, polygonSet, renderState, groupUsed, graphicsArg);
                                                } else {
                                                    if (matrix && (ownMatrixSet && ownMatrixSet->useFlags)) {
                                                        ((Com26_2 *)deviceLocal)->m26(1, matrix);
                                                    }
                                                    if (!polygonSet->clipOn) {
                                                        *(int *)((char *)batch + 32) |= 4;
                                                    } else {
                                                        *(int *)((char *)batch + 32) &= ~0x4;
                                                    }
                                                    do {
                                                        result_value = ((Com30_7 *)deviceLocal)->m30(*(int *)((char *)batch + 8), *(int *)((char *)batch + 12), *(int *)((char *)batch + 16), *(int *)((char *)batch + 20), *(int *)((char *)batch + 24), *(int *)((char *)batch + 28), (int)batch->drawFlags);
                                                        switch (result_value) {
                                                        case 0:
                                                            break;
                                                        case -0x7789fde4:
                                                            CountBusyDraw(1, (int)graphicsArg);
                                                            break;
                                                        default:
                                                            CheckDirectXResult(result_value, "C:\\lib\\src\\graphics\\dx_rendi.cpp", 0x5ff);
                                                            result_value = 0;
                                                        }
                                                    } while (result_value);
                                                }
                                            }
                                        }
                                    }
                                } while ((instanceHeld = *(Matrix4 **)&instanceHeld->m00) != 0);
                                break;
                            case 1:
                                do {
                                    if (myWaits) {
                                        notedNow = AddDeferredDrawing(graphicsArg->deferredDrawings);
                                        if (notedNow) {
                                            notedNow->partNumber = part;
                                            notedNow->polygonSet = polygonSet;
                                            notedNow->renderState = renderState;
                                            if (polygonSet->effectOn) {
                                                memcpy((void *)((int)notedNow + 92), (const void *)polygonSet->effect, 68);
                                            }
                                            switch (instanceList->matrixUse) {
                                            case 0:
                                                notedNow->hasOwnMatrix = 0;
                                                notedNow->hasMatrixAddress = 0;
                                                break;
                                            case 1:
                                                notedNow->hasOwnMatrix = 0;
                                                notedNow->hasMatrixAddress = 1;
                                                notedNow->matrixAddress = (int)instanceHeld + 12;
                                                break;
                                            case 2:
                                                notedNow->hasOwnMatrix = 1;
                                                MultiplyMoveMatrix((int)instanceHeld + 12, (int)graphicsArg->cameraMatrix, (int)notedNow + 20);
                                                ClearMatrixLastColumn((Matrix4 *)((int)notedNow + 20));
                                                notedNow->hasMatrixAddress = 0;
                                                break;
                                            default:
                                                notedNow->hasOwnMatrix = 0;
                                                notedNow->hasMatrixAddress = 0;
                                            }
                                        }
                                    } else {
                                        switch (instanceList->matrixUse) {
                                        case 0:
                                            oneWorldMatrixHeld = 0;
                                            break;
                                        case 1:
                                            oneWorldMatrixHeld = (int)instanceHeld + 12;
                                            break;
                                        case 2:
                                            MultiplyMoveMatrix((int)instanceHeld + 12, (int)graphicsArg->cameraMatrix, (int)setInstanceMatrix);
                                            oneWorldMatrixHeld = (int)setInstanceMatrix;
                                            break;
                                        default:
                                            oneWorldMatrixHeld = 0;
                                        }
                                        if (polygonSet->batches) {
                                            batch = (PolygonBatch *)polygonSet->batches[part];
                                            if (batch) {
                                                if (instanceHeld->effectSwitchA || instanceHeld->effectSwitchB) {
                                                    ApplyVertexEffect(part, polygonSet, (ModelDrawState *)((int)instanceHeld + 76));
                                                    DrawMeshWithShift(oneWorldMatrixHeld, batch, polygonSet, (int)renderState, groupUsed, (MeshShiftEffect *)((int)instanceHeld + 76), graphicsArg);
                                                } else if (isSorted) {
                                                    AddMeshToDepthList(oneWorldMatrixHeld, 0, batch, polygonSet, renderState, groupUsed, graphicsArg);
                                                } else {
                                                    ApplyVertexEffect(part, polygonSet, (ModelDrawState *)((int)instanceHeld + 76));
                                                    if (oneWorldMatrixHeld && (ownMatrixSet && ownMatrixSet->useFlags)) {
                                                        ((Com26_2 *)deviceLocal)->m26(1, oneWorldMatrixHeld);
                                                    }
                                                    if (!polygonSet->clipOn) {
                                                        *(int *)((char *)batch + 32) |= 4;
                                                    } else {
                                                        *(int *)((char *)batch + 32) &= ~0x4;
                                                    }
                                                    do {
                                                        theResultHere = ((Com30_7 *)deviceLocal)->m30(*(int *)((char *)batch + 8), *(int *)((char *)batch + 12), *(int *)((char *)batch + 16), *(int *)((char *)batch + 20), *(int *)((char *)batch + 24), *(int *)((char *)batch + 28), (int)batch->drawFlags);
                                                        switch (theResultHere) {
                                                        case 0:
                                                            break;
                                                        case -0x7789fde4:
                                                            CountBusyDraw(1, (int)graphicsArg);
                                                            break;
                                                        default:
                                                            CheckDirectXResult(theResultHere, "C:\\lib\\src\\graphics\\dx_rendi.cpp", 0x6bd);
                                                            theResultHere = 0;
                                                        }
                                                    } while (theResultHere);
                                                }
                                            }
                                        }
                                    }
                                } while ((instanceHeld = *(Matrix4 **)&instanceHeld->m00) != 0);
                                break;
                            case 2:
                                if (polygonSet->batches) {
                                    batch = (PolygonBatch *)polygonSet->batches[part];
                                    if (batch) {
                                        verticesHeld = *(int *)((char *)batch + 16);
                                        if (!polygonSet->clipOn) {
                                            *(int *)((char *)batch + 32) |= 4;
                                        } else {
                                            *(int *)((char *)batch + 32) &= ~0x4;
                                        }
                                        do {
                                            switch (instanceList->matrixUse) {
                                            case 0:
                                                thisMatrixVal = 0;
                                                break;
                                            case 1:
                                                thisMatrixVal = (int)instanceHeld + 12;
                                                break;
                                            case 2:
                                                MultiplyMoveMatrix((int)instanceHeld + 12, (int)graphicsArg->cameraMatrix, (int)setInstanceMatrix);
                                                thisMatrixVal = (int)setInstanceMatrix;
                                                break;
                                            default:
                                                thisMatrixVal = 0;
                                            }
                                            if (thisMatrixVal && (ownMatrixSet && (ownMatrixSet->useFlags && !isSorted))) {
                                                ((Com26_2 *)deviceLocal)->m26(1, thisMatrixVal);
                                            }
                                            spriteNow = *(SpriteInstance **)&instanceHeld->m02;
                                            if (spriteNow->shapeKind == 17) {
                                                verticesHeld = spriteNow->quadVertices;
                                            } else {
                                                FillSpriteVertices(isSorted, renderState, spriteNow);
                                            }
                                            if (isSorted) {
                                                AddSpriteToDepthList(thisMatrixVal, verticesHeld, batch, renderState, spriteNow, graphicsArg);
                                            } else {
                                                do {
                                                    curResult = ((Com30_7 *)deviceLocal)->m30(*(int *)((char *)batch + 8), *(int *)((char *)batch + 12), verticesHeld, *(int *)((char *)batch + 20), *(int *)((char *)batch + 24), *(int *)((char *)batch + 28), (int)batch->drawFlags);
                                                    switch (curResult) {
                                                    case 0:
                                                        break;
                                                    case -0x7789fde4:
                                                        CountBusyDraw(1, (int)graphicsArg);
                                                        break;
                                                    default:
                                                        CheckDirectXResult(curResult, "C:\\lib\\src\\graphics\\dx_rendi.cpp", 0x74e);
                                                        curResult = 0;
                                                    }
                                                } while (curResult);
                                            }
                                        } while ((instanceHeld = *(Matrix4 **)&instanceHeld->m00) != 0);
                                    }
                                }
                            }
                        }
                    }
                } else if (myWaits) {
                    drawingNow = AddDeferredDrawing(graphicsArg->deferredDrawings);
                    if (drawingNow) {
                        drawingNow->partNumber = part;
                        drawingNow->polygonSet = polygonSet;
                        drawingNow->renderState = renderState;
                        if (polygonSet->effectOn) {
                            memcpy((void *)((int)drawingNow + 92), (const void *)polygonSet->effect, 68);
                        }
                        setMatrixUsed = GetMatrixOfKind(0, ownMatrixSet);
                        if (setMatrixUsed) {
                            drawingNow->hasOwnMatrix = 1;
                            *(Block64 *)((char *)drawingNow + 20) = *(Block64 *)setMatrixUsed;
                            drawingNow->hasMatrixAddress = 0;
                        } else {
                            drawingNow->hasOwnMatrix = 0;
                            drawingNow->hasMatrixAddress = 0;
                        }
                    }
                } else if (polygonSet->batches) {
                    batch = (PolygonBatch *)polygonSet->batches[part];
                    if (batch) {
                        if (isSorted) {
                            AddMeshToDepthList(ownMatrixSet->worldMatrix, 0, batch, polygonSet, renderState, groupUsed, graphicsArg);
                        } else {
                            if (ownMatrixSet && ownMatrixSet->useFlags) {
                                ((Com26_2 *)deviceLocal)->m26(1, ownMatrixSet->worldMatrix);
                            }
                            if (!polygonSet->clipOn) {
                                *(int *)((char *)batch + 32) |= 4;
                            } else {
                                *(int *)((char *)batch + 32) &= ~0x4;
                            }
                            do {
                                resultKept = ((Com30_7 *)deviceLocal)->m30(*(int *)((char *)batch + 8), *(int *)((char *)batch + 12), *(int *)((char *)batch + 16), *(int *)((char *)batch + 20), *(int *)((char *)batch + 24), *(int *)((char *)batch + 28), (int)batch->drawFlags);
                                switch (resultKept) {
                                case 0:
                                    break;
                                case -0x7789fde4:
                                    CountBusyDraw(1, (int)graphicsArg);
                                    break;
                                default:
                                    CheckDirectXResult(resultKept, "C:\\lib\\src\\graphics\\dx_rendi.cpp", 0x7f7);
                                    resultKept = 0;
                                }
                            } while (resultKept);
                        }
                    }
                }
            }
            if (renderState) {
                *(int *)&renderState += 100;
            }
            if (groupUsed) {
                *(&groupUsed) += 56;
            }
        }
    }
    if (0) {
        sprintf((int)curLogLine, (int)"ASYNC COUNT %d \n", busyDrawCount);
        LogText((char *)curLogLine);
        busyDrawCount = 0;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Draws a polygon set when a scene has begun.
 * HOW: Direct3D 5 draws from batches, the first interface through execute buffers.
 * Entry: polygonSet the polygon set or 0; graphics the graphics record.
 * Exit: nothing. */
/* @implements 0x0068B099 ff7 DrawPolygonSetInScene */
void DrawPolygonSetInScene(DrawnPolygonSet *polygonSet, GraphicsState *graphics)
{
    if (polygonSet && graphics->sceneBegun) {
        if (graphics->useDirect3d2) {
            DrawPolygonSetByBatch(polygonSet, graphics);
        } else {
            DrawPolygonSetByBuffer(polygonSet, graphics);
        }
    }
}

/* WHAT IT DOES: Draws a polygon set without asking whether a scene has begun; used to switch
 *      settings.
 * HOW: As DrawPolygonSetInScene without its test.
 * Entry: polygonSet the polygon set or 0; graphics the graphics record.
 * Exit: nothing. */
/* @implements 0x0068B0DE ff7 DrawPolygonSetAnyTime */
void DrawPolygonSetAnyTime(DrawnPolygonSet *polygonSet, GraphicsState *graphics)
{
    if (polygonSet) {
        if (graphics->useDirect3d2) {
            DrawPolygonSetByBatch(polygonSet, graphics);
        } else {
            DrawPolygonSetByBuffer(polygonSet, graphics);
        }
    }
}

/* WHAT IT DOES: Draws the polygon set of a sprite.
 * HOW: Hands it to DrawPolygonSet, which goes through the driver.
 * Entry: sprite the sprite or 0; graphics the graphics record.
 * Exit: nothing. */
/* @implements 0x0068B117 ff7 DrawSpriteInScene */
void DrawSpriteInScene(SpriteInScene *sprite, GraphicsState *graphics)
{
    if (sprite) {
        DrawPolygonSet(sprite->polygonSet, graphics);
    }
}

/* WHAT IT DOES: Draws the polygon set that a model holds.
 * HOW: Hands it to DrawPolygonSet, which goes through the driver.
 * Entry: model the model or 0; graphics the graphics record.
 * Exit: nothing. */
/* @implements 0x0068B135 ff7 DrawModelPolygonSet */
void DrawModelPolygonSet(int model, GraphicsState *graphics)
{
    if (model) {
        DrawPolygonSet(*(int *)((char *)model + 4), graphics);
    }
}

/* WHAT IT DOES: Draws the polygon sets of all models of a list.
 * HOW: One after the other through DrawPolygonSet. Nothing calls it.
 * Entry: modelList the list or 0; graphics the graphics record.
 * Exit: nothing. */
/* @implements 0x0068B153 ff7 DrawModelListSets */
void DrawModelListSets(ModelSetList *modelList, GraphicsState *graphics)
{
    int model;

    if (modelList) {
        for (model = 0; model < modelList->modelCount; model++) {
            DrawPolygonSet(*(int *)((char *)modelList->models[model] + 4), graphics);
        }
    }
}

/* WHAT IT DOES: Notes the number of the pass and draws the empty set that starts it.
 * HOW: Pass 0 switches on the set of the solid drawings, pass 1 that of the blended ones, and
 *      the other one off. Other numbers are only noted.
 * Entry: pass the number of the pass; graphics the graphics record. Nothing happens outside a
 *        scene.
 * Exit: nothing. */
/* @implements 0x0068B19B ff7 StartDirect3dPass */
void StartDirect3dPass(int pass, GraphicsState *graphics)
{
    if (graphics && graphics->sceneBegun) {
        graphics->drawPass = pass;
        switch (pass) {
        case 0:
            graphics->solidPassStart->shown = 1;
            graphics->blendedPassStart->shown = 0.0f;
            DrawPolygonSet((int)graphics->solidPassStart, graphics);
            break;
        case 1:
            graphics->solidPassStart->shown = 0.0f;
            graphics->blendedPassStart->shown = 1;
            DrawPolygonSet((int)graphics->blendedPassStart, graphics);
        }
    }
}

/* WHAT IT DOES: Begins a scene on the device and starts a pass.
 * HOW: With Direct3D 5 the viewport is set first. The driver is asked to start the pass even
 *      when the scene could not begin; it does nothing then. When a scene is already running
 *      nothing is begun, but the mark for it is taken away.
 * Entry: pass the number of the first pass; graphics the graphics record.
 * Exit: 1 when the scene has begun, else 0. */
/* @implements 0x0068B247 ff7 BeginDirect3dScene */
int BeginDirect3dScene(int pass, GraphicsState *graphicsArg)
{
    int *oneDevice;
    int *newDevice;
    int begun;

    begun = 0;
    if (graphicsArg && !graphicsArg->sceneBegun) {
        if (graphicsArg->useDirect3d2) {
            if (SetDirect3d2Targets(0, 1, GetScreenSurface(1), graphicsArg->viewport2, graphicsArg)) {
                newDevice = graphicsArg->d3dDevice2;
                if (newDevice && CheckDirectXResult(((Com10_0 *)newDevice)->m10(), "C:\\lib\\src\\graphics\\dx_rendi.cpp", 0x89e)) {
                    begun = 1;
                }
            }
        } else {
            oneDevice = graphicsArg->d3dDevice;
            if (oneDevice && CheckDirectXResult(((Com19_0 *)oneDevice)->m19(), "C:\\lib\\src\\graphics\\dx_rendi.cpp", 0x8a9)) {
                begun = 1;
            }
        }
        graphicsArg->sceneBegun = begun;
        StartDrawPass(pass, graphicsArg);
    }
    graphicsArg->sceneBegun = begun;
    return begun;
}

/* WHAT IT DOES: Ends the scene on the device.
 * HOW: The mark that a scene is running is cleared only when the device agrees.
 * Entry: graphics the graphics record.
 * Exit: nothing. */
/* @implements 0x0068B34C ff7 EndDirect3dScene */
void EndDirect3dScene(SceneEndRecord *graphicsArg)
{
    int *this_device;
    int *device;

    if (graphicsArg && graphicsArg->sceneBegun) {
        if (graphicsArg->useDirect3d2) {
            device = graphicsArg->d3dDevice2;
            if (device && CheckDirectXResult(((Com11_0 *)device)->m11(), "C:\\lib\\src\\graphics\\dx_rendi.cpp", 0x8c2)) {
                graphicsArg->sceneBegun = 0;
            }
        } else {
            this_device = graphicsArg->d3dDevice;
            if (this_device && CheckDirectXResult(((Com20_0 *)this_device)->m20(), "C:\\lib\\src\\graphics\\dx_rendi.cpp", 0x8cc)) {
                graphicsArg->sceneBegun = 0;
            }
        }
    }
}

/* WHAT IT DOES: Draws one part that was noted for a later pass, through its execute buffer.
 * HOW: The matrix kept in the note is set, or the one whose address it holds. A texture whose
 *      surface reports itself lost is restored through RestoreLostTexture first. The part is
 *      left out when the restore fails. The buffer is executed without clipping when the
 *      polygon set does not ask for it.
 * Entry: drawing the note; graphics the graphics record.
 * Exit: the part is drawn. */
/* @implements 0x0068B402 ff7 DrawDeferredByBuffer */
void DrawDeferredByBuffer(DeferredBufferDrawing *drawing, GraphicsState *graphicsArg)
{
    int clipMode;
    int surfaceState;
    TextureOrDeviceCaps *oneTexture;
    int thisTextureMissing;
    int group;
    int theExecuteBuffer;
    int *device;
    DeferredBufferState *theRenderState;
    DeferredBufferSet *polygonSet;

    thisTextureMissing = 0;
    device = graphicsArg->d3dDevice;
    polygonSet = drawing->polygonSet;
    theRenderState = (DeferredBufferState *)(polygonSet->ownStates + drawing->partNumber * 100);
    if (drawing->hasOwnMatrix) {
        SetTransformMatrix(0, (int)drawing + 20, polygonSet->matrixSet, graphicsArg);
    }
    if (drawing->hasMatrixAddress) {
        SetTransformMatrix(0, drawing->matrixAddress, polygonSet->matrixSet, graphicsArg);
    }
    group = 0;
    if (polygonSet->polygonFile) {
        group = polygonSet->polygonFile->groups + drawing->partNumber * 56;
    }
    if (theRenderState) {
        oneTexture = (TextureOrDeviceCaps *)theRenderState->texture;
        if (oneTexture && *(int *)((char *)oneTexture + 8)) {
            surfaceState = ((Com24_0 *)*(int *)((char *)oneTexture + 8))->m24();
            if (surfaceState == -0x7789fe3e) {
                theRenderState->texture = (int)RestoreLostTexture(oneTexture);
                if (!theRenderState->texture) {
                    thisTextureMissing = 1;
                }
            }
        }
    }
    if (!thisTextureMissing) {
        theExecuteBuffer = polygonSet->executeBuffers[drawing->partNumber];
        if (theExecuteBuffer) {
            if (polygonSet->clipOn) {
                clipMode = 1;
            } else {
                clipMode = 2;
            }
            CheckDirectXResult(((Com8_3 *)device)->m8(theExecuteBuffer, (int)graphicsArg->viewport, clipMode), "C:\\lib\\src\\graphics\\dx_rendi.cpp", 0x937);
        }
    }
}

/* WHAT IT DOES: Draws a waiting part from its indexed batch.
 * HOW: The render state is sent, then the matrix kept in the note or the one whose address it
 *      holds. Clipping is asked for as the polygon set wants it. A draw answered with
 *      0x8876021C is counted by CountBusyDraw and tried again; any other error is reported and
 *      ends the loop. A lost texture is not looked for here.
 * Entry: drawing the note; graphics the graphics record.
 * Exit: the part is drawn. */
/* @implements 0x0068B573 ff7 DrawDeferredByBatch */
void DrawDeferredByBatch(DeferredBatchDrawing *drawing, GraphicsState *graphicsArg)
{
    int thisResult;
    int *device;
    DeferredBatch *theBatch;
    int theRenderState;
    DeferredBatchSet *polygonSet;

    device = graphicsArg->d3dDevice2;
    polygonSet = drawing->polygonSet;
    theRenderState = drawing->renderState;
    if (polygonSet->batches) {
        theBatch = (DeferredBatch *)polygonSet->batches[drawing->partNumber];
        if (theBatch) {
            BindRenderState(theRenderState, graphicsArg);
            if (drawing->hasOwnMatrix) {
                ((Com26_2 *)device)->m26(1, (int)drawing + 20);
            }
            if (drawing->hasMatrixAddress) {
                ((Com26_2 *)device)->m26(1, drawing->matrixAddress);
            }
            if (!polygonSet->clipOn) {
                theBatch->drawFlags |= 4;
            } else {
                theBatch->drawFlags &= ~0x4;
            }
            do {
                thisResult = ((Com30_7 *)device)->m30(theBatch->drawKind, theBatch->vertexType, theBatch->vertices, theBatch->vertexCount, theBatch->cornerNumbers, theBatch->cornerCount, theBatch->drawFlags);
                switch (thisResult) {
                case 0:
                    break;
                case -0x7789fde4:
                    CountBusyDraw(1, (int)graphicsArg);
                    break;
                default:
                    CheckDirectXResult(thisResult, "C:\\lib\\src\\graphics\\dx_rendi.cpp", 0x998);
                    thisResult = 0;
                }
            } while (thisResult);
        }
    }
}
