#include "game.h"

/* WHAT IT DOES: Hands the texture in use to the renderer and chooses the routines for the
 *      triangles that come.
 * HOW: With a texture its texels, its palette and its size go to the raster record and to the
 *      vertex data; the size is turned into floats by a table, and the width is kept as a whole
 *      number for the sprites. Then ChooseTriangleRoutines picks the routines by the flags of
 *      the shapes.
 * Entry: the kind of shape and the graphics record.
 * Exit: the renderer is ready to draw. */
/* @implements 0x006ACBD0 ff7 PrepareSoftwareTriangles */
void PrepareSoftwareTriangles(SoftwareShapeKind *shapeKind, GraphicsState *graphics)
{
    SoftwareRasterState *raster_state_here;
    int heightValue;
    GraphicsPools *image;
    VertexRenderData *vertexOutput;
    int textureWidth;
    SoftwareTexture *myTexture;
    SoftwareRenderState *state;
    SoftwareRendererData *renderer;
    int *drawData;

    state = graphics->featureStates;
    renderer = graphics->softwareRenderer;
    drawData = (int *)((int)renderer + 56);
    myTexture = state->texture;
    if (myTexture) {
        image = myTexture->image;
        vertexOutput = renderer->vertexData;
        raster_state_here = renderer->rasterState;
        textureWidth = drawData[image->imageWidth + 2542];
        heightValue = drawData[image->imageHeight + 2542];
        if (*(int *)((char *)myTexture->pixelFormat + 16)) {
            SetRasterPaletteTexture(myTexture, raster_state_here);
        } else {
            SetRasterTexture(myTexture, raster_state_here);
        }
        SetVertexTextureSize(textureWidth, (MemoryBlock *)heightValue, vertexOutput);
        vertexOutput->texelRowLength = image->imageWidth;
    }
    ChooseTriangleRoutines(shapeKind->drawFlags, state, (TriangleRoutineSet *)((int)drawData + 340));
}

/* WHAT IT DOES: Sets the state for untextured shapes on the screen.
 * HOW: When the shapes have a render state it is put in force by UsePlainRenderState; then
 *      PrepareSoftwareTriangles chooses the routines.
 * Entry: the kind of shape, the list, which is not used, and the graphics record.
 * Exit: the shapes can be drawn. */
/* @implements 0x006ACCC8 ff7 SetSoftwareUntextured2dState */
void SetSoftwareUntextured2dState(SoftwareShapeKind *shapeKind, int shapeList, GraphicsState *graphics)
{
    int renderState;

    if (shapeKind->hasRenderState) {
        renderState = shapeKind->renderState;
        UsePlainRenderState(renderState, graphics);
    }
    PrepareSoftwareTriangles(shapeKind, graphics);
}

/* WHAT IT DOES: Sets the state for textured shapes on the screen.
 * HOW: When the shapes have a render state it is put in force by UseTexturedRenderState; then
 *      PrepareSoftwareTriangles chooses the routines.
 * Entry: the kind of shape, the list, which is not used, and the graphics record.
 * Exit: the shapes can be drawn. */
/* @implements 0x006ACD02 ff7 SetSoftwareTextured2dState */
void SetSoftwareTextured2dState(SoftwareShapeKind *shapeKind, int shapeList, GraphicsState *graphics)
{
    int renderState;

    if (shapeKind->hasRenderState) {
        renderState = shapeKind->renderState;
        UseTexturedRenderState(renderState, graphics);
    }
    PrepareSoftwareTriangles(shapeKind, graphics);
}

/* WHAT IT DOES: Sets the state for shapes on the screen with one palette.
 * HOW: The same as for other textured shapes: the render state is put in force by
 *      UseTexturedRenderState, and PrepareSoftwareTriangles chooses the routines.
 * Entry: the kind of shape, the list, which is not used, and the graphics record.
 * Exit: the shapes can be drawn. */
