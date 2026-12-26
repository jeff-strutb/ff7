#include "game.h"

/* WHAT IT DOES: Releases the viewport, the device and the interface of Direct3D 5.
 * HOW: In that order; each address is cleared after its release. Nothing happens when the first
 *      Direct3D interface is not open.
 * Entry: graphics the graphics record.
 * Exit: nothing. */
/* @implements 0x0069EBC0 ff7 ReleaseDirect3d2 */
void ReleaseDirect3d2(GraphicsState *graphics)
{
    if (graphics && graphics->direct3d) {
        if (graphics->viewport2) {
            ((Com2_0 *)graphics->viewport2)->m2();
            graphics->viewport2 = 0;
        }
        if (graphics->d3dDevice2) {
            ((Com2_0 *)graphics->d3dDevice2)->m2();
            graphics->d3dDevice2 = 0;
        }
        if (graphics->direct3d2) {
            ((Com2_0 *)graphics->direct3d2)->m2();
            graphics->direct3d2 = 0;
        }
    }
}

/* WHAT IT DOES: Asks for the interface of Direct3D 5.
 * HOW: The first Direct3D interface is asked for the newer one by its identifier; the answer is
 *      stored at direct3d2. An error is logged.
 * Entry: graphics the graphics record; useDirect3d2 must be set.
 * Exit: 1 when the interface is there, else 0. */
/* @implements 0x0069EC72 ff7 OpenDirect3d2Interface */
int OpenDirect3d2Interface(GraphicsState *graphics)
{
    int opened;
    int *theDirect3d2;

    opened = 0;
    if (graphics && (graphics->useDirect3d2 && (graphics->direct3d && CheckDirectXResult(((Com0_2 *)graphics->direct3d)->m0((int)direct3D2InterfaceId, (int)graphics + 732), batchSourceName, 289)))) {
        theDirect3d2 = graphics->direct3d2;
        if (theDirect3d2) {
            opened = 1;
        }
    }
    return opened;
}

/* WHAT IT DOES: Sets the target surface and the viewport of the Direct3D 5 device.
 * HOW: Each is set only when its switch is on. A viewport that was set well makes the answer 1
 *      again, even after the surface has failed.
 * Entry: setsSurface and setsViewport the two switches; surface the surface to draw to;
 *        viewport the viewport, both have to be given; graphics the graphics record.
 * Exit: 1 when it went well, else 0. */
/* @implements 0x0069ECFA ff7 SetDirect3d2Targets */
int SetDirect3d2Targets(int setsSurface, int setsViewport, int *surface, int *viewport, GraphicsState *graphicsArg)
{
    int *device;
    int good;
    int *oneDirect3d2;
    int flags;

    good = 0;
    if (surface && (viewport && graphicsArg)) {
        oneDirect3d2 = graphicsArg->direct3d2;
        device = graphicsArg->d3dDevice2;
        if (oneDirect3d2 && device) {
            good = 1;
            flags = 0;
            if (setsSurface) {
                if (CheckDirectXResult(((Com15_2 *)device)->m15((int)surface, flags), "C:\\lib\\src\\graphics\\dx_rend5.cpp", 322)) {
                } else {
                    good = 0;
                }
            }
            if (setsViewport) {
                good = 0;
                if (CheckDirectXResult(((Com13_1 *)device)->m13((int)viewport), "C:\\lib\\src\\graphics\\dx_rend5.cpp", 335)) {
                    good = 1;
                }
            }
        }
    }
    return good;
}

/* WHAT IT DOES: Fills an indexed batch with its first settings.
 * HOW: Clears the 40 bytes, sets the kind of drawing to a list of triangles (4) and the flags
 *      to 8, by which the device does not keep track of the area drawn.
 * Entry: batch the batch or 0.
 * Exit: nothing. */
/* @implements 0x0069EDDB ff7 InitPolygonBatch */
void InitPolygonBatch(MemoryBlock *batch)
{
    if (batch) {
        ClearMemory(40, (int)batch);
        batch->polygonCount = 4;
        batch->useFlags = 8;
    }
}

/* WHAT IT DOES: Frees an indexed batch.
 * HOW: Frees the memory of the vertices, the corner numbers and the batch.
 * Entry: batch the batch or 0.
 * Exit: nothing. */
/* @implements 0x0069EE08 ff7 FreePolygonBatch */
void FreePolygonBatch(int *batch)
{
    if (batch) {
        FreeMemory(batch[9], "C:\\lib\\src\\graphics\\dx_rend5.cpp", 365);
        FreeMemory(batch[6], "C:\\lib\\src\\graphics\\dx_rend5.cpp", 366);
        FreeMemory((int)batch, "C:\\lib\\src\\graphics\\dx_rend5.cpp", 367);
    }
}

/* WHAT IT DOES: Allocates an empty indexed batch.
 * HOW: Takes 40 bytes and lets InitPolygonBatch fill them.
 * Entry: nothing.
 * Exit: the batch, or 0 without memory. */
