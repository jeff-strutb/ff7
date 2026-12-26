#include "game.h"

/* A place in a list of vertices, copied as a record. */
struct ListPlace {
    int address;
};

/* WHAT IT DOES: Applies the render state of a sprite without a texture.
 * HOW: Hands the state of the polygon set to UsePlainRenderState. It is an entry of the
 *      driver's table.
 * Entry: the polygon set, the block and the graphics record.
 * Exit: nothing happens when the polygon set does not use its render states. */
/* @implements 0x0066CAD0 ff7 StartFlatSprites */
void StartFlatSprites(FlatSpriteSet *polygonSet, int block, GraphicsState *state)
{
    int renderState;

    if (polygonSet->usesStates) {
        renderState = polygonSet->renderState;
        UsePlainRenderState(renderState, state);
    }
}

/* WHAT IT DOES: Applies the render state of a sprite with a texture.
 * HOW: Hands the state of the polygon set to UseTexturedRenderState.
 * Entry: the polygon set, the block and the graphics record.
 * Exit: nothing happens when the polygon set does not use its render states. */
/* @implements 0x0066CAFA ff7 StartTexturedSprites */
void StartTexturedSprites(TexturedSpriteSet *polygonSet, int block, GraphicsState *state)
{
    int renderState;

    if (polygonSet->usesStates) {
        renderState = polygonSet->renderState;
        UseTexturedRenderState(renderState, state);
    }
}

/* WHAT IT DOES: Applies the render state of a sprite and shows the palette the sprite uses.
 * HOW: Hands the state of the polygon set to UseTexturedRenderState; a palette number of -1
 *      leaves the palette alone.
 * Entry: the polygon set, the block and the graphics record.
 * Exit: nothing happens when the polygon set does not use its render states. */
/* @implements 0x0066CB24 ff7 StartOnePaletteSprites */
void StartOnePaletteSprites(OnePaletteSpriteSet *polygonSet, OnePaletteBlock *block, GraphicsState *state)
{
    RenderStateForm *renderState;

    if (polygonSet->usesStates) {
        renderState = (RenderStateForm *)polygonSet->renderState;
        UseTexturedRenderState((int)renderState, state);
        if (block->drawingList->shownPalette != -1) {
            SelectTexturePalette(block->drawingList->shownPalette, renderState);
        }
    }
}

/* WHAT IT DOES: Applies the render state of a sprite whose primitives have palettes of their
 *      own.
 * HOW: Hands the state of the polygon set to UseTexturedRenderState. The palettes are chosen
 *      while the block is drawn.
 * Entry: the polygon set, the block and the graphics record.
 * Exit: nothing happens when the polygon set does not use its render states. */
/* @implements 0x0066CB70 ff7 StartManyPaletteSprites */
void StartManyPaletteSprites(ManyPaletteSpriteSet *polygonSet, int block, GraphicsState *state)
{
    int renderState;

    if (polygonSet->usesStates) {
        renderState = polygonSet->renderState;
        UseTexturedRenderState(renderState, state);
    }
}

/* WHAT IT DOES: Applies the render state of a sprite without a texture and sets its matrix.
 * HOW: Hands the state of the polygon set to UsePlainRenderState. The world matrix is the one
 *      the drawing list points to, or else its own copy.
 * Entry: the polygon set, the block and the graphics record.
 * Exit: nothing happens when the polygon set does not use its render states. */
/* @implements 0x0066CB9A ff7 StartFlatSprites3d */
void StartFlatSprites3d(FlatSpaceSpriteSet *polygonSet, FlatSpaceBlock *block, GraphicsState *state)
{
    int renderState;

    if (polygonSet->usesStates) {
        renderState = polygonSet->renderState;
        UsePlainRenderState(renderState, state);
        if (block->drawingList->usesOtherMatrix) {
            ((Com26_2 *)state->d3dDevice2)->m26(1, block->drawingList->otherMatrix);
        } else {
            ((Com26_2 *)state->d3dDevice2)->m26(1, (int)block->drawingList + 160);
        }
    }
}

/* WHAT IT DOES: Applies the render state of a sprite with a texture and sets its matrix.
 * HOW: Hands the state of the polygon set to UseTexturedRenderState. The world matrix is the
 *      one the drawing list points to, or else its own copy.
 * Entry: the polygon set, the block and the graphics record.
 * Exit: nothing happens when the polygon set does not use its render states. */
/* @implements 0x0066CC23 ff7 StartTexturedSprites3d */
void StartTexturedSprites3d(TexturedSpaceSpriteSet *polygonSet, TexturedSpaceBlock *block, GraphicsState *state)
{
    int renderState;

    if (polygonSet->usesStates) {
        renderState = polygonSet->renderState;
        UseTexturedRenderState(renderState, state);
        if (block->drawingList->usesOtherMatrix) {
            ((Com26_2 *)state->d3dDevice2)->m26(1, block->drawingList->otherMatrix);
        } else {
            ((Com26_2 *)state->d3dDevice2)->m26(1, (int)block->drawingList + 160);
        }
    }
}

/* WHAT IT DOES: Applies the render state of a sprite, shows its palette and sets its matrix.
 * HOW: Hands the state of the polygon set to UseTexturedRenderState; a palette number of -1
 *      leaves the palette alone. The world matrix is the one the drawing list points to, or
 *      else its own copy.
 * Entry: the polygon set, the block and the graphics record.
 * Exit: nothing happens when the polygon set does not use its render states. */
/* @implements 0x0066CCAC ff7 StartOnePaletteSprites3d */
void StartOnePaletteSprites3d(OnePaletteSpaceSpriteSet *polygonSet, OnePaletteSpaceBlock *block, GraphicsState *state)
{
    RenderStateForm *renderState;

    if (polygonSet->usesStates) {
        renderState = (RenderStateForm *)polygonSet->renderState;
        UseTexturedRenderState((int)renderState, state);
        if (block->drawingList->shownPalette != -1) {
            SelectTexturePalette(block->drawingList->shownPalette, renderState);
        }
        if (block->drawingList->usesOtherMatrix) {
            ((Com26_2 *)state->d3dDevice2)->m26(1, block->drawingList->otherMatrix);
        } else {
            ((Com26_2 *)state->d3dDevice2)->m26(1, (int)block->drawingList + 160);
        }
    }
}

/* WHAT IT DOES: Applies the render state of a sprite with several palettes and sets its matrix.
 * HOW: Hands the state of the polygon set to UseTexturedRenderState. The palettes are chosen
 *      while the block is drawn. The world matrix is the one the drawing list points to, or
 *      else its own copy.
 * Entry: the polygon set, the block and the graphics record.
 * Exit: nothing happens when the polygon set does not use its render states. */
/* @implements 0x0066CD5B ff7 StartManyPaletteSprites3d */
void StartManyPaletteSprites3d(ManyPaletteSpaceSpriteSet *polygonSet, ManyPaletteSpaceBlock *block, GraphicsState *state)
{
    int renderState;

    if (polygonSet->usesStates) {
        renderState = polygonSet->renderState;
        UseTexturedRenderState(renderState, state);
        if (block->drawingList->usesOtherMatrix) {
            ((Com26_2 *)state->d3dDevice2)->m26(1, block->drawingList->otherMatrix);
        } else {
            ((Com26_2 *)state->d3dDevice2)->m26(1, (int)block->drawingList + 160);
        }
    }
}

/* WHAT IT DOES: Applies the render state of a sprite that is made of lines.
 * HOW: Hands the state of the polygon set to UsePlainRenderState.
 * Entry: the polygon set, the block and the graphics record.
 * Exit: nothing happens when the polygon set does not use its render states. */
/* @implements 0x0066CDE4 ff7 StartLines */
void StartLines(LineSpriteSet *polygonSet, int block, GraphicsState *state)
{
    int renderState;

    if (polygonSet->usesStates) {
        renderState = polygonSet->renderState;
        UsePlainRenderState(renderState, state);
    }
}

/* WHAT IT DOES: Draws a block of triangles whose vertices are places on the screen.
 * HOW: The device draws all corners with the indices of the block in one go. The clipping of
 *      the device is left out when the polygon set does not ask for it. A draw answered with
 *      0x8876021C is counted and tried again; any other error is reported and ends the loop.
 * Entry: the polygon set, the block and the graphics record.
 * Exit: the block is drawn. */
/* @implements 0x0066CE0E ff7 DrawScreenBlock */
void DrawScreenBlock(ScreenBlockSet *polygonSet, ScreenBlock *block, GraphicsState *state)
{
    int drawResult;
    int *device;
    int flags;

    if (polygonSet->clipOn) {
        flags = 8;
    } else {
        flags = 12;
    }
    device = state->d3dDevice2;
    do {
        drawResult = ((Com30_7 *)device)->m30(4, 3, block->vertices, block->vertexCount, block->indices, block->indexCount, flags);
        if (!drawResult) {
            break;
        }
        if (drawResult == -0x7789fde4) {
            CountBusyDraw(1, (int)state);
        } else {
            CheckDirectXResult(drawResult, "C:\\lib\\src\\graphics\\dx_spr.cpp", 238);
            drawResult = 0;
        }
    } while (drawResult);
}

/* WHAT IT DOES: Draws a block of screen triangles, one draw for each run of the same palette.
 * HOW: Counts how many primitives in a row have the same palette number, shows that palette and
 *      draws them together. Every run starts again at the first index, as its corners are
 *      counted from its own first one. The clipping of the device is left out when the polygon
 *      set does not ask for it. A draw answered with 0x8876021C is counted and tried again; any
 *      other error is reported and ends the loop.
 * Entry: the polygon set, the block and the graphics record.
 * Exit: the block is drawn; nothing happens when the polygon set does not use its render
 *        states. */
