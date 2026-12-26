#include "game.h"

/* A packed color, copied as one record. */
struct ColorWord {
    int word;
};

/* WHAT IT DOES: Tells whether a triangle on the screen turns the way that the triangles of a
 *      mesh are seen from. Nothing calls it.
 * HOW: Compares the two products of the edges that meet in the middle corner. The same test is
 *      written out in AddMeshToDepthList.
 * Entry: the first, the middle and the last corner.
 * Exit: 1 when the triangle is seen from its front, 0 otherwise. */
/* @implements 0x00664950 ff7 IsScreenTriangleVisible */
int IsScreenTriangleVisible(FirstScreenCorner *firstCorner, MiddleScreenCorner *middleCorner, LastScreenCorner *lastCorner)
{
    return (firstCorner->screenX - middleCorner->screenX) * (lastCorner->screenY - middleCorner->screenY) <= (firstCorner->screenY - middleCorner->screenY) * (lastCorner->screenX - middleCorner->screenX);
}

/* WHAT IT DOES: Draws an entry of the depth list that holds a triangle or a quad with its own
 *      corners.
 * HOW: A texture whose surface was lost (0x887601C2) is loaded again first, and the palette of
 *      the entry is chosen. What to do when the texture is still missing has been left empty.
 *      The render state is sent to the device only when it is not the one used last. The
 *      corners of the entry are then drawn with the indices of the batch. A draw answered with
 *      0x8876021C is counted and tried again; any other error is reported and ends the loop.
 * Entry: the entry, with its render state or 0.
 * Exit: the triangles are drawn and the render state is noted as the last one. */
/* @implements 0x006649A4 ff7 DrawSortedTriangles */
void DrawSortedTriangles(SortedDrawing *entry)
{
    int drawResult;
    SortedIndexBatch *batch;
    int lostResult;
    int textureRecord;
    int *device;
    RenderStateForm *stateBlock;
    GraphicsState *ownState;

    ownState = GetGraphicsState();
    device = ownState->d3dDevice2;
    stateBlock = (RenderStateForm *)entry->renderState;
    if (stateBlock) {
        textureRecord = *(int *)((char *)stateBlock + 20);
        if (textureRecord && *(int *)((char *)textureRecord + 8)) {
            lostResult = ((Com24_0 *)*(int *)((char *)textureRecord + 8))->m24();
            if (lostResult == -0x7789fe3e) {
                *(int *)((char *)stateBlock + 20) = (int)RestoreLostTexture((TextureOrDeviceCaps *)textureRecord);
                /* What to do when the texture is still missing has been left empty. */
                if (!*(int *)((char *)stateBlock + 20)) {
                }
            }
            SelectTexturePalette(entry->paletteNumber, stateBlock);
        }
        if (lastSortedRenderState != (int)stateBlock) {
            lastSortedRenderState = (int)stateBlock;
            BindRenderState((int)stateBlock, ownState);
        }
    }
    batch = entry->batch;
    do {
        drawResult = ((Com30_7 *)device)->m30(4, 3, (int)entry + 112, batch->vertexCount, batch->indices, batch->indexCount, batch->drawFlags);
        switch (drawResult) {
        case 0:
            break;
        case -0x7789fde4:
            CountBusyDraw(1, (int)ownState);
            break;
        default:
            CheckDirectXResult(drawResult, "C:\\lib\\src\\graphics\\dx_3d2d.cpp", 123);
            drawResult = 0;
        }
    } while (drawResult);
}

/* WHAT IT DOES: Draws an entry of the depth list that holds a whole part of a polygon set.
 * HOW: A texture whose surface was lost (0x887601C2) is loaded again first. What to do when the
 *      texture is still missing has been left empty. The render state is sent to the device
 *      only when it is not the one used last. The world matrix is the one the entry points to,
 *      or else its own copy; it is set when the matrix set has a handle for it. The batch is
 *      drawn without clipping when the polygon set does not ask for it. A draw answered with
 *      0x8876021C is counted and tried again; any other error is reported and ends the loop.
 * Entry: the entry with the polygon set, the batch, the render state and the matrix set.
 * Exit: the part is drawn when it has a batch. */