/* @implements 0x0069EE5B ff7 NewPolygonBatch */
MemoryBlock *NewPolygonBatch(void)
{
    MemoryBlock *batch;

    batch = AllocateMemory(40, "C:\\lib\\src\\graphics\\dx_rend5.cpp", 375);
    if (batch) {
        InitPolygonBatch(batch);
    }
    return batch;
}

/* WHAT IT DOES: Makes the vertices and corner numbers with which the Direct3D 5 device draws
 *      one part of a polygon file.
 * HOW: A file with groups gives the vertices and polygons of the group, one without gives all
 *      of them. The kind of vertex of the file, 0 to 2, becomes the vertex type 1 to 3 of the
 *      device. One vertex more than needed is allocated, so that the vertices can begin at a
 *      multiple of 32. The corner numbers of the polygons are copied one after the other, three
 *      for each; they count from the first vertex of the group.
 * Entry: part the number of the part; polygonFile the data.
 * Exit: the batch, or 0 without memory or when there is no such group. */
/* @implements 0x0069EE8F ff7 MakePolygonBatch */
int *MakePolygonBatch(int part, PolygonFileParts *polygonFile)
{
    BatchFilePolygon *cornersUsed;
    int target;
    int i;
    void *vertexMemory;
    BatchGroup *group;
    int vertexCount;
    int curPolygonCount;
    int theFirstVertex;
    int curFirstPolygon;
    BatchAlphaState *theRenderState;
    int noSuchGroupUsed;
    int failed;
    int *batchAt;

    failed = 1;
    batchAt = 0;
    if (polygonFile) {
        batchAt = (int *)NewPolygonBatch();
        if (batchAt) {
            noSuchGroupUsed = 0;
            theRenderState = 0;
            group = 0;
            if (polygonFile->groupCount > 0) {
                if (part < polygonFile->groupCount) {
                    group = (BatchGroup *)(polygonFile->groups + part * 56);
                    vertexCount = group->vertexCount;
                    curPolygonCount = group->polygonCount;
                    theFirstVertex = group->firstVertex;
                    curFirstPolygon = group->firstPolygon;
                    if (polygonFile->renderStates) {
                        theRenderState = (BatchAlphaState *)(polygonFile->renderStates + part * 100);
                    } else {
                        theRenderState = 0;
                    }
                } else {
                    noSuchGroupUsed = 1;
                }
            } else {
                vertexCount = polygonFile->vertexCount;
                curPolygonCount = polygonFile->polygonCount;
                theFirstVertex = 0;
                curFirstPolygon = 0;
                theRenderState = (BatchAlphaState *)polygonFile->renderStates;
            }
            if (!noSuchGroupUsed) {
                batchAt[1] = GetFileVertexSize(polygonFile);
                batchAt[2] = 4;
                switch (polygonFile->vertexKind) {
                case 0:
                    batchAt[3] = 1;
                    break;
                case 1:
                    batchAt[3] = 2;
                    break;
                case 2:
                    batchAt[3] = 3;
                    break;
                default:
                    batchAt[3] = 1;
                }
                batchAt[5] = vertexCount;
                batchAt[9] = (int)AllocateClearedMemory(batchAt[5] + 1, batchAt[1], "C:\\lib\\src\\graphics\\dx_rend5.cpp", 470);
                vertexMemory = (void *)batchAt[9];
                batchAt[4] = (int)vertexMemory + 31 & ~0x1f;
                batchAt[7] = curPolygonCount * 3;
                batchAt[6] = (int)AllocateClearedMemory(batchAt[7], 2, "C:\\lib\\src\\graphics\\dx_rend5.cpp", 482);
                if (batchAt[4] && batchAt[6]) {
                    WriteBatchVertices((ScreenVertex *)batchAt[4], theRenderState, group, polygonFile);
                    target = 0;
                    for (i = curFirstPolygon; i < curFirstPolygon + curPolygonCount; i++) {
                        cornersUsed = (BatchFilePolygon *)(polygonFile->polygons + i * 24);
                        *(s16 *)((char *)batchAt[6] + target * 2) = cornersUsed->firstCorner;
                        *(s16 *)((char *)batchAt[6] + target * 2 + 2) = cornersUsed->secondCorner;
                        *(s16 *)((char *)batchAt[6] + target * 2 + 4) = cornersUsed->thirdCorner;
                        target += 3;
                    }
                    failed = 0;
                }
            }
            if (failed) {
                FreePolygonBatch(batchAt);
                batchAt = 0;
            }
        }
    }
    return batchAt;
}

/* WHAT IT DOES: Writes the vertices of a part into its indexed batch.
 * HOW: The kind of vertex of the polygon file decides what stands beside the place and the
 *      texture place. Kind 0, which the device lights, has the normal, or 1, 0, 0 when the file
 *      has none. Kind 1, lit already, has the colour with the alpha of the render state and
 *      black as added colour. Kind 2, on the screen, is the same with 1 for the division by the
 *      distance. A part without texture places gets 0 for them.
 * Entry: vertices where to write; renderState the render state or 0; group the group of the
 *        part or 0 for the whole file; polygonFile the data.
 * Exit: the place behind the vertices. */
