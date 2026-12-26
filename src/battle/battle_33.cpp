#include "game.h"

/* WHAT IT DOES: Finds the picture of a texture in a set of polygons by the texture's number.
 * HOW: Goes through the entries of 100 bytes and skips those without a texture. It counts the
 *      ones that do not fit, but nothing reads the count.
 * Entry: the number and the set of polygons.
 * Exit: the picture, or 0. */
/* @implements 0x005D19A0 ff7 FindTextureImageByNumber */
int FindTextureImageByNumber(int textureNumber, TextureSettingsList *settingsList)
{
    int index;
    int passed;
    int image;
    TextureSettingsEntry *entry;

    image = 0;
    passed = 0;
    entry = settingsList->textures;
    for (index = 0; index < settingsList->textureCount; index++) {
        if (entry->texture) {
            if (entry->textureNumber == textureNumber) {
                image = entry->texture->image;
                break;
            }
            passed++;
        }
        *(int *)&entry += 100;
    }
    return image;
}

/* WHAT IT DOES: Finds the drawing settings of a texture in a set of polygons by the texture's
 *      number.
 * HOW: Goes through the entries of 100 bytes and skips those without a texture. It counts the
 *      ones that do not fit, but nothing reads the count.
 * Entry: the number and the set of polygons.
 * Exit: the entry, or 0. */
/* @implements 0x005D1A1A ff7 FindTextureByNumber */
int FindTextureByNumber(int textureNumber, DrawnPolygonSet *polygonSet)
{
    int index;
    int passed;
    int entry;
    int result;

    passed = 0;
    result = 0;
    entry = (int)polygonSet->ownStates;
    for (index = 0; index < *(int *)((char *)polygonSet + 16); index++) {
        if (*(int *)((char *)entry + 20)) {
            if (*(int *)((char *)entry + 16) == textureNumber) {
                result = entry;
                break;
            }
            passed++;
        }
        *(&entry) += 100;
    }
    return result;
}

/* WHAT IT DOES: Puts three values in the draw state of the next effect model, where nothing
 *      reads them. Their purpose is not known.
 * HOW: Keeps the values and sets a mark that the next model clears.
 * Entry: the three values.
 * Exit: nothing; the values wait for the next model. */
/* @implements 0x005D1A8B ff7 SetNextModelVector */
void SetNextModelVector(int valueX, int valueY, int valueZ)
{
    nextModelVectorX = valueX;
    nextModelVectorY = valueY;
    nextModelVectorZ = valueZ;
    nextModelVectorSet = 1;
}

/* WHAT IT DOES: Puts a mode and a value in the draw state of the next effect model, where
 *      nothing reads them. Their purpose is not known.
 * HOW: Keeps the two and sets a mark that the next model clears.
 * Entry: the mode and the value.
 * Exit: nothing; the two wait for the next model. */
/* @implements 0x005D1AB4 ff7 SetNextModelMode */
void SetNextModelMode(int mode, int modeValue)
{
    nextModelMode = mode;
    nextModelModeValue = modeValue;
    nextModelModeSet = 1;
}

/* WHAT IT DOES: Makes the next effect model take its texture upside down, from a height that
 *      can be given.
 * HOW: Keeps the mode and the height, a float handed over as a whole word. The next model
 *      clears the mode.
 * Entry: the mode and the height.
 * Exit: nothing; the two wait for the next model. */
/* @implements 0x005D1AD4 ff7 SetNextModelTextureMirror */
void SetNextModelTextureMirror(int mirrorMode, int mirrorHeight)
{
    nextModelMirrorMode = mirrorMode;
    nextModelMirrorHeight = mirrorHeight;
}

/* WHAT IT DOES: Gives the next effect model another texture.
 * HOW: Takes the drawing settings out of a loaded texture. Does nothing when there is no
 *      texture or no settings.
 * Entry: the texture.
 * Exit: nothing; the settings wait for the next model. */
/* @implements 0x005D1AEA ff7 SetNextModelTexture */
void SetNextModelTexture(int texture)
{
    if (texture && *(int *)((char *)texture + 12)) {
        nextModelTexture = *(int *)((char *)texture + 12);
        nextModelTextureSet = 1;
    }
}