/* @implements 0x00664AD8 ff7 DrawSortedMesh */
void DrawSortedMesh(SortedDrawing *entry)
{
    int drawResult;
    int lostResult;
    int textureRecord;
    int *device;
    SortedMatrixSet *oneMatrices;
    SortedIndexBatch *theBatch;
    RenderStateForm *stateBlock;
    GraphicsState *ownState;
    int thisWorldMatrix;
    SortedPolygonSet *polygonSet;

    ownState = GetGraphicsState();
    device = ownState->d3dDevice2;
    polygonSet = entry->polygonSet;
    theBatch = entry->batch;
    stateBlock = (RenderStateForm *)entry->renderState;
    oneMatrices = entry->matrixSet;
    if (entry->otherMatrix) {
        thisWorldMatrix = entry->otherMatrix;
    } else {
        thisWorldMatrix = (int)entry + 28;
    }
    if (stateBlock) {
        textureRecord = *(int *)((char *)stateBlock + 20);
        if (textureRecord && *(int *)((char *)textureRecord + 8)) {
            lostResult = ((Com24_0 *)*(int *)((char *)textureRecord + 8))->m24();
            if (lostResult == -0x7789fe3e) {
                *(int *)((char *)stateBlock + 20) = (int)RestoreLostTexture((TextureOrDeviceCaps *)textureRecord);
                /* What to do when the texture is still missing has been left empty. */
                if (!*(int *)((char *)stateBlock + 20)) {
                }
            }
            SelectTexturePalette(entry->paletteNumber, stateBlock);
        }
        if (lastSortedRenderState != (int)stateBlock) {
            lastSortedRenderState = (int)stateBlock;
            BindRenderState((int)stateBlock, ownState);
        }
    }
    if (theBatch) {
        if (oneMatrices && oneMatrices->worldHandle) {
            ((Com26_2 *)device)->m26(1, thisWorldMatrix);
        }
        if (!polygonSet->needsClipping) {
            theBatch->drawFlags |= 4;
        } else {
            theBatch->drawFlags &= ~0x4;
        }
        do {
            drawResult = ((Com30_7 *)device)->m30(theBatch->primitiveKind, theBatch->vertexKind, theBatch->vertices, theBatch->vertexCount, theBatch->indices, theBatch->indexCount, theBatch->drawFlags);
            switch (drawResult) {
            case 0:
                break;
            case -0x7789fde4:
                CountBusyDraw(1, (int)ownState);
                break;
            default:
                CheckDirectXResult(drawResult, "C:\\lib\\src\\graphics\\dx_3d2d.cpp", 298);
                drawResult = 0;
            }
        } while (drawResult);
    }
}

/* WHAT IT DOES: Draws an entry of the depth list that holds one triangle of a polygon set.
 * HOW: A texture whose surface was lost (0x887601C2) is loaded again first, and the palette of
 *      the entry is chosen. What to do when the texture is still missing has been left empty.
 *      The render state is sent to the device only when it is not the one used last. The three
 *      corners of the entry are drawn without indices. A draw answered with 0x8876021C is
 *      counted and tried again; any other error is reported and ends the loop.
 * Entry: the entry, with its render state or 0.
 * Exit: the triangle is drawn and the render state is noted as the last one. */
/* @implements 0x00664C9F ff7 DrawSortedMeshTriangle */
void DrawSortedMeshTriangle(SortedDrawing *entry)
{
    int drawResult;
    int lostResult;
    int textureRecord;
    int *device;
    RenderStateForm *stateBlock;
    GraphicsState *ownState;

    ownState = GetGraphicsState();
    device = ownState->d3dDevice2;
    stateBlock = (RenderStateForm *)entry->renderState;
    if (stateBlock) {
        textureRecord = *(int *)((char *)stateBlock + 20);
        if (textureRecord && *(int *)((char *)textureRecord + 8)) {
            lostResult = ((Com24_0 *)*(int *)((char *)textureRecord + 8))->m24();
            if (lostResult == -0x7789fe3e) {
                *(int *)((char *)stateBlock + 20) = (int)RestoreLostTexture((TextureOrDeviceCaps *)textureRecord);
                /* What to do when the texture is still missing has been left empty. */
                if (!*(int *)((char *)stateBlock + 20)) {
                }
            }
            SelectTexturePalette(entry->paletteNumber, stateBlock);
        }
        if (lastSortedRenderState != (int)stateBlock) {
            lastSortedRenderState = (int)stateBlock;
            BindRenderState((int)stateBlock, ownState);
        }
    }
    do {
        drawResult = ((Com29_5 *)device)->m29(4, 3, (int)entry + 112, 3, 8);
        switch (drawResult) {
        case 0:
            break;
        case -0x7789fde4:
            CountBusyDraw(1, (int)ownState);
            break;
        default:
            CheckDirectXResult(drawResult, "C:\\lib\\src\\graphics\\dx_3d2d.cpp", 410);
            drawResult = 0;
        }
    } while (drawResult);
}

/* WHAT IT DOES: Draws an entry of the depth list whose corners lie in the blocks of a drawing
 *      list.
 * HOW: The render state is that of the polygon set of the drawing list. A texture whose surface
 *      was lost (0x887601C2) is loaded again first, and the palette of the entry is chosen.
 *      What to do when the texture is still missing has been left empty. The state is sent to
 *      the device only when it is not the one used last. The corners and indices of one item
 *      are drawn. A draw answered with 0x8876021C is counted and tried again; any other error
 *      is reported and ends the loop.
 * Entry: the entry with the drawing list, the first corner, the indices and the palette number.
 * Exit: the item is drawn and the render state is noted as the last one. */
/* @implements 0x00664DB5 ff7 DrawSortedListItem */
void DrawSortedListItem(SortedDrawing *entry)
{
    int drawResult;
    int lostResult;
    int textureRecord;
    int *device;
    SortedDrawingList *spriteList;
    RenderStateForm *stateBlock;
    GraphicsState *ownState;

    ownState = GetGraphicsState();
    device = ownState->d3dDevice2;
    spriteList = entry->drawingList;
    stateBlock = (RenderStateForm *)spriteList->polygonSet->renderState;
    if (stateBlock) {
        textureRecord = *(int *)((char *)stateBlock + 20);
        if (textureRecord && *(int *)((char *)textureRecord + 8)) {
            lostResult = ((Com24_0 *)*(int *)((char *)textureRecord + 8))->m24();
            if (lostResult == -0x7789fe3e) {
                *(int *)((char *)stateBlock + 20) = (int)RestoreLostTexture((TextureOrDeviceCaps *)textureRecord);
                /* What to do when the texture is still missing has been left empty. */
                if (!*(int *)((char *)stateBlock + 20)) {
                }
            }
            SelectTexturePalette(entry->paletteNumber, stateBlock);
        }
        if (lastSortedRenderState != (int)stateBlock) {
            lastSortedRenderState = (int)stateBlock;
            BindRenderState((int)stateBlock, ownState);
        }
    }
    do {
        drawResult = ((Com30_7 *)device)->m30(4, 3, entry->listCorners, spriteList->verticesPerItem, entry->listIndices, spriteList->indicesPerItem, 8);
        switch (drawResult) {
        case 0:
            break;
        case -0x7789fde4:
            CountBusyDraw(1, (int)ownState);
            break;
        default:
            CheckDirectXResult(drawResult, "C:\\lib\\src\\graphics\\dx_3d2d.cpp", 526);
            drawResult = 0;
        }
    } while (drawResult);
}