/* @implements 0x0069F135 ff7 WriteBatchVertices */
ScreenVertex *WriteBatchVertices(ScreenVertex *vertices, BatchAlphaState *renderState, BatchGroup *group, PolygonFileParts *polygonFile)
{
    ScreenVertex *screenVertex;
    float theDistance;
    ScreenVertex *coloured_vertex_used;
    ScreenVertex *vertex;
    int hasTexture;
    int thePoint;
    int vertexCount;
    int myFirstVertex;
    int texCoord;
    int firstTexCoordNow;

    hasTexture = 0;
    if (group) {
        vertexCount = group->vertexCount;
        myFirstVertex = group->firstVertex;
        firstTexCoordNow = group->firstTexCoord;
        texCoord = firstTexCoordNow;
        hasTexture = group->hasTexture;
    } else {
        vertexCount = polygonFile->vertexCount;
        myFirstVertex = 0;
        firstTexCoordNow = 0;
        texCoord = firstTexCoordNow;
        hasTexture = polygonFile->texCoordCount > 0;
    }
    switch (polygonFile->vertexKind) {
    case 0:
        vertex = vertices;
        for (thePoint = myFirstVertex; thePoint < myFirstVertex + vertexCount; thePoint++) {
            *(int *)vertex = (int)((BatchFilePoint *)polygonFile->vertices)[thePoint].x;
            *(int *)((char *)vertex + 4) = (int)((BatchFilePoint *)polygonFile->vertices)[thePoint].y;
            *(int *)((char *)vertex + 8) = (int)((BatchFilePoint *)polygonFile->vertices)[thePoint].z;
            if (polygonFile->normalCount > 0) {
                *(int *)((char *)vertex + 12) = (int)((BatchFileNormal *)polygonFile->normals)[thePoint].x;
                vertex->colour = ((BatchFileNormal *)polygonFile->normals)[thePoint].y;
                vertex->specular = ((BatchFileNormal *)polygonFile->normals)[thePoint].z;
            } else {
                *(float *)&vertex->rhw = 1.0f;
                vertex->colour = 0;
                vertex->specular = 0;
            }
            if (hasTexture && texCoord < polygonFile->texCoordCount) {
                *(int *)((char *)vertex + 24) = (int)((BatchFileTexCoord *)polygonFile->texCoords)[texCoord].u;
                *(int *)((char *)vertex + 28) = (int)((BatchFileTexCoord *)polygonFile->texCoords)[texCoord].v;
            } else {
                *(float *)&vertex->u = 0.0f;
                *(float *)&vertex->v = 0.0f;
            }
            vertex++;
            texCoord++;
        }
        vertices = vertex;
        break;
    case 1:
        coloured_vertex_used = vertices;
        for (thePoint = myFirstVertex; thePoint < myFirstVertex + vertexCount; thePoint++) {
            *(int *)coloured_vertex_used = (int)((BatchFilePoint *)polygonFile->vertices)[thePoint].x;
            *(int *)((char *)coloured_vertex_used + 4) = (int)((BatchFilePoint *)polygonFile->vertices)[thePoint].y;
            *(int *)((char *)coloured_vertex_used + 8) = (int)((BatchFilePoint *)polygonFile->vertices)[thePoint].z;
            *(float *)&coloured_vertex_used->rhw = 0.0f;
            coloured_vertex_used->colour = polygonFile->vertexColours[thePoint];
            SetBatchVertexAlpha((int *)((int)coloured_vertex_used + 16), renderState);
            coloured_vertex_used->specular = -0x1000000;
            if (hasTexture > 0 && texCoord < polygonFile->texCoordCount) {
                *(int *)((char *)coloured_vertex_used + 24) = (int)((BatchFileTexCoord *)polygonFile->texCoords)[texCoord].u;
                *(int *)((char *)coloured_vertex_used + 28) = (int)((BatchFileTexCoord *)polygonFile->texCoords)[texCoord].v;
            } else {
                *(float *)&coloured_vertex_used->u = 0.0f;
                *(float *)&coloured_vertex_used->v = 0.0f;
            }
            coloured_vertex_used++;
            texCoord++;
        }
        vertices = coloured_vertex_used;
        break;
    case 2:
        screenVertex = vertices;
        for (thePoint = myFirstVertex; thePoint < myFirstVertex + vertexCount; thePoint++) {
            *(int *)screenVertex = (int)((BatchFilePoint *)polygonFile->vertices)[thePoint].x;
            *(int *)((char *)screenVertex + 4) = (int)((BatchFilePoint *)polygonFile->vertices)[thePoint].y;
            *(int *)((char *)screenVertex + 8) = (int)((BatchFilePoint *)polygonFile->vertices)[thePoint].z;
            theDistance = 1.0f;
            *(float *)&screenVertex->rhw = 1.0f / theDistance;
            screenVertex->colour = polygonFile->vertexColours[thePoint];
            SetBatchVertexAlpha((int *)((int)screenVertex + 16), renderState);
            screenVertex->specular = -0x1000000;
            if (hasTexture > 0 && texCoord < polygonFile->texCoordCount) {
                *(int *)((char *)screenVertex + 24) = (int)((BatchFileTexCoord *)polygonFile->texCoords)[texCoord].u;
                *(int *)((char *)screenVertex + 28) = (int)((BatchFileTexCoord *)polygonFile->texCoords)[texCoord].v;
            } else {
                *(float *)&screenVertex->u = 0.0f;
                *(float *)&screenVertex->v = 0.0f;
            }
            screenVertex++;
            texCoord++;
        }
        vertices = screenVertex;
    }
    return vertices;
}