/* @implements 0x0066CEB4 ff7 DrawScreenBlockByPalette */
void DrawScreenBlockByPalette(PalettedScreenBlockSet *polygonSet, PalettedScreenBlock *block, GraphicsState *state)
{
    int drawResultNow;
    int thisRunVertices;
    int thisVertexCount;
    int runLength;
    PalettedScreenList *drawingList;
    int paletteNumber;
    int runIndexCount;
    RenderStateForm *renderState;
    int vertices;
    u8 *thePalettes;
    int itemsLeft;
    int *device;
    int flags;

    if (polygonSet->clipOn) {
        flags = 8;
    } else {
        flags = 12;
    }
    device = state->d3dDevice2;
    drawingList = block->drawingList;
    if (polygonSet->usesStates) {
        renderState = (RenderStateForm *)polygonSet->renderState;
        thePalettes = block->palettes;
        vertices = block->vertices;
        itemsLeft = block->itemCount;
        while (itemsLeft > 0) {
            runLength = 0;
            thisRunVertices = vertices;
            thisVertexCount = drawingList->verticesPerItem;
            runIndexCount = drawingList->indicesPerItem;
            paletteNumber = (int)((void *)*thePalettes);
            SelectTexturePalette(paletteNumber, renderState);
            thePalettes++;
            runLength++;
            while (runLength < itemsLeft) {
                if (paletteNumber == *thePalettes) {
                    thisVertexCount += drawingList->verticesPerItem;
                    runIndexCount += drawingList->indicesPerItem;
                    thePalettes++;
                    runLength++;
                } else {
                    break;
                }
            }
            vertices += drawingList->verticesPerItem * runLength * 32;
            itemsLeft -= runLength;
            do {
                drawResultNow = ((Com30_7 *)device)->m30(4, 3, thisRunVertices, thisVertexCount, block->indices, runIndexCount, flags);
                if (!drawResultNow) {
                    break;
                }
                if (drawResultNow == -0x7789fde4) {
                    CountBusyDraw(1, (int)state);
                } else {
                    CheckDirectXResult(drawResultNow, "C:\\lib\\src\\graphics\\dx_spr.cpp", 354);
                    drawResultNow = 0;
                }
            } while (drawResultNow);
        }
    }
}

/* WHAT IT DOES: Draws a block of lines.
 * HOW: The device draws all ends with the indices of the block in one go, as places on the
 *      screen. The clipping of the device is left out when the polygon set does not ask for it.
 *      A draw answered with 0x8876021C is counted and tried again; any other error is reported
 *      and ends the loop.
 * Entry: the polygon set, the block and the graphics record.
 * Exit: the block is drawn. */
/* @implements 0x0066D047 ff7 DrawLineBlock */
void DrawLineBlock(LineBlockSet *polygonSet, LineBlock *block, GraphicsState *state)
{
    int drawResult;
    int *device;
    int flags;

    if (polygonSet->clipOn) {
        flags = 8;
    } else {
        flags = 12;
    }
    device = state->d3dDevice2;
    do {
        drawResult = ((Com30_7 *)device)->m30(2, 3, block->vertices, block->vertexCount, block->indices, block->indexCount, flags);
        if (!drawResult) {
            break;
        }
        if (drawResult == -0x7789fde4) {
            CountBusyDraw(1, (int)state);
        } else {
            CheckDirectXResult(drawResult, "C:\\lib\\src\\graphics\\dx_spr.cpp", 415);
            drawResult = 0;
        }
    } while (drawResult);
}

/* WHAT IT DOES: Draws a block of triangles whose vertices are points in space.
 * HOW: The device draws all corners with the indices of the block in one go. The colours are
 *      finished, only the places go through the matrices. The clipping of the device is left
 *      out when the polygon set does not ask for it. A draw answered with 0x8876021C is counted
 *      and tried again; any other error is reported and ends the loop.
 * Entry: the polygon set, the block and the graphics record.
 * Exit: the block is drawn. */
/* @implements 0x0066D0ED ff7 DrawSpaceBlock */
void DrawSpaceBlock(SpaceBlockSet *polygonSet, SpaceBlock *block, GraphicsState *state)
{
    int drawResult;
    int *device;
    int flags;

    if (polygonSet->clipOn) {
        flags = 8;
    } else {
        flags = 12;
    }
    device = state->d3dDevice2;
    do {
        drawResult = ((Com30_7 *)device)->m30(4, 2, block->vertices, block->vertexCount, block->indices, block->indexCount, flags);
        if (!drawResult) {
            break;
        }
        if (drawResult == -0x7789fde4) {
            CountBusyDraw(1, (int)state);
        } else {
            CheckDirectXResult(drawResult, "C:\\lib\\src\\graphics\\dx_spr.cpp", 477);
            drawResult = 0;
        }
    } while (drawResult);
}

/* WHAT IT DOES: Draws a block of triangles in space, one draw for each run of the same palette.
 * HOW: Counts how many primitives in a row have the same palette number, shows that palette and
 *      draws them together. Every run starts again at the first index, as its corners are
 *      counted from its own first one. The clipping of the device is left out when the polygon
 *      set does not ask for it. A draw answered with 0x8876021C is counted and tried again; any
 *      other error is reported and ends the loop.
 * Entry: the polygon set, the block and the graphics record.
 * Exit: the block is drawn; nothing happens when the polygon set does not use its render
 *        states. */
/* @implements 0x0066D193 ff7 DrawSpaceBlockByPalette */
void DrawSpaceBlockByPalette(PalettedSpaceBlockSet *polygonSet, PalettedSpaceBlock *block, GraphicsState *state)
{
    int drawResultNow;
    int thisRunVertices;
    int thisVertexCount;
    int runLength;
    PalettedSpaceList *drawingList;
    int paletteNumber;
    int runIndexCount;
    RenderStateForm *renderState;
    int vertices;
    u8 *thePalettes;
    int itemsLeft;
    int *device;
    int flags;

    if (polygonSet->clipOn) {
        flags = 8;
    } else {
        flags = 12;
    }
    device = state->d3dDevice2;
    drawingList = block->drawingList;
    if (polygonSet->usesStates) {
        renderState = (RenderStateForm *)polygonSet->renderState;
        thePalettes = block->palettes;
        vertices = block->vertices;
        itemsLeft = block->itemCount;
        while (itemsLeft > 0) {
            runLength = 0;
            thisRunVertices = vertices;
            thisVertexCount = drawingList->verticesPerItem;
            runIndexCount = drawingList->indicesPerItem;
            paletteNumber = (int)((void *)*thePalettes);
            SelectTexturePalette(paletteNumber, renderState);
            thePalettes++;
            runLength++;
            while (runLength < itemsLeft) {
                if (paletteNumber == *thePalettes) {
                    thisVertexCount += drawingList->verticesPerItem;
                    runIndexCount += drawingList->indicesPerItem;
                    thePalettes++;
                    runLength++;
                } else {
                    break;
                }
            }
            vertices += drawingList->verticesPerItem * runLength * 32;
            itemsLeft -= runLength;
            do {
                drawResultNow = ((Com30_7 *)device)->m30(4, 2, thisRunVertices, thisVertexCount, block->indices, runIndexCount, flags);
                if (!drawResultNow) {
                    break;
                }
                if (drawResultNow == -0x7789fde4) {
                    CountBusyDraw(1, (int)state);
                } else {
                    CheckDirectXResult(drawResultNow, "C:\\lib\\src\\graphics\\dx_spr.cpp", 593);
                    drawResultNow = 0;
                }
            } while (drawResultNow);
        }
    }
}

/* WHAT IT DOES: Chooses the sizes, the index table and the driver functions for the shape of a
 *      sprite.
 * HOW: Kinds up to 7 are triangles, 8 to 17 quads, 18 and 19 lines. Odd kinds below 16 lie in
 *      space, the others on the screen. In each group come one colour, a colour for each
 *      corner, and texture in turn. With a texture that has a palette the sprite uses one
 *      palette when there is only one or bit 0x8000 asks for it, and one for each primitive
 *      otherwise; bit 0x10000 always asks for the second way. Bit 2 chooses the index table
 *      with the corners in the other order.
 * Entry: the settings bits and the drawing list, which may be 0.
 * Exit: the list knows the routine that starts its drawing and the one that draws a block; both
 *        are 0 when a texture is missing. */