/* WHAT IT DOES: Draws an entry of the list sorted by depth with Direct3D.
 * HOW: Chooses the routine by the kind of the entry: 0 a triangle and 1 a quad of a sprite, 2 a
 *      triangle and 3 a quad of a drawing list, 4 a whole part of a polygon set, 5 one triangle
 *      of a polygon set.
 * Entry: the entry.
 * Exit: the entry is drawn. */
/* @implements 0x00664EEA ff7 DrawSortedDirect3dItem */
void DrawSortedDirect3dItem(SortedDrawing *entry)
{
    SortedDrawing *item;

    item = entry;
    switch (item->drawKind) {
    case 0:
        DrawSortedTriangles(item);
        break;
    case 1:
        DrawSortedTriangles(item);
        break;
    case 2:
        DrawSortedListItem(item);
        break;
    case 3:
        DrawSortedListItem(item);
        break;
    case 4:
        DrawSortedMesh(item);
        break;
    case 5:
        DrawSortedMeshTriangle(item);
    }
}

/* WHAT IT DOES: Frees the list that sorts triangles by depth.
 * HOW: Frees the pool of its entries, the table of its rows and the list itself.
 * Entry: the list; it may be 0.
 * Exit: nothing. */
/* @implements 0x00664F7C ff7 FreeDepthSortList */
void FreeDepthSortList(DepthSortList *depthList)
{
    if (depthList) {
        FreeBlockPool(depthList->entryPool);
        FreeSortTable(*(int *)((char *)depthList + 36));
        FreeMemory((int)depthList, "C:\\lib\\src\\graphics\\dx_3d2d.cpp", 599);
    }
}

/* WHAT IT DOES: Makes the list that sorts triangles by depth.
 * HOW: Notes the two factors that turn a depth into a row and into a place in the row, and
 *      takes a pool of entries of 240 bytes and a table of rows. The depth test is switched on
 *      for its drawings.
 * Entry: the number of entries, the scale of the places in a row and the number of rows.
 * Exit: the list, or 0 when something could not be made. */
/* @implements 0x00664FBB ff7 NewDepthSortList */
DepthSortList *NewDepthSortList(int entryCount, int placeScale, int rowCount)
{
    int failure;
    DepthSortList *depthList;

    failure = 1;
    depthList = (DepthSortList *)AllocateClearedMemory(1, 40, "C:\\lib\\src\\graphics\\dx_3d2d.cpp", 609);
    if (depthList) {
        depthList->usesDepthTest = 1;
        *(int *)((char *)depthList + 8) = placeScale;
        depthList->placeScale = (float)placeScale;
        *(int *)((char *)depthList + 16) = rowCount;
        depthList->rowScale = (float)rowCount;
        depthList->entryPool = (BlockPool *)MakeBlockPool(240, entryCount * 240, 0);
        if (depthList->entryPool) {
            *(int *)((char *)depthList + 36) = MakeSortTable(rowCount, entryCount);
            if (*(int *)((char *)depthList + 36)) {
                failure = 0;
            }
        }
    }
    if (failure) {
        FreeDepthSortList(depthList);
        depthList = 0;
    }
    return depthList;
}

/* WHAT IT DOES: Takes entries from the pool of the list that sorts triangles by depth.
 * HOW: Asks the pool for a number of entries in one piece.
 * Entry: the number of entries and the list, which may be 0.
 * Exit: the first entry, or 0 when there are none left. */
/* @implements 0x00665083 ff7 TakeDepthSortEntries */
SortedDrawingEntry *TakeDepthSortEntries(int count, DepthSortList *depthList)
{
    int taken;
    int entries;

    entries = 0;
    if (depthList) {
        taken = (int)TakePoolBlocks(count, depthList->entryPool);
        entries = taken;
    }
    return (SortedDrawingEntry *)entries;
}

/* WHAT IT DOES: Empties the list that sorts triangles by depth.
 * HOW: Marks all entries of the pool as free and empties all rows.
 * Entry: the list, which may be 0, and the graphics record, which is not used.
 * Exit: the list is empty. */
/* @implements 0x006650B9 ff7 EmptyDepthSortList */
void EmptyDepthSortList(DepthSortList *depthList, int state)
{
    if (depthList) {
        depthList->clearedCount = 0;
        ResetBlockPool(depthList->entryPool);
        ClearSortTable(depthList->rows);
    }
}

/* WHAT IT DOES: Draws the list that sorts triangles by depth.
 * HOW: Starts the blended pass when the list asks for it, switches the depth test on when the
 *      list asks for it, forgets the render state used last and draws the entries row by row,
 *      the farthest first.
 * Entry: the list, which may be 0, and the graphics record.
 * Exit: the entries are drawn; they stay in the list. */