/* WHAT IT DOES: Gives the colour of a vertex the alpha of its render state.
 * HOW: Only when the render state has blending switched on (flag 0x400); the top byte of the
 *      colour is replaced.
 * Entry: colour the address of the colour; renderState the render state or 0.
 * Exit: nothing. */
/* @implements 0x0069F52E ff7 SetBatchVertexAlpha */
void SetBatchVertexAlpha(int *colour, BatchAlphaState *renderState)
{
    int newColour[1];

    if (renderState && renderState->flags & 0x400) {
        newColour[0] = *colour;
        *(u8 *)((char *)newColour + 3) = renderState->alpha;
        *colour = newColour[0];
    }
}

/* WHAT IT DOES: Gives the size of a vertex of the kind a polygon file uses.
 * HOW: Asks GetVertexKindSize with the kind of the file.
 * Entry: polygon file.
 * Exit: 32. */
/* @implements 0x0069F565 ff7 GetFileVertexSize */
int GetFileVertexSize(PolygonFileParts *polygonFile)
{
    return GetVertexKindSize(polygonFile->vertexKind);
}

/* WHAT IT DOES: Gives the size of a vertex of a kind.
 * HOW: The three kinds are told apart, but every one takes 32 bytes.
 * Entry: vertex kind.
 * Exit: 32. */
/* @implements 0x0069F579 ff7 GetVertexKindSize */
int GetVertexKindSize(int vertexKind)
{
    int vertexSize;

    switch (vertexKind) {
    case 0:
        vertexSize = 32;
        break;
    case 1:
        vertexSize = 32;
        break;
    case 2:
        vertexSize = 32;
        break;
    default:
        vertexSize = 32;
    }
    return vertexSize;
}

/* WHAT IT DOES: Makes the list of the indexed batches of a polygon set.
 * HOW: One empty entry for each part.
 * Entry: polygonSet the polygon set or 0.
 * Exit: 1 when the list was made, else 0. */
/* @implements 0x0069F5C2 ff7 AllocateDrawBatches */
int AllocateDrawBatches(PolygonSetBatchCount *polygonSet)
{
    int done;

    done = 0;
    if (polygonSet) {
        polygonSet->batches = AllocateClearedMemory(polygonSet->numParts, 4, "C:\\lib\\src\\graphics\\dx_rend5.cpp", 537);
        if (polygonSet->batches) {
            done = 1;
        }
    }
    return done;
}

/* WHAT IT DOES: Makes the indexed batch of one part of a polygon set.
 * HOW: MakePolygonBatch does the work. A set without a polygon file needs no batch.
 * Entry: part the number of the part; polygonFile the data or 0; polygonSet the set that gets
 *        the batch. The matrix set, the render state, the group and the graphics record are
 *        handed over by the driver but not used.
 * Exit: 1 when the batch is there or none is needed, else 0. */
/* @implements 0x0069F60B ff7 BuildDrawBatch */
int BuildDrawBatch(int part, int matrixSet, int renderState, int group, PolygonFileParts *polygonFile, PolygonSetBatches *polygonSet, int graphics)
{
    int done;

    done = 0;
    if (polygonFile) {
        if (polygonSet->batches) {
            polygonSet->batches[part] = (int)MakePolygonBatch(part, polygonFile);
            if (polygonSet->batches[part]) {
                done = 1;
            } else {
                done = 0;
            }
        }
    } else {
        done = 1;
    }
    return done;
}

/* WHAT IT DOES: Sends the changed settings of a render state to the Direct3D 5 device.
 * HOW: Every bit of the changed settings stands for one or more states of the device, and the
 *      flag of the same number tells which value they get: fill mode, texture and colour key,
 *      dithering, texture filter, perspective, culling, depth test (less or equal) and writing,
 *      blending, texture blending (always modulate), alpha test (greater, or always when off),
 *      edge smoothing, fog, specular light, shade mode, light states and the repeating of the
 *      texture. The colour key is on when the shown palette says so, or, without such a list,
 *      when the image has one. Blending takes its factors from the forced blend state when
 *      there is one. Shading is flat when it is forced or not asked for. When nothing but
 *      texture, blending and shade mode changed, a shorter way sets only these.
 * Entry: renderState the render state; graphics the graphics record.
 * Exit: nothing. */