/* @implements 0x0066D326 ff7 SetSpriteDrawMode */
void SetSpriteDrawMode(int stateFlagsArg, DrawingList *drawingList)
{
    SpriteTexture *spaceTexture;
    SpriteRenderState *spaceState;
    SpriteTexturePalette *paletteInSpace;
    SpriteTexture *textureOnScreen;
    SpriteRenderState *screenState;
    SpriteTexturePalette *screenPalette;
    int curIndexTable;
    SpritePolygonSet *polygonSetUsed;
    DriverTable *driver;
    GraphicsState *ownState;

    ownState = GetGraphicsState();
    driver = GetDriverTable(ownState);
    if (drawingList) {
        drawingList->stateFlags = stateFlagsArg;
        drawingList->beginDraw = 0;
        drawingList->drawBlock = 0;
        if ((int)drawingList->kind >= 18 && (int)drawingList->kind < 20) {
            drawingList->lineVertices = 2;
            drawingList->lineIndices = 2;
            drawingList->lineVertexBytes = 64;
            drawingList->lineIndexBytes = 4;
            drawingList->lineIndexTable = drawingList->pools->lineIndices;
        } else {
            if ((int)drawingList->kind <= 7) {
                if (drawingList->stateFlags & 2) {
                    curIndexTable = drawingList->pools->triangleIndices;
                } else {
                    curIndexTable = drawingList->pools->turnedTriangleIndices;
                }
            } else if (drawingList->stateFlags & 2) {
                curIndexTable = drawingList->pools->quadIndices;
            } else {
                curIndexTable = drawingList->pools->turnedQuadIndices;
            }
            drawingList->indexTable = curIndexTable;
            if ((int)drawingList->kind <= 7) {
                drawingList->verticesPerItem = 3;
                drawingList->indicesPerItem = 3;
            } else {
                drawingList->verticesPerItem = 4;
                drawingList->indicesPerItem = 6;
            }
            drawingList->vertexBytes = drawingList->verticesPerItem * 32;
            drawingList->indexBytes = drawingList->indicesPerItem * 2;
        }
        drawingList->paletteUse = 0;
        switch ((int)drawingList->kind) {
        case 8:
            drawingList->beginDraw = driver->startFlat2d;
            drawingList->drawBlock = driver->drawFlat2d;
            break;
        case 10:
            drawingList->beginDraw = driver->startSmooth2d;
            drawingList->drawBlock = driver->drawSmooth2d;
            break;
        case 0:
            drawingList->beginDraw = driver->startFlat2d;
            drawingList->drawBlock = driver->drawFlat2d;
            break;
        case 2:
            drawingList->beginDraw = driver->startSmooth2d;
            drawingList->drawBlock = driver->drawSmooth2d;
            break;
        case 4:
        case 6:
        case 12:
        case 14:
        case 17:
            polygonSetUsed = drawingList->polygonSet;
            if (polygonSetUsed && polygonSetUsed->renderState) {
                screenState = polygonSetUsed->renderState;
                textureOnScreen = screenState->texture;
                if (textureOnScreen) {
                    screenPalette = textureOnScreen->palette;
                    if (screenPalette) {
                        if ((screenPalette->paletteCount == 1 || drawingList->stateFlags & 0x8000) && !(drawingList->stateFlags & 0x10000)) {
                            drawingList->beginDraw = driver->startPaletted2d;
                            drawingList->drawBlock = driver->drawPaletted2d;
                            drawingList->paletteUse = 1;
                        } else {
                            drawingList->beginDraw = driver->startManyPalettes2d;
                            drawingList->drawBlock = driver->drawPaletted2d;
                            drawingList->paletteUse = 2;
                        }
                    } else {
                        drawingList->beginDraw = driver->startTextured2d;
                        drawingList->drawBlock = driver->drawTextured2d;
                    }
                }
            }
            break;
        case 9:
            drawingList->beginDraw = driver->startFlat3d;
            drawingList->drawBlock = driver->drawFlat3d;
            break;
        case 11:
            drawingList->beginDraw = driver->startSmooth3d;
            drawingList->drawBlock = driver->drawSmooth3d;
            break;
        case 1:
            drawingList->beginDraw = driver->startFlat3d;
            drawingList->drawBlock = driver->drawFlat3d;
            break;
        case 3:
            drawingList->beginDraw = driver->startSmooth3d;
            drawingList->drawBlock = driver->drawSmooth3d;
            break;
        case 5:
        case 7:
        case 13:
        case 15:
            polygonSetUsed = drawingList->polygonSet;
            if (polygonSetUsed && polygonSetUsed->renderState) {
                spaceState = polygonSetUsed->renderState;
                spaceTexture = spaceState->texture;
                if (spaceTexture) {
                    paletteInSpace = spaceTexture->palette;
                    if (paletteInSpace) {
                        if ((paletteInSpace->paletteCount == 1 || drawingList->stateFlags & 0x8000) && !(drawingList->stateFlags & 0x10000)) {
                            drawingList->beginDraw = driver->startPaletted3d;
                            drawingList->drawBlock = driver->drawPaletted3d;
                            drawingList->paletteUse = 1;
                        } else {
                            drawingList->beginDraw = driver->startManyPalettes3d;
                            drawingList->drawBlock = driver->drawPaletted3d;
                            drawingList->paletteUse = 2;
                        }
                    } else {
                        drawingList->beginDraw = driver->startTextured3d;
                        drawingList->drawBlock = driver->drawTextured3d;
                    }
                }
            }
            break;
        case 18:
            drawingList->beginDraw = driver->startFlatLines;
            drawingList->drawBlock = driver->drawFlatLines;
            break;
        case 19:
            drawingList->beginDraw = driver->startSmoothLines;
            drawingList->drawBlock = driver->drawSmoothLines;
        }
    }
}

/* WHAT IT DOES: Writes the corner numbers of triangles or quads one after the other.
 * HOW: A quad becomes two triangles that share the edge from its second to its third corner.
 *      The other order turns every triangle round, so that it is seen from the other side.
 * Entry: 1 for the order 0, 1, 2, or 0 for 2, 1, 0; the corners of a shape, 3 or 4; the indices
 *        of a shape; the number of shapes; the number of the first corner; and the place to
 *        write to.
 * Exit: the indices are written. */
/* @implements 0x0066D87B ff7 FillShapeIndices */
void FillShapeIndices(int forwards, int cornersPerShape, int indicesPerShape, int shapeCount, int firstCorner, ShapeIndices *indices)
{
    int shapesLeft;

    if (cornersPerShape == 3) {
        if (forwards) {
            for (shapesLeft = shapeCount; shapesLeft > 0; shapesLeft--) {
                indices->firstTriangleOneCorner = firstCorner;
                indices->firstTriangleTwoCorner = firstCorner + 1;
                indices->firstTriangleThreeCorner = firstCorner + 2;
                *(int *)&indices += indicesPerShape * 2;
                firstCorner += cornersPerShape;
            }
        } else {
            for (shapesLeft = shapeCount; shapesLeft > 0; shapesLeft--) {
                indices->firstTriangleOneCorner = firstCorner + 2;
                indices->firstTriangleTwoCorner = firstCorner + 1;
                indices->firstTriangleThreeCorner = firstCorner;
                *(int *)&indices += indicesPerShape * 2;
                firstCorner += cornersPerShape;
            }
        }
    } else if (forwards) {
        for (shapesLeft = shapeCount; shapesLeft > 0; shapesLeft--) {
            indices->firstTriangleOneCorner = firstCorner;
            indices->firstTriangleTwoCorner = firstCorner + 1;
            indices->firstTriangleThreeCorner = firstCorner + 2;
            indices->secondTriangleOneCorner = firstCorner + 3;
            indices->secondTriangleTwoCorner = firstCorner + 2;
            indices->secondTriangleThreeCorner = firstCorner + 1;
            *(int *)&indices += indicesPerShape * 2;
            firstCorner += cornersPerShape;
        }
    } else {
        for (shapesLeft = shapeCount; shapesLeft > 0; shapesLeft--) {
            indices->firstTriangleOneCorner = firstCorner + 2;
            indices->firstTriangleTwoCorner = firstCorner + 1;
            indices->firstTriangleThreeCorner = firstCorner;
            indices->secondTriangleOneCorner = firstCorner + 3;
            indices->secondTriangleTwoCorner = firstCorner + 1;
            indices->secondTriangleThreeCorner = firstCorner + 2;
            *(int *)&indices += indicesPerShape * 2;
            firstCorner += cornersPerShape;
        }
    }
}

/* WHAT IT DOES: Writes the corner numbers for a block of a drawing list that is too large for
 *      the shared table.
 * HOW: Takes the order and the sizes from the list. The first corner is taken from the number
 *      of indices of the block, which is 0 for a new one.
 * Entry: the number of shapes, the place to write to and the drawing list, which may be 0.
 * Exit: the indices are written. */
/* @implements 0x0066DA38 ff7 FillBlockIndices */
void FillBlockIndices(int shapeCount, ShapeIndices *indices, DrawingList *drawingList)
{
    int firstCorner;

    if (drawingList) {
        firstCorner = *(int *)((char *)drawingList->blocks + 24);
        FillShapeIndices(drawingList->stateFlags & 2 ? 1 : 0, drawingList->verticesPerItem, drawingList->indicesPerItem, shapeCount, firstCorner, indices);
    }
}

/* WHAT IT DOES: Writes the corner numbers of lines one after the other.
 * HOW: Every line takes the next two numbers.
 * Entry: the number of lines and the place to write to.
 * Exit: the indices are written. */
/* @implements 0x0066DA87 ff7 FillLineIndices */
void FillLineIndices(int lineCount, LineIndices *indices)
{
    int index;

    for (index = 0; index < lineCount; index++) {
        indices->startCorner = index * 2;
        indices->endCorner = index * 2 + 1;
        indices++;
    }
}

/* WHAT IT DOES: Makes the index tables that all sprites of a kit share.
 * HOW: Makes one table for triangles and one for quads, both in either order, and one for
 *      lines.
 * Entry: the number of shapes a table is made for, and the sprite kit, which may be 0.
 * Exit: the kit holds the five tables. */
/* @implements 0x0066DACD ff7 CreateSpriteIndexTables */
void CreateSpriteIndexTables(int shapeCount, SoftwareRenderer *spriteKit)
{
    ShapeIndices *theTable;
    int indicesPerShape;

    if (spriteKit) {
        indicesPerShape = 3;
        theTable = (ShapeIndices *)AllocateClearedMemory(shapeCount * indicesPerShape, 2, "C:\\lib\\src\\graphics\\dx_spr.cpp", 933);
        spriteKit->triangleIndices = theTable;
        FillShapeIndices(1, 3, indicesPerShape, shapeCount, 0, theTable);
        indicesPerShape = 6;
        theTable = (ShapeIndices *)AllocateClearedMemory(shapeCount * indicesPerShape, 2, "C:\\lib\\src\\graphics\\dx_spr.cpp", 938);
        spriteKit->quadIndices = theTable;
        FillShapeIndices(1, 4, indicesPerShape, shapeCount, 0, theTable);
        indicesPerShape = 3;
        theTable = (ShapeIndices *)AllocateClearedMemory(shapeCount * indicesPerShape, 2, "C:\\lib\\src\\graphics\\dx_spr.cpp", 943);
        spriteKit->turnedTriangleIndices = (int)theTable;
        FillShapeIndices(0, 3, indicesPerShape, shapeCount, 0, theTable);
        indicesPerShape = 6;
        theTable = (ShapeIndices *)AllocateClearedMemory(shapeCount * indicesPerShape, 2, "C:\\lib\\src\\graphics\\dx_spr.cpp", 948);
        spriteKit->turnedQuadIndices = (int)theTable;
        FillShapeIndices(0, 4, indicesPerShape, shapeCount, 0, theTable);
        theTable = (ShapeIndices *)AllocateClearedMemory(shapeCount * 2, 2, "C:\\lib\\src\\graphics\\dx_spr.cpp", 952);
        spriteKit->lineIndices = theTable;
        FillLineIndices(shapeCount, (LineIndices *)theTable);
    }
}