/* WHAT IT DOES: Draws a model of an effect with its fade, texture scroll, palette and mirror
 *      settings.
 * HOW: Adds an instance of the model to the drawing list with the present matrix. The fade is a
 *      level of 4096 or a brightness up to 128 that is doubled. The far colour tints the model;
 *      the software driver chooses its colour effect by that colour and by the fade. Then come
 *      the settings left for the next model. Each is cleared once it is used, and all of them
 *      are cleared while drawing is switched off. The low flags turn the axes of the matrix
 *      round.
 * Entry: the request, two values that are not read, and the packet pointer.
 * Exit: the packet pointer as it came in. */
/* @implements 0x005D1B14 ff7 DrawEffectModel */
PsxTexturedPacket *DrawEffectModel(ModelDrawRequest *request, int depthTable, int depthShift, PsxTexturedPacket *packet)
{
    int farColourKept;
    Matrix4 *mirrored;
    float scrollVWord;
    float curScrollU;
    int tintHeld;
    int curTexture;
    ModelDrawState *myDrawState;
    int textureNumber;
    int modelColour;
    int oneAlpha;
    int textureChoice;
    PsxTurnMatrix *matrix;
    Matrix4 *instance;
    GraphicsState *driver;
    DrawnPolygonSet *polygonSet;
    DrawingList *ownModel;

    if (!IsPrimitiveDrawingOn()) {
        nextModelVectorSet = 0;
        nextModelModeSet = 0;
        nextModelMirrorMode = 0;
        nextModelTextureSet = 0;
        return packet;
    }
    ownModel = request->model;
    if (ownModel && ownModel->contents) {
        matrix = PsxGetMatrix();
        driver = GetGraphicsState();
        polygonSet = (DrawnPolygonSet *)ownModel->contents;
        instance = AddInstance((InstanceList *)((int)polygonSet + 20), (InstancePool *)*(int *)((char *)polygonSet + 40));
        if (instance) {
            *(int *)&instance->m01 = 1;
            textureNumber = 0;
            curTexture = FindTextureByNumber(textureNumber, polygonSet);
            myDrawState = (ModelDrawState *)((int)instance + 76);
            if (request->flags & 0x80) {
                oneAlpha = FadeToAlpha(request->fade);
            } else if (request->fade < 128) {
                oneAlpha = request->fade * 2;
            } else {
                oneAlpha = 255;
            }
            farColourKept = PsxGetFarColour();
            modelColour = farColourKept;
            if (driver->driverKind == 1) {
                tintHeld = modelColour & 0xffffff;
                if (request->flags & 0x10) {
                    if (tintHeld) {
                        InitVertexEffect(11, myDrawState);
                    } else {
                        InitVertexEffect(12, myDrawState);
                    }
                } else if (tintHeld) {
                    if (oneAlpha == 255) {
                        InitVertexEffect(12, myDrawState);
                    } else {
                        InitVertexEffect(13, myDrawState);
                    }
                } else {
                    InitVertexEffect(12, myDrawState);
                }
                myDrawState->colour = modelColour;
                *(u8 *)((char *)myDrawState + 11) = oneAlpha;
            } else {
                if (modelColour == -0x1000000) {
                    InitVertexEffect(10, myDrawState);
                } else {
                    InitVertexEffect(9, myDrawState);
                }
                myDrawState->colour = modelColour;
                *(u8 *)((char *)myDrawState + 11) = oneAlpha;
            }
            textureChoice = request->texturePage & ~0x20;
            if (textureChoice && textureChoice < 2) {
                myDrawState->textureOn = 1;
                curTexture = *(int *)((char *)polygonSet + textureChoice * 4 + 156);
            }
            if (nextModelTextureSet) {
                myDrawState->textureOn = 1;
                curTexture = nextModelTexture;
                nextModelTextureSet = 0;
            }
            if (request->textureScroll) {
                myDrawState->scrollMode = 2;
                curScrollU = (float)(*(u16 *)((char *)request + 8) & 0xff);
                scrollVWord = (float)(*(u16 *)((char *)request + 8) >> 8);
                myDrawState->scrollU = curScrollU * 0.00390625f;
                myDrawState->scrollV = scrollVWord * 0.00390625f;
            } else {
                myDrawState->scrollMode = 1;
            }
            if (request->palette) {
                myDrawState->paletteOn = 1;
                myDrawState->palette = request->palette >> 6;
            } else {
                myDrawState->paletteOn = 0;
                myDrawState->palette = 0;
            }
            if (nextModelVectorSet) {
                myDrawState->vectorOn = 1;
                myDrawState->vectorX = nextModelVectorX;
                myDrawState->vectorY = nextModelVectorY;
                myDrawState->vectorZ = nextModelVectorZ;
                nextModelVectorSet = 0;
            }
            if (nextModelModeSet) {
                myDrawState->extraMode = nextModelMode;
                myDrawState->extraModeValue = nextModelModeValue;
                nextModelModeSet = 0;
            }
            if (nextModelMirrorMode) {
                myDrawState->mirrorMode = nextModelMirrorMode;
                *(int *)((char *)myDrawState + 40) = nextModelMirrorHeight;
                nextModelMirrorMode = 0;
            }
            myDrawState->texture = curTexture;
            PsxMatrixToTransposedFloat(matrix, (Matrix4 *)((int)instance + 12));
            if (request->flags & 7) {
                mirrored = (Matrix4 *)((int)instance + 12);
                if (request->flags & 1) {
                    mirrored->m00 = -mirrored->m00;
                    mirrored->m01 = -mirrored->m01;
                    mirrored->m02 = -mirrored->m02;
                }
                if (request->flags & 2) {
                    mirrored->m10 = -mirrored->m10;
                    mirrored->m11 = -mirrored->m11;
                    mirrored->m12 = -mirrored->m12;
                }
                if (request->flags & 4) {
                    mirrored->m20 = -mirrored->m20;
                    mirrored->m21 = -mirrored->m21;
                    mirrored->m22 = -mirrored->m22;
                }
            }
        }
    }
    return packet;
}