/* @implements 0x0069F670 ff7 ApplyDirect3dRenderState */
void ApplyDirect3dRenderState(DeviceRenderState *renderState, DeviceStateSource *graphics)
{
    DeviceTexture *texture;
    KeyedImage *image;
    int textureHandle;
    PaletteKeyList *paletteNow;
    int ambientLight;
    int alphaReference;
    DeviceTexture *textureNow;
    KeyedImage *imageNow;
    int handleKept;
    PaletteKeyList *thePalette;
    int curSetting;
    int switchedOn;
    int changed;
    int *device;

    device = graphics->device;
    if (renderState && device) {
        changed = renderState->changedMask;
        if (changed & ~0x20402) {
            if (changed & 1) {
                if (renderState->flags & 1) {
                    curSetting = 2;
                } else {
                    curSetting = 3;
                }
                ((Com23_2 *)device)->m23(8, curSetting);
            }
            if (changed & 2) {
                textureNow = renderState->texture;
                if (textureNow && renderState->flags & 2) {
                    imageNow = textureNow->image;
                    handleKept = textureNow->textureHandle;
                    thePalette = textureNow->palette;
                    if (thePalette) {
                        if (thePalette->hasKeyList) {
                            if (thePalette->keyList[textureNow->shownPalette] & 1) {
                                switchedOn = 1;
                            } else {
                                switchedOn = 0;
                            }
                        } else if (imageNow->hasColourKey) {
                            switchedOn = 1;
                        } else {
                            switchedOn = 0;
                        }
                    } else if (imageNow->hasColourKey) {
                        switchedOn = 1;
                    } else {
                        switchedOn = 0;
                    }
                    ((Com23_2 *)device)->m23(41, switchedOn);
                } else {
                    ((Com23_2 *)device)->m23(41, 0);
                    handleKept = 0;
                }
                ((Com23_2 *)device)->m23(1, handleKept);
            }
            if (changed & 0x200) {
                if (renderState->flags & 0x200) {
                    switchedOn = 1;
                } else {
                    switchedOn = 0;
                }
                ((Com23_2 *)device)->m23(26, switchedOn);
            }
            if (changed & 4) {
                if (renderState->flags & 4) {
                    if (graphics) {
                        if (graphics->useHardware3d) {
                            curSetting = 1;
                        } else {
                            curSetting = 2;
                        }
                    } else {
                        curSetting = 1;
                    }
                } else {
                    curSetting = 1;
                }
                ((Com23_2 *)device)->m23(17, curSetting);
                ((Com23_2 *)device)->m23(18, curSetting);
            }
            if (changed & 8) {
                if (renderState->flags & 8) {
                    switchedOn = 1;
                } else {
                    switchedOn = 0;
                }
                ((Com23_2 *)device)->m23(4, switchedOn);
            }
            if (changed & 0x4000) {
                if (renderState->flags & 0x4000) {
                    curSetting = 1;
                    ((Com23_2 *)device)->m23(22, curSetting);
                } else if (changed & 0x2000) {
                    if (renderState->flags & 0x2000) {
                        curSetting = 2;
                    } else {
                        curSetting = 3;
                    }
                    ((Com23_2 *)device)->m23(22, curSetting);
                }
            } else if (changed & 0x2000) {
                if (renderState->flags & 0x2000) {
                    curSetting = 2;
                } else {
                    curSetting = 3;
                }
                ((Com23_2 *)device)->m23(22, curSetting);
            }
            if (changed & 0x8000) {
                if (renderState->flags & 0x8000) {
                    switchedOn = 1;
                } else {
                    switchedOn = 0;
                }
                ((Com23_2 *)device)->m23(7, switchedOn);
                ((Com23_2 *)device)->m23(23, 4);
            }
            if (changed & 0x10000) {
                if (renderState->flags & 0x10000) {
                    switchedOn = 1;
                } else {
                    switchedOn = 0;
                }
                ((Com23_2 *)device)->m23(14, switchedOn);
            }
            if (changed & 0x100) {
                if (renderState->flags & 0x100) {
                    switchedOn = 1;
                } else {
                    switchedOn = 0;
                }
                ((Com23_2 *)device)->m23(41, switchedOn);
            }
            if (changed & 0x400) {
                if (renderState->flags & 0x400) {
                    switchedOn = 1;
                } else {
                    switchedOn = 0;
                }
                if (graphics->blendOption) {
                    ((Com23_2 *)device)->m23(27, switchedOn);
                } else {
                    ((Com23_2 *)device)->m23(27, switchedOn);
                }
                if (switchedOn) {
                    if (graphics->blendStateForced) {
                        curSetting = graphics->forcedBlendState->sourceBlend;
                        ((Com23_2 *)device)->m23(19, curSetting);
                        curSetting = graphics->forcedBlendState->targetBlend;
                        ((Com23_2 *)device)->m23(20, curSetting);
                    } else {
                        curSetting = renderState->sourceBlend;
                        ((Com23_2 *)device)->m23(19, curSetting);
                        curSetting = renderState->targetBlend;
                        ((Com23_2 *)device)->m23(20, curSetting);
                    }
                } else {
                    curSetting = 2;
                    ((Com23_2 *)device)->m23(19, curSetting);
                    curSetting = 1;
                    ((Com23_2 *)device)->m23(20, curSetting);
                }
            }
            if (changed & 0x10) {
                if (renderState->flags & 0x10) {
                    curSetting = 2;
                } else {
                    curSetting = 2;
                }
                ((Com23_2 *)device)->m23(21, curSetting);
            }
            if (changed & 0x800) {
                if (renderState->flags & 0x800) {
                    switchedOn = 1;
                } else {
                    switchedOn = 0;
                }
                ((Com23_2 *)device)->m23(15, switchedOn);
                if (switchedOn) {
                    curSetting = 5;
                    alphaReference = renderState->alphaReference;
                    ((Com23_2 *)device)->m23(25, curSetting);
                    ((Com23_2 *)device)->m23(24, alphaReference);
                } else {
                    curSetting = 8;
                    ((Com23_2 *)device)->m23(25, curSetting);
                    ((Com23_2 *)device)->m23(24, renderState->alphaReference);
                }
            }
            if (changed & 0x1000) {
                if (renderState->flags & 0x1000) {
                    switchedOn = 1;
                } else {
                    switchedOn = 0;
                }
                ((Com23_2 *)device)->m23(2, switchedOn);
            }
            if (changed & 0x100000) {
                if (renderState->flags & 0x100000) {
                    switchedOn = 1;
                } else {
                    switchedOn = 0;
                }
                ((Com23_2 *)device)->m23(28, switchedOn);
            }
            if (changed & 0x40000) {
                if (renderState->flags & 0x40000) {
                    switchedOn = 1;
                } else {
                    switchedOn = 0;
                }
                ((Com23_2 *)device)->m23(29, switchedOn);
            }
            if (changed & 0x20000) {
                if (renderState->flags & 0x20000 && !graphics->flatShadingForced) {
                    curSetting = renderState->shadeMode;
                } else {
                    curSetting = 1;
                }
                ((Com23_2 *)device)->m23(9, curSetting);
            }
            if (changed & 0x80000) {
                ambientLight = renderState->ambientLight;
                if (renderState->material && renderState->flags & 0x80000) {
                    ((Com25_2 *)device)->m25(1, *renderState->material);
                    ((Com25_2 *)device)->m25(2, ambientLight);
                } else {
                    ((Com25_2 *)device)->m25(1, 0);
                    ((Com25_2 *)device)->m25(2, ambientLight);
                }
            }
            if (changed & 0x20) {
                if (renderState->flags & 0x20) {
                    ((Com23_2 *)device)->m23(5, 1);
                } else {
                    ((Com23_2 *)device)->m23(5, 0);
                }
            }
            if (changed & 0x40) {
                if (renderState->flags & 0x40) {
                    ((Com23_2 *)device)->m23(6, 1);
                } else {
                    ((Com23_2 *)device)->m23(6, 0);
                }
            }
        } else {
            if (changed & ~0x20002 && changed & 0x400) {
                if (renderState->flags & 0x400) {
                    switchedOn = 1;
                } else {
                    switchedOn = 0;
                }
                if (graphics->blendOption) {
                    ((Com23_2 *)device)->m23(27, switchedOn);
                } else {
                    ((Com23_2 *)device)->m23(27, switchedOn);
                }
                if (switchedOn) {
                    if (graphics->blendStateForced) {
                        curSetting = graphics->forcedBlendState->sourceBlend;
                        ((Com23_2 *)device)->m23(19, curSetting);
                        curSetting = graphics->forcedBlendState->targetBlend;
                        ((Com23_2 *)device)->m23(20, curSetting);
                    } else {
                        curSetting = renderState->sourceBlend;
                        ((Com23_2 *)device)->m23(19, curSetting);
                        curSetting = renderState->targetBlend;
                        ((Com23_2 *)device)->m23(20, curSetting);
                    }
                } else {
                    curSetting = 2;
                    ((Com23_2 *)device)->m23(19, curSetting);
                    curSetting = 1;
                    ((Com23_2 *)device)->m23(20, curSetting);
                }
            }
            if (changed & 2) {
                texture = renderState->texture;
                if (texture && renderState->flags & 2) {
                    image = texture->image;
                    textureHandle = texture->textureHandle;
                    paletteNow = texture->palette;
                    if (paletteNow) {
                        if (paletteNow->hasKeyList) {
                            if (paletteNow->keyList[texture->shownPalette] & 1) {
                                switchedOn = 1;
                            } else {
                                switchedOn = 0;
                            }
                        } else if (image->hasColourKey) {
                            switchedOn = 1;
                        } else {
                            switchedOn = 0;
                        }
                    } else if (image->hasColourKey) {
                        switchedOn = 1;
                    } else {
                        switchedOn = 0;
                    }
                    ((Com23_2 *)device)->m23(41, switchedOn);
                } else {
                    ((Com23_2 *)device)->m23(41, 0);
                    textureHandle = 0;
                }
                ((Com23_2 *)device)->m23(1, textureHandle);
            }
            if (changed & 0x20000) {
                if (renderState->flags & 0x20000 && !graphics->flatShadingForced) {
                    curSetting = renderState->shadeMode;
                } else {
                    curSetting = 1;
                }
                ((Com23_2 *)device)->m23(9, curSetting);
            }
        }
    }
}