/* @implements 0x006ACD3C ff7 SetSoftwarePaletted2dState */
void SetSoftwarePaletted2dState(SoftwareShapeKind *shapeKind, int shapeList, GraphicsState *graphics)
{
    int renderState;

    if (shapeKind->hasRenderState) {
        renderState = shapeKind->renderState;
        UseTexturedRenderState(renderState, graphics);
    }
    PrepareSoftwareTriangles(shapeKind, graphics);
}

/* WHAT IT DOES: Sets the state for shapes on the screen with several palettes.
 * HOW: The same work as SetSoftwarePaletted2dState; the palettes are chosen while the shapes
 *      are drawn.
 * Entry: the kind of shape, the list, which is not used, and the graphics record.
 * Exit: the shapes can be drawn. */
/* @implements 0x006ACD76 ff7 SetSoftwarePaletted2dStateToo */
void SetSoftwarePaletted2dStateToo(SoftwareShapeKind *shapeKind, int shapeList, GraphicsState *graphics)
{
    int renderState;

    if (shapeKind->hasRenderState) {
        renderState = shapeKind->renderState;
        UseTexturedRenderState(renderState, graphics);
    }
    PrepareSoftwareTriangles(shapeKind, graphics);
}

/* WHAT IT DOES: Draws untextured shapes on the screen, flat or smooth.
 * HOW: A shape whose kind of primitive is above 7 counts as two triangles. All go to
 *      DrawIndexedTriangles at once.
 * Entry: the kind of shape, which is not used, the list, and the graphics record.
 * Exit: the shapes are in the picture. */
/* @implements 0x006ACDB0 ff7 DrawSoftwareUntextured2d */
void DrawSoftwareUntextured2d(int shapeKind, SoftwareUntexturedList2d *shapeList, GraphicsState *graphics)
{
    DrawIndexedTriangles(0, shapeList->vertexCount, shapeList->cornerNumbers, *shapeList->shapeForm <= 7 ? shapeList->shapeCount : shapeList->shapeCount * 2, (DrawVertex *)shapeList->vertices, graphics);
}

/* WHAT IT DOES: Draws textured shapes on the screen.
 * HOW: A shape whose kind of primitive is above 7 counts as two triangles. With the flag
 *      0x100000 the two blend tables are exchanged for this time by those that take a quarter
 *      of the texture and three quarters of the picture.
 * Entry: the kind of shape, the list, and the graphics record.
 * Exit: the shapes are in the picture; the tables for half and half are in use again. */
/* @implements 0x006ACE00 ff7 DrawSoftwareTextured2d */
void DrawSoftwareTextured2d(TexturedShapeKind *shapeKind, SoftwareTexturedList2d *shapeList, GraphicsState *graphics)
{
    SoftwareRasterState *theRasterState;
    SoftwareRendererData *renderer;
    int triangleCount;

    if (shapeKind->drawFlags & 0x100000) {
        renderer = graphics->softwareRenderer;
        theRasterState = renderer->rasterState;
        theRasterState->halfColours = renderer->quarterColours;
        theRasterState->doubledColours = renderer->threeQuarterColours;
        if (*shapeList->shapeForm <= 7) {
            triangleCount = shapeList->shapeCount;
        } else {
            triangleCount = shapeList->shapeCount * 2;
        }
        DrawIndexedTriangles(0, shapeList->vertexCount, shapeList->cornerNumbers, triangleCount, (DrawVertex *)shapeList->vertices, graphics);
        theRasterState->halfColours = renderer->halfColours;
        theRasterState->doubledColours = renderer->doubledColours;
    } else {
        if (*shapeList->shapeForm <= 7) {
            triangleCount = shapeList->shapeCount;
        } else {
            triangleCount = shapeList->shapeCount * 2;
        }
        DrawIndexedTriangles(0, shapeList->vertexCount, shapeList->cornerNumbers, triangleCount, (DrawVertex *)shapeList->vertices, graphics);
    }
}