/* WHAT IT DOES: Makes room for primitives in a drawing list that shares its index table.
 * HOW: When the frame of the list is not the present one the list starts anew. When fewer
 *      places are left than asked for, a block for at least 32 is taken from the pools and put
 *      in front of the chain of blocks. Its indices are the shared table up to 512 primitives
 *      and are written by FillBlockIndices above that. The write positions for vertices,
 *      indices and palette numbers are then handed out and moved on by the sizes for one
 *      primitive.
 * Entry: the number of primitives and the list, which may be 0.
 * Exit: 1 with the places to write to in the list, 0 when there is no list. */
/* @implements 0x0066DC3B ff7 ReserveSpritePrimitives */
int ReserveSpritePrimitives(int count, DrawingList *drawingList)
{
    int smallMemoryNow;
    int thisLargeMemory;
    DrawingBlock *newBlockPointer;
    int ownIndicesHeld;
    int blockMemory;
    int capacity;
    int frameCounter;
    DrawingBlock *thisBlock;
    int reserved;

    reserved = 0;
    if (drawingList) {
        frameCounter = drawingList->frameNumber;
        if ((u32)drawingList->lastFrame < *(int *)frameCounter) {
            drawingList->usedCount = 0;
            drawingList->freeCount = 0;
            drawingList->blocks = 0;
            drawingList->lastPalette = -1;
            drawingList->lastFrame = *(int *)frameCounter;
        }
        if (count > (int)drawingList->freeCount) {
            newBlockPointer = (DrawingBlock *)TakePoolBlock((BlockPool *)*(int *)((char *)*(int *)((char *)drawingList + 44) + 8));
            thisBlock = newBlockPointer;
            thisBlock->drawingList = drawingList;
            *(int *)thisBlock = drawingList->blocks;
            drawingList->blocks = (int)thisBlock;
            thisBlock->itemCount = 0.0f;
            thisBlock->vertexCount = 0.0f;
            thisBlock->indexCount = 0.0f;
            if (count > 32) {
                capacity = count;
                thisLargeMemory = (int)TakePoolBlocks(capacity, (BlockPool *)*(int *)((char *)*(int *)((char *)drawingList + 44) + 12));
                blockMemory = thisLargeMemory;
                *(int *)((char *)thisBlock + 20) = blockMemory;
                thisBlock->indices = blockMemory + capacity * 128;
                *(int *)((char *)thisBlock + 40) = thisBlock->indices + capacity * 16;
            } else {
                capacity = 32;
                smallMemoryNow = (int)TakePoolBlocks(capacity, (BlockPool *)*(int *)((char *)*(int *)((char *)drawingList + 44) + 12));
                blockMemory = smallMemoryNow;
                *(int *)((char *)thisBlock + 20) = blockMemory;
                thisBlock->indices = blockMemory + 0x1000;
                *(int *)((char *)thisBlock + 40) = thisBlock->indices + 512;
            }
            if (count > 512) {
                ownIndicesHeld = thisBlock->indices;
                FillBlockIndices(capacity, (ShapeIndices *)ownIndicesHeld, drawingList);
            } else {
                thisBlock->indices = drawingList->indexTable;
            }
            *(ListPlace *)((char *)thisBlock + 16) = *(ListPlace *)((char *)thisBlock + 20);
            *(ListPlace *)((char *)thisBlock + 28) = *(ListPlace *)((char *)thisBlock + 32);
            thisBlock->palettes = thisBlock->paletteMemory;
            *(ListPlace *)((char *)drawingList + 128) = *(ListPlace *)((char *)thisBlock + 16);
            *(ListPlace *)((char *)drawingList + 132) = *(ListPlace *)((char *)thisBlock + 28);
            drawingList->nextPalette = *(int *)((char *)thisBlock + 36);
            drawingList->freeCount = (int *)capacity;
        }
        thisBlock = (DrawingBlock *)drawingList->blocks;
        *(int *)((char *)thisBlock + 8) += count;
        *(int *)((char *)drawingList + 76) += count;
        *(int *)((char *)drawingList + 80) -= count;
        *(ListPlace *)((char *)drawingList + 112) = *(ListPlace *)((char *)drawingList + 128);
        *(ListPlace *)((char *)drawingList + 116) = *(ListPlace *)((char *)drawingList + 132);
        drawingList->currentPalette = (u8 *)drawingList->nextPalette;
        if (count > 1) {
            *(int *)((char *)drawingList + 128) += drawingList->vertexBytes * count;
            *(int *)((char *)drawingList + 132) += drawingList->indexBytes * count;
            *(int *)((char *)drawingList + 136) += count;
            *(int *)((char *)thisBlock + 12) += drawingList->verticesPerItem * count;
            *(int *)((char *)thisBlock + 24) += drawingList->indicesPerItem * count;
        } else {
            *(int *)((char *)drawingList + 128) += drawingList->vertexBytes;
            *(int *)((char *)drawingList + 132) += drawingList->indexBytes;
            (*(int *)((char *)drawingList + 136))++;
            *(int *)((char *)thisBlock + 12) += drawingList->verticesPerItem;
            *(int *)((char *)thisBlock + 24) += drawingList->indicesPerItem;
        }
        reserved = 1;
    }
    return reserved;
}

/* WHAT IT DOES: Moves the place where corners are written to the next primitive. Nothing calls
 *      it.
 * HOW: Adds the bytes of the corners of one primitive.
 * Entry: the drawing list; it may be 0.
 * Exit: nothing. */
/* @implements 0x0066DFAC ff7 NextSpritePrimitive */
void NextSpritePrimitive(SteppedSpriteList *drawingList)
{
    if (drawingList) {
        drawingList->currentVertices += drawingList->vertexBytes;
    }
}

/* WHAT IT DOES: Moves the places where corners and palette numbers are written to the next
 *      primitive. Nothing calls it.
 * HOW: Adds the bytes of the corners of one primitive, and one to the place of the palette
 *      number.
 * Entry: the drawing list; it may be 0.
 * Exit: nothing. */
/* @implements 0x0066DFC9 ff7 NextPalettedPrimitive */
void NextPalettedPrimitive(SteppedPaletteList *drawingList)
{
    if (drawingList) {
        drawingList->currentVertices += drawingList->vertexBytes;
        drawingList->currentPalette++;
    }
}

/* WHAT IT DOES: Marks the blocks of a sprite as old so that they are started anew.
 * HOW: Sets the frame of the list to 0.
 * Entry: the drawing list; it may be 0.
 * Exit: nothing. */
/* @implements 0x0066DFF5 ff7 ForgetSpriteBlocks */
void ForgetSpriteBlocks(DrawingList *drawingList)
{
    if (drawingList) {
        drawingList->lastFrame = 0;
    }
}

/* WHAT IT DOES: Draws the blocks of a sprite that were filled in this round.
 * HOW: When triangles are sorted by depth and the render state asks for it, the primitives go
 *      to AddFacesToDepthList. Otherwise the routine of the list starts the drawing and the
 *      other one draws each block, the newest first.
 * Entry: the drawing list, which may be 0, and the graphics record.
 * Exit: nothing is drawn when the list was not filled in this frame. */
/* @implements 0x0066E00A ff7 DrawSpriteBlocks */
void DrawSpriteBlocks(DrawingList *drawingList, GraphicsState *state)
{
    DrawnSpriteState *thisRenderState;
    int *frameCounter;
    int *drawingBlock;
    DrawnSpriteSet *polygonSet;

    if (drawingList) {
        frameCounter = (int *)drawingList->frameNumber;
        if (drawingList->lastFrame == *frameCounter) {
            polygonSet = (DrawnSpriteSet *)*(int *)((char *)drawingList + 20);
            thisRenderState = polygonSet->renderState;
            if (state->depthSortOn && (thisRenderState && thisRenderState->sortsByDepth)) {
                AddFacesToDepthList(drawingList, state);
            } else {
                drawingBlock = (int *)drawingList->blocks;
                if (drawingBlock && drawingList->beginDraw) {
                    ((int (*)(int, int, int))drawingList->beginDraw)((int)polygonSet, (int)drawingBlock, (int)state);
                    do {
                        ((int (*)(int, int, int))drawingList->drawBlock)((int)polygonSet, (int)drawingBlock, (int)state);
                        drawingBlock = (int *)*drawingBlock;
                    } while (drawingBlock);
                }
            }
        }
    }
}

/* WHAT IT DOES: Copies a matrix into a sprite, or makes the sprite use the given one.
 * HOW: Notes the address of the matrix when that is asked for; otherwise copies its 64 bytes.
 * Entry: not 0 to note the address, 0 to copy; the matrix; and the drawing list, which may be
 *        0.
 * Exit: nothing. */
/* @implements 0x0066E0D3 ff7 SetSpriteMatrix */
void SetSpriteMatrix(int *byAddress, ModelDrawState *matrixArg, DrawingList *drawingList)
{
    if (drawingList) {
        drawingList->usesOtherMatrix = byAddress;
        if (byAddress) {
            drawingList->matrix = (int)matrixArg;
        } else {
            *(Block64 *)((char *)drawingList + 160) = *(Block64 *)matrixArg;
        }
    }
}