/* WHAT IT DOES: Counts a draw that has to be tried again because the device was busy.
 * HOW: Adds 1 to the counter; neither argument is looked at.
 * Entry: count, graphics.
 * Exit: nothing. */
/* @implements 0x006A00DC ff7 CountBusyDraw */
void CountBusyDraw(int count, int graphics)
{
    busyDrawCount++;
}

/* WHAT IT DOES: Draws the polygon sets of a layer from their vertices and corner numbers with
 *      the Direct3D 5 device.
 * HOW: The walk is the one of DrawLayerByBuffer: pass 0 draws the parts whose flags have none
 *      of the bits 0x410, pass 1 the parts that have one. A texture whose surface reports
 *      itself lost is restored through RestoreLostTexture first. The view and projection
 *      matrices of the set are given to the device, then each part is drawn, once for each
 *      instance in the list when the set has one. An instance of a sprite, kind 2, brings its
 *      own vertices or changes, which FillSpriteVertices writes in. A draw answered with
 *      0x8876021C is counted by CountBusyDraw and tried again; any other error is reported
 *      through CheckDirectXResult and ends the loop. The line that writes the count of the
 *      repeats is switched off.
 * Entry: pass the pass, 0 or 1; layer the layer; graphics the graphics record.
 * Exit: the parts of the pass are drawn. */