/* @implements 0x006650EB ff7 DrawDepthSortList */
void DrawDepthSortList(DepthSortList *depthList, GraphicsState *state)
{
    DriverTable *driver;

    if (depthList) {
        driver = GetDriverTable(state);
        if (depthList->startsBlendedPass) {
            StartDrawPass(1, state);
        }
        if (*(int *)&depthList->usesDepthTest) {
            SetRenderFeature(15, 1, state);
        }
        if (depthList->rows) {
            lastSortedRenderState = 0;
            ForEachSortTableEntry(depthList->rows, driver->drawSortedItem);
        }
    }
}

/* WHAT IT DOES: Empties the list that sorts triangles by depth.
 * HOW: Does nothing when sorting is off.
 * Entry: the graphics record; it may be 0.
 * Exit: nothing. */
/* @implements 0x00665164 ff7 ResetDepthSortedDrawings */
void ResetDepthSortedDrawings(GraphicsState *state)
{
    if (state && state->depthSortOn) {
        EmptyDepthSortList(state->depthSortList, (int)state);
    }
}

/* WHAT IT DOES: Draws the triangles that were sorted by depth.
 * HOW: Does nothing when sorting is off.
 * Entry: the graphics record; it may be 0.
 * Exit: nothing. */
/* @implements 0x00665191 ff7 DrawDepthSortedDrawings */
void DrawDepthSortedDrawings(GraphicsState *state)
{
    if (state && state->depthSortOn) {
        DrawDepthSortList(state->depthSortList, state);
    }
}

/* WHAT IT DOES: Puts an entry in the list that sorts triangles by depth.
 * HOW: The rounding is hand-written assembly in the original. The depth is turned round (1
 *      minus it), so that the farthest comes first. Its product with the number of rows gives
 *      the row, less 1, and that with the scale of the places gives the place in the row. The
 *      place is also stored in the entry.
 * Entry: the depth as a float, the entry and the list.
 * Exit: 1 when the row lies in the table; otherwise 0, and nothing is stored. */
/* @behaves 0x006651BE ff7 SortEntryByDepth */
int SortEntryByDepth(int depthBits, int entry, int table)
{
    int found;
    float depth;
    float scaledRow;
    float scaledColumn;
    int row;
    int column;

    found = 0;
    depth = 1.0f - *(float *)&depthBits;
    scaledRow = depth * *(float *)(table + 20);
    row = RoundFloatToInt(scaledRow);
    row -= 1;
    if (row >= 0 && row < *(int *)(table + 16)) {
        scaledColumn = depth * *(float *)(table + 12);
        column = RoundFloatToInt(scaledColumn);
        *(float *)(entry + 4) = scaledColumn;
        AddSortTableEntry(*(SortTable **)(table + 36), column, row, entry);
        found = 1;
    }
    return found;
}

/* WHAT IT DOES: Puts the triangles of a part of a polygon set in the list sorted by depth.
 * HOW: When the render state does not ask for single triangles, one entry stands for the whole
 *      part, sorted by the depth of the origin of its matrix. Otherwise all points of the part
 *      are projected, and each triangle that is seen from its front gets an entry of kind 5,
 *      sorted by the mean depth of its corners, with the projected corners and their colours
 *      and texture places. The test that a corner lies in front of the viewer reads a number
 *      that the projection used here does not store.
 * Entry: the world matrix, a second matrix that is used in its place when it is not 0, the
 *        batch, the polygon set, the render state, the part or 0 for the whole set, and the
 *        graphics record.
 * Exit: the entries are in the list. Nothing happens when sorting is off. */