/* WHAT IT DOES: Makes room for lines in a drawing list.
 * HOW: It is ReserveSpritePrimitives with the sizes and the index table for lines, and without
 *      palette numbers in the block. Above 512 lines the indices are written by
 *      FillLineIndices, two for each line.
 * Entry: the number of lines and the list, which may be 0.
 * Exit: 1 with the places to write to in the list, 0 when there is no list. */
/* @implements 0x0066E115 ff7 ReserveSpriteLines */
int ReserveSpriteLines(int count, DrawingList *drawingList)
{
    int smallMemoryNow;
    int thisLargeMemory;
    DrawingBlock *newBlockPointer;
    LineIndices *indicesPtr;
    int blockMemory;
    int capacity;
    int frameCounter;
    DrawingBlock *thisBlock;
    int reserved;

    reserved = 0;
    if (drawingList) {
        frameCounter = drawingList->frameNumber;
        if ((u32)drawingList->lastFrame < *(int *)frameCounter) {
            drawingList->usedCount = 0;
            drawingList->freeCount = 0;
            drawingList->blocks = 0;
            drawingList->lastFrame = *(int *)frameCounter;
        }
        if (count > (int)drawingList->freeCount) {
            newBlockPointer = (DrawingBlock *)TakePoolBlock((BlockPool *)*(int *)((char *)*(int *)((char *)drawingList + 44) + 8));
            thisBlock = newBlockPointer;
            thisBlock->drawingList = drawingList;
            *(int *)thisBlock = drawingList->blocks;
            drawingList->blocks = (int)thisBlock;
            thisBlock->itemCount = 0.0f;
            thisBlock->vertexCount = 0.0f;
            thisBlock->indexCount = 0.0f;
            if (count > 32) {
                capacity = count;
                thisLargeMemory = (int)TakePoolBlocks(capacity, (BlockPool *)*(int *)((char *)*(int *)((char *)drawingList + 44) + 12));
                blockMemory = thisLargeMemory;
                *(int *)((char *)thisBlock + 20) = blockMemory;
                thisBlock->indices = blockMemory + capacity * 128;
            } else {
                capacity = 32;
                smallMemoryNow = (int)TakePoolBlocks(capacity, (BlockPool *)*(int *)((char *)*(int *)((char *)drawingList + 44) + 12));
                blockMemory = smallMemoryNow;
                *(int *)((char *)thisBlock + 20) = blockMemory;
                thisBlock->indices = blockMemory + 0x1000;
            }
            if (count > 512) {
                indicesPtr = (LineIndices *)thisBlock->indices;
                FillLineIndices(capacity, indicesPtr);
            } else {
                thisBlock->indices = drawingList->lineIndexTable;
            }
            *(ListPlace *)((char *)thisBlock + 16) = *(ListPlace *)((char *)thisBlock + 20);
            *(ListPlace *)((char *)thisBlock + 28) = *(ListPlace *)((char *)thisBlock + 32);
            *(ListPlace *)((char *)drawingList + 128) = *(ListPlace *)((char *)thisBlock + 16);
            *(ListPlace *)((char *)drawingList + 132) = *(ListPlace *)((char *)thisBlock + 28);
            drawingList->freeCount = (int *)capacity;
        }
        thisBlock = (DrawingBlock *)drawingList->blocks;
        *(int *)((char *)thisBlock + 8) += count;
        *(int *)((char *)drawingList + 76) += count;
        *(int *)((char *)drawingList + 80) -= count;
        *(ListPlace *)((char *)drawingList + 112) = *(ListPlace *)((char *)drawingList + 128);
        *(ListPlace *)((char *)drawingList + 116) = *(ListPlace *)((char *)drawingList + 132);
        drawingList->currentPalette = (u8 *)drawingList->nextPalette;
        if (count > 1) {
            *(int *)((char *)drawingList + 128) += drawingList->lineVertexBytes * count;
            *(int *)((char *)drawingList + 132) += drawingList->lineIndexBytes * count;
            *(int *)((char *)thisBlock + 12) += drawingList->lineVertices * count;
            *(int *)((char *)thisBlock + 24) += drawingList->lineIndices * count;
        } else {
            *(int *)((char *)drawingList + 128) += drawingList->lineVertexBytes;
            *(int *)((char *)drawingList + 132) += drawingList->lineIndexBytes;
            *(int *)((char *)thisBlock + 12) += drawingList->lineVertices;
            *(int *)((char *)thisBlock + 24) += drawingList->lineIndices;
        }
        reserved = 1;
    }
    return reserved;
}

/* WHAT IT DOES: Moves the place where corners are written to the next line. Nothing calls it.
 * HOW: Adds the bytes of the two ends of a line.
 * Entry: the drawing list; it may be 0.
 * Exit: nothing. */
/* @implements 0x0066E408 ff7 NextSpriteLine */
void NextSpriteLine(SteppedLineList *drawingList)
{
    if (drawingList) {
        drawingList->currentVertices += drawingList->lineVertexBytes;
    }
}

/* WHAT IT DOES: Draws two coloured squares as a test of a drawing list. Nothing calls it.
 * HOW: Writes the corners of a square of 100 pixels with four colours and of a green one 50
 *      pixels further on, draws them at once and forgets them.
 * Entry: a drawing list for quads.
 * Exit: nothing. */
/* @implements 0x0066E425 ff7 DrawTestColourQuads */
void DrawTestColourQuads(DrawingList *drawingList)
{
    ScreenVertex *secondBottomRight;
    ScreenVertex *secondTopRight;
    ScreenVertex *secondBottomLeft;
    ScreenVertex *secondTopLeftNow;
    ScreenVertex *oneBottomRight;
    ScreenVertex *oneTopRight;
    ScreenVertex *oneBottomLeft;
    ScreenVertex *firstTopLeft;
    int depth;
    float positionY;
    float thisLeft;
    float quadHeight;
    float width;
    int colourHere;
    int quadCount;

    quadCount = 2;
    if (ReserveSpritePrimitives(quadCount, drawingList)) {
        thisLeft = 300.0f;
        positionY = 300.0f;
        depth = 0x3e4ccccd;
        width = 100.0f;
        quadHeight = 100.0f;
        colourHere = -0xffff80;
        firstTopLeft = drawingList->currentVertices;
        *(int *)&firstTopLeft->x = *(int *)&thisLeft;
        *(int *)&firstTopLeft->y = *(int *)&positionY;
        firstTopLeft->z = depth;
        firstTopLeft->rhw = 0x3f800000;
        firstTopLeft->colour = colourHere;
        firstTopLeft->specular = -0x1000000;
        colourHere = -0xff8000;
        oneBottomLeft = drawingList->currentVertices + 1;
        *(int *)&oneBottomLeft->x = *(int *)&thisLeft;
        oneBottomLeft->y = positionY + quadHeight;
        oneBottomLeft->z = depth;
        oneBottomLeft->rhw = 0x3f800000;
        oneBottomLeft->colour = colourHere;
        oneBottomLeft->specular = -0x1000000;
        colourHere = -0x800000;
        oneTopRight = drawingList->currentVertices + 2;
        oneTopRight->x = thisLeft + width;
        *(int *)&oneTopRight->y = *(int *)&positionY;
        oneTopRight->z = depth;
        oneTopRight->rhw = 0x3f800000;
        oneTopRight->colour = colourHere;
        oneTopRight->specular = -0x1000000;
        colourHere = -0x7f7f80;
        oneBottomRight = drawingList->currentVertices + 3;
        oneBottomRight->x = thisLeft + width;
        oneBottomRight->y = positionY + quadHeight;
        oneBottomRight->z = depth;
        oneBottomRight->rhw = 0x3f800000;
        oneBottomRight->colour = colourHere;
        oneBottomRight->specular = -0x1000000;
        *(int *)((char *)drawingList + 112) += drawingList->vertexBytes;
        thisLeft += 50.0f;
        positionY += 50.0f;
        colourHere = -0xff0100;
        secondTopLeftNow = drawingList->currentVertices;
        *(int *)&secondTopLeftNow->x = *(int *)&thisLeft;
        *(int *)&secondTopLeftNow->y = *(int *)&positionY;
        secondTopLeftNow->z = depth;
        secondTopLeftNow->rhw = 0x3f800000;
        secondTopLeftNow->colour = colourHere;
        secondTopLeftNow->specular = -0x1000000;
        secondBottomLeft = drawingList->currentVertices + 1;
        *(int *)&secondBottomLeft->x = *(int *)&thisLeft;
        secondBottomLeft->y = positionY + quadHeight;
        secondBottomLeft->z = depth;
        secondBottomLeft->rhw = 0x3f800000;
        secondBottomLeft->colour = colourHere;
        secondBottomLeft->specular = -0x1000000;
        secondTopRight = drawingList->currentVertices + 2;
        secondTopRight->x = thisLeft + width;
        *(int *)&secondTopRight->y = *(int *)&positionY;
        secondTopRight->z = depth;
        secondTopRight->rhw = 0x3f800000;
        secondTopRight->colour = colourHere;
        secondTopRight->specular = -0x1000000;
        secondBottomRight = drawingList->currentVertices + 3;
        secondBottomRight->x = thisLeft + width;
        secondBottomRight->y = positionY + quadHeight;
        secondBottomRight->z = depth;
        secondBottomRight->rhw = 0x3f800000;
        secondBottomRight->colour = colourHere;
        secondBottomRight->specular = -0x1000000;
        DrawSpriteBlocks(drawingList, GetGraphicsState());
        ForgetSpriteBlocks(drawingList);
    }
}

/* WHAT IT DOES: Draws four textured squares as a test of a drawing list. Nothing calls it.
 * HOW: Writes the corners of four squares of 100 pixels, each 50 pixels further on, with the
 *      whole texture and different colours, draws them at once and forgets them.
 * Entry: a drawing list for quads with a texture.
 * Exit: nothing. */