/* WHAT IT DOES: Draws shapes on the screen that have a palette each, as sprites where that can
 *      be done.
 * HOW: Without a render state nothing is drawn. With the flag 0x1000000 every shape is drawn
 *      alone: the colours of its palette are multiplied by the colour of its first corner and
 *      written to the texture first. Without it shapes that follow each other with the same
 *      palette are drawn together. A shape whose kind of primitive is above 7 counts as two
 *      triangles. Shapes of two triangles with one of the flags 0xE0 go to DrawSoftwareSprites;
 *      when that has no routine for the case they are drawn as triangles.
 * Entry: the kind of shape, the list, and the graphics record.
 * Exit: the shapes are in the picture. */
/* @implements 0x006ACF13 ff7 DrawSoftwarePaletted2d */
void DrawSoftwarePaletted2d(SoftwareShapeKind *shapeKind, SoftwarePalettedList2d *shapeList, GraphicsState *graphics)
{
    int thisTintColour;
    int tintHeld[4];
    int firstEntry;
    int texturePalette;
    DrawVertex *theGroupStart;
    int vertexTotal;
    int shapeTotal;
    PalettedForm2d *shapeForm;
    int curChosenPalette;
    int myIndexTotal;
    RenderStateForm *renderState;
    DrawVertex *vertices;
    int flags;
    int triangleCount;
    u8 *ownPaletteNumbers;
    int shapesLeft;

    flags = shapeKind->drawFlags;
    shapeForm = shapeList->shapeForm;
    if (shapeKind->hasRenderState) {
        renderState = (RenderStateForm *)shapeKind->renderState;
        ownPaletteNumbers = shapeList->paletteNumbers;
        vertices = (DrawVertex *)shapeList->vertices;
        shapesLeft = shapeList->shapeCount;
        if (shapeKind->drawFlags & 0x1000000) {
            while (shapesLeft > 0) {
                shapeTotal = 0;
                theGroupStart = vertices;
                vertexTotal = shapeForm->verticesPerShape;
                myIndexTotal = shapeForm->indicesPerShape;
                curChosenPalette = *ownPaletteNumbers;
                texturePalette = *(int *)((char *)*(int *)((char *)renderState + 20) + 140);
                if (curChosenPalette >= 0 && curChosenPalette < *(int *)((char *)texturePalette + 12)) {
                } else {
                    curChosenPalette = 0;
                }
                firstEntry = curChosenPalette * *(int *)((char *)texturePalette + 16);
                thisTintColour = theGroupStart->colour;
                ColourToFloats(thisTintColour, (FloatColour *)tintHeld);
                MultiplyPaletteColours((int)tintHeld, curChosenPalette, texturePalette);
                WriteTexturePalette(firstEntry, *(int *)((char *)texturePalette + 16), *(int *)((char *)texturePalette + 24), firstEntry, (WritablePaletteTexture *)*(int *)((char *)renderState + 20));
                SelectTexturePalette(curChosenPalette, renderState);
                PrepareSoftwareTriangles(shapeKind, graphics);
                ownPaletteNumbers++;
                shapeTotal++;
                *(int *)&vertices += shapeForm->verticesPerShape * shapeTotal * 32;
                shapesLeft -= shapeTotal;
                if (shapeForm->primitiveKind <= 7) {
                    triangleCount = shapeTotal;
                    DrawIndexedTriangles(0, vertexTotal, shapeList->cornerNumbers, triangleCount, theGroupStart, graphics);
                } else {
                    triangleCount = shapeTotal * 2;
                    if (flags & 0xe0) {
                        if (DrawSoftwareSprites(flags, shapeTotal, (int)shapeList->cornerNumbers, theGroupStart, graphics)) {
                        } else {
                            DrawIndexedTriangles(0, vertexTotal, shapeList->cornerNumbers, triangleCount, theGroupStart, graphics);
                        }
                    } else {
                        DrawIndexedTriangles(0, vertexTotal, shapeList->cornerNumbers, triangleCount, theGroupStart, graphics);
                    }
                }
            }
        } else {
            while (shapesLeft > 0) {
                shapeTotal = 0;
                theGroupStart = vertices;
                vertexTotal = shapeForm->verticesPerShape;
                myIndexTotal = shapeForm->indicesPerShape;
                curChosenPalette = *ownPaletteNumbers;
                SelectTexturePalette(curChosenPalette, renderState);
                PrepareSoftwareTriangles(shapeKind, graphics);
                ownPaletteNumbers++;
                shapeTotal++;
                while (shapeTotal < shapesLeft) {
                    if (curChosenPalette == *ownPaletteNumbers) {
                        vertexTotal += shapeForm->verticesPerShape;
                        myIndexTotal += shapeForm->indicesPerShape;
                        ownPaletteNumbers++;
                        shapeTotal++;
                    } else {
                        break;
                    }
                }
                *(int *)&vertices += shapeForm->verticesPerShape * shapeTotal * 32;
                shapesLeft -= shapeTotal;
                if (shapeForm->primitiveKind <= 7) {
                    triangleCount = shapeTotal;
                    DrawIndexedTriangles(0, vertexTotal, shapeList->cornerNumbers, triangleCount, theGroupStart, graphics);
                } else {
                    triangleCount = shapeTotal * 2;
                    if (flags & 0xe0) {
                        if (DrawSoftwareSprites(flags, shapeTotal, (int)shapeList->cornerNumbers, theGroupStart, graphics)) {
                        } else {
                            DrawIndexedTriangles(0, vertexTotal, shapeList->cornerNumbers, triangleCount, theGroupStart, graphics);
                        }
                    } else {
                        DrawIndexedTriangles(0, vertexTotal, shapeList->cornerNumbers, triangleCount, theGroupStart, graphics);
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Sets the matrix and the state for untextured shapes of a model.
 * HOW: The world matrix is the one of the shapes, or stands in another place when they say so.
 *      It is multiplied with a matrix of the graphics record to the one that takes vertices to
 *      the screen, and both go to the vertex data. Then the render state is put in force by
 *      UsePlainRenderState and PrepareSoftwareTriangles chooses the routines.
 * Entry: the kind of shape, the list with the matrix, and the graphics record.
 * Exit: the shapes can be drawn. */
/* @implements 0x006AD2B7 ff7 SetSoftwareUntextured3dState */
void SetSoftwareUntextured3dState(SoftwareShapeKind *shapeKind, SoftwareUntexturedMatrixList *shapeList, GraphicsState *graphics)
{
    int thisRenderState;
    int toScreen;
    UntexturedModelForm *shapeForm;
    int modelMatrix;
    SoftwareRendererData *renderer;

    renderer = graphics->softwareRenderer;
    shapeForm = shapeList->shapeForm;
    if (shapeForm->outsideMatrixUsed) {
        modelMatrix = shapeForm->outsideMatrix;
    } else {
        modelMatrix = (int)shapeForm + 160;
    }
    toScreen = (int)renderer + 0x27b0;
    MultiplyByTransposedMatrix(modelMatrix, (int)graphics + 0x8d0, toScreen);
    SetVertexMatrices(modelMatrix, toScreen, renderer->vertexData);
    if (shapeKind->hasRenderState) {
        thisRenderState = shapeKind->renderState;
        UsePlainRenderState(thisRenderState, graphics);
    }
    PrepareSoftwareTriangles(shapeKind, graphics);
}

/* WHAT IT DOES: Draws untextured shapes of a model, flat or smooth.
 * HOW: A shape whose kind of primitive is above 7 counts as two triangles. The vertices are
 *      transformed and drawn by DrawIndexedTriangles.
 * Entry: the kind of shape, which is not used, the list, and the graphics record.
 * Exit: the shapes are in the picture. */
/* @implements 0x006AD36E ff7 DrawSoftwareUntextured3d */
void DrawSoftwareUntextured3d(int shapeKind, SoftwareUntexturedList3d *shapeList, GraphicsState *graphics)
{
    DrawIndexedTriangles(1, shapeList->vertexCount, shapeList->cornerNumbers, *shapeList->shapeForm <= 7 ? shapeList->shapeCount : shapeList->shapeCount * 2, (DrawVertex *)shapeList->vertices, graphics);
}

/* WHAT IT DOES: Sets the matrix and the state for textured shapes of a model.
 * HOW: The world matrix is the one of the shapes, or stands in another place when they say so.
 *      It is multiplied with a matrix of the graphics record to the one that takes vertices to
 *      the screen, and both go to the vertex data. Then the render state is put in force by
 *      UseTexturedRenderState and PrepareSoftwareTriangles chooses the routines.
 * Entry: the kind of shape, the list with the matrix, and the graphics record.
 * Exit: the shapes can be drawn. */
/* @implements 0x006AD3BE ff7 SetSoftwareTextured3dState */
void SetSoftwareTextured3dState(SoftwareShapeKind *shapeKind, SoftwareTexturedMatrixList *shapeList, GraphicsState *graphics)
{
    int thisRenderState;
    int toScreen;
    TexturedModelForm *shapeForm;
    int modelMatrix;
    SoftwareRendererData *renderer;

    renderer = graphics->softwareRenderer;
    shapeForm = shapeList->shapeForm;
    if (shapeForm->outsideMatrixUsed) {
        modelMatrix = shapeForm->outsideMatrix;
    } else {
        modelMatrix = (int)shapeForm + 160;
    }
    toScreen = (int)renderer + 0x27b0;
    MultiplyByTransposedMatrix(modelMatrix, (int)graphics + 0x8d0, toScreen);
    SetVertexMatrices(modelMatrix, toScreen, renderer->vertexData);
    if (shapeKind->hasRenderState) {
        thisRenderState = shapeKind->renderState;
        UseTexturedRenderState(thisRenderState, graphics);
    }
    PrepareSoftwareTriangles(shapeKind, graphics);
}

/* WHAT IT DOES: Sets the matrix and the state for shapes of a model with one palette.
 * HOW: The world matrix is the one of the shapes, or stands in another place when they say so.
 *      It is multiplied with a matrix of the graphics record to the one that takes vertices to
 *      the screen, and both go to the vertex data. Then the render state is put in force by
 *      UseTexturedRenderState and PrepareSoftwareTriangles chooses the routines.
 * Entry: the kind of shape, the list with the matrix, and the graphics record.
 * Exit: the shapes can be drawn. */
/* @implements 0x006AD475 ff7 SetSoftwarePaletted3dState */
void SetSoftwarePaletted3dState(SoftwareShapeKind *shapeKind, SoftwarePalettedMatrixList *shapeList, GraphicsState *graphics)
{
    int thisRenderState;
    int toScreen;
    PalettedModelForm *shapeForm;
    int modelMatrix;
    SoftwareRendererData *renderer;

    renderer = graphics->softwareRenderer;
    shapeForm = shapeList->shapeForm;
    if (shapeForm->outsideMatrixUsed) {
        modelMatrix = shapeForm->outsideMatrix;
    } else {
        modelMatrix = (int)shapeForm + 160;
    }
    toScreen = (int)renderer + 0x27b0;
    MultiplyByTransposedMatrix(modelMatrix, (int)graphics + 0x8d0, toScreen);
    SetVertexMatrices(modelMatrix, toScreen, renderer->vertexData);
    if (shapeKind->hasRenderState) {
        thisRenderState = shapeKind->renderState;
        UseTexturedRenderState(thisRenderState, graphics);
    }
    PrepareSoftwareTriangles(shapeKind, graphics);
}

/* WHAT IT DOES: Sets the matrix and the state for shapes of a model with several palettes.
 * HOW: The same work as SetSoftwarePaletted3dState; the palettes are chosen while the shapes
 *      are drawn. The world matrix is the one of the shapes, or stands in another place when
 *      they say so. It is multiplied with a matrix of the graphics record to the one that takes
 *      vertices to the screen, and both go to the vertex data. Then the render state is put in
 *      force by UseTexturedRenderState and PrepareSoftwareTriangles chooses the routines.
 * Entry: the kind of shape, the list with the matrix, and the graphics record.
 * Exit: the shapes can be drawn. */
/* @implements 0x006AD52C ff7 SetSoftwarePaletted3dStateToo */
void SetSoftwarePaletted3dStateToo(SoftwareShapeKind *shapeKind, SoftwarePalettedMatrixListToo *shapeList, GraphicsState *graphics)
{
    int thisRenderState;
    int toScreen;
    PalettedModelFormToo *shapeForm;
    int modelMatrix;
    SoftwareRendererData *renderer;

    renderer = graphics->softwareRenderer;
    shapeForm = shapeList->shapeForm;
    if (shapeForm->outsideMatrixUsed) {
        modelMatrix = shapeForm->outsideMatrix;
    } else {
        modelMatrix = (int)shapeForm + 160;
    }
    toScreen = (int)renderer + 0x27b0;
    MultiplyByTransposedMatrix(modelMatrix, (int)graphics + 0x8d0, toScreen);
    SetVertexMatrices(modelMatrix, toScreen, renderer->vertexData);
    if (shapeKind->hasRenderState) {
        thisRenderState = shapeKind->renderState;
        UseTexturedRenderState(thisRenderState, graphics);
    }
    PrepareSoftwareTriangles(shapeKind, graphics);
}

/* WHAT IT DOES: Draws textured shapes of a model.
 * HOW: A shape whose kind of primitive is above 7 counts as two triangles. The vertices are
 *      transformed and drawn by DrawIndexedTriangles.
 * Entry: the kind of shape, which is not used, the list, and the graphics record.
 * Exit: the shapes are in the picture. */
/* @implements 0x006AD5E3 ff7 DrawSoftwareTextured3d */
void DrawSoftwareTextured3d(int shapeKind, SoftwareTexturedList3d *shapeList, GraphicsState *graphics)
{
    DrawIndexedTriangles(1, shapeList->vertexCount, shapeList->cornerNumbers, *shapeList->shapeForm <= 7 ? shapeList->shapeCount : shapeList->shapeCount * 2, (DrawVertex *)shapeList->vertices, graphics);
}

/* WHAT IT DOES: Draws shapes of a model that have a palette each.
 * HOW: Without a render state nothing is drawn. Shapes that follow each other with the same
 *      palette are drawn together; for each group the palette is chosen and the texture handed
 *      on again. A shape whose kind of primitive is above 7 counts as two triangles.
 * Entry: the kind of shape, the list, and the graphics record.
 * Exit: the shapes are in the picture. */
/* @implements 0x006AD633 ff7 DrawSoftwarePaletted3d */
void DrawSoftwarePaletted3d(SoftwareShapeKind *shapeKind, SoftwarePalettedList3d *shapeList, GraphicsState *graphics)
{
    DrawVertex *theGroupStart;
    int vertexTotal;
    int shapeTotal;
    PalettedForm3d *shapeForm;
    int curChosenPalette;
    int myIndexTotal;
    RenderStateForm *renderState;
    DrawVertex *vertices;
    int triangleCount;
    u8 *ownPaletteNumbers;
    int shapesLeft;

    shapeForm = shapeList->shapeForm;
    if (shapeKind->hasRenderState) {
        renderState = (RenderStateForm *)shapeKind->renderState;
        ownPaletteNumbers = shapeList->paletteNumbers;
        vertices = (DrawVertex *)shapeList->vertices;
        shapesLeft = shapeList->shapeCount;
        while (shapesLeft > 0) {
            shapeTotal = 0;
            theGroupStart = vertices;
            vertexTotal = shapeForm->verticesPerShape;
            myIndexTotal = shapeForm->indicesPerShape;
            curChosenPalette = (int)((void *)*ownPaletteNumbers);
            SelectTexturePalette(curChosenPalette, renderState);
            PrepareSoftwareTriangles(shapeKind, graphics);
            ownPaletteNumbers++;
            shapeTotal++;
            while (shapeTotal < shapesLeft) {
                if (curChosenPalette == *ownPaletteNumbers) {
                    vertexTotal += shapeForm->verticesPerShape;
                    myIndexTotal += shapeForm->indicesPerShape;
                    ownPaletteNumbers++;
                    shapeTotal++;
                } else {
                    break;
                }
            }
            *(int *)&vertices += shapeForm->verticesPerShape * shapeTotal * 32;
            shapesLeft -= shapeTotal;
            if (shapeForm->primitiveKind <= 7) {
                triangleCount = shapeTotal;
            } else {
                triangleCount = shapeTotal * 2;
            }
            DrawIndexedTriangles(1, vertexTotal, shapeList->cornerNumbers, triangleCount, theGroupStart, graphics);
        }
    }
}

/* WHAT IT DOES: Sets the state for lines of one colour.
 * HOW: The render state is put in force by UseTexturedRenderState, although lines have no
 *      texture, and PrepareSoftwareTriangles sets the routines for faces. ChooseLineRoutine
 *      then sets the routine for lines by the blend mode and the shading.
 * Entry: the kind of shape, the list, which is not used, and the graphics record.
 * Exit: the lines can be drawn. */
/* @implements 0x006AD77C ff7 SetSoftwareFlatLineState */
void SetSoftwareFlatLineState(SoftwareShapeKind *shapeKind, int shapeList, GraphicsState *graphics)
{
    TriangleRoutines *routines;
    SoftwareRenderState *state;
    int renderState;

    if (shapeKind->hasRenderState) {
        renderState = shapeKind->renderState;
        UseTexturedRenderState(renderState, graphics);
    }
    PrepareSoftwareTriangles(shapeKind, graphics);
    routines = (TriangleRoutines *)((int)graphics->softwareRenderer + 396);
    state = graphics->featureStates;
    ChooseLineRoutine(state, routines);
}

/* WHAT IT DOES: Sets the state for lines with a running colour.
 * HOW: The same work as SetSoftwareFlatLineState. The render state is put in force by
 *      UseTexturedRenderState, although lines have no texture, and PrepareSoftwareTriangles
 *      sets the routines for faces. ChooseLineRoutine then sets the routine for lines by the
 *      blend mode and the shading.
 * Entry: the kind of shape, the list, which is not used, and the graphics record.
 * Exit: the lines can be drawn. */
/* @implements 0x006AD7E6 ff7 SetSoftwareShadedLineState */
void SetSoftwareShadedLineState(SoftwareShapeKind *shapeKind, int shapeList, GraphicsState *graphics)
{
    TriangleRoutines *routines;
    SoftwareRenderState *state;
    int renderState;

    if (shapeKind->hasRenderState) {
        renderState = shapeKind->renderState;
        UseTexturedRenderState(renderState, graphics);
    }
    PrepareSoftwareTriangles(shapeKind, graphics);
    routines = (TriangleRoutines *)((int)graphics->softwareRenderer + 396);
    state = graphics->featureStates;
    ChooseLineRoutine(state, routines);
}

/* WHAT IT DOES: Draws a list of lines of one colour.
 * HOW: Hands the list to DrawSoftwareLineList.
 * Entry: the kind of shape, which is not used, the list, and the graphics record.
 * Exit: the lines are in the picture. */
/* @implements 0x006AD850 ff7 DrawSoftwareFlatLines */
void DrawSoftwareFlatLines(int shapeKind, SoftwareFlatLineList *lineList, GraphicsState *graphics)
{
    DrawSoftwareLineList(lineList->vertexCount, lineList->cornerNumbers, lineList->lineCount, (DrawVertex *)lineList->vertices, graphics);
}

/* WHAT IT DOES: Draws a list of lines with a running colour.
 * HOW: Hands the list to DrawSoftwareLineList, the same as for lines of one colour; the state
 *      set before makes the difference.
 * Entry: the kind of shape, which is not used, the list, and the graphics record.
 * Exit: the lines are in the picture. */
/* @implements 0x006AD87D ff7 DrawSoftwareShadedLines */
void DrawSoftwareShadedLines(int shapeKind, SoftwareShadedLineList *lineList, GraphicsState *graphics)
{
    DrawSoftwareLineList(lineList->vertexCount, lineList->cornerNumbers, lineList->lineCount, (DrawVertex *)lineList->vertices, graphics);
}