/* @implements 0x006A00EE ff7 DrawLayerByBatch */
void DrawLayerByBatch(int pass, int layer, GraphicsState *graphicsArg)
{
    int curLogLine[50];
    int resultVal;
    int resultKept;
    SpriteInstance *spriteKept;
    int oneVertices;
    int worldMatrixKept;
    int resultHeld;
    int worldMatrix;
    Matrix4 *theInstance;
    int oneSurfaceState;
    int thisTexture;
    int drawsNow;
    int *theLights;
    int specularOnValue;
    int groupVar;
    int part;
    BatchInstanceList *instanceList;
    int theIsCurrent;
    int renderState;
    int curHasInstances;
    BatchMatrixSet *ownMatrixSet;
    int *deviceLocal;
    BatchLayerItem *layerItemPtr;
    LayerBatch *batch;
    int spare;
    BatchLayerSet *polygonSet;

    spare = 0;
    deviceLocal = graphicsArg->d3dDevice2;
    if (layer && (graphicsArg && deviceLocal)) {
        layerItemPtr = (BatchLayerItem *)*(int *)((char *)layer + 12);
        while (layerItemPtr) {
            polygonSet = layerItemPtr->polygonSet;
            if (polygonSet && polygonSet->shown) {
                ownMatrixSet = polygonSet->matrixSet;
                instanceList = (BatchInstanceList *)((int)polygonSet + 20);
                curHasInstances = 0;
                if (instanceList->inUse) {
                    curHasInstances = 1;
                    if (*instanceList->roundNow == instanceList->round) {
                        theIsCurrent = 1;
                    } else {
                        theIsCurrent = 0;
                    }
                }
                renderState = polygonSet->ownStates;
                specularOnValue = 0;
                theLights = polygonSet->lights;
                if (theLights && *theLights & 2) {
                    specularOnValue = 1;
                }
                SetRenderFeature(18, specularOnValue, graphicsArg);
                groupVar = 0;
                if (polygonSet->polygonFile) {
                    groupVar = polygonSet->polygonFile->groups;
                }
                for (part = 0; part < polygonSet->numParts; part++) {
                    if (renderState) {
                        switch (pass) {
                        case 0:
                            drawsNow = !(*(int *)((char *)renderState + 8) & 0x410);
                            break;
                        case 1:
                            drawsNow = *(int *)((char *)renderState + 8) & 0x410;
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
                        BindRenderState(renderState, graphicsArg);
                        if (ownMatrixSet) {
                            if (ownMatrixSet->setsView) {
                                ((Com26_2 *)deviceLocal)->m26(2, ownMatrixSet->viewMatrix);
                            }
                            if (ownMatrixSet->setsProjection) {
                                ((Com26_2 *)deviceLocal)->m26(3, ownMatrixSet->projectionMatrix);
                            }
                        }
                        if (curHasInstances) {
                            if (theIsCurrent) {
                                theInstance = instanceList->first;
                                if (theInstance) {
                                    switch (*(int *)&theInstance->m01) {
                                    case 0:
                                        do {
                                            switch (instanceList->matrixUse) {
                                            case 0:
                                                worldMatrix = 0;
                                                break;
                                            case 1:
                                                worldMatrix = (int)theInstance + 12;
                                                break;
                                            case 2:
                                                MultiplyMoveMatrix((int)theInstance + 12, (int)graphicsArg->cameraMatrix, (int)batchInstanceMatrix);
                                                worldMatrix = (int)batchInstanceMatrix;
                                                break;
                                            default:
                                                worldMatrix = 0;
                                            }
                                            if (worldMatrix && (ownMatrixSet && ownMatrixSet->setsWorld)) {
                                                ((Com26_2 *)deviceLocal)->m26(1, worldMatrix);
                                            }
                                            if (polygonSet->batches) {
                                                batch = (LayerBatch *)polygonSet->batches[part];
                                                if (batch) {
                                                    if (!polygonSet->clipOn) {
                                                        batch->drawFlags |= 4;
                                                    } else {
                                                        batch->drawFlags &= ~0x4;
                                                    }
                                                    do {
                                                        resultHeld = ((Com30_7 *)deviceLocal)->m30(batch->drawKind, batch->vertexType, batch->vertices, batch->vertexCount, batch->cornerNumbers, batch->cornerCount, batch->drawFlags);
                                                        switch (resultHeld) {
                                                        case 0:
                                                            break;
                                                        case -0x7789fde4:
                                                            CountBusyDraw(1, (int)graphicsArg);
                                                            break;
                                                        default:
                                                            CheckDirectXResult(resultHeld, "C:\\lib\\src\\graphics\\dx_rend5.cpp", 0x5c8);
                                                            resultHeld = 0;
                                                        }
                                                    } while (resultHeld);
                                                }
                                            }
                                            theInstance = *(Matrix4 **)&theInstance->m00;
                                        } while (theInstance);
                                        break;
                                    case 2:
                                        do {
                                            switch (instanceList->matrixUse) {
                                            case 0:
                                                worldMatrixKept = 0;
                                                break;
                                            case 1:
                                                worldMatrixKept = (int)theInstance + 12;
                                                break;
                                            case 2:
                                                MultiplyMoveMatrix((int)theInstance + 12, (int)graphicsArg->cameraMatrix, (int)batchInstanceMatrix);
                                                worldMatrixKept = (int)batchInstanceMatrix;
                                                break;
                                            default:
                                                worldMatrixKept = 0;
                                            }
                                            if (worldMatrixKept && (ownMatrixSet && ownMatrixSet->setsWorld)) {
                                                ((Com26_2 *)deviceLocal)->m26(1, worldMatrixKept);
                                            }
                                            if (polygonSet->batches) {
                                                batch = (LayerBatch *)polygonSet->batches[part];
                                                if (batch) {
                                                    spriteKept = *(SpriteInstance **)&theInstance->m02;
                                                    if (spriteKept->shapeKind == 17) {
                                                        oneVertices = spriteKept->quadVertices;
                                                    } else {
                                                        FillSpriteVertices(0, (RenderStateForm *)renderState, spriteKept);
                                                        oneVertices = batch->vertices;
                                                    }
                                                    if (!polygonSet->clipOn) {
                                                        batch->drawFlags |= 4;
                                                    } else {
                                                        batch->drawFlags &= ~0x4;
                                                    }
                                                    do {
                                                        resultKept = ((Com30_7 *)deviceLocal)->m30(batch->drawKind, batch->vertexType, oneVertices, batch->vertexCount, batch->cornerNumbers, batch->cornerCount, batch->drawFlags);
                                                        switch (resultKept) {
                                                        case 0:
                                                            break;
                                                        case -0x7789fde4:
                                                            CountBusyDraw(1, (int)graphicsArg);
                                                            break;
                                                        default:
                                                            CheckDirectXResult(resultKept, "C:\\lib\\src\\graphics\\dx_rend5.cpp", 0x64f);
                                                            resultKept = 0;
                                                        }
                                                    } while (resultKept);
                                                }
                                            }
                                            theInstance = *(Matrix4 **)&theInstance->m00;
                                        } while (theInstance);
                                    }
                                }
                            }
                        } else if (polygonSet->batches) {
                            batch = (LayerBatch *)polygonSet->batches[part];
                            if (batch) {
                                if (ownMatrixSet && ownMatrixSet->setsWorld) {
                                    ((Com26_2 *)deviceLocal)->m26(1, ownMatrixSet->worldMatrix);
                                }
                                if (!polygonSet->clipOn) {
                                    batch->drawFlags |= 4;
                                } else {
                                    batch->drawFlags &= ~0x4;
                                }
                                do {
                                    resultVal = ((Com30_7 *)deviceLocal)->m30(batch->drawKind, batch->vertexType, batch->vertices, batch->vertexCount, batch->cornerNumbers, batch->cornerCount, batch->drawFlags);
                                    switch (resultVal) {
                                    case 0:
                                        break;
                                    case -0x7789fde4:
                                        CountBusyDraw(1, (int)graphicsArg);
                                        break;
                                    default:
                                        CheckDirectXResult(resultVal, "C:\\lib\\src\\graphics\\dx_rend5.cpp", 0x6c8);
                                        resultVal = 0;
                                    }
                                } while (resultVal);
                            }
                        }
                    }
                    if (renderState) {
                        *(&renderState) += 100;
                    }
                    if (groupVar) {
                        groupVar += 56;
                    }
                }
            }
            layerItemPtr = layerItemPtr->next;
        }
    }
    if (0) {
        sprintf((int)curLogLine, (int)"ASYNC COUNT %d \n", busyDrawCount);
        LogText((char *)curLogLine);
        busyDrawCount = 0;
    }
}