/* @implements 0x0066E706 ff7 DrawTestTextureQuads */
void DrawTestTextureQuads(DrawingList *drawingList)
{
    ScreenVertex *curFourthBottomRight;
    ScreenVertex *fourTopRightKept;
    ScreenVertex *fourthBottomLeftAt;
    ScreenVertex *fourthTopLeftPointer;
    ScreenVertex *threeBottomRight;
    ScreenVertex *thirdTopRight;
    ScreenVertex *theThirdBottomLeft;
    ScreenVertex *theThirdTopLeft;
    ScreenVertex *secondBottomRightHere;
    ScreenVertex *secondTopRight;
    ScreenVertex *secondBottomLeft;
    ScreenVertex *secondTopLeftNow;
    ScreenVertex *oneBottomRight;
    ScreenVertex *oneTopRight;
    ScreenVertex *oneBottomLeft;
    ScreenVertex *oneTopLeft;
    float spanV;
    int inverseWNow;
    float spanU;
    int depth;
    float positionY;
    float thisLeft;
    float quadHeight;
    float width;
    u8 curUnusedGreen;
    float the_texture_top;
    float startUWord;
    int colourWord;
    u8 mySpareRed;
    u8 ownUnusedBlue;
    int quadCount;

    quadCount = 4;
    if (ReserveSpritePrimitives(quadCount, drawingList)) {
        thisLeft = 100.0f;
        positionY = 200.0f;
        depth = 0x3e4ccccd;
        inverseWNow = 0x3f800000;
        width = 100.0f;
        quadHeight = 100.0f;
        startUWord = 0.0f;
        the_texture_top = 0.0f;
        spanU = 1.0f;
        spanV = 1.0f;
        colourWord = -0xffff01;
        oneTopLeft = drawingList->currentVertices;
        *(int *)&oneTopLeft->x = *(int *)&thisLeft;
        *(int *)&oneTopLeft->y = *(int *)&positionY;
        oneTopLeft->z = depth;
        oneTopLeft->rhw = 0x3f800000;
        oneTopLeft->colour = colourWord;
        oneTopLeft->specular = -0x1000000;
        oneTopLeft->u = *(int *)&startUWord;
        oneTopLeft->v = *(int *)&the_texture_top;
        colourWord = -0xff0100;
        oneBottomLeft = drawingList->currentVertices + 1;
        *(int *)&oneBottomLeft->x = *(int *)&thisLeft;
        oneBottomLeft->y = positionY + quadHeight;
        oneBottomLeft->z = depth;
        oneBottomLeft->rhw = 0x3f800000;
        oneBottomLeft->colour = colourWord;
        oneBottomLeft->specular = -0x1000000;
        oneBottomLeft->u = *(int *)&startUWord;
        *(float *)&oneBottomLeft->v = the_texture_top + spanV;
        colourWord = -0x10000;
        oneTopRight = drawingList->currentVertices + 2;
        oneTopRight->x = thisLeft + width;
        *(int *)&oneTopRight->y = *(int *)&positionY;
        oneTopRight->z = depth;
        oneTopRight->rhw = 0x3f800000;
        oneTopRight->colour = colourWord;
        oneTopRight->specular = -0x1000000;
        *(float *)&oneTopRight->u = startUWord + spanU;
        oneTopRight->v = *(int *)&the_texture_top;
        colourWord = -1;
        oneBottomRight = drawingList->currentVertices + 3;
        oneBottomRight->x = thisLeft + width;
        oneBottomRight->y = positionY + quadHeight;
        oneBottomRight->z = depth;
        oneBottomRight->rhw = 0x3f800000;
        oneBottomRight->colour = colourWord;
        oneBottomRight->specular = -0x1000000;
        *(float *)&oneBottomRight->u = startUWord + spanU;
        *(float *)&oneBottomRight->v = the_texture_top + spanV;
        *(int *)((char *)drawingList + 112) += drawingList->vertexBytes;
        thisLeft += 50.0f;
        positionY += 50.0f;
        colourWord = -0xff0100;
        secondTopLeftNow = drawingList->currentVertices;
        *(int *)&secondTopLeftNow->x = *(int *)&thisLeft;
        *(int *)&secondTopLeftNow->y = *(int *)&positionY;
        secondTopLeftNow->z = depth;
        secondTopLeftNow->rhw = 0x3f800000;
        secondTopLeftNow->colour = colourWord;
        secondTopLeftNow->specular = -0x1000000;
        secondTopLeftNow->u = *(int *)&startUWord;
        secondTopLeftNow->v = *(int *)&the_texture_top;
        secondBottomLeft = drawingList->currentVertices + 1;
        *(int *)&secondBottomLeft->x = *(int *)&thisLeft;
        secondBottomLeft->y = positionY + quadHeight;
        secondBottomLeft->z = depth;
        secondBottomLeft->rhw = 0x3f800000;
        secondBottomLeft->colour = colourWord;
        secondBottomLeft->specular = -0x1000000;
        secondBottomLeft->u = *(int *)&startUWord;
        *(float *)&secondBottomLeft->v = the_texture_top + spanV;
        secondTopRight = drawingList->currentVertices + 2;
        secondTopRight->x = thisLeft + width;
        *(int *)&secondTopRight->y = *(int *)&positionY;
        secondTopRight->z = depth;
        secondTopRight->rhw = 0x3f800000;
        secondTopRight->colour = -0xffff01;
        secondTopRight->specular = -0x1000000;
        *(float *)&secondTopRight->u = startUWord + spanU;
        secondTopRight->v = *(int *)&the_texture_top;
        secondBottomRightHere = drawingList->currentVertices + 3;
        secondBottomRightHere->x = thisLeft + width;
        secondBottomRightHere->y = positionY + quadHeight;
        secondBottomRightHere->z = depth;
        secondBottomRightHere->rhw = 0x3f800000;
        secondBottomRightHere->colour = -0xffff01;
        secondBottomRightHere->specular = -0x1000000;
        *(float *)&secondBottomRightHere->u = startUWord + spanU;
        *(float *)&secondBottomRightHere->v = the_texture_top + spanV;
        *(int *)((char *)drawingList + 112) += drawingList->vertexBytes;
        thisLeft += 50.0f;
        positionY += 50.0f;
        mySpareRed = 128;
        curUnusedGreen = 0;
        ownUnusedBlue = 0;
        colourWord = -0xffff01;
        theThirdTopLeft = drawingList->currentVertices;
        *(int *)&theThirdTopLeft->x = *(int *)&thisLeft;
        *(int *)&theThirdTopLeft->y = *(int *)&positionY;
        theThirdTopLeft->z = depth;
        theThirdTopLeft->rhw = 0x3f800000;
        theThirdTopLeft->colour = colourWord;
        theThirdTopLeft->specular = -0x1000000;
        theThirdTopLeft->u = *(int *)&startUWord;
        theThirdTopLeft->v = *(int *)&the_texture_top;
        colourWord = -0xff0100;
        theThirdBottomLeft = drawingList->currentVertices + 1;
        *(int *)&theThirdBottomLeft->x = *(int *)&thisLeft;
        theThirdBottomLeft->y = positionY + quadHeight;
        theThirdBottomLeft->z = depth;
        theThirdBottomLeft->rhw = 0x3f800000;
        theThirdBottomLeft->colour = colourWord;
        theThirdBottomLeft->specular = -0x1000000;
        theThirdBottomLeft->u = *(int *)&startUWord;
        *(float *)&theThirdBottomLeft->v = the_texture_top + spanV;
        colourWord = -0x10000;
        thirdTopRight = drawingList->currentVertices + 2;
        thirdTopRight->x = thisLeft + width;
        *(int *)&thirdTopRight->y = *(int *)&positionY;
        thirdTopRight->z = depth;
        thirdTopRight->rhw = 0x3f800000;
        thirdTopRight->colour = colourWord;
        thirdTopRight->specular = -0x1000000;
        *(float *)&thirdTopRight->u = startUWord + spanU;
        thirdTopRight->v = *(int *)&the_texture_top;
        colourWord = -1;
        threeBottomRight = drawingList->currentVertices + 3;
        threeBottomRight->x = thisLeft + width;
        threeBottomRight->y = positionY + quadHeight;
        threeBottomRight->z = depth;
        threeBottomRight->rhw = 0x3f800000;
        threeBottomRight->colour = colourWord;
        threeBottomRight->specular = -0x1000000;
        *(float *)&threeBottomRight->u = startUWord + spanU;
        *(float *)&threeBottomRight->v = the_texture_top + spanV;
        *(int *)((char *)drawingList + 112) += drawingList->vertexBytes;
        thisLeft += 50.0f;
        positionY += 50.0f;
        colourWord = -0xffff01;
        fourthTopLeftPointer = drawingList->currentVertices;
        *(int *)&fourthTopLeftPointer->x = *(int *)&thisLeft;
        *(int *)&fourthTopLeftPointer->y = *(int *)&positionY;
        fourthTopLeftPointer->z = depth;
        fourthTopLeftPointer->rhw = 0x3f800000;
        fourthTopLeftPointer->colour = colourWord;
        fourthTopLeftPointer->specular = -0x1000000;
        fourthTopLeftPointer->u = *(int *)&startUWord;
        fourthTopLeftPointer->v = *(int *)&the_texture_top;
        colourWord = -0xff0100;
        fourthBottomLeftAt = drawingList->currentVertices + 1;
        *(int *)&fourthBottomLeftAt->x = *(int *)&thisLeft;
        fourthBottomLeftAt->y = positionY + quadHeight;
        fourthBottomLeftAt->z = depth;
        fourthBottomLeftAt->rhw = 0x3f800000;
        fourthBottomLeftAt->colour = colourWord;
        fourthBottomLeftAt->specular = -0x1000000;
        fourthBottomLeftAt->u = *(int *)&startUWord;
        *(float *)&fourthBottomLeftAt->v = the_texture_top + spanV;
        colourWord = -0x10000;
        fourTopRightKept = drawingList->currentVertices + 2;
        fourTopRightKept->x = thisLeft + width;
        *(int *)&fourTopRightKept->y = *(int *)&positionY;
        fourTopRightKept->z = depth;
        fourTopRightKept->rhw = 0x3f800000;
        fourTopRightKept->colour = colourWord;
        fourTopRightKept->specular = -0x1000000;
        *(float *)&fourTopRightKept->u = startUWord + spanU;
        fourTopRightKept->v = *(int *)&the_texture_top;
        colourWord = -1;
        curFourthBottomRight = drawingList->currentVertices + 3;
        curFourthBottomRight->x = thisLeft + width;
        curFourthBottomRight->y = positionY + quadHeight;
        curFourthBottomRight->z = depth;
        curFourthBottomRight->rhw = 0x3f800000;
        curFourthBottomRight->colour = colourWord;
        curFourthBottomRight->specular = -0x1000000;
        *(float *)&curFourthBottomRight->u = startUWord + spanU;
        *(float *)&curFourthBottomRight->v = the_texture_top + spanV;
        DrawSpriteBlocks(drawingList, GetGraphicsState());
        ForgetSpriteBlocks(drawingList);
    }
}