/* @implements 0x00665253 ff7 AddMeshToDepthList */
void AddMeshToDepthList(int worldMatrix, int otherMatrix, PolygonBatch *batch, DrawnPolygonSet *polygonSet, RenderStateForm *renderState, int part, GraphicsState *state)
{
    float oneMeanDepth;
    SecondProjectedMeshCorner *thisSecondCorner;
    FirstProjectedMeshCorner *firstCorner;
    SecondMeshVertex *secondVertexAt;
    FirstMeshVertex *firstVertexKept;
    ProjectedCorner *projectedRef;
    u16 *cornerNumbersHere;
    ThirdProjectedMeshCorner *thirdCorner;
    int clipPoint[4];
    ThirdMeshVertex *ownThirdVertex;
    int trianglesLeftVar;
    int toScreen[16];
    int matrix;
    int theNumber;
    int theTriangleCount;
    int numPoints;
    MemoryBlock *thePoints;
    int partVertices;
    int cornersNow;
    int originOnScreen[2];
    int originScreenDepth;
    int unused;
    int curOriginClip[4];
    int originDepth;
    int originMatrix;
    SortedDrawingEntry *curEntry;
    DepthSortList *depthList;

    if (state->depthSortOn) {
        depthList = state->depthSortList;
        if (!renderState->sortsTriangles) {
            curEntry = TakeDepthSortEntries(1, depthList);
            if (curEntry) {
                if (otherMatrix) {
                    originMatrix = otherMatrix;
                } else {
                    originMatrix = worldMatrix;
                }
                ProjectMatrixOrigin(originMatrix, (ClipPoint *)curOriginClip, (ScreenPoint *)originOnScreen);
                originDepth = originScreenDepth;
                if (SortEntryByDepth(originDepth, (int)curEntry, (int)depthList)) {
                    curEntry->drawKind = 4;
                    *(int *)((char *)curEntry + 8) = (int)polygonSet;
                    *(int *)((char *)curEntry + 12) = (int)batch;
                    curEntry->paletteNumber = 0.0f;
                    *(int *)((char *)curEntry + 20) = (int)renderState;
                    *(int *)((char *)curEntry + 24) = part;
                    curEntry->otherMatrix = otherMatrix;
                    if (worldMatrix) {
                        *(Block64 *)((char *)curEntry + 28) = *(Block64 *)worldMatrix;
                    } else if (!otherMatrix) {
                        MakeIdentityMatrix((Matrix4 *)((int)curEntry + 28));
                    }
                    curEntry->matrixSet = (int)polygonSet->matrixSet;
                }
            }
        } else {
            if (part) {
                theTriangleCount = *(int *)((char *)part + 8);
                numPoints = *(int *)((char *)part + 16);
                thePoints = (MemoryBlock *)(polygonSet->polygonFile->points + *(int *)((char *)part + 12) * 12);
                cornersNow = polygonSet->projectedCorners + *(int *)((char *)part + 12) * 20;
            } else {
                theTriangleCount = *(int *)((char *)polygonSet->polygonFile + 36);
                numPoints = *(int *)((char *)polygonSet->polygonFile + 12);
                thePoints = (MemoryBlock *)polygonSet->polygonFile->points;
                cornersNow = polygonSet->projectedCorners;
            }
            partVertices = *(int *)((char *)batch + 16);
            curEntry = TakeDepthSortEntries(theTriangleCount, depthList);
            if (curEntry) {
                if (otherMatrix) {
                    matrix = otherMatrix;
                } else {
                    matrix = worldMatrix;
                }
                if (polygonSet->projectedCorners && GetPointToScreenMatrix(matrix, (int)toScreen)) {
                    projectedRef = (ProjectedCorner *)cornersNow;
                    for (theNumber = numPoints; theNumber > 0; theNumber--) {
                        TransformPointToClip((int)toScreen, (int)thePoints, (int)clipPoint);
                        ProjectPointWithInverse((ClipPoint *)clipPoint, projectedRef);
                        *(int *)&thePoints += 12;
                        *(int *)&projectedRef += 20;
                    }
                    cornerNumbersHere = (u16 *)*(int *)((char *)batch + 24);
                    for (trianglesLeftVar = theTriangleCount; trianglesLeftVar > 0; (*(&trianglesLeftVar))--) {
                        theNumber = *cornerNumbersHere;
                        cornerNumbersHere++;
                        firstCorner = (FirstProjectedMeshCorner *)(cornersNow + theNumber * 20);
                        firstVertexKept = (FirstMeshVertex *)(partVertices + theNumber * 32);
                        theNumber = *cornerNumbersHere;
                        cornerNumbersHere++;
                        thisSecondCorner = (SecondProjectedMeshCorner *)(cornersNow + theNumber * 20);
                        secondVertexAt = (SecondMeshVertex *)(partVertices + theNumber * 32);
                        theNumber = *cornerNumbersHere;
                        cornerNumbersHere++;
                        thirdCorner = (ThirdProjectedMeshCorner *)(cornersNow + theNumber * 20);
                        ownThirdVertex = (ThirdMeshVertex *)(partVertices + theNumber * 32);
                        if (firstCorner->clipW > 0.0 && (thisSecondCorner->clipW > 0.0 && (thirdCorner->clipW > 0.0 && (firstCorner->screenX - thisSecondCorner->screenX) * (thirdCorner->screenY - thisSecondCorner->screenY) <= (firstCorner->screenY - thisSecondCorner->screenY) * (thirdCorner->screenX - thisSecondCorner->screenX)))) {
                            oneMeanDepth = (firstCorner->depth + thisSecondCorner->depth + thirdCorner->depth) * 0.33333334f;
                            if (SortEntryByDepth(*(int *)&oneMeanDepth, (int)curEntry, (int)depthList)) {
                                curEntry->drawKind = 5;
                                *(int *)((char *)curEntry + 12) = (int)batch;
                                curEntry->paletteNumber = 0.0f;
                                *(int *)((char *)curEntry + 20) = (int)renderState;
                                curEntry->firstX = *(int *)firstCorner;
                                curEntry->firstY = *(int *)((char *)firstCorner + 4);
                                curEntry->firstZ = (u8 *)*(int *)((char *)firstCorner + 8);
                                curEntry->firstRhw = firstCorner->inverseW;
                                curEntry->firstColour = firstVertexKept->colour;
                                curEntry->firstSpecular = firstVertexKept->specular;
                                curEntry->firstU = firstVertexKept->textureU;
                                curEntry->firstV = firstVertexKept->textureV;
                                curEntry->secondX = *(int *)thisSecondCorner;
                                curEntry->secondY = *(int *)((char *)thisSecondCorner + 4);
                                curEntry->secondZ = (int *)*(int *)((char *)thisSecondCorner + 8);
                                curEntry->secondRhw = thisSecondCorner->inverseW;
                                curEntry->secondColour = secondVertexAt->colour;
                                curEntry->secondSpecular = secondVertexAt->specular;
                                curEntry->secondU = secondVertexAt->textureU;
                                curEntry->secondV = secondVertexAt->textureV;
                                curEntry->thirdX = *(int *)thirdCorner;
                                curEntry->thirdY = *(int *)((char *)thirdCorner + 4);
                                curEntry->thirdZ = *(int *)((char *)thirdCorner + 8);
                                curEntry->thirdRhw = thirdCorner->inverseW;
                                curEntry->thirdColour = ownThirdVertex->colour;
                                curEntry->thirdSpecular = ownThirdVertex->specular;
                                curEntry->thirdU = ownThirdVertex->textureU;
                                curEntry->thirdV = ownThirdVertex->textureV;
                                *(int *)&curEntry += 240;
                            }
                        }
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Puts the triangles of a sprite instance in the list sorted by depth.
 * HOW: One entry holds the whole shape, of kind 0 for a triangle and 1 for a quad. Shapes whose
 *      corners are places on the screen are copied and sorted by the depth of their first
 *      corner. The corners of shapes in space are projected first; they get an entry only when
 *      they are seen from their front, sorted by the mean depth of the corners. The test that a
 *      corner lies in front of the viewer reads a number that the projection used here does not
 *      store. The entry is taken from the pool even when it is not used.
 * Entry: the world matrix, a second matrix that is noted but not used, the batch with the
 *        indices, the render state, the instance and the graphics record.
 * Exit: the entry is in the list. Nothing happens when sorting is off. */
/* @implements 0x0066585A ff7 AddSpriteToDepthList */
void AddSpriteToDepthList(int worldMatrix, int otherMatrix, PolygonBatch *batch, RenderStateForm *renderState, SpriteInstance *instance, GraphicsState *state)
{
    SecondProjectedCorner *thisSecondCorner;
    ProjectedCorner *firstCorner;
    float theDepth;
    int toScreen[16];
    int points;
    SpriteOwner *thisSprite;
    ProjectedCorner *projected;
    FourthProjectedCorner *oneFourthCorner;
    ThirdProjectedCorner *cornerThree;
    SortedDrawingEntry *sorted;
    int cornersLeftKept;
    DepthSortList *sortList;
    int ownClipPoint[4];
    int theKeptMatrix;
    int pointOne[5];
    int pointTwo[5];
    int thirdPointNow[5];
    int fourthPoint[5];

    if (state->depthSortOn) {
        sortList = state->depthSortList;
        sorted = TakeDepthSortEntries(1, sortList);
        if (sorted) {
            points = (int)instance + 12;
            theKeptMatrix = otherMatrix;
            thisSprite = instance->owner;
            switch (thisSprite->shapeKind) {
            case 0:
            case 2:
            case 4:
                *(int *)&theDepth = (int)instance->firstZ;
                if (SortEntryByDepth(*(int *)&theDepth, (int)sorted, (int)sortList)) {
                    sorted->drawKind = 0.0f;
                    *(int *)((char *)sorted + 12) = (int)batch;
                    *(int *)((char *)sorted + 16) = instance->paletteNumber;
                    *(int *)((char *)sorted + 20) = (int)renderState;
                    sorted->firstX = instance->firstX;
                    sorted->firstY = instance->firstY;
                    sorted->firstZ = instance->firstZ;
                    sorted->firstRhw = instance->firstRhw;
                    sorted->firstColour = instance->firstColour;
                    sorted->firstSpecular = -0x1000000;
                    sorted->firstU = instance->firstU;
                    sorted->firstV = instance->firstV;
                    sorted->secondX = instance->secondX;
                    sorted->secondY = instance->secondY;
                    sorted->secondZ = instance->secondZ;
                    sorted->secondRhw = instance->secondRhw;
                    sorted->secondColour = instance->secondColour;
                    sorted->secondSpecular = (int *)-0x1000000;
                    sorted->secondU = instance->secondU;
                    sorted->secondV = instance->secondV;
                    sorted->thirdX = instance->thirdX;
                    sorted->thirdY = instance->thirdY;
                    sorted->thirdZ = instance->thirdZ;
                    sorted->thirdRhw = instance->thirdRhw;
                    sorted->thirdColour = instance->thirdColour;
                    sorted->thirdSpecular = -0x1000000;
                    sorted->thirdU = instance->thirdU;
                    sorted->thirdV = instance->thirdV;
                    sorted->fourthX = instance->fourthX;
                    sorted->fourthY = instance->fourthY;
                    sorted->fourthZ = instance->fourthZ;
                    sorted->fourthRhw = instance->fourthRhw;
                    sorted->fourthColour = instance->fourthColour;
                    sorted->fourthSpecular = -0x1000000;
                    sorted->fourthU = instance->fourthU;
                    sorted->fourthV = instance->fourthV;
                }
                break;
            case 8:
            case 10:
            case 12:
            case 17:
                *(int *)&theDepth = (int)instance->firstZ;
                if (SortEntryByDepth(*(int *)&theDepth, (int)sorted, (int)sortList)) {
                    sorted->drawKind = 1;
                    *(int *)((char *)sorted + 12) = (int)batch;
                    *(int *)((char *)sorted + 16) = instance->paletteNumber;
                    *(int *)((char *)sorted + 20) = (int)renderState;
                    sorted->firstX = instance->firstX;
                    sorted->firstY = instance->firstY;
                    sorted->firstZ = instance->firstZ;
                    sorted->firstRhw = instance->firstRhw;
                    sorted->firstColour = instance->firstColour;
                    sorted->firstSpecular = -0x1000000;
                    sorted->firstU = instance->firstU;
                    sorted->firstV = instance->firstV;
                    sorted->secondX = instance->secondX;
                    sorted->secondY = instance->secondY;
                    sorted->secondZ = instance->secondZ;
                    sorted->secondRhw = instance->secondRhw;
                    sorted->secondColour = instance->secondColour;
                    sorted->secondSpecular = (int *)-0x1000000;
                    sorted->secondU = instance->secondU;
                    sorted->secondV = instance->secondV;
                    sorted->thirdX = instance->thirdX;
                    sorted->thirdY = instance->thirdY;
                    sorted->thirdZ = instance->thirdZ;
                    sorted->thirdRhw = instance->thirdRhw;
                    sorted->thirdColour = instance->thirdColour;
                    sorted->thirdSpecular = -0x1000000;
                    sorted->thirdU = instance->thirdU;
                    sorted->thirdV = instance->thirdV;
                    sorted->fourthX = instance->fourthX;
                    sorted->fourthY = instance->fourthY;
                    sorted->fourthZ = instance->fourthZ;
                    sorted->fourthRhw = instance->fourthRhw;
                    sorted->fourthColour = instance->fourthColour;
                    sorted->fourthSpecular = -0x1000000;
                    sorted->fourthU = instance->fourthU;
                    sorted->fourthV = instance->fourthV;
                }
                break;
            case 1:
            case 3:
            case 5:
                if (GetPointToScreenMatrix(worldMatrix, (int)toScreen)) {
                    projected = (ProjectedCorner *)pointOne;
                    for (cornersLeftKept = 3; cornersLeftKept > 0; cornersLeftKept--) {
                        TransformPointToClip((int)toScreen, points, (int)ownClipPoint);
                        ProjectPointWithInverse((ClipPoint *)ownClipPoint, projected);
                        points += 12;
                        *(int *)&projected += 20;
                    }
                    firstCorner = (ProjectedCorner *)pointOne;
                    thisSecondCorner = (SecondProjectedCorner *)pointTwo;
                    cornerThree = (ThirdProjectedCorner *)thirdPointNow;
                    if (firstCorner->clipW > 0.0 && (thisSecondCorner->clipW > 0.0 && (cornerThree->clipW > 0.0 && (firstCorner->screenX - thisSecondCorner->screenX) * (cornerThree->screenY - thisSecondCorner->screenY) >= (firstCorner->screenY - thisSecondCorner->screenY) * (cornerThree->screenX - thisSecondCorner->screenX)))) {
                        theDepth = (firstCorner->depth + thisSecondCorner->depth + cornerThree->depth) * 0.33333334f;
                        if (SortEntryByDepth(*(int *)&theDepth, (int)sorted, (int)sortList)) {
                            sorted->drawKind = 0.0f;
                            *(int *)((char *)sorted + 12) = (int)batch;
                            *(int *)((char *)sorted + 16) = instance->paletteNumber;
                            *(int *)((char *)sorted + 20) = (int)renderState;
                            sorted->firstX = *(int *)firstCorner;
                            sorted->firstY = *(int *)((char *)firstCorner + 4);
                            sorted->firstZ = (u8 *)*(int *)((char *)firstCorner + 8);
                            sorted->firstRhw = (void *)firstCorner->inverseW;
                            sorted->firstColour = instance->firstColour;
                            sorted->firstSpecular = -0x1000000;
                            sorted->firstU = instance->firstU;
                            sorted->firstV = instance->firstV;
                            sorted->secondX = *(int *)thisSecondCorner;
                            sorted->secondY = *(int *)((char *)thisSecondCorner + 4);
                            sorted->secondZ = (int *)*(int *)((char *)thisSecondCorner + 8);
                            sorted->secondColour = instance->secondColour;
                            sorted->secondSpecular = (int *)-0x1000000;
                            sorted->secondU = instance->secondU;
                            sorted->secondV = instance->secondV;
                            sorted->secondRhw = thisSecondCorner->inverseW;
                            sorted->thirdX = *(int *)cornerThree;
                            sorted->thirdY = *(int *)((char *)cornerThree + 4);
                            sorted->thirdZ = *(int *)((char *)cornerThree + 8);
                            sorted->thirdRhw = cornerThree->inverseW;
                            sorted->thirdColour = instance->thirdColour;
                            sorted->thirdSpecular = -0x1000000;
                            sorted->thirdU = instance->thirdU;
                            sorted->thirdV = instance->thirdV;
                        }
                    }
                }
                break;
            case 9:
            case 11:
            case 13:
                if (GetPointToScreenMatrix(worldMatrix, (int)toScreen)) {
                    projected = (ProjectedCorner *)pointOne;
                    for (cornersLeftKept = 4; cornersLeftKept > 0; cornersLeftKept--) {
                        TransformPointToClip((int)toScreen, points, (int)ownClipPoint);
                        ProjectPointWithInverse((ClipPoint *)ownClipPoint, projected);
                        points += 12;
                        *(int *)&projected += 20;
                    }
                    firstCorner = (ProjectedCorner *)pointOne;
                    thisSecondCorner = (SecondProjectedCorner *)pointTwo;
                    cornerThree = (ThirdProjectedCorner *)thirdPointNow;
                    oneFourthCorner = (FourthProjectedCorner *)fourthPoint;
                    if (firstCorner->clipW > 0.0 && (thisSecondCorner->clipW > 0.0 && (cornerThree->clipW > 0.0 && (oneFourthCorner->clipW > 0.0 && (firstCorner->screenX - thisSecondCorner->screenX) * (cornerThree->screenY - thisSecondCorner->screenY) >= (firstCorner->screenY - thisSecondCorner->screenY) * (cornerThree->screenX - thisSecondCorner->screenX))))) {
                        theDepth = (firstCorner->depth + thisSecondCorner->depth + cornerThree->depth + oneFourthCorner->depth) * 0.25f;
                        if (SortEntryByDepth(*(int *)&theDepth, (int)sorted, (int)sortList)) {
                            sorted->drawKind = 1;
                            *(int *)((char *)sorted + 12) = (int)batch;
                            *(int *)((char *)sorted + 16) = instance->paletteNumber;
                            *(int *)((char *)sorted + 20) = (int)renderState;
                            sorted->firstX = *(int *)firstCorner;
                            sorted->firstY = *(int *)((char *)firstCorner + 4);
                            sorted->firstZ = (u8 *)*(int *)((char *)firstCorner + 8);
                            sorted->firstRhw = (void *)firstCorner->inverseW;
                            sorted->firstColour = instance->firstColour;
                            sorted->firstSpecular = -0x1000000;
                            sorted->firstU = instance->firstU;
                            sorted->firstV = instance->firstV;
                            sorted->secondX = *(int *)thisSecondCorner;
                            sorted->secondY = *(int *)((char *)thisSecondCorner + 4);
                            sorted->secondZ = (int *)*(int *)((char *)thisSecondCorner + 8);
                            sorted->secondRhw = thisSecondCorner->inverseW;
                            sorted->secondColour = instance->secondColour;
                            sorted->secondSpecular = (int *)-0x1000000;
                            sorted->secondU = instance->secondU;
                            sorted->secondV = instance->secondV;
                            sorted->thirdX = *(int *)cornerThree;
                            sorted->thirdY = *(int *)((char *)cornerThree + 4);
                            sorted->thirdZ = *(int *)((char *)cornerThree + 8);
                            sorted->thirdRhw = cornerThree->inverseW;
                            sorted->thirdColour = instance->thirdColour;
                            sorted->thirdSpecular = -0x1000000;
                            sorted->thirdU = instance->thirdU;
                            sorted->thirdV = instance->thirdV;
                            sorted->fourthX = oneFourthCorner->screenX;
                            sorted->fourthY = oneFourthCorner->screenY;
                            sorted->fourthZ = *(int *)((char *)oneFourthCorner + 8);
                            sorted->fourthRhw = oneFourthCorner->inverseW;
                            sorted->fourthColour = instance->fourthColour;
                            sorted->fourthSpecular = -0x1000000;
                            sorted->fourthU = instance->fourthU;
                            sorted->fourthV = instance->fourthV;
                        }
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Puts the primitives of a sprite's drawing blocks in the list sorted by depth.
 * HOW: For every block a run of entries is taken from the pool. Each primitive is sorted by the
 *      depth of its first corner. The entry gets kind 2 for shapes up to 5, which are
 *      triangles, and 3 above, the drawing list, the first corner and the indices of the block.
 *      The palette number is that of the primitive when each has its own, otherwise 0. Each
 *      empty if (0) is a test the compiler left out: no code of it is left, only a gap in the
 *      order the registers are used.
 * Entry: the drawing list with its blocks, and the graphics record.
 * Exit: the entries are in the list. Nothing happens without blocks or without a routine that
 *        prepares the drawing. */
/* @implements 0x0066641C ff7 AddFacesToDepthList */
void AddFacesToDepthList(DrawingList *drawingList, GraphicsState *state)
{
    int thisItemsLeft;
    void *curCorners;
    int firstPalette;
    int drawKind;
    SortedDrawingEntry *sorted;
    DepthSortList *sortList;
    DrawingBlock *drawingBlock;
    u8 *palettesNow;

    drawingBlock = (DrawingBlock *)drawingList->blocks;
    if (drawingBlock && drawingList->beginDraw) {
        sortList = state->depthSortList;
        if ((int)drawingList->kind <= 5) {
            drawKind = 2;
        } else {
            drawKind = 3;
        }
        firstPalette = 0;
        if (0) {
            /* left out by the compiler */
        }
        do {
            sorted = TakeDepthSortEntries(*(int *)&drawingBlock->itemCount, sortList);
            if (sorted) {
                curCorners = drawingBlock->corners;
                palettesNow = *(u8 **)&drawingBlock->paletteMemory;
                for (thisItemsLeft = *(int *)&drawingBlock->itemCount; thisItemsLeft > 0; thisItemsLeft--) {
                    if (SortEntryByDepth(*(int *)((char *)curCorners + 8), (int)sorted, (int)sortList)) {
                        *(int *)sorted = drawKind;
                        if (drawingList->paletteUse == 2) {
                            *(int *)((char *)sorted + 16) = *palettesNow;
                        } else {
                            *(int *)((char *)sorted + 16) = firstPalette;
                        }
                        sorted->drawingList = drawingList;
                        sorted->listCorners = curCorners;
                        *(ColorWord *)&sorted->listIndices = *(ColorWord *)&drawingBlock->indices;
                    }
                    *(int *)&curCorners += drawingList->verticesPerItem * 32;
                    palettesNow++;
                    *(int *)&sorted += 240;
                }
            }
            drawingBlock = drawingBlock->nextBlock;
        } while (drawingBlock);
    }
}
