#include "game.h"

/* WHAT IT DOES: Gives the colour of a vertex the alpha of its render state.
 * HOW: Only when the render state has blending switched on (flag 0x400); the top byte of the
 *      colour is replaced.
 * Entry: colour the address of the colour; renderState the render state or 0.
 * Exit: nothing. */
/* @implements 0x0069B5E0 ff7 SetExecuteVertexAlpha */
void SetExecuteVertexAlpha(int *colour, ExecuteRenderState *renderState)
{
    int newColour[1];

    if (renderState && renderState->flags & 0x400) {
        newColour[0] = *colour;
        *(u8 *)((char *)newColour + 3) = renderState->alpha;
        *colour = newColour[0];
    }
}

/* WHAT IT DOES: Frees a polygon set with its buffers.
 * HOW: Frees the memory for depth sorting, the vertex records of the parts, the list of render
 *      states, the indexed batches, the two lists of device buffers, whose buffers are released
 *      one by one, and at last the set itself.
 * Entry: polygonSet the polygon set or 0.
 * Exit: nothing. */
/* @implements 0x0069B617 ff7 FreePolygonSet */
void FreePolygonSet(PolygonSet *polygonSet)
{
    int part;

    if (polygonSet) {
        FreeMemory((int)polygonSet->depthPoints, "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x4bf);
        FreeLockedParts(*(int *)((char *)polygonSet + 16), polygonSet->lockedParts);
        FreeMemory((int)polygonSet->stateList, "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x4c3);
        if (polygonSet->batches) {
            for (part = 0; part < *(int *)((char *)polygonSet + 16); part++) {
                FreePolygonBatch((int *)polygonSet->batches[part]);
            }
            FreeMemory((int)polygonSet->batches, "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x4cc);
        }
        if (polygonSet->spareBuffers) {
            for (part = 0; part < *(int *)((char *)polygonSet + 16); part++) {
                if (*(int *)((char *)polygonSet->spareBuffers + part * 4)) {
                    ((Com2_0 *)*(int *)((char *)polygonSet->spareBuffers + part * 4))->m2();
                    *(int *)((char *)polygonSet->spareBuffers + part * 4) = 0;
                }
            }
            FreeMemory((int)polygonSet->spareBuffers, "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x4da);
        }
        if (polygonSet->executeBuffers) {
            for (part = 0; part < *(int *)((char *)polygonSet + 16); part++) {
                if (*(int *)((char *)polygonSet->executeBuffers + part * 4)) {
                    ((Com2_0 *)*(int *)((char *)polygonSet->executeBuffers + part * 4))->m2();
                    *(int *)((char *)polygonSet->executeBuffers + part * 4) = 0;
                }
            }
            FreeMemory((int)polygonSet->executeBuffers, "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x4e8);
        }
        FreeMemory(polygonSet->extraMemory, "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x4eb);
        FreeMemory((int)polygonSet, "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x4ed);
    }
}

/* WHAT IT DOES: Allocates a polygon set that is switched on.
 * HOW: The memory is cleared; then the set is shown, asks the device to clip it and uses render
 *      states.
 * Entry: nothing.
 * Exit: the set, or 0 without memory. */
/* @implements 0x0069B7F5 ff7 NewPolygonSet */
PolygonSet *NewPolygonSet(void)
{
    PolygonSet *polygonSet;

    polygonSet = (PolygonSet *)AllocateClearedMemory(1, 176, "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x4f5);
    if (polygonSet) {
        *(int *)&polygonSet->shown = 1;
        polygonSet->clipOn = 1;
        polygonSet->usesStates = 1;
    }
    return polygonSet;
}

/* WHAT IT DOES: Makes the lists of the execute buffers of a polygon set.
 * HOW: Two lists with an entry for each part are made; only the second one is filled by
 *      BuildExecuteBuffer.
 * Entry: polygonSet the polygon set with the number of its parts.
 * Exit: 1 when both lists were made, else 0. */
/* @implements 0x0069B83F ff7 AllocateExecuteBuffers */
int AllocateExecuteBuffers(ExecuteBufferLists *polygonSet)
{
    int done;

    done = 0;
    if (polygonSet) {
        polygonSet->spareBuffers = AllocateClearedMemory(polygonSet->numParts, 4, "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x508);
        polygonSet->executeBuffers = AllocateClearedMemory(polygonSet->numParts, 4, "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x509);
        if (polygonSet->spareBuffers && polygonSet->executeBuffers) {
            done = 1;
        }
    }
    return done;
}

/* WHAT IT DOES: Makes and fills the execute buffer of one part of a polygon set.
 * HOW: The log is switched off for as long as the work lasts. CompileExecuteBuffer is first
 *      asked for the size only, a buffer of that size is made and locked, and
 *      CompileExecuteBuffer is called again to write the vertices and instructions into it.
 *      After the unlocking the device is told where vertices and instructions lie. The record
 *      of the first run hands the numbers of render and light states to the second one, because
 *      the instructions name them before the states follow.
 * Entry: part the number of the part; matrixHandles, renderState, group and polygonFile what
 *        the buffer is made from, each may be 0; polygonSet the set that gets the buffer;
 *        graphics the graphics record.
 * Exit: 1 when the buffer is ready, else 0. */
/* @implements 0x0069B8B2 ff7 BuildExecuteBuffer */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int BuildExecuteBuffer(int part, ExecuteMatrixHandles *matrixHandles, ExecuteRenderState *renderState, ExecuteGroup *group, ExecutePolygonFile *polygonFile, ExecuteTransformSet *polygonSet, GraphicsState *graphicsArg)
{
    int oneExecuteDataSize;
    int dataVertexStartKept;
    int ownDataVertexCount;
    int dataInstructionStartCur;
    int dataInstructionBytes;
    int dataScreenVertexStart;
    int oneSpare[6];
    TextureOrDeviceCaps *oneLockDescription;
    int sizeLayout[7];
    int renderStateCountHere;
    int ownLightStateCount;
    TextureOrDeviceCaps *bufferDescription;
    int layoutTotal;
    int layoutData;
    int curLayoutVertexStart;
    int layoutVertexCount;
    int layoutInstructionStart;
    int layoutInstructionBytes;
    int myLayoutScreenVertexStart;
    int layoutRenderStatesHeld;
    int lightStates;
    int logLineKept[50];
    int descriptionStore[5];
    int ownDone;
    int log_was_on_used;

    ownDone = 0;
    bufferDescription = (TextureOrDeviceCaps *)descriptionStore;
    log_was_on_used = GetLogEnabled(graphicsArg);
    SetLogEnabled(0, graphicsArg);
    ClearExecuteLayout((int)sizeLayout);
    ClearExecuteLayout((int)&layoutTotal);
    ownDone = 0;
    if (polygonSet && CompileExecuteBuffer(0, matrixHandles, renderState, group, polygonFile, (ExecuteLayout *)sizeLayout, polygonSet)) {
        memset(bufferDescription, 0, 20);
        bufferDescription->sizeOrSurface = 20;
        bufferDescription->flagsOrTexture = 1;
        bufferDescription->widthOrCaps = sizeLayout[0];
        sprintf((int)logLineKept, (int)"EXECUTE BUFFER COMPILE SIZE %d. \n", sizeLayout[0]);
        LogText((char *)logLineKept);
        sprintf((int)logLineKept, (int)"RENDER STATES %d. \n", renderStateCountHere);
        LogText((char *)logLineKept);
        sprintf((int)logLineKept, (int)"LIGHT STATES  %d. \n", ownLightStateCount);
        LogText((char *)logLineKept);
        if (CheckDirectXResult(((Com6_3 *)graphicsArg->d3dDevice)->m6((int)bufferDescription, (int)polygonSet->executeBuffers + part * 4, 0), "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x53e)) {
            sprintf((int)logLineKept, (int)"EXECUTE BUFFER OBJECT %p \n", polygonSet->executeBuffers[part]);
            LogText((char *)logLineKept);
            oneLockDescription = bufferDescription;
            if (CheckDirectXResult(((Com4_1 *)polygonSet->executeBuffers[part])->m4((int)oneLockDescription), "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x557)) {
                sprintf((int)logLineKept, (int)"EXECUTE BUFFER POINTER %p  SIZE %d. \n", oneLockDescription->redMaskOrSize, oneLockDescription->widthOrCaps);
                LogText((char *)logLineKept);
                if (oneLockDescription->redMaskOrSize) {
                    layoutTotal = sizeLayout[0];
                    layoutData = oneLockDescription->redMaskOrSize;
                    lightStates = ownLightStateCount;
                    layoutRenderStatesHeld = renderStateCountHere;
                    if (CompileExecuteBuffer(1, matrixHandles, renderState, group, polygonFile, (ExecuteLayout *)&layoutTotal, polygonSet)) {
                        LogText("AFTER DATA COMPILE \n");
                        if (CheckDirectXResult(((Com5_0 *)polygonSet->executeBuffers[part])->m5(), "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x575)) {
                            LogText("AFTER UNLOCK \n");
                            memset(&oneExecuteDataSize, 0, 48);
                            oneExecuteDataSize = 48;
                            dataVertexStartKept = curLayoutVertexStart;
                            ownDataVertexCount = layoutVertexCount;
                            dataInstructionStartCur = layoutInstructionStart;
                            dataInstructionBytes = layoutInstructionBytes;
                            dataScreenVertexStart = myLayoutScreenVertexStart;
                            if (CheckDirectXResult(((Com6_1 *)polygonSet->executeBuffers[part])->m6((int)&oneExecuteDataSize), "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x58d)) {
                                LogText("EXECUTE BUFFER CREATED AND SET \n");
                                ownDone = 1;
                            }
                        }
                    }
                } else {
                    LogText("ERROR: INVALID EXECUTION BUFFER DATA POINTER. \n");
                    CheckDirectXResult(((Com5_0 *)polygonSet->executeBuffers[part])->m5(), "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x59e);
                }
            }
        }
    }
    SetLogEnabled(log_was_on_used, graphicsArg);
    return ownDone;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Clears the record that says how an execute buffer is laid out.
 * HOW: Sets its 36 bytes to 0.
 * Entry: layout.
 * Exit: nothing. */
/* @implements 0x0069BCBD ff7 ClearExecuteLayout */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void ClearExecuteLayout(int layout)
{
    memset((void *)layout, 0, 36);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Works out the size of an execute buffer, or writes its vertices and
 *      instructions.
 * HOW: The buffer holds the vertices, the render and light states, the world, view and
 *      projection matrices that have a handle, the instruction to process the vertices, one
 *      filler when the triangles would not start on 8 bytes, the triangles and the end
 *      instruction. Every step adds its bytes to a count and writes only when there is a place
 *      to write to. In the writing run the bytes written are compared with the size found
 *      before; a difference is logged and is a failure.
 * Entry: writing 0 to measure, 1 to write; matrixHandles, renderState, group and polygonFile
 *        the contents, each may be 0; layout the layout record, with the size, the address and
 *        the numbers of states for the writing run; polygonSet the set of the part.
 * Exit: 1 when it went well, else 0; the layout holds the size, or the places of vertices and
 *        instructions. */
/* @implements 0x0069BCD0 ff7 CompileExecuteBuffer */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int CompileExecuteBuffer(int writing, ExecuteMatrixHandles *matrixHandles, ExecuteRenderState *renderState, ExecuteGroup *group, ExecutePolygonFile *polygonFile, ExecuteLayout *layout, ExecuteTransformSet *polygonSet)
{
    int thisWrittenBytes;
    int triangleBytes;
    ProcessVerticesEntry *processEntry;
    int processKind;
    int matrixBytesHeld;
    int matrixCount;
    int oneStateBytes;
    int oneVertexCount;
    int allVertexBytesKept;
    int vertexSize;
    int instruction_bytes;
    ProcessVerticesEntry *writePlaceUsed;
    int good;
    int logLineKept[50];

    writePlaceUsed = 0;
    good = 0;
    if (group) {
        oneVertexCount = group->vertexCount;
    } else if (polygonFile) {
        oneVertexCount = polygonFile->vertexCount;
    } else {
        oneVertexCount = 0;
    }
    if (!writing) {
        layout->totalBytes = 0;
        layout->bufferData = 0;
    } else {
        writePlaceUsed = (ProcessVerticesEntry *)layout->bufferData;
    }
    vertexSize = 0;
    allVertexBytesKept = 0;
    if (polygonFile) {
        vertexSize = GetExecuteVertexSize(polygonFile);
        allVertexBytesKept = oneVertexCount * vertexSize;
        if (writing == 1) {
            writePlaceUsed = WriteExecuteVertices((ExecuteVertex *)writePlaceUsed, renderState, group, polygonFile, polygonSet);
        }
    }
    LogText("AFTER VERTEX LIST \n");
    instruction_bytes = 0;
    if (renderState) {
        writePlaceUsed = WriteExecuteStates(allVertexBytesKept, writing, &oneStateBytes, writePlaceUsed, renderState, layout);
        instruction_bytes += oneStateBytes;
    }
    LogText("AFTER INSTRUCTION LIST \n");
    if (matrixHandles) {
        matrixBytesHeld = 0;
        matrixCount = 0;
        if (matrixHandles->worldHandle) {
            writePlaceUsed = AddExecuteInstruction(6, 8, 1, &matrixBytesHeld, (ExecuteInstruction *)writePlaceUsed);
            writePlaceUsed = AddExecuteMatrix(1, matrixHandles->worldHandle, &matrixCount, &matrixBytesHeld, (ExecuteMatrixEntry *)writePlaceUsed);
        }
        if (matrixHandles->viewHandle) {
            writePlaceUsed = AddExecuteInstruction(6, 8, 1, &matrixBytesHeld, (ExecuteInstruction *)writePlaceUsed);
            writePlaceUsed = AddExecuteMatrix(2, matrixHandles->viewHandle, &matrixCount, &matrixBytesHeld, (ExecuteMatrixEntry *)writePlaceUsed);
        }
        if (matrixHandles->projectionHandle) {
            writePlaceUsed = AddExecuteInstruction(6, 8, 1, &matrixBytesHeld, (ExecuteInstruction *)writePlaceUsed);
            writePlaceUsed = AddExecuteMatrix(3, matrixHandles->projectionHandle, &matrixCount, &matrixBytesHeld, (ExecuteMatrixEntry *)writePlaceUsed);
        }
        instruction_bytes += matrixBytesHeld;
    }
    LogText("AFTER TRANSFORM \n");
    if (polygonFile) {
        LogText("STARTING PROCESS VERTICES \n");
        switch (polygonFile->vertexKind) {
        case 0:
            processKind = 0;
            break;
        case 1:
            processKind = 1;
            break;
        case 2:
            processKind = 2;
            break;
        default:
            processKind = 0;
        }
        writePlaceUsed = AddExecuteInstruction(9, 16, 1, &instruction_bytes, (ExecuteInstruction *)writePlaceUsed);
        if (writePlaceUsed) {
            processEntry = writePlaceUsed;
            memset(processEntry, 0, 16);
            processEntry->processKind = processKind;
            processEntry->sourceStart = 0;
            processEntry->targetStart = 0;
            processEntry->vertexCount = oneVertexCount;
            processEntry->reservedValue = 0;
            processEntry++;
            writePlaceUsed = processEntry;
        }
        instruction_bytes += 16;
    }
    LogText("AFTER PROCESS VERTICES \n");
    writePlaceUsed = AlignExecuteInstructions(8, &instruction_bytes, writePlaceUsed);
    writePlaceUsed = WriteExecuteTriangles(writing, &triangleBytes, writePlaceUsed, group, polygonFile);
    instruction_bytes += triangleBytes;
    LogText("AFTER TRIANGLE LIST \n");
    writePlaceUsed = AddExecuteInstruction(11, 0, 0, &instruction_bytes, (ExecuteInstruction *)writePlaceUsed);
    LogText("AFTER D3DOP_EXIT \n");
    if (writing == 1) {
        thisWrittenBytes = (int)writePlaceUsed - layout->bufferData;
        if (thisWrittenBytes == layout->totalBytes) {
            layout->vertexStart = 0;
            layout->vertexCount = 0;
            if (polygonFile) {
                layout->vertexCount = oneVertexCount;
            }
            layout->instructionStart = allVertexBytesKept;
            layout->instructionBytes = instruction_bytes;
            layout->screenVertexStart = 0;
            good = 1;
        } else {
            sprintf((int)logLineKept, (int)"ERROR: EXECUTION BUFFER COMPILE SIZE %d != COMPILE DATA SIZE %d \n", layout->totalBytes, thisWrittenBytes);
            LogText((char *)logLineKept);
        }
    } else {
        layout->totalBytes = allVertexBytesKept + instruction_bytes;
        good = 1;
    }
    return good;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Adds the head of an instruction to an execute buffer.
 * HOW: Counts 4 bytes and, when there is a place to write to, stores the kind, the size and the
 *      number of the entries that follow.
 * Entry: opcode the kind of instruction; entryBytes the size of one entry; entryCount their
 *        number; byteCount the count to add to; writePlace where to write, or 0.
 * Exit: the place behind the head, or 0. */
/* @implements 0x0069C1F6 ff7 AddExecuteInstruction */
ProcessVerticesEntry *AddExecuteInstruction(u8 opcode, u8 entryBytes, int entryCount, int *byteCount, ExecuteInstruction *writePlace)
{
    ExecuteInstruction *instruction;

    *byteCount += 4;
    if (writePlace) {
        instruction = writePlace;
        instruction->opcode = opcode;
        instruction->entryBytes = entryBytes;
        instruction->entryCount = entryCount;
        instruction++;
        writePlace = instruction;
    }
    return (ProcessVerticesEntry *)writePlace;
}

/* WHAT IT DOES: Adds the entry that sets the world, view or projection matrix to an execute
 *      buffer.
 * HOW: Counts 8 bytes and one entry and, when there is a place to write to, stores the kind and
 *      the handle.
 * Entry: matrixKind 1 world, 2 view, 3 projection; matrixHandle; entryCount and byteCount the
 *        counts to add to; writePlace where to write, or 0.
 * Exit: the place behind the entry, or 0. */
/* @implements 0x0069C245 ff7 AddExecuteMatrix */
ProcessVerticesEntry *AddExecuteMatrix(int matrixKind, int matrixHandle, int *entryCount, int *byteCount, ExecuteMatrixEntry *writePlace)
{
    ExecuteMatrixEntry *matrixEntry;

    *byteCount += 8;
    (*entryCount)++;
    if (writePlace) {
        matrixEntry = writePlace;
        matrixEntry->matrixKind = matrixKind;
        matrixEntry->matrixHandle = matrixHandle;
        matrixEntry++;
        writePlace = matrixEntry;
    }
    return (ProcessVerticesEntry *)writePlace;
}

/* WHAT IT DOES: Writes the vertices of a part into an execute buffer.
 * HOW: The kind of vertex of the polygon file decides what stands beside the place and the
 *      texture place. Kind 0, which the device lights, has the normal, or 1, 0, 0 when the file
 *      has none. Kind 1, lit already, has the colour with the alpha of the render state and
 *      black as added colour. Kind 2, on the screen, is the same with 1 for the division by the
 *      distance. A part without texture places gets 0 for them. When the file asks for it,
 *      vertices of kind 1 are also copied to memory of their own and the set gets the sizes and
 *      addresses with which the device could transform them.
 * Entry: vertices where to write; renderState the render state; group the group of the part or
 *        0 for the whole file; polygonFile the data; polygonSet the set.
 * Exit: the place behind the vertices. */
/* @implements 0x0069C296 ff7 WriteExecuteVertices */
ProcessVerticesEntry *WriteExecuteVertices(ExecuteVertex *vertices, ExecuteRenderState *renderState, ExecuteGroup *group, ExecutePolygonFile *polygonFile, ExecuteTransformSet *polygonSet)
{
    ExecuteVertex *screenVertex;
    float theDistance;
    void *thisVertexCopies;
    ExecuteVertex *coloured_vertex_used;
    void *myTransformed;
    void *screenPlaces;
    ExecuteVertex *vertex;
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
            vertex->x = ((ExecuteFilePoint *)polygonFile->vertices)[thePoint].x;
            vertex->y = ((ExecuteFilePoint *)polygonFile->vertices)[thePoint].y;
            vertex->z = ((ExecuteFilePoint *)polygonFile->vertices)[thePoint].z;
            if (polygonFile->normalCount > 0) {
                *(int *)((char *)vertex + 12) = ((ExecuteFileNormal *)polygonFile->normals)[thePoint].x;
                vertex->colour = ((ExecuteFileNormal *)polygonFile->normals)[thePoint].y;
                vertex->specular = ((ExecuteFileNormal *)polygonFile->normals)[thePoint].z;
            } else {
                vertex->rhw = 1.0f;
                vertex->colour = 0;
                vertex->specular = 0;
            }
            if (hasTexture && texCoord < polygonFile->texCoordCount) {
                vertex->u = ((ExecuteFileTexCoord *)polygonFile->texCoords)[texCoord].u;
                vertex->v = ((ExecuteFileTexCoord *)polygonFile->texCoords)[texCoord].v;
            } else {
                vertex->u = 0;
                vertex->v = 0;
            }
            vertex++;
            texCoord++;
        }
        vertices = vertex;
        break;
    case 1:
        if (polygonFile->wantsTransformData) {
            thisVertexCopies = AllocateClearedMemory(1, vertexCount * 32, executeSourceName, 284);
            myTransformed = AllocateClearedMemory(1, vertexCount * 32, "C:\\lib\\src\\graphics\\dx_rend.cpp", 285);
            screenPlaces = AllocateClearedMemory(1, vertexCount * 16, "C:\\lib\\src\\graphics\\dx_rend.cpp", 286);
            polygonSet->transformSize = 52;
            polygonSet->inputVertices = thisVertexCopies;
            polygonSet->inputVertexBytes = 32;
            polygonSet->outputVertices = myTransformed;
            polygonSet->outputVertexBytes = 32;
            polygonSet->clippedPlaces = screenPlaces;
            polygonSet->clipPlanes = 63;
        }
        coloured_vertex_used = vertices;
        for (thePoint = myFirstVertex; thePoint < myFirstVertex + vertexCount; thePoint++) {
            coloured_vertex_used->x = ((ExecuteFilePoint *)polygonFile->vertices)[thePoint].x;
            coloured_vertex_used->y = ((ExecuteFilePoint *)polygonFile->vertices)[thePoint].y;
            coloured_vertex_used->z = ((ExecuteFilePoint *)polygonFile->vertices)[thePoint].z;
            coloured_vertex_used->rhw = 0.0f;
            coloured_vertex_used->colour = polygonFile->vertexColours[thePoint];
            SetExecuteVertexAlpha((int *)((int)coloured_vertex_used + 16), renderState);
            coloured_vertex_used->specular = -0x1000000;
            if (hasTexture > 0 && texCoord < polygonFile->texCoordCount) {
                coloured_vertex_used->u = ((ExecuteFileTexCoord *)polygonFile->texCoords)[texCoord].u;
                coloured_vertex_used->v = ((ExecuteFileTexCoord *)polygonFile->texCoords)[texCoord].v;
            } else {
                coloured_vertex_used->u = 0;
                coloured_vertex_used->v = 0;
            }
            if (polygonFile->wantsTransformData) {
                *(Block32 *)((char *)thisVertexCopies + thePoint * 32) = *(Block32 *)coloured_vertex_used;
            }
            coloured_vertex_used++;
            texCoord++;
        }
        vertices = coloured_vertex_used;
        break;
    case 2:
        screenVertex = vertices;
        for (thePoint = myFirstVertex; thePoint < myFirstVertex + vertexCount; thePoint++) {
            screenVertex->x = ((ExecuteFilePoint *)polygonFile->vertices)[thePoint].x;
            screenVertex->y = ((ExecuteFilePoint *)polygonFile->vertices)[thePoint].y;
            screenVertex->z = ((ExecuteFilePoint *)polygonFile->vertices)[thePoint].z;
            theDistance = 1.0f;
            screenVertex->rhw = 1.0f / theDistance;
            screenVertex->colour = polygonFile->vertexColours[thePoint];
            SetExecuteVertexAlpha((int *)((int)screenVertex + 16), renderState);
            screenVertex->specular = -0x1000000;
            if (hasTexture > 0 && texCoord < polygonFile->texCoordCount) {
                screenVertex->u = ((ExecuteFileTexCoord *)polygonFile->texCoords)[texCoord].u;
                screenVertex->v = ((ExecuteFileTexCoord *)polygonFile->texCoords)[texCoord].v;
            } else {
                screenVertex->u = 0;
                screenVertex->v = 0;
            }
            screenVertex++;
            texCoord++;
        }
        vertices = screenVertex;
    }
    return (ProcessVerticesEntry *)vertices;
}

/* WHAT IT DOES: Makes the next instruction of an execute buffer end on a boundary.
 * HOW: When the bytes counted so far are not a multiple of the boundary, an instruction for no
 *      triangles, 4 bytes long, is added.
 * Entry: boundary a power of 2; byteCount the bytes so far; writePlace where to write, or 0.
 * Exit: the place to go on writing at. */
/* @implements 0x0069C75B ff7 AlignExecuteInstructions */
ProcessVerticesEntry *AlignExecuteInstructions(int boundary, int *byteCount, ProcessVerticesEntry *writePlace)
{
    if (*byteCount & boundary - 1) {
        writePlace = AddExecuteInstruction(3, 8, 0, byteCount, (ExecuteInstruction *)writePlace);
    }
    return writePlace;
}

/* WHAT IT DOES: Gives the size of a vertex of the kind a polygon file uses.
 * HOW: The three kinds are told apart, but every one takes 32 bytes.
 * Entry: polygon file.
 * Exit: 32. */
/* @implements 0x0069C78D ff7 GetExecuteVertexSize */
int GetExecuteVertexSize(ExecutePolygonFile *polygonFile)
{
    int vertexSize;

    switch (polygonFile->vertexKind) {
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

/* WHAT IT DOES: Adds the settings of a render state to an execute buffer.
 * HOW: For every bit of the changed settings an entry is added with the value that the flag of
 *      the same number asks for: fill mode, dithering, texture filter, perspective, culling,
 *      depth test (less or equal) and depth writing, blending with its two factors, texture
 *      blending (always modulate), alpha test (greater, or always when off), edge smoothing,
 *      fog, specular light and shade mode. The light states, material and ambient light, follow
 *      under an instruction of their own. The texture itself is not among them. The instruction
 *      head names the number of entries that the measuring run has counted; the writing run
 *      logs a line when it comes to another number.
 * Entry: vertexBytes the size of the vertices, used only in the log lines; writing 0 to
 *        measure, 1 to write; stateBytes where the size goes; writePlace where to write;
 *        renderState the render state; layout the layout record with the counts.
 * Exit: the place behind the entries; stateBytes and the counts in the layout are set. */
/* @implements 0x0069C7D9 ff7 WriteExecuteStates */
ProcessVerticesEntry *WriteExecuteStates(int vertexBytes, int writing, int *stateBytes, ProcessVerticesEntry *writePlace, ExecuteRenderState *renderState, ExecuteLayout *layout)
{
    int ambient;
    int ownAlphaReference;
    GraphicsState *graphics;
    int oldLightCountKept;
    int setting;
    int renderCount;
    int expectedStates;
    int theSwitchedOn;
    int logLine[50];
    int byteCountWord;
    int changedMask;
    int lightStates;

    byteCountWord = 0;
    changedMask = renderState->changedMask;
    lightStates = 0;
    renderCount = 0;
    if (!writing) {
        writePlace = 0;
        oldLightCountKept = 0;
        expectedStates = 0;
    } else {
        oldLightCountKept = layout->lightStateCount;
        expectedStates = layout->renderStateCount;
    }
    if (renderState->sendsStates) {
        writePlace = AddExecuteInstruction(8, 8, expectedStates, &byteCountWord, (ExecuteInstruction *)writePlace);
        LogText("AFTER D3DOP_STATERENDER \n");
        if (writing == 1) {
            sprintf((int)logLine, (int)"SIZE %u \n", (int)writePlace - layout->bufferData);
        } else {
            sprintf((int)logLine, (int)"SIZE %u \n", byteCountWord + vertexBytes);
        }
        LogText((char *)logLine);
        if (changedMask & 1) {
            if (renderState->flags & 1) {
                setting = 2;
            } else {
                setting = 3;
            }
            writePlace = AddExecuteRenderState(8, setting, &renderCount, &byteCountWord, (ExecuteStateEntry *)writePlace);
        }
        if (changedMask & 0x200) {
            if (renderState->flags & 0x200) {
                theSwitchedOn = 1;
            } else {
                theSwitchedOn = 0;
            }
            writePlace = AddExecuteRenderState(26, theSwitchedOn, &renderCount, &byteCountWord, (ExecuteStateEntry *)writePlace);
        }
        if (changedMask & 4) {
            if (renderState->flags & 4) {
                graphics = GetGraphicsState();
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
            writePlace = AddExecuteRenderState(17, setting, &renderCount, &byteCountWord, (ExecuteStateEntry *)writePlace);
            writePlace = AddExecuteRenderState(18, setting, &renderCount, &byteCountWord, (ExecuteStateEntry *)writePlace);
        }
        if (changedMask & 8) {
            if (renderState->flags & 8) {
                theSwitchedOn = 1;
            } else {
                theSwitchedOn = 0;
            }
            writePlace = AddExecuteRenderState(4, theSwitchedOn, &renderCount, &byteCountWord, (ExecuteStateEntry *)writePlace);
        }
        if (changedMask & 0x4000) {
            if (renderState->flags & 0x4000) {
                setting = 1;
                writePlace = AddExecuteRenderState(22, setting, &renderCount, &byteCountWord, (ExecuteStateEntry *)writePlace);
            } else if (changedMask & 0x2000) {
                if (renderState->flags & 0x2000) {
                    setting = 2;
                } else {
                    setting = 3;
                }
                writePlace = AddExecuteRenderState(22, setting, &renderCount, &byteCountWord, (ExecuteStateEntry *)writePlace);
            }
        } else if (changedMask & 0x2000) {
            if (renderState->flags & 0x2000) {
                setting = 2;
            } else {
                setting = 3;
            }
            writePlace = AddExecuteRenderState(22, setting, &renderCount, &byteCountWord, (ExecuteStateEntry *)writePlace);
        }
        if (changedMask & 0x8000) {
            if (renderState->flags & 0x8000) {
                theSwitchedOn = 1;
            } else {
                theSwitchedOn = 0;
            }
            writePlace = AddExecuteRenderState(7, theSwitchedOn, &renderCount, &byteCountWord, (ExecuteStateEntry *)writePlace);
            writePlace = AddExecuteRenderState(23, 4, &renderCount, &byteCountWord, (ExecuteStateEntry *)writePlace);
        }
        LogText("AFTER D3DRENDERSTATE_ZENABLE \n");
        if (writing == 1) {
            sprintf((int)logLine, (int)"SIZE %u \n", (int)writePlace - layout->bufferData);
        } else {
            sprintf((int)logLine, (int)"SIZE %u \n", byteCountWord + vertexBytes);
        }
        LogText((char *)logLine);
        if (changedMask & 0x10000) {
            if (renderState->flags & 0x10000) {
                theSwitchedOn = 1;
            } else {
                theSwitchedOn = 0;
            }
            writePlace = AddExecuteRenderState(14, theSwitchedOn, &renderCount, &byteCountWord, (ExecuteStateEntry *)writePlace);
        }
        if (changedMask & 0x400) {
            if (renderState->flags & 0x400) {
                theSwitchedOn = 1;
            } else {
                theSwitchedOn = 0;
            }
            writePlace = AddExecuteRenderState(27, theSwitchedOn, &renderCount, &byteCountWord, (ExecuteStateEntry *)writePlace);
            if (theSwitchedOn) {
                setting = renderState->sourceBlend;
                writePlace = AddExecuteRenderState(19, setting, &renderCount, &byteCountWord, (ExecuteStateEntry *)writePlace);
                setting = renderState->targetBlend;
                writePlace = AddExecuteRenderState(20, setting, &renderCount, &byteCountWord, (ExecuteStateEntry *)writePlace);
            } else {
                setting = 2;
                writePlace = AddExecuteRenderState(19, setting, &renderCount, &byteCountWord, (ExecuteStateEntry *)writePlace);
                setting = 1;
                writePlace = AddExecuteRenderState(20, setting, &renderCount, &byteCountWord, (ExecuteStateEntry *)writePlace);
            }
        }
        LogText("AFTER D3DRENDERSTATE_BLENDENABLE \n");
        if (changedMask & 0x10) {
            if (renderState->flags & 0x10) {
                setting = 2;
            } else {
                setting = 2;
            }
            writePlace = AddExecuteRenderState(21, setting, &renderCount, &byteCountWord, (ExecuteStateEntry *)writePlace);
        }
        if (changedMask & 0x800) {
            if (renderState->flags & 0x800) {
                theSwitchedOn = 1;
            } else {
                theSwitchedOn = 0;
            }
            writePlace = AddExecuteRenderState(15, theSwitchedOn, &renderCount, &byteCountWord, (ExecuteStateEntry *)writePlace);
            if (theSwitchedOn) {
                setting = 5;
                ownAlphaReference = renderState->alphaReference;
                writePlace = AddExecuteRenderState(25, setting, &renderCount, &byteCountWord, (ExecuteStateEntry *)writePlace);
                writePlace = AddExecuteRenderState(24, ownAlphaReference, &renderCount, &byteCountWord, (ExecuteStateEntry *)writePlace);
            } else {
                setting = 8;
                writePlace = AddExecuteRenderState(25, setting, &renderCount, &byteCountWord, (ExecuteStateEntry *)writePlace);
                writePlace = AddExecuteRenderState(24, renderState->alphaReference, &renderCount, &byteCountWord, (ExecuteStateEntry *)writePlace);
            }
        }
        if (changedMask & 0x1000) {
            if (renderState->flags & 0x1000) {
                theSwitchedOn = 1;
            } else {
                theSwitchedOn = 0;
            }
            writePlace = AddExecuteRenderState(2, theSwitchedOn, &renderCount, &byteCountWord, (ExecuteStateEntry *)writePlace);
        }
        if (changedMask & 0x100000) {
            if (renderState->flags & 0x100000) {
                theSwitchedOn = 1;
            } else {
                theSwitchedOn = 0;
            }
            writePlace = AddExecuteRenderState(28, theSwitchedOn, &renderCount, &byteCountWord, (ExecuteStateEntry *)writePlace);
        }
        if (changedMask & 0x40000) {
            if (renderState->flags & 0x40000) {
                theSwitchedOn = 1;
            } else {
                theSwitchedOn = 0;
            }
            writePlace = AddExecuteRenderState(29, theSwitchedOn, &renderCount, &byteCountWord, (ExecuteStateEntry *)writePlace);
        }
        LogText("AFTER D3DRENDERSTATE_SPECULARENABLE \n");
        if (changedMask & 0x20000) {
            if (renderState->flags & 0x20000) {
                setting = renderState->shadeMode;
            } else {
                setting = 1;
            }
            writePlace = AddExecuteRenderState(9, setting, &renderCount, &byteCountWord, (ExecuteStateEntry *)writePlace);
        }
        LogText("AFTER D3DRENDERSTATE_SHADEMODE \n");
        if (changedMask & 0x80000) {
            ambient = renderState->ambientLight;
            writePlace = AddExecuteInstruction(7, 8, oldLightCountKept, &byteCountWord, (ExecuteInstruction *)writePlace);
            LogText("AFTER D3DOP_STATELIGHT \n");
            if (renderState->material && renderState->flags & 0x80000) {
                writePlace = AddExecuteLightState(1, *renderState->material, &lightStates, &byteCountWord, (ExecuteLightEntry *)writePlace);
                writePlace = AddExecuteLightState(2, ambient, &lightStates, &byteCountWord, (ExecuteLightEntry *)writePlace);
            } else {
                writePlace = AddExecuteLightState(1, 0, &lightStates, &byteCountWord, (ExecuteLightEntry *)writePlace);
                writePlace = AddExecuteLightState(2, ambient, &lightStates, &byteCountWord, (ExecuteLightEntry *)writePlace);
            }
            LogText("AFTER D3DLIGHTSTATE_MATERIAL, D3DLIGHTSTATE_AMBIENT\n");
        }
    }
    layout->lightStateCount = lightStates;
    layout->renderStateCount = renderCount;
    *stateBytes = byteCountWord;
    if (writing == 1) {
        if (lightStates != oldLightCountKept) {
            LogText("TOTAL LIGHT STATES ERROR \n");
        }
        if (renderCount != expectedStates) {
            LogText("TOTAL RENDER STATES ERROR \n");
        }
    }
    return writePlace;
}

/* WHAT IT DOES: Adds the entry that sets one render state to an execute buffer.
 * HOW: Counts 8 bytes and one entry and, when there is a place to write to, stores the number
 *      of the state and its value.
 * Entry: stateNumber the Direct3D number of the state; stateValue its value; entryCount and
 *        byteCount the counts to add to; writePlace where to write, or 0.
 * Exit: the place behind the entry, or 0. */
/* @implements 0x0069D1D3 ff7 AddExecuteRenderState */
ProcessVerticesEntry *AddExecuteRenderState(int stateNumber, int stateValue, int *entryCount, int *byteCount, ExecuteStateEntry *writePlace)
{
    ExecuteStateEntry *stateEntry;

    *byteCount += 8;
    (*entryCount)++;
    if (writePlace) {
        stateEntry = writePlace;
        stateEntry->stateNumber = stateNumber;
        stateEntry->stateValue = stateValue;
        stateEntry++;
        writePlace = stateEntry;
    }
    return (ProcessVerticesEntry *)writePlace;
}

/* WHAT IT DOES: Adds the entry that sets one light state to an execute buffer.
 * HOW: Counts 8 bytes and one entry and, when there is a place to write to, stores the number
 *      of the state and its value.
 * Entry: stateNumber 1 the material, 2 the ambient light; stateValue its value; entryCount and
 *        byteCount the counts to add to; writePlace where to write, or 0.
 * Exit: the place behind the entry, or 0. */
/* @implements 0x0069D224 ff7 AddExecuteLightState */
ProcessVerticesEntry *AddExecuteLightState(int stateNumber, int stateValue, int *entryCount, int *byteCount, ExecuteLightEntry *writePlace)
{
    ExecuteLightEntry *lightEntry;

    *byteCount += 8;
    (*entryCount)++;
    if (writePlace) {
        lightEntry = writePlace;
        lightEntry->stateNumber = stateNumber;
        lightEntry->stateValue = stateValue;
        lightEntry++;
        writePlace = lightEntry;
    }
    return (ProcessVerticesEntry *)writePlace;
}

/* WHAT IT DOES: Adds the triangles of a part to an execute buffer.
 * HOW: One instruction with the number of triangles, then for each the numbers of its three
 *      corners and the mark that all three edges are drawn. The corners are only written in the
 *      writing run; the size is always counted.
 * Entry: writing 0 to measure, 1 to write; triangleBytes where the size goes; writePlace where
 *        to write; group the group of the part or 0 for the whole file; polygonFile the data.
 * Exit: the place behind the triangles. */
/* @implements 0x0069D275 ff7 WriteExecuteTriangles */
ProcessVerticesEntry *WriteExecuteTriangles(int writing, int *triangleBytes, ProcessVerticesEntry *writePlace, ExecuteGroup *group, ExecutePolygonFile *polygonFile)
{
    int thePolygon;
    ExecuteTriangle *thisTriangleEntry;
    int polygonCount;
    int firstPolygon;

    *triangleBytes = 0;
    if (polygonFile) {
        if (group) {
            polygonCount = group->polygonCount;
            firstPolygon = group->firstPolygon;
        } else {
            polygonCount = polygonFile->polygonCount;
            firstPolygon = 0;
        }
        writePlace = AddExecuteInstruction(3, 8, polygonCount, triangleBytes, (ExecuteInstruction *)writePlace);
        *triangleBytes += polygonCount * 8;
        if (writing == 1) {
            thisTriangleEntry = (ExecuteTriangle *)writePlace;
            for (thePolygon = firstPolygon; thePolygon < firstPolygon + polygonCount; thePolygon++) {
                thisTriangleEntry->firstCorner = ((ExecuteFilePolygon *)polygonFile->polygons)[thePolygon].firstCorner;
                thisTriangleEntry->secondCorner = ((ExecuteFilePolygon *)polygonFile->polygons)[thePolygon].secondCorner;
                thisTriangleEntry->thirdCorner = ((ExecuteFilePolygon *)polygonFile->polygons)[thePolygon].thirdCorner;
                thisTriangleEntry->edgeFlags = 0x700;
                thisTriangleEntry++;
            }
            writePlace = (ProcessVerticesEntry *)thisTriangleEntry;
        }
    }
    return writePlace;
}

/* WHAT IT DOES: Draws the polygon sets of a layer through the execute buffers of the device.
 * HOW: The layer holds a list of polygon sets, and every set has parts with a render state of
 *      100 bytes and an execute buffer. Pass 0 draws the parts whose flags have none of the
 *      bits 0x410, pass 1 the parts that have one. A texture whose surface reports itself lost
 *      is restored through RestoreLostTexture first; when that fails the rest of the set is
 *      left out. A set with a list of instances is drawn once for each of them, with the matrix
 *      of the instance, when the round of the list is the present one; an instance of a sprite
 *      writes its corners into the buffer first. Instances of kind 1 are not drawn here. The
 *      buffer is executed without clipping when the set does not ask for it.
 * Entry: pass the pass, 0 or 1; layer the layer; graphics the graphics record.
 * Exit: the parts of the pass are drawn. */
/* @implements 0x0069D377 ff7 DrawLayerByBuffer */
void DrawLayerByBuffer(int pass, int layer, GraphicsState *graphicsArg)
{
    int clipChoiceValue;
    int clipChoiceNow;
    int matrixVar;
    int clipMode;
    int matrixWord;
    Matrix4 *instanceHeld;
    int oneSurfaceState;
    int thisTexture;
    int drawsNow;
    int *theLights;
    int specularOnValue;
    int groupVar;
    int part;
    BufferInstanceList *instanceList;
    int theIsCurrent;
    int renderState;
    int curHasInstances;
    int ownMatrixSet;
    BufferLayerItem *item;
    int *viewportNow;
    int theExecuteBuffer;
    int *device;
    int notUsedHeld;
    BufferLayerSet *polygonSet;

    notUsedHeld = 0;
    device = graphicsArg->d3dDevice;
    viewportNow = graphicsArg->viewport;
    if (layer && (graphicsArg && (device && viewportNow))) {
        item = (BufferLayerItem *)*(int *)((char *)layer + 12);
        while (item) {
            polygonSet = item->polygonSet;
            if (polygonSet && polygonSet->shown) {
                ownMatrixSet = polygonSet->matrixSet;
                instanceList = (BufferInstanceList *)((int)polygonSet + 20);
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
                        if (curHasInstances) {
                            if (theIsCurrent) {
                                instanceHeld = instanceList->first;
                                if (instanceHeld) {
                                    switch (*(int *)&instanceHeld->m01) {
                                    case 0:
                                        do {
                                            switch (instanceList->matrixUse) {
                                            case 0:
                                                matrixWord = 0;
                                                break;
                                            case 1:
                                                matrixWord = (int)instanceHeld + 12;
                                                break;
                                            case 2:
                                                MultiplyMoveMatrix((int)instanceHeld + 12, (int)graphicsArg->cameraMatrix, (int)layerInstanceMatrix);
                                                matrixWord = (int)layerInstanceMatrix;
                                                break;
                                            default:
                                                matrixWord = 0;
                                            }
                                            if (matrixWord && ownMatrixSet) {
                                                SetTransformMatrix(0, matrixWord, ownMatrixSet, graphicsArg);
                                            }
                                            theExecuteBuffer = polygonSet->executeBuffers[part];
                                            if (theExecuteBuffer) {
                                                if (polygonSet->clipOn) {
                                                    clipMode = 1;
                                                } else {
                                                    clipMode = 2;
                                                }
                                                CheckDirectXResult(((Com8_3 *)device)->m8(theExecuteBuffer, (int)viewportNow, clipMode), "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x69f);
                                            }
                                            instanceHeld = *(Matrix4 **)&instanceHeld->m00;
                                        } while (instanceHeld);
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
                                                MultiplyMoveMatrix((int)instanceHeld + 12, (int)graphicsArg->cameraMatrix, (int)layerInstanceMatrix);
                                                matrixVar = (int)layerInstanceMatrix;
                                                break;
                                            default:
                                                matrixVar = 0;
                                            }
                                            if (matrixVar && ownMatrixSet) {
                                                SetTransformMatrix(0, matrixVar, ownMatrixSet, graphicsArg);
                                            }
                                            theExecuteBuffer = polygonSet->executeBuffers[part];
                                            if (theExecuteBuffer) {
                                                if (polygonSet->clipOn) {
                                                    clipChoiceNow = 1;
                                                } else {
                                                    clipChoiceNow = 2;
                                                }
                                                CheckDirectXResult(((Com8_3 *)device)->m8(theExecuteBuffer, (int)viewportNow, clipChoiceNow), "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x6fa);
                                            }
                                            instanceHeld = *(Matrix4 **)&instanceHeld->m00;
                                        } while (instanceHeld);
                                    }
                                }
                            }
                        } else {
                            theExecuteBuffer = polygonSet->executeBuffers[part];
                            if (theExecuteBuffer) {
                                if (polygonSet->clipOn) {
                                    clipChoiceValue = 1;
                                } else {
                                    clipChoiceValue = 2;
                                }
                                CheckDirectXResult(((Com8_3 *)device)->m8(theExecuteBuffer, (int)viewportNow, clipChoiceValue), "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x749);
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
            item = item->next;
        }
    }
}

/* WHAT IT DOES: Draws the layer of polygon sets in a scene of its own.
 * HOW: Nothing is drawn while the window is minimized. A depth buffer that was lost is restored
 *      first; the layer is left out this time when that call went well, and drawn when it
 *      failed. After that a scene is begun on the Direct3D 5 device or the first one, the set
 *      that starts a pass is switched on and the one of the other pass off, the pass is drawn,
 *      and the scene is ended.
 * Entry: passes 0 the solid parts, 1 the blended ones, 5 both; graphics the graphics record.
 * Exit: nothing. */
/* @implements 0x0069D83B ff7 DrawLayerPasses */
void DrawLayerPasses(int passes, GraphicsState *graphicsArg)
{
    int *oneDevice;
    int *newDevice;
    int restored;

    if (graphicsArg && (!graphicsArg->windowMinimized && graphicsArg->d3dDevice)) {
        restored = 0;
        if (graphicsArg->zBufferSurface && ((Com24_0 *)graphicsArg->zBufferSurface)->m24() == -0x7789fe3e) {
            restored |= CheckDirectXResult(((Com27_0 *)graphicsArg->zBufferSurface)->m27(), "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x77d);
        }
        if (!restored) {
            if (graphicsArg->useDirect3d2) {
                if (SetDirect3d2Targets(0, 1, GetScreenSurface(1), graphicsArg->viewport2, graphicsArg)) {
                    newDevice = graphicsArg->d3dDevice2;
                    if (newDevice && CheckDirectXResult(((Com10_0 *)newDevice)->m10(), "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x793)) {
                        if (!passes || passes == 5) {
                            graphicsArg->solidPassStart->shown = 1;
                            graphicsArg->blendedPassStart->shown = 0.0f;
                            DrawLayerByBatch(0, (int)graphicsArg->layer, graphicsArg);
                        }
                        if (passes == 1 || passes == 5) {
                            graphicsArg->solidPassStart->shown = 0.0f;
                            graphicsArg->blendedPassStart->shown = 1;
                            DrawLayerByBatch(1, (int)graphicsArg->layer, graphicsArg);
                        }
                        CheckDirectXResult(((Com11_0 *)newDevice)->m11(), "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x7b4);
                    }
                }
            } else {
                oneDevice = graphicsArg->d3dDevice;
                if (oneDevice && CheckDirectXResult(((Com19_0 *)oneDevice)->m19(), "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x7c0)) {
                    if (!passes || passes == 5) {
                        graphicsArg->solidPassStart->shown = 1;
                        graphicsArg->blendedPassStart->shown = 0.0f;
                        DrawLayerByBuffer(0, (int)graphicsArg->layer, graphicsArg);
                    }
                    if (passes == 1 || passes == 5) {
                        graphicsArg->solidPassStart->shown = 0.0f;
                        graphicsArg->blendedPassStart->shown = 1;
                        DrawLayerByBuffer(1, (int)graphicsArg->layer, graphicsArg);
                    }
                    CheckDirectXResult(((Com20_0 *)oneDevice)->m20(), "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x7de);
                }
            }
        }
    }
}

/* WHAT IT DOES: Draws both passes of the layer of polygon sets.
 * HOW: Calls DrawLayerPasses with 5.
 * Entry: graphics.
 * Exit: nothing. */
/* @implements 0x0069DADD ff7 DrawWholeLayer */
void DrawWholeLayer(GraphicsState *graphics)
{
    DrawLayerPasses(5, graphics);
}

/* WHAT IT DOES: Does nothing; it is the callback of the list of the layer.
 * HOW: The body is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0069DAF0 ff7 LayerItemCallback */
void LayerItemCallback(void)
{
}

/* WHAT IT DOES: Adds a polygon set to the layer.
 * HOW: It goes to the end of the list, so it is drawn after those that are there already.
 * Entry: polygonSet the polygon set or 0; graphics the graphics record.
 * Exit: nothing. */
/* @implements 0x0069DAF5 ff7 AddToLayer */
void AddToLayer(int polygonSet, GraphicsState *graphics)
{
    int item;

    if (polygonSet) {
        item = polygonSet;
        AddListItemLast(item, (int)graphics->layer);
    }
}

/* WHAT IT DOES: Takes a polygon set out of the layer.
 * HOW: The entry of the list goes, the set itself is not freed.
 * Entry: polygonSet the polygon set or 0; graphics the graphics record.
 * Exit: nothing. */
/* @implements 0x0069DB1F ff7 RemoveFromLayer */
void RemoveFromLayer(PolygonSet *polygonSet, GraphicsState *graphics)
{
    PolygonSet *item;

    if (polygonSet) {
        item = polygonSet;
        RemoveListItem(item, graphics->layer);
    }
}

/* WHAT IT DOES: Makes the render state that the pass of solid drawings starts with.
 * HOW: Switches on perspective, dithering, the colour key, the depth test, depth writing and
 *      smooth shading, and the soft texture filter when no hardware device is asked for. All
 *      light is white and the factors are those of plain drawing.
 * Entry: graphics the graphics record.
 * Exit: the render state, or 0 without memory. */
/* @implements 0x0069DB49 ff7 NewSolidPassState */
RenderStateForm *NewSolidPassState(GraphicsState *graphics)
{
    RenderStateForm *renderState;

    renderState = NewRenderState();
    if (renderState) {
        renderState->flags = 0.0f;
        if (!graphics->useSoftware3d) {
            *(int *)((char *)renderState + 8) |= 4;
        }
        *(int *)((char *)renderState + 8) |= 8;
        *(int *)((char *)renderState + 8) |= 0x200;
        *(int *)((char *)renderState + 8) |= 0x100;
        *(int *)((char *)renderState + 8) |= 0x8000;
        *(int *)((char *)renderState + 8) |= 0x10000;
        *(int *)((char *)renderState + 8) |= 0x20000;
        renderState->shadeMode = 2;
        *(int *)((char *)renderState + 40) = -1;
        renderState->sourceBlend = 2;
        renderState->targetBlend = 1;
    }
    return renderState;
}

/* WHAT IT DOES: Makes the render state that the pass of blended drawings starts with.
 * HOW: As NewSolidPassState, but with blending in place of dithering and without depth writing.
 *      The factors are the alpha of the drawing and 1, so the drawing is added to the picture;
 *      the inverse alpha is set first and replaced at once.
 * Entry: graphics the graphics record.
 * Exit: the render state, or 0 without memory. */
/* @implements 0x0069DC0F ff7 NewBlendedPassState */
RenderStateForm *NewBlendedPassState(GraphicsState *graphics)
{
    RenderStateForm *renderState;

    renderState = NewRenderState();
    if (renderState) {
        renderState->flags = 0.0f;
        if (!graphics->useSoftware3d) {
            *(int *)((char *)renderState + 8) |= 4;
        }
        *(int *)((char *)renderState + 8) |= 8;
        *(int *)((char *)renderState + 8) |= 0x400;
        *(int *)((char *)renderState + 8) |= 0x100;
        *(int *)((char *)renderState + 8) |= 0x8000;
        *(int *)((char *)renderState + 8) &= ~0x10000;
        *(int *)((char *)renderState + 8) |= 0x20000;
        renderState->shadeMode = 2;
        *(int *)((char *)renderState + 40) = -1;
        renderState->sourceBlend = 5;
        renderState->targetBlend = 6;
        renderState->targetBlend = 2;
    }
    return renderState;
}

/* WHAT IT DOES: Makes the two empty polygon sets that start the passes, with their matrices.
 * HOW: The set of the solid pass gets a matrix set with the projection of the present view and
 *      with a view and a world matrix that turn by 0 degrees. Both sets have a render state but
 *      no polygons and go into the layer. At the end the projection is set anew.
 * Entry: graphics the graphics record.
 * Exit: solidPassStart and blendedPassStart of the graphics record are set. */
/* @implements 0x0069DCDF ff7 CreatePassStartSets */
void CreatePassStartSets(GraphicsState *graphics)
{
    Matrix4 *worldMatrix;
    Matrix4 *viewMatrix;
    int thisProjectionMatrix;
    int myMatrixSet;
    GraphicsLoadOptions *loadOptions;
    RenderStateForm *solidState;
    RenderStateForm *thisBlendedState;
    int thisOptionStore[29];
    int solidSet;
    int blendedSetHeld;

    if (graphics) {
        loadOptions = (GraphicsLoadOptions *)thisOptionStore;
        InitLoadOptions(loadOptions);
        myMatrixSet = 0;
        solidState = NewSolidPassState(graphics);
        thisBlendedState = NewBlendedPassState(graphics);
        if (solidState && thisBlendedState) {
            myMatrixSet = NewEmptyMatrixSet();
            if (myMatrixSet) {
                thisProjectionMatrix = (int)NewMatrix();
                if (thisProjectionMatrix) {
                    ((int (*)(float, int, int, int, int, int, float, float, int))MakeProjectionMatrix)(GetViewAspect(graphics), *(int *)((char *)graphics + 0x99c), graphics->nearPlane, *(int *)((char *)graphics + 0x9a4), *(int *)((char *)graphics + 0x9a8), *(int *)((char *)graphics + 0x9ac), (float)graphics->viewportWidth, (float)graphics->viewportHeight, thisProjectionMatrix);
                    SetTransformMatrix(2, thisProjectionMatrix, myMatrixSet, graphics);
                }
                viewMatrix = NewMatrix();
                if (viewMatrix) {
                    MakeRotationMatrixY(0.0f, viewMatrix);
                    SetTransformMatrix(1, (int)viewMatrix, myMatrixSet, graphics);
                }
                worldMatrix = NewMatrix();
                if (worldMatrix) {
                    MakeRotationMatrixZ(0.0f, worldMatrix);
                    SetTransformMatrix(0, (int)worldMatrix, myMatrixSet, graphics);
                }
                UseFullScreenViewport(graphics);
            }
            solidSet = (int)PreparePolygonSet((MemoryBlock *)myMatrixSet, solidState, 0, loadOptions, graphics);
            if (solidSet) {
                AddToLayer(solidSet, graphics);
                graphics->solidPassStart = (PolygonSet *)solidSet;
            }
            blendedSetHeld = (int)PreparePolygonSet(0, thisBlendedState, 0, loadOptions, graphics);
            if (blendedSetHeld) {
                AddToLayer(blendedSetHeld, graphics);
                graphics->blendedPassStart = (PolygonSet *)blendedSetHeld;
            }
            SetProjection(*(int *)((char *)graphics + 0x99c), graphics->nearPlane, *(int *)((char *)graphics + 0x9a4), *(int *)((char *)graphics + 0x9a8), *(int *)((char *)graphics + 0x9ac), (float)graphics->viewportWidth, (float)graphics->viewportHeight, graphics);
        }
    }
}

/* WHAT IT DOES: Frees the two polygon sets that start the passes.
 * HOW: Both leave the layer first; then the matrix set of the solid pass, the two render states
 *      and the sets are freed. Only the address of the solid one is cleared.
 * Entry: graphics the graphics record.
 * Exit: nothing. */
/* @implements 0x0069DF71 ff7 FreePassStartSets */
void FreePassStartSets(GraphicsState *graphics)
{
    if (graphics) {
        RemoveFromLayer(graphics->blendedPassStart, graphics);
        RemoveFromLayer(graphics->solidPassStart, graphics);
        FreeMatrixSet((MatrixSet *)graphics->solidPassStart->matrixSet);
        FreeRenderState((int)graphics->blendedPassStart->ownStates);
        FreeRenderState((int)graphics->solidPassStart->ownStates);
        FreePolygonSet(graphics->blendedPassStart);
        FreePolygonSet(graphics->solidPassStart);
        graphics->solidPassStart = 0;
    }
}

/* WHAT IT DOES: Chooses whether the render states of a polygon set are used when it is drawn.
 * HOW: Stores the switch in the set.
 * Entry: usesStates 1 or 0; polygonSet the polygon set or 0.
 * Exit: nothing. */
/* @implements 0x0069E01C ff7 SetPolygonSetUsesStates */
void SetPolygonSetUsesStates(int usesStates, StateUseSwitch *polygonSet)
{
    if (polygonSet) {
        polygonSet->usesStates = usesStates;
    }
}

/* WHAT IT DOES: Gives the render state that a part of a polygon set brought with it.
 * HOW: The states lie one behind the other, 100 bytes each. The number of the part is not
 *      checked.
 * Entry: part the number of the part; polygonSet the polygon set.
 * Exit: the address of the render state, or 0 when the set has none. */
/* @implements 0x0069E030 ff7 GetPartRenderState */
int GetPartRenderState(int part, OwnStateTable *polygonSet)
{
    int renderState;

    renderState = 0;
    if (polygonSet && polygonSet->ownStates) {
        renderState = polygonSet->ownStates + part * 100;
    }
    return renderState;
}

/* WHAT IT DOES: Chooses whether the parts of a polygon set take their render states from its
 *      list.
 * HOW: Stores the switch in the set.
 * Entry: usesList 1 or 0; polygonSet the polygon set or 0.
 * Exit: nothing. */
/* @implements 0x0069E062 ff7 SetPolygonSetUsesStateList */
void SetPolygonSetUsesStateList(int usesList, StateListSwitch *polygonSet)
{
    if (polygonSet) {
        polygonSet->usesStateList = usesList;
    }
}

/* WHAT IT DOES: Gives every part of a polygon set its own render state again.
 * HOW: Fills the list of render states with the addresses of the states the set brought with
 *      it.
 * Entry: polygonSet the polygon set or 0.
 * Exit: nothing. */
/* @implements 0x0069E076 ff7 ResetPartRenderStates */
void ResetPartRenderStates(PolygonSetStates *polygonSet)
{
    int part;

    if (polygonSet) {
        for (part = 0; part < polygonSet->numParts; part++) {
            SetPartRenderState(part, polygonSet->ownStates + part * 100, polygonSet);
        }
    }
}

/* WHAT IT DOES: Sets the render state of one part of a polygon set.
 * HOW: Stores its address in the list of the set, which counts only when the use of the list is
 *      switched on.
 * Entry: part the number of the part; renderState the render state; polygonSet the polygon set.
 *        Without one of them, or with a number too high, nothing happens.
 * Exit: nothing. */
/* @implements 0x0069E0C2 ff7 SetPartRenderState */
void SetPartRenderState(int part, int renderState, PolygonSetStates *polygonSet)
{
    if (polygonSet && (renderState && part < polygonSet->numParts)) {
        polygonSet->stateList[part] = renderState;
    }
}

/* WHAT IT DOES: Gives all parts of a polygon set the same render state.
 * HOW: Calls SetPartRenderState for every part.
 * Entry: renderState the render state; polygonSet the polygon set.
 * Exit: nothing. */
/* @implements 0x0069E0ED ff7 SetAllPartRenderStates */
void SetAllPartRenderStates(int renderState, PolygonSetStates *polygonSet)
{
    int part;

    if (polygonSet && renderState) {
        for (part = 0; part < polygonSet->numParts; part++) {
            SetPartRenderState(part, renderState, polygonSet);
        }
    }
}

/* WHAT IT DOES: Frees a list of waiting drawings.
 * HOW: Frees the pool of its entries and then the list.
 * Entry: list the list or 0.
 * Exit: nothing. */
/* @implements 0x0069E134 ff7 FreeDeferredList */
void FreeDeferredList(DeferredList *list)
{
    if (list) {
        FreeBlockPool(list->drawingPool);
        FreeMemory((int)list, "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x930);
    }
}

/* WHAT IT DOES: Makes a list of waiting drawings with a pool for its entries.
 * HOW: An entry takes 160 bytes.
 * Entry: entryCount the number of entries of the first pool.
 * Exit: the empty list, or 0 without memory. */
/* @implements 0x0069E163 ff7 NewDeferredList */
int *NewDeferredList(int entryCount)
{
    int *list;

    list = (int *)AllocateClearedMemory(1, 12, "C:\\lib\\src\\graphics\\dx_rend.cpp", 0x938);
    if (list) {
        *list = (int)MakeBlockPoolForCount(entryCount, 160, 0);
    }
    return list;
}

/* WHAT IT DOES: Adds an entry to the end of a list of waiting drawings.
 * HOW: Takes a block from the pool; its contents are left as they were except for the address
 *      of the next entry.
 * Entry: list the list.
 * Exit: the new entry, or 0 without memory. */
/* @implements 0x0069E1A5 ff7 AddDeferredDrawing */
DeferredDrawing *AddDeferredDrawing(DeferredList *list)
{
    DeferredDrawing *block;
    DeferredDrawing *drawing;

    block = (DeferredDrawing *)TakePoolBlock(list->drawingPool);
    drawing = block;
    if (drawing) {
        drawing->next = 0;
        if (list->first) {
            list->last->next = (int)drawing;
        } else {
            list->first = (int)drawing;
        }
        list->last = drawing;
    }
    return drawing;
}

/* WHAT IT DOES: Empties a list of waiting drawings and its pool.
 * HOW: Forgets the first and the last entry and marks all blocks as free.
 * Entry: list the list or 0.
 * Exit: nothing. */
/* @implements 0x0069E200 ff7 EmptyDeferredList */
void EmptyDeferredList(DeferredList *list)
{
    if (list) {
        list->first = 0;
        list->last = 0;
        ResetBlockPool(list->drawingPool);
    }
}