/* WHAT IT DOES: Draws one textured triangle as a test of a drawing list. Nothing calls it.
 * HOW: Writes three corners with different colours and the whole texture, draws them at once
 *      and forgets them.
 * Entry: a drawing list for triangles with a texture.
 * Exit: nothing. */
/* @implements 0x0066EE1E ff7 DrawTestTriangle */
void DrawTestTriangle(DrawingList *drawingList)
{
    ScreenVertex *oneTopRightCorner;
    ScreenVertex *bottomLeftCorner;
    ScreenVertex *topLeftCorner;
    float thisTextureHeight;
    int cornerRhw;
    float textureWidth;
    int depth;
    float positionY;
    float thisLeft;
    float heightNow;
    float width;
    float startVHeld;
    float startUVar;
    int colourHere;
    int triangleCount;

    triangleCount = 1;
    if (ReserveSpritePrimitives(triangleCount, drawingList)) {
        thisLeft = 200.0f;
        positionY = 100.0f;
        depth = 0x3e4ccccd;
        cornerRhw = 0x3f800000;
        width = 100.0f;
        heightNow = 100.0f;
        startUVar = 0.0f;
        startVHeld = 0.0f;
        textureWidth = 1.0f;
        thisTextureHeight = 1.0f;
        colourHere = -0xffff01;
        topLeftCorner = drawingList->currentVertices;
        *(int *)&topLeftCorner->x = *(int *)&thisLeft;
        *(int *)&topLeftCorner->y = *(int *)&positionY;
        topLeftCorner->z = depth;
        topLeftCorner->rhw = 0x3f800000;
        topLeftCorner->colour = colourHere;
        topLeftCorner->specular = -0x1000000;
        topLeftCorner->u = *(int *)&startUVar;
        topLeftCorner->v = *(int *)&startVHeld;
        colourHere = -0xff0100;
        bottomLeftCorner = drawingList->currentVertices + 1;
        *(int *)&bottomLeftCorner->x = *(int *)&thisLeft;
        bottomLeftCorner->y = positionY + heightNow;
        bottomLeftCorner->z = depth;
        bottomLeftCorner->rhw = 0x3f800000;
        bottomLeftCorner->colour = colourHere;
        bottomLeftCorner->specular = -0x1000000;
        bottomLeftCorner->u = *(int *)&startUVar;
        *(float *)&bottomLeftCorner->v = startVHeld + thisTextureHeight;
        colourHere = -0x10000;
        oneTopRightCorner = drawingList->currentVertices + 2;
        oneTopRightCorner->x = thisLeft + width;
        *(int *)&oneTopRightCorner->y = *(int *)&positionY;
        oneTopRightCorner->z = depth;
        oneTopRightCorner->rhw = 0x3f800000;
        oneTopRightCorner->colour = colourHere;
        oneTopRightCorner->specular = -0x1000000;
        *(float *)&oneTopRightCorner->u = startUVar + textureWidth;
        oneTopRightCorner->v = *(int *)&startVHeld;
        DrawSpriteBlocks(drawingList, GetGraphicsState());
        ForgetSpriteBlocks(drawingList);
    }
}

/* WHAT IT DOES: Covers the screen twice with textured squares as a test of a drawing list.
 *      Nothing calls it.
 * HOW: Fills 14 rows of 20 squares of 32 pixels, draws them, forgets them and does the same
 *      once more. A list of the picture kind gets the squares as pictures through
 *      AddPictureQuad. For other lists all 280 squares are reserved at once; the way that
 *      reserves them one by one is switched off.
 * Entry: a drawing list for quads with a texture.
 * Exit: nothing. */