/* WHAT IT DOES: Draws one frame of a sprite animation as textured quads.
 * HOW: Looks up the frame, clamping its number to the last one, and goes through its pieces.
 *      For each it finds the texture set, gets a quad, and writes position, colour and texture
 *      coordinates of the four corners, turned round where the piece asks for it. Colours of
 *      128 and more become 255, others are doubled. Each empty if (0) is a test the compiler
 *      left out: no code of it is left, only a gap in the order the registers are used.
 * Entry: the sprite record, two values that are not read, the packet pointer.
 * Exit: the packet pointer as it came in. */
/* @implements 0x005D1F6B ff7 DrawEffectSpriteFrame */
PsxTexturedPacket *DrawEffectSpriteFrame(SpriteFrameRequest *request, int depthTable, int depthShift, PsxTexturedPacket *packet)
{
    int myPaletteRow;
    TextureImageData *imageHere;
    int paletteYNow;
    int ownPaletteX;
    float thisUpperV;
    SpriteFrameQuad *quadHere;
    float height;
    int index;
    float secondUKept;
    int blueHere;
    float firstU;
    int colour[1];
    int depthHeld;
    int ownGreen;
    float x;
    float myColumns;
    int curRed;
    float originV;
    float originU;
    float acrossU;
    float yNow;
    float oneWide;
    float spanV;
    float texelsDownWord;
    float bottomV;
    int textureIndex;
    int piecesLeftHere;
    SpriteAnimationPiece *piece;
    SpriteAnimationFrame *frameRef;
    int ownPaletteNow;
    int myFrameNumber;
    int added;
    GraphicsState *theDriver;
    PsxTurnMatrix *theMatrix;
    DrawingList *sheet;
    DrawingList *animationRef;

    if (!IsPrimitiveDrawingOn()) {
        return packet;
    }
    theMatrix = PsxGetMatrix();
    animationRef = request->animation;
    sheet = request->texture;
    if (animationRef && (sheet && (sheet->renderSet && sheet->renderSet->texture))) {
        myFrameNumber = request->frame;
        ownPaletteNow = 0;
        if (myFrameNumber & 0x8000) {
            ownPaletteNow = 1;
        }
        myFrameNumber &= ~0x8000;
        if (myFrameNumber >= animationRef->kind->frameCount) {
            myFrameNumber = animationRef->kind->frameCount - 1;
        }
        if (myFrameNumber >= 0 && myFrameNumber < animationRef->kind->frameCount) {
            theDriver = GetGraphicsState();
            frameRef = (SpriteAnimationFrame *)(animationRef->contents + myFrameNumber * 8);
            piece = frameRef->pieces;
            for (piecesLeftHere = frameRef->frameHeader->pieceCount; piecesLeftHere > 0; piecesLeftHere--) {
                if ((int)animationRef->renderSet > 1) {
                    sheet = 0;
                    for (textureIndex = 0; animationRef->renderSet; textureIndex++) {
                        if (piece->texturePage == *(int *)((char *)animationRef + textureIndex * 4 + 16)) {
                            sheet = (DrawingList *)*(int *)((char *)animationRef + textureIndex * 4 + 32);
                            break;
                        }
                    }
                }
                added = (int)AddSpriteInstance(sheet);
                if (added) {
                    depthHeld = 0;
                    curRed = request->red;
                    if (curRed >= 128) {
                        curRed = 255;
                    } else {
                        curRed *= 2;
                    }
                    ownGreen = request->green;
                    if (ownGreen >= 128) {
                        ownGreen = 255;
                    } else {
                        ownGreen *= 2;
                    }
                    blueHere = request->blue;
                    if (blueHere >= 128) {
                        blueHere = 255;
                    } else {
                        blueHere *= 2;
                    }
                    *(u8 *)((char *)colour + 2) = curRed;
                    *(u8 *)((char *)colour + 1) = ownGreen;
                    *(u8 *)colour = blueHere;
                    *(u8 *)((char *)colour + 3) = sheet->polygonSet->renderState->alpha;
                    x = (float)(piece->x * 8);
                    yNow = (float)(piece->y * 8);
                    oneWide = (float)((piece->width & 0xff) * 8);
                    height = (float)((piece->height & 0xff) * 8);
                    originU = (float)piece->u * sheet->texelWidth + sheet->texelWidth / 2.0f;
                    originV = (float)piece->v * sheet->texelHeight + sheet->texelHeight / 2.0f;
                    myColumns = (float)((piece->width & 0xff) - 1);
                    texelsDownWord = (float)((piece->height & 0xff) - 1);
                    acrossU = sheet->texelWidth * myColumns;
                    spanV = sheet->texelHeight * texelsDownWord;
                    index = 0;
                    quadHere = (SpriteFrameQuad *)*(int *)((char *)added + 8);
                    if (piece->mirrorFlags & 1) {
                        secondUKept = originU;
                        firstU = originU + acrossU;
                    } else {
                        firstU = originU;
                        secondUKept = originU + acrossU;
                    }
                    if (piece->mirrorFlags & 2) {
                        bottomV = originV;
                        thisUpperV = originV + spanV;
                    } else {
                        thisUpperV = originV;
                        bottomV = originV + spanV;
                    }
                    *(int *)((char *)quadHere + index * 12 + 12) = *(int *)&x;
                    *(int *)((char *)quadHere + index * 12 + 16) = *(int *)&yNow;
                    *(int *)((char *)quadHere + index * 12 + 20) = depthHeld;
                    *(int *)((char *)quadHere + index * 4 + 92) = colour[0];
                    *(int *)((char *)quadHere + index * 8 + 60) = *(int *)&firstU;
                    *(int *)((char *)quadHere + index * 8 + 64) = *(int *)&thisUpperV;
                    index++;
                    *(int *)((char *)quadHere + index * 12 + 12) = *(int *)&x;
                    *(float *)((char *)quadHere + index * 12 + 16) = yNow + height;
                    *(int *)((char *)quadHere + index * 12 + 20) = depthHeld;
                    *(int *)((char *)quadHere + index * 4 + 92) = colour[0];
                    *(int *)((char *)quadHere + index * 8 + 60) = *(int *)&firstU;
                    *(int *)((char *)quadHere + index * 8 + 64) = *(int *)&bottomV;
                    index++;
                    *(float *)((char *)quadHere + index * 12 + 12) = x + oneWide;
                    *(int *)((char *)quadHere + index * 12 + 16) = *(int *)&yNow;
                    *(int *)((char *)quadHere + index * 12 + 20) = depthHeld;
                    *(int *)((char *)quadHere + index * 4 + 92) = colour[0];
                    *(int *)((char *)quadHere + index * 8 + 60) = *(int *)&secondUKept;
                    *(int *)((char *)quadHere + index * 8 + 64) = *(int *)&thisUpperV;
                    index++;
                    *(float *)((char *)quadHere + index * 12 + 12) = x + oneWide;
                    *(float *)((char *)quadHere + index * 12 + 16) = yNow + height;
                    *(int *)((char *)quadHere + index * 12 + 20) = depthHeld;
                    *(int *)((char *)quadHere + index * 4 + 92) = colour[0];
                    *(int *)((char *)quadHere + index * 8 + 60) = *(int *)&secondUKept;
                    *(int *)((char *)quadHere + index * 8 + 64) = *(int *)&bottomV;
                    if (ownPaletteNow) {
                        quadHere->palette = request->palette >> 6;
                    } else {
                        imageHere = sheet->renderSet->texture->image;
                        ownPaletteX = (piece->palette & 0x3f) * 16;
                        paletteYNow = piece->palette >> 6;
                        if (0) {
                            /* left out by the compiler */
                        }
                        if (0) {
                            /* left out by the compiler */
                        }
                        myPaletteRow = paletteYNow - imageHere->firstPaletteRow;
                        if (myPaletteRow < 0) {
                            myPaletteRow = 0;
                        }
                        quadHere->palette = myPaletteRow;
                    }
                    PsxMatrixToTransposedFloat(theMatrix, (Matrix4 *)(added + 12));
                }
                piece++;
            }
        }
    }
    return packet;
}