/* @implements 0x0066EFC8 ff7 DrawTestScreen */
void DrawTestScreen(DrawingList *drawingList)
{
    int pictureColumn;
    int one_picture_y;
    int pictureXNow;
    int pictureRow;
    ScreenVertex *secondBottomRightHere;
    ScreenVertex *secondTopRight;
    ScreenVertex *secondBottomLeft;
    ScreenVertex *secondTopLeftNow;
    ScreenVertex *oneBottomRight;
    ScreenVertex *oneTopRight;
    ScreenVertex *oneBottomLeft;
    ScreenVertex *oneTopLeft;
    ScreenVertex *offSecondBottomRight;
    ScreenVertex *ownSingleSecondTopRight;
    ScreenVertex *theOffSecondBottomLeft;
    ScreenVertex *singleSecondTopLeft;
    ScreenVertex *singleFirstBottomRight;
    ScreenVertex *singleFirstTopRightNow;
    ScreenVertex *thisOffFirstBottomLeft;
    ScreenVertex *ownSingleFirstTopLeft;
    int column;
    float curSpanV;
    int inverseWNow;
    float spanU;
    int count;
    int depth;
    float positionY;
    float thisLeft;
    float squareHeight;
    float width;
    float startVHeld;
    float startUVar;
    int colourHere;
    int line;

    if ((int)drawingList->kind != 17) {
        if (0) {
            count = 280;
            depth = 0x3f666666;
            inverseWNow = 0x3f800000;
            width = 32.0f;
            squareHeight = 32.0f;
            startUVar = 0.0f;
            startVHeld = 0.0f;
            spanU = 0.25f;
            curSpanV = 0.5f;
            positionY = 0.0f;
            for (line = 0; line < 14; line++) {
                thisLeft = 0.0f;
                for (column = 0; column < 20; column++) {
                    if (ReserveSpritePrimitives(1, drawingList)) {
                        colourHere = -0xffff01;
                        ownSingleFirstTopLeft = drawingList->currentVertices;
                        *(int *)&ownSingleFirstTopLeft->x = *(int *)&thisLeft;
                        *(int *)&ownSingleFirstTopLeft->y = *(int *)&positionY;
                        ownSingleFirstTopLeft->z = depth;
                        ownSingleFirstTopLeft->rhw = 0x3f800000;
                        ownSingleFirstTopLeft->colour = colourHere;
                        ownSingleFirstTopLeft->specular = -0x1000000;
                        ownSingleFirstTopLeft->u = *(int *)&startUVar;
                        ownSingleFirstTopLeft->v = *(int *)&startVHeld;
                        colourHere = -0xff0100;
                        thisOffFirstBottomLeft = drawingList->currentVertices + 1;
                        *(int *)&thisOffFirstBottomLeft->x = *(int *)&thisLeft;
                        thisOffFirstBottomLeft->y = positionY + squareHeight;
                        thisOffFirstBottomLeft->z = depth;
                        thisOffFirstBottomLeft->rhw = 0x3f800000;
                        thisOffFirstBottomLeft->colour = colourHere;
                        thisOffFirstBottomLeft->specular = -0x1000000;
                        thisOffFirstBottomLeft->u = *(int *)&startUVar;
                        *(float *)&thisOffFirstBottomLeft->v = startVHeld + curSpanV;
                        colourHere = -0x10000;
                        singleFirstTopRightNow = drawingList->currentVertices + 2;
                        singleFirstTopRightNow->x = thisLeft + width;
                        *(int *)&singleFirstTopRightNow->y = *(int *)&positionY;
                        singleFirstTopRightNow->z = depth;
                        singleFirstTopRightNow->rhw = 0x3f800000;
                        singleFirstTopRightNow->colour = colourHere;
                        singleFirstTopRightNow->specular = -0x1000000;
                        *(float *)&singleFirstTopRightNow->u = startUVar + spanU;
                        singleFirstTopRightNow->v = *(int *)&startVHeld;
                        colourHere = -1;
                        singleFirstBottomRight = drawingList->currentVertices + 3;
                        singleFirstBottomRight->x = thisLeft + width;
                        singleFirstBottomRight->y = positionY + squareHeight;
                        singleFirstBottomRight->z = depth;
                        singleFirstBottomRight->rhw = 0x3f800000;
                        singleFirstBottomRight->colour = colourHere;
                        singleFirstBottomRight->specular = -0x1000000;
                        *(float *)&singleFirstBottomRight->u = startUVar + spanU;
                        *(float *)&singleFirstBottomRight->v = startVHeld + curSpanV;
                    }
                    thisLeft += 32.0f;
                }
                positionY += 32.0f;
            }
            DrawSpriteBlocks(drawingList, GetGraphicsState());
            ForgetSpriteBlocks(drawingList);
            count = 280;
            positionY = 0.0f;
            for (line = 0; line < 14; line++) {
                thisLeft = 0.0f;
                for (column = 0; column < 20; column++) {
                    if (ReserveSpritePrimitives(1, drawingList)) {
                        colourHere = -0xffff01;
                        singleSecondTopLeft = drawingList->currentVertices;
                        *(int *)&singleSecondTopLeft->x = *(int *)&thisLeft;
                        *(int *)&singleSecondTopLeft->y = *(int *)&positionY;
                        singleSecondTopLeft->z = depth;
                        singleSecondTopLeft->rhw = 0x3f800000;
                        singleSecondTopLeft->colour = colourHere;
                        singleSecondTopLeft->specular = -0x1000000;
                        singleSecondTopLeft->u = *(int *)&startUVar;
                        singleSecondTopLeft->v = *(int *)&startVHeld;
                        colourHere = -0xff0100;
                        theOffSecondBottomLeft = drawingList->currentVertices + 1;
                        *(int *)&theOffSecondBottomLeft->x = *(int *)&thisLeft;
                        theOffSecondBottomLeft->y = positionY + squareHeight;
                        theOffSecondBottomLeft->z = depth;
                        theOffSecondBottomLeft->rhw = 0x3f800000;
                        theOffSecondBottomLeft->colour = colourHere;
                        theOffSecondBottomLeft->specular = -0x1000000;
                        theOffSecondBottomLeft->u = *(int *)&startUVar;
                        *(float *)&theOffSecondBottomLeft->v = startVHeld + curSpanV;
                        colourHere = -0x10000;
                        ownSingleSecondTopRight = drawingList->currentVertices + 2;
                        ownSingleSecondTopRight->x = thisLeft + width;
                        *(int *)&ownSingleSecondTopRight->y = *(int *)&positionY;
                        ownSingleSecondTopRight->z = depth;
                        ownSingleSecondTopRight->rhw = 0x3f800000;
                        ownSingleSecondTopRight->colour = colourHere;
                        ownSingleSecondTopRight->specular = -0x1000000;
                        *(float *)&ownSingleSecondTopRight->u = startUVar + spanU;
                        ownSingleSecondTopRight->v = *(int *)&startVHeld;
                        colourHere = -1;
                        offSecondBottomRight = drawingList->currentVertices + 3;
                        offSecondBottomRight->x = thisLeft + width;
                        offSecondBottomRight->y = positionY + squareHeight;
                        offSecondBottomRight->z = depth;
                        offSecondBottomRight->rhw = 0x3f800000;
                        offSecondBottomRight->colour = colourHere;
                        offSecondBottomRight->specular = -0x1000000;
                        *(float *)&offSecondBottomRight->u = startUVar + spanU;
                        *(float *)&offSecondBottomRight->v = startVHeld + curSpanV;
                    }
                    thisLeft += 32.0f;
                }
                positionY += 32.0f;
            }
            DrawSpriteBlocks(drawingList, GetGraphicsState());
            ForgetSpriteBlocks(drawingList);
        } else {
            count = 280;
            if (ReserveSpritePrimitives(count, drawingList)) {
                *drawingList->currentPalette = 0;
                drawingList->lastPalette = 0;
                depth = 0x3f666666;
                inverseWNow = 0x3f800000;
                width = 32.0f;
                squareHeight = 32.0f;
                startUVar = 0.0f;
                startVHeld = 0.0f;
                spanU = 0.25f;
                curSpanV = 0.5f;
                positionY = 0.0f;
                for (line = 0; line < 14; line++) {
                    thisLeft = 0.0f;
                    for (column = 0; column < 20; column++) {
                        colourHere = -0x10000;
                        colourHere = -0xff0100;
                        colourHere = -0xffff01;
                        colourHere = -1;
                        oneTopLeft = drawingList->currentVertices;
                        *(int *)&oneTopLeft->x = *(int *)&thisLeft;
                        *(int *)&oneTopLeft->y = *(int *)&positionY;
                        oneTopLeft->z = depth;
                        oneTopLeft->rhw = 0x3f800000;
                        oneTopLeft->colour = colourHere;
                        oneTopLeft->specular = -0x1000000;
                        oneTopLeft->u = *(int *)&startUVar;
                        oneTopLeft->v = *(int *)&startVHeld;
                        oneBottomLeft = drawingList->currentVertices + 1;
                        *(int *)&oneBottomLeft->x = *(int *)&thisLeft;
                        oneBottomLeft->y = positionY + squareHeight;
                        oneBottomLeft->z = depth;
                        oneBottomLeft->rhw = 0x3f800000;
                        oneBottomLeft->colour = colourHere;
                        oneBottomLeft->specular = -0x1000000;
                        oneBottomLeft->u = *(int *)&startUVar;
                        *(float *)&oneBottomLeft->v = startVHeld + curSpanV;
                        oneTopRight = drawingList->currentVertices + 2;
                        oneTopRight->x = thisLeft + width;
                        *(int *)&oneTopRight->y = *(int *)&positionY;
                        oneTopRight->z = depth;
                        oneTopRight->rhw = 0x3f800000;
                        oneTopRight->colour = colourHere;
                        oneTopRight->specular = -0x1000000;
                        *(float *)&oneTopRight->u = startUVar + spanU;
                        oneTopRight->v = *(int *)&startVHeld;
                        oneBottomRight = drawingList->currentVertices + 3;
                        oneBottomRight->x = thisLeft + width;
                        oneBottomRight->y = positionY + squareHeight;
                        oneBottomRight->z = depth;
                        oneBottomRight->rhw = 0x3f800000;
                        oneBottomRight->colour = colourHere;
                        oneBottomRight->specular = -0x1000000;
                        *(float *)&oneBottomRight->u = startUVar + spanU;
                        *(float *)&oneBottomRight->v = startVHeld + curSpanV;
                        *(int *)((char *)drawingList + 112) += drawingList->vertexBytes;
                        thisLeft += 32.0f;
                    }
                    positionY += 32.0f;
                }
                DrawSpriteBlocks(drawingList, GetGraphicsState());
                ForgetSpriteBlocks(drawingList);
            }
            count = 280;
            if (ReserveSpritePrimitives(count, drawingList)) {
                positionY = 0.0f;
                for (line = 0; line < 14; line++) {
                    thisLeft = 0.0f;
                    for (column = 0; column < 20; column++) {
                        colourHere = -0x10000;
                        colourHere = -0xff0100;
                        colourHere = -0xffff01;
                        colourHere = -1;
                        secondTopLeftNow = drawingList->currentVertices;
                        *(int *)&secondTopLeftNow->x = *(int *)&thisLeft;
                        *(int *)&secondTopLeftNow->y = *(int *)&positionY;
                        secondTopLeftNow->z = depth;
                        secondTopLeftNow->rhw = 0x3f800000;
                        secondTopLeftNow->colour = colourHere;
                        secondTopLeftNow->specular = -0x1000000;
                        secondTopLeftNow->u = *(int *)&startUVar;
                        secondTopLeftNow->v = *(int *)&startVHeld;
                        secondBottomLeft = drawingList->currentVertices + 1;
                        *(int *)&secondBottomLeft->x = *(int *)&thisLeft;
                        secondBottomLeft->y = positionY + squareHeight;
                        secondBottomLeft->z = depth;
                        secondBottomLeft->rhw = 0x3f800000;
                        secondBottomLeft->colour = colourHere;
                        secondBottomLeft->specular = -0x1000000;
                        secondBottomLeft->u = *(int *)&startUVar;
                        *(float *)&secondBottomLeft->v = startVHeld + curSpanV;
                        secondTopRight = drawingList->currentVertices + 2;
                        secondTopRight->x = thisLeft + width;
                        *(int *)&secondTopRight->y = *(int *)&positionY;
                        secondTopRight->z = depth;
                        secondTopRight->rhw = 0x3f800000;
                        secondTopRight->colour = colourHere;
                        secondTopRight->specular = -0x1000000;
                        *(float *)&secondTopRight->u = startUVar + spanU;
                        secondTopRight->v = *(int *)&startVHeld;
                        secondBottomRightHere = drawingList->currentVertices + 3;
                        secondBottomRightHere->x = thisLeft + width;
                        secondBottomRightHere->y = positionY + squareHeight;
                        secondBottomRightHere->z = depth;
                        secondBottomRightHere->rhw = 0x3f800000;
                        secondBottomRightHere->colour = colourHere;
                        secondBottomRightHere->specular = -0x1000000;
                        *(float *)&secondBottomRightHere->u = startUVar + spanU;
                        *(float *)&secondBottomRightHere->v = startVHeld + curSpanV;
                        *(int *)((char *)drawingList + 112) += drawingList->vertexBytes;
                        thisLeft += 32.0f;
                    }
                    positionY += 32.0f;
                }
                DrawSpriteBlocks(drawingList, GetGraphicsState());
                ForgetSpriteBlocks(drawingList);
            }
        }
    } else {
        one_picture_y = 0;
        for (pictureRow = 0; pictureRow < 14; pictureRow++) {
            pictureXNow = 0;
            for (pictureColumn = 0; pictureColumn < 20; pictureColumn++) {
                AddPictureQuad(pictureXNow, one_picture_y, 0, 0, drawingList);
                pictureXNow += 32;
            }
            one_picture_y += 32;
        }
        DrawSprite((int)drawingList, GetGraphicsState());
        ResetSpriteQuads(drawingList);
        ResetSprite(drawingList);
        one_picture_y = 0;
        for (pictureRow = 0; pictureRow < 14; pictureRow++) {
            pictureXNow = 0;
            for (pictureColumn = 0; pictureColumn < 20; pictureColumn++) {
                AddPictureQuad(pictureXNow, one_picture_y, 0, 0, drawingList);
                pictureXNow += 32;
            }
            one_picture_y += 32;
        }
        DrawSprite((int)drawingList, GetGraphicsState());
        ResetSpriteQuads(drawingList);
        ResetSprite(drawingList);
    }
}