/* WHAT IT DOES: Draws one sprite as a textured quad.
 * HOW: Takes the texture page and the palette from the sprite record, gets a quad, and writes
 *      position, colour and texture coordinates of its four corners. The palette counts from
 *      the first one of the texture. The page is worked out for pictures of 4 and 8 bits, but
 *      nothing reads it. Colours of 128 and more become 255, others are doubled. Each empty if
 *      (0) is a test the compiler left out: no code of it is left, only a gap in the order the
 *      registers are used.
 * Entry: the sprite record, two values that are not read, the packet pointer.
 * Exit: the packet pointer as it came in. */
/* @implements 0x005D2532 ff7 DrawEffectSprite */
PsxTexturedPacket *DrawEffectSprite(SpriteRectRequest *request, int depthTable, int depthShift, PsxTexturedPacket *packet)
{
    MemoryBlock *upperV;
    SpriteRectQuad *thisQuad;
    float height;
    int index;
    float secondUKept;
    int blue;
    int firstU;
    int colourBytes[1];
    int thisDepth;
    int green;
    float x;
    float myColumns;
    int red;
    float originV;
    float originU;
    float acrossU;
    float yNow;
    float oneWide;
    float spanV;
    float texelsDownWord;
    float bottomV;
    SpriteSheetImage *myImage;
    int paletteY;
    int paletteX;
    PsxTurnMatrix *matrixKept;
    int paletteRowHere;
    DrawingList *textureHere;
    int instanceHere;
    int blendMode;
    int pageNumber;

    if (!IsPrimitiveDrawingOn()) {
        return packet;
    }
    textureHere = request->texture;
    if (textureHere) {
        myImage = (SpriteSheetImage *)*(int *)((char *)*(int *)((char *)*(int *)((char *)textureHere + 12) + 20) + 132);
        switch (myImage->bitsPerPixel) {
        case 4:
            blendMode = (request->texturePage & 0x60) >> 5;
            pageNumber = request->texturePage & ~0x60;
            break;
        case 8:
            blendMode = (request->texturePage & 0x180) >> 7;
            pageNumber = request->texturePage & ~0x180;
        }
        paletteX = (request->palette & 0x3f) * 16;
        paletteY = request->palette >> 6;
        if (0) {
            /* left out by the compiler */
        }
        if (0) {
            /* left out by the compiler */
        }
        paletteRowHere = paletteY - (int)myImage->firstPaletteRow;
        if (paletteRowHere < 0) {
            paletteRowHere = 0;
        }
        matrixKept = PsxGetMatrix();
        instanceHere = (int)AddSpriteInstance(textureHere);
        if (instanceHere) {
            thisDepth = 0;
            red = request->red;
            if (red >= 128) {
                red = 255;
            } else {
                red *= 2;
            }
            green = request->green;
            if (green >= 128) {
                green = 255;
            } else {
                green *= 2;
            }
            blue = request->blue;
            if (blue >= 128) {
                blue = 255;
            } else {
                blue *= 2;
            }
            *(u8 *)((char *)colourBytes + 2) = red;
            *(u8 *)((char *)colourBytes + 1) = green;
            *(u8 *)colourBytes = blue;
            *(u8 *)((char *)colourBytes + 3) = *(u8 *)((char *)*(int *)((char *)*(int *)((char *)textureHere + 20) + 52) + 92);
            x = (float)(request->x * 8);
            yNow = (float)(request->y * 8);
            oneWide = (float)((request->width & 0xff) * 8);
            height = (float)((request->height & 0xff) * 8);
            originU = (float)request->u * textureHere->texelWidth + textureHere->texelWidth / 2.0f;
            originV = (float)request->v * textureHere->texelHeight + textureHere->texelHeight / 2.0f;
            myColumns = (float)(request->width - 1);
            texelsDownWord = (float)(request->height - 1);
            acrossU = textureHere->texelWidth * myColumns;
            spanV = textureHere->texelHeight * texelsDownWord;
            index = 0;
            thisQuad = (SpriteRectQuad *)*(int *)((char *)instanceHere + 8);
            firstU = *(int *)&originU;
            secondUKept = originU + acrossU;
            upperV = (MemoryBlock *)*(int *)&originV;
            bottomV = originV + spanV;
            *(int *)((char *)thisQuad + index * 12 + 12) = *(int *)&x;
            *(int *)((char *)thisQuad + index * 12 + 16) = *(int *)&yNow;
            *(int *)((char *)thisQuad + index * 12 + 20) = thisDepth;
            *(int *)((char *)thisQuad + index * 4 + 92) = colourBytes[0];
            *(int *)((char *)thisQuad + index * 8 + 60) = firstU;
            *(int *)((char *)thisQuad + index * 8 + 64) = (int)upperV;
            index++;
            *(int *)((char *)thisQuad + index * 12 + 12) = *(int *)&x;
            *(float *)((char *)thisQuad + index * 12 + 16) = yNow + height;
            *(int *)((char *)thisQuad + index * 12 + 20) = thisDepth;
            *(int *)((char *)thisQuad + index * 4 + 92) = colourBytes[0];
            *(int *)((char *)thisQuad + index * 8 + 60) = firstU;
            *(int *)((char *)thisQuad + index * 8 + 64) = *(int *)&bottomV;
            index++;
            *(float *)((char *)thisQuad + index * 12 + 12) = x + oneWide;
            *(int *)((char *)thisQuad + index * 12 + 16) = *(int *)&yNow;
            *(int *)((char *)thisQuad + index * 12 + 20) = thisDepth;
            *(int *)((char *)thisQuad + index * 4 + 92) = colourBytes[0];
            *(int *)((char *)thisQuad + index * 8 + 60) = *(int *)&secondUKept;
            *(int *)((char *)thisQuad + index * 8 + 64) = (int)upperV;
            index++;
            *(float *)((char *)thisQuad + index * 12 + 12) = x + oneWide;
            *(float *)((char *)thisQuad + index * 12 + 16) = yNow + height;
            *(int *)((char *)thisQuad + index * 12 + 20) = thisDepth;
            *(int *)((char *)thisQuad + index * 4 + 92) = colourBytes[0];
            *(int *)((char *)thisQuad + index * 8 + 60) = *(int *)&secondUKept;
            *(int *)((char *)thisQuad + index * 8 + 64) = *(int *)&bottomV;
            thisQuad->palette = paletteRowHere;
            PsxMatrixToTransposedFloat(matrixKept, (Matrix4 *)(instanceHere + 12));
        }
    }
    return packet;
}
