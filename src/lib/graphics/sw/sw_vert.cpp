#include "game.h"

/* WHAT IT DOES: Frees the vertex data of the software renderer.
 * HOW: Frees the memory of the vertices and the record.
 * Entry: the vertex data; 0 does nothing.
 * Exit: the memory is given back. */
/* @implements 0x006A4B20 ff7 FreeVertexRenderData */
void FreeVertexRenderData(int vertexData)
{
    if (vertexData) {
        FreeMemory(*(int *)((char *)vertexData + 16), "C:\\lib\\src\\graphics\\sw\\sw_vert.cpp", 31);
        FreeMemory(vertexData, "C:\\lib\\src\\graphics\\sw\\sw_vert.cpp", 32);
    }
}

/* WHAT IT DOES: Makes the vertex data of the software renderer with room for a number of
 *      vertices.
 * HOW: Room for one vertex more than asked for is taken, 96 bytes each, so that the table can
 *      start at a multiple of 32.
 * Entry: number of vertices.
 * Exit: returns the vertex data, or 0 when there was no memory. */
/* @implements 0x006A4B54 ff7 CreateVertexRenderData */
int CreateVertexRenderData(int vertexRoom)
{
    int vertexMemory;
    int vertexData;

    vertexData = (int)AllocateClearedMemory(1, 80, "C:\\lib\\src\\graphics\\sw\\sw_vert.cpp", 40);
    if (vertexData) {
        *(int *)((char *)vertexData + 8) = vertexRoom;
        *(int *)((char *)vertexData + 16) = (int)AllocateClearedMemory(vertexRoom + 1, 96, "C:\\lib\\src\\graphics\\sw\\sw_vert.cpp", 44);
        if (!*(int *)((char *)vertexData + 16)) {
            FreeVertexRenderData(vertexData);
            vertexData = 0;
        } else {
            vertexMemory = *(int *)((char *)vertexData + 16);
            *(int *)((char *)vertexData + 12) = vertexMemory + 31 & ~0x1f;
        }
    }
    return vertexData;
}

/* WHAT IT DOES: Sets the sides of the viewport that the vertices are compared with.
 * HOW: Copies left, top, width and height; right and bottom are one pixel behind the last.
 * Entry: the vertex data and the graphics record.
 * Exit: the sides are set. */
/* @implements 0x006A4BD9 ff7 SetVertexViewArea */
void SetVertexViewArea(VertexRenderData *vertexData, GraphicsState *graphics)
{
    *(int *)((char *)vertexData + 20) = graphics->viewportX;
    *(int *)((char *)vertexData + 24) = graphics->viewportY;
    *(int *)((char *)vertexData + 28) = graphics->viewportWidth;
    vertexData->viewHeight = graphics->viewportHeight;
    *(int *)((char *)vertexData + 36) = graphics->viewportRight + 1;
    *(int *)((char *)vertexData + 40) = graphics->viewportBottom + 1;
}

/* WHAT IT DOES: Keeps the world matrix for the vertices.
 * HOW: Only the address is kept.
 * Entry: the world matrix and the vertex data.
 * Exit: the vertex data have the matrix. */
/* @implements 0x006A4C3E ff7 SetVertexWorldMatrix */
void SetVertexWorldMatrix(int worldMatrix, VertexRenderData *vertexData)
{
    *(int *)((char *)vertexData + 44) = worldMatrix;
}

/* WHAT IT DOES: Keeps the matrix that takes vertices to the screen.
 * HOW: Only the address is kept.
 * Entry: the screen matrix and the vertex data.
 * Exit: the vertex data have the matrix. */
/* @implements 0x006A4C4C ff7 SetVertexScreenMatrix */
void SetVertexScreenMatrix(int screenMatrix, VertexRenderData *vertexData)
{
    vertexData->screenMatrix = screenMatrix;
}

/* WHAT IT DOES: Keeps the world matrix and the matrix that takes vertices to the screen.
 * HOW: Only the addresses are kept.
 * Entry: the world matrix, the screen matrix, and the vertex data.
 * Exit: the vertex data have both. */
/* @implements 0x006A4C5A ff7 SetVertexMatrices */
void SetVertexMatrices(int worldMatrix, int screenMatrix, VertexRenderData *vertexData)
{
    *(int *)((char *)vertexData + 44) = worldMatrix;
    vertexData->screenMatrix = screenMatrix;
}

/* WHAT IT DOES: Sets the depth offset of the frame and the depth scale.
 * HOW: The offset is kept as a float and as a whole number.
 * Entry: the depth offset, the depth scale, both floats, and the vertex data.
 * Exit: the depths of the frame are made with both. */
/* @implements 0x006A4C71 ff7 SetVertexDepthRange */
void SetVertexDepthRange(float depthOffset, int depthScale, VertexRenderData *vertexData)
{
    vertexData->depthOffset = *(int *)&depthOffset;
    vertexData->depthScale = depthScale;
    vertexData->wholeDepthOffset = (void *)(int)depthOffset;
}

/* WHAT IT DOES: Sets the size of the texture that the texture places are multiplied by.
 * HOW: Both are kept as floats.
 * Entry: the width and the height as floats, and the vertex data. The type of the height is not
 *        right.
 * Exit: the size is set. */
/* @implements 0x006A4C96 ff7 SetVertexTextureSize */
void SetVertexTextureSize(int textureWidth, MemoryBlock *textureHeight, VertexRenderData *vertexData)
{
    vertexData->textureWidth = textureWidth;
    vertexData->textureHeight = (int)textureHeight;
}

/* WHAT IT DOES: Finishes a vertex on the screen, with all a vertex can have: position, depth,
 *      texture place and colour. Nothing is known to use it; FinishFullVisibleVertex does the
 *      same work.
 * HOW: A vertex that has the mark is left alone. The whole parts of x and y become floats
 *      through a table. The depth is multiplied by the depth scale. The texture place is
 *      multiplied by the size of the texture. Red, green and blue become floats through the
 *      same table, and the colour is also kept as one word.
 * Entry: the vertex and the drawing data.
 * Exit: the vertex has its values. */
/* @implements 0x006A4CAD ff7 FinishSpareFullVertex */
void FinishSpareFullVertex(SpareFullVertex *vertex, int *drawData)
{
    SpareFullColour *theSourceColour;
    SpareFullTexture *sourceVertex;
    SpareFullScales *vertexData;

    if (!vertex->converted) {
        vertexData = (SpareFullScales *)drawData[99];
        sourceVertex = vertex->sourceVertex;
        vertex->screenX = drawData[vertex->pixelX + 2542];
        vertex->screenY = drawData[vertex->pixelY + 2542];
        vertex->depth *= vertexData->depthScale;
        vertex->textureU = sourceVertex->textureU * vertexData->textureWidth;
        vertex->textureV = sourceVertex->textureV * vertexData->textureHeight;
        theSourceColour = (SpareFullColour *)((int)sourceVertex + 16);
        vertex->red = drawData[*(u8 *)((char *)theSourceColour + 2) + 2542];
        vertex->green = drawData[*(u8 *)((char *)theSourceColour + 1) + 2542];
        vertex->blue = drawData[*(u8 *)theSourceColour + 2542];
        vertex->colour = theSourceColour->colourWord;
    }
}

/* WHAT IT DOES: Finishes a vertex on the screen, for a triangle without texture, with one
 *      colour and with the depth test: position, depth and the colour as one word. Nothing is
 *      known to use it; FinishFlatDepthVisibleVertex does the same work.
 * HOW: A vertex that has the mark is left alone. The whole parts of x and y become floats
 *      through a table. The depth is multiplied by the depth scale.
 * Entry: the vertex and the drawing data.
 * Exit: the vertex has its values. */
/* @implements 0x006A4D95 ff7 FinishSpareFlatDepthVertex */
void FinishSpareFlatDepthVertex(SpareFlatDepthVertex *vertex, int *drawData)
{
    int *theSourceColour;
    int sourceVertex;
    SpareFlatDepthScales *vertexData;

    if (!vertex->converted) {
        vertexData = (SpareFlatDepthScales *)drawData[99];
        sourceVertex = vertex->sourceVertex;
        vertex->screenX = drawData[vertex->pixelX + 2542];
        vertex->screenY = drawData[vertex->pixelY + 2542];
        vertex->depth *= vertexData->depthScale;
        theSourceColour = (int *)(sourceVertex + 16);
        vertex->colour = *theSourceColour;
    }
}

/* WHAT IT DOES: Finishes a vertex on the screen, for a triangle without texture, with one
 *      colour and without the depth test: position and the colour as one word. Nothing is known
 *      to use it; FinishFlatVisibleVertex does the same work.
 * HOW: A vertex that has the mark is left alone. The whole parts of x and y become floats
 *      through a table.
 * Entry: the vertex and the drawing data.
 * Exit: the vertex has its values. */
/* @implements 0x006A4E0E ff7 FinishSpareFlatVertex */
void FinishSpareFlatVertex(SpareFlatVertex *vertex, int *drawData)
{
    int *theSourceColour;
    int sourceVertex;
    int vertexData;

    if (!vertex->converted) {
        vertexData = drawData[99];
        sourceVertex = vertex->sourceVertex;
        vertex->screenX = drawData[vertex->pixelX + 2542];
        vertex->screenY = drawData[vertex->pixelY + 2542];
        theSourceColour = (int *)(sourceVertex + 16);
        vertex->colour = *theSourceColour;
    }
}

/* WHAT IT DOES: Finishes a vertex on the screen, for a triangle with texture and with the depth
 *      test: position, depth and texture place. Nothing is known to use it;
 *      FinishTexturedDepthVisibleVertex does the same work.
 * HOW: A vertex that has the mark is left alone. The whole parts of x and y become floats
 *      through a table. The depth is multiplied by the depth scale. The texture place is
 *      multiplied by the size of the texture.
 * Entry: the vertex and the drawing data.
 * Exit: the vertex has its values. */
/* @implements 0x006A4E75 ff7 FinishSpareTexturedDepthVertex */
void FinishSpareTexturedDepthVertex(SpareTexturedDepthVertex *vertex, int *drawData)
{
    SpareTexturedDepthTexture *sourceVertex;
    SpareTexturedDepthScales *vertexData;

    if (!vertex->converted) {
        vertexData = (SpareTexturedDepthScales *)drawData[99];
        sourceVertex = vertex->sourceVertex;
        vertex->screenX = drawData[vertex->pixelX + 2542];
        vertex->screenY = drawData[vertex->pixelY + 2542];
        vertex->depth *= vertexData->depthScale;
        vertex->textureU = sourceVertex->textureU * vertexData->textureWidth;
        vertex->textureV = sourceVertex->textureV * vertexData->textureHeight;
    }
}

/* WHAT IT DOES: Finishes a vertex on the screen, for a triangle with texture and without the
 *      depth test: position and texture place. Nothing is known to use it;
 *      FinishTexturedVisibleVertex does the same work.
 * HOW: A vertex that has the mark is left alone. The whole parts of x and y become floats
 *      through a table. The texture place is multiplied by the size of the texture.
 * Entry: the vertex and the drawing data.
 * Exit: the vertex has its values. */
/* @implements 0x006A4EFE ff7 FinishSpareTexturedVertex */
void FinishSpareTexturedVertex(SpareTexturedVertex *vertex, int *drawData)
{
    SpareTexturedTexture *sourceVertex;
    SpareTexturedScales *vertexData;

    if (!vertex->converted) {
        vertexData = (SpareTexturedScales *)drawData[99];
        sourceVertex = vertex->sourceVertex;
        vertex->screenX = drawData[vertex->pixelX + 2542];
        vertex->screenY = drawData[vertex->pixelY + 2542];
        vertex->textureU = sourceVertex->textureU * vertexData->textureWidth;
        vertex->textureV = sourceVertex->textureV * vertexData->textureHeight;
    }
}

/* WHAT IT DOES: Finishes a vertex on the screen, for a triangle without texture, with smooth
 *      shading and with the depth test: position, depth and colour. Nothing is known to use it;
 *      FinishSmoothDepthVisibleVertex does the same work.
 * HOW: A vertex that has the mark is left alone. The whole parts of x and y become floats
 *      through a table. The depth is multiplied by the depth scale. Red, green and blue become
 *      floats through the same table, and the colour is also kept as one word.
 * Entry: the vertex and the drawing data.
 * Exit: the vertex has its values. */
/* @implements 0x006A4F75 ff7 FinishSpareSmoothDepthVertex */
void FinishSpareSmoothDepthVertex(SpareSmoothDepthVertex *vertex, int *drawData)
{
    SpareSmoothDepthColour *theSourceColour;
    int sourceVertex;
    SpareSmoothDepthScales *vertexData;

    if (!vertex->converted) {
        vertexData = (SpareSmoothDepthScales *)drawData[99];
        sourceVertex = vertex->sourceVertex;
        vertex->screenX = drawData[vertex->pixelX + 2542];
        vertex->screenY = drawData[vertex->pixelY + 2542];
        vertex->depth *= vertexData->depthScale;
        theSourceColour = (SpareSmoothDepthColour *)(sourceVertex + 16);
        vertex->red = drawData[*(u8 *)((char *)theSourceColour + 2) + 2542];
        vertex->green = drawData[*(u8 *)((char *)theSourceColour + 1) + 2542];
        vertex->blue = drawData[*(u8 *)theSourceColour + 2542];
        vertex->colour = theSourceColour->colourWord;
    }
}

/* WHAT IT DOES: Finishes a vertex on the screen, for a triangle without texture, with smooth
 *      shading and without the depth test: position and colour. Nothing is known to use it;
 *      FinishSmoothVisibleVertex does the same work.
 * HOW: A vertex that has the mark is left alone. The whole parts of x and y become floats
 *      through a table. Red, green and blue become floats through the same table, and the
 *      colour is also kept as one word.
 * Entry: the vertex and the drawing data.
 * Exit: the vertex has its values. */
/* @implements 0x006A5039 ff7 FinishSpareSmoothVertex */
void FinishSpareSmoothVertex(SpareSmoothVertex *vertex, int *drawData)
{
    SpareSmoothColour *theSourceColour;
    int sourceVertex;
    int vertexData;

    if (!vertex->converted) {
        vertexData = drawData[99];
        sourceVertex = vertex->sourceVertex;
        vertex->screenX = drawData[vertex->pixelX + 2542];
        vertex->screenY = drawData[vertex->pixelY + 2542];
        theSourceColour = (SpareSmoothColour *)(sourceVertex + 16);
        vertex->red = drawData[*(u8 *)((char *)theSourceColour + 2) + 2542];
        vertex->green = drawData[*(u8 *)((char *)theSourceColour + 1) + 2542];
        vertex->blue = drawData[*(u8 *)theSourceColour + 2542];
        vertex->colour = theSourceColour->colourWord;
    }
}

/* WHAT IT DOES: Transforms, projects and clips the vertices of a model for the software
 *      renderer.
 * HOW: Hand-written assembly in the original. Every vertex goes through the matrix. One in
 *      front of the eye is divided by its depth; when the depth lies between 0 and 1 the
 *      position is turned into fixed point and compared with the four sides of the picture, and
 *      a vertex inside is passed to the routine for its colour and texture. What is wrong with
 *      a vertex is kept as flags: left, right, above, below, nearer than 0, beyond 1, behind
 *      the eye. When there are more vertices than room only a message is printed. The original
 *      moves the stack the wrong way after each call and so loses three registers of its
 *      caller, which keeps nothing in them.
 * Entry: number of vertices, the vertices, the vertex data with matrix and sides of the
 *        viewport, and the drawing data.
 * Exit: nothing; the buffer is filled, and it holds the flags that any vertex has and those
 *        that all have. */
/* @behaves 0x006A50EB ff7 TransformModelVertices */
void TransformModelVertices(int count, int source, int buffer, int graphics)
{
    float transformed[4];
    DrawVertex *vertex;
    SoftScreenVertex *screen;
    VertexRenderData *output;
    VertexRoutineSet *routines;
    int flags;

    vertex = (DrawVertex *)source;
    output = (VertexRenderData *)buffer;
    screen = output->screenVertices;
    output->clipFlagsAny = 0;
    output->clipFlagsAll = -1;
    routines = (VertexRoutineSet *)(graphics + 340);
    if (count <= output->vertexRoom) {
        do {
            TransformPointToClip(*(int *)(buffer + 48), (int)vertex, (int)transformed);
            screen->sourceVertex = vertex;
            screen->converted = 0;
            screen->visible = 0;
            screen->clipFlags = 0;
            if (transformed[3] > 0.0f) {
                ProjectPointKeepW((ClipPoint *)transformed, screen);
                if (*(int *)&screen->depth & 0x80000000) {
                    flags = 16;
                } else if (screen->depth < 1.0f) {
                    FloatToFixed64(*(int *)&screen->screenX, (int)screen + 40);
                    FloatToFixed64(*(int *)&screen->screenY, (int)screen + 48);
                    flags = 0;
                    if (screen->pixelX < output->leftColumn) {
                        flags |= 1;
                    }
                    if (screen->pixelX > output->rightColumn) {
                        flags |= 2;
                    }
                    if (screen->pixelY < output->topRow) {
                        flags |= 4;
                    }
                    if (screen->pixelY > output->bottomRow) {
                        flags |= 8;
                    }
                    if (!flags) {
                        ((void (*)(SoftScreenVertex *, int))routines->finishVisibleVertex)(screen, graphics);
                        *(u8 *)&screen->visible = 1;
                    }
                } else {
                    flags = 32;
                }
            } else {
                flags = 256;
            }
            screen->clipFlags = flags;
            output->clipFlagsAny |= flags;
            output->clipFlagsAll &= flags;
            count--;
            vertex++;
            *(int *)&screen += 96;
        } while (count > 0);
    } else {
        LogText("ERROR: SW VERTEX OVERFLOW \n");
    }
}

/* WHAT IT DOES: Takes over vertices that stand on the screen already for the software renderer.
 * HOW: The fourth value of a vertex has to be above 0. When its depth lies between 0 and 1, x
 *      and y are turned into fixed point and compared with the four sides of the viewport; a
 *      vertex inside goes to the routine for its kind of face and counts as visible. What is
 *      wrong with a vertex is kept as flags: 1 left, 2 right, 4 above, 8 below, 16 nearer than
 *      0, 32 beyond 1, 256 behind the camera. When there are more vertices than room only a
 *      message is printed.
 * Entry: number of vertices, the vertices, the vertex data, and the drawing data.
 * Exit: the vertex data have the vertices, the flags that any vertex has and those that all
 *        have. */
/* @implements 0x006A5251 ff7 LoadScreenVertices */
void LoadScreenVertices(int vertexCount, DrawVertex *vertices, VertexRenderData *vertexData, int drawData)
{
    int theDepthBits;
    VertexRoutineSet *routines;
    SoftScreenVertex *screenVertexKept;
    DrawVertex *vertex;
    int theVerticesLeft;

    vertex = vertices;
    screenVertexKept = vertexData->screenVertices;
    vertexData->clipFlagsAny = 0;
    vertexData->clipFlagsAll = -1;
    routines = (VertexRoutineSet *)(drawData + 340);
    if (vertexCount <= vertexData->vertexRoom) {
        for (theVerticesLeft = vertexCount; theVerticesLeft > 0; theVerticesLeft--) {
            screenVertexKept->sourceVertex = vertex;
            screenVertexKept->visible = 0;
            screenVertexKept->converted = 0;
            screenVertexKept->clipFlags = 0;
            if (vertex->inverseW > 0.0f) {
                *(int *)&screenVertexKept->screenX = *(int *)vertex;
                *(int *)&screenVertexKept->screenY = *(int *)((char *)vertex + 4);
                screenVertexKept->depth = vertex->positionZ;
                screenVertexKept->inverseW = *(int *)((char *)vertex + 12);
                theDepthBits = *(int *)((char *)screenVertexKept + 8);
                if (!(theDepthBits & ~0x7fffffff)) {
                    if (screenVertexKept->depth < 1.0f) {
                        FloatToFixed64(*(int *)&screenVertexKept->screenX, (int)screenVertexKept + 40);
                        FloatToFixed64(*(int *)&screenVertexKept->screenY, (int)screenVertexKept + 48);
                        if (screenVertexKept->pixelX < vertexData->leftColumn) {
                            screenVertexKept->clipFlags |= 1;
                        }
                        if (screenVertexKept->pixelX > vertexData->rightColumn) {
                            screenVertexKept->clipFlags |= 2;
                        }
                        if (screenVertexKept->pixelY < vertexData->topRow) {
                            screenVertexKept->clipFlags |= 4;
                        }
                        if (screenVertexKept->pixelY > vertexData->bottomRow) {
                            screenVertexKept->clipFlags |= 8;
                        }
                        if (!screenVertexKept->clipFlags) {
                            ((int (*)(int, int))routines->finishVisibleVertex)((int)screenVertexKept, drawData);
                            screenVertexKept->visible = 1;
                        }
                    } else {
                        screenVertexKept->clipFlags = 32;
                    }
                } else {
                    screenVertexKept->clipFlags = 16;
                }
            } else {
                screenVertexKept->clipFlags = 256;
            }
            vertexData->clipFlagsAny |= screenVertexKept->clipFlags;
            vertexData->clipFlagsAll &= screenVertexKept->clipFlags;
            vertex++;
            *(int *)&screenVertexKept += 96;
        }
    } else {
        LogText("ERROR: SW VERTEX OVERFLOW \n");
    }
}

/* WHAT IT DOES: Finishes a vertex inside the viewport, with all a vertex can have: position,
 *      depth, texture place and colour. Nothing is known to reach it.
 * HOW: Hand-written assembly in the original. A vertex that has the mark is left alone. The
 *      whole parts of x and y become floats through a table. The depth is multiplied by the
 *      depth scale. The texture place is multiplied by the size of the texture. Red, green and
 *      blue become floats through the same table, and the colour is also kept as one word.
 * Entry: the vertex on the screen and the drawing data.
 * Exit: the vertex is changed. */
/* @behaves 0x006A547A ff7 FinishFullVisibleVertex */
void FinishFullVisibleVertex(VisibleFullVertex *vertex, int *drawData)
{
    if (!vertex->converted) {
        vertex->screenX = drawData[vertex->pixelX + 2542];
        vertex->screenY = drawData[vertex->pixelY + 2542];
        vertex->depth *= *(float *)((char *)drawData[99] + 56);
        vertex->textureU = vertex->sourceVertex->textureU * *(float *)((char *)drawData[99] + 60);
        vertex->textureV = vertex->sourceVertex->textureV * *(float *)((char *)drawData[99] + 64);
        vertex->red = drawData[*(u8 *)((char *)vertex->sourceVertex + 18) + 2542];
        vertex->green = drawData[*(u8 *)((char *)vertex->sourceVertex + 17) + 2542];
        vertex->blue = drawData[*(u8 *)((char *)vertex->sourceVertex + 16) + 2542];
        vertex->colour = vertex->sourceVertex->colour;
    }
}

/* WHAT IT DOES: Finishes a vertex inside the viewport, for a triangle without texture, with one
 *      colour and with the depth test: position, depth and the colour as one word.
 * HOW: Hand-written assembly in the original. A vertex that has the mark is left alone. The
 *      whole parts of x and y become floats through a table. The depth is multiplied by the
 *      depth scale.
 * Entry: the vertex on the screen and the drawing data. Reached through a table of vertex
 *        routines.
 * Exit: the vertex is changed. */
/* @behaves 0x006A54EF ff7 FinishFlatDepthVisibleVertex */
void FinishFlatDepthVisibleVertex(VisibleFlatDepthVertex *vertex, int *drawData)
{
    if (!vertex->converted) {
        vertex->screenX = drawData[vertex->pixelX + 2542];
        vertex->screenY = drawData[vertex->pixelY + 2542];
        vertex->depth *= *(float *)((char *)drawData[99] + 56);
        vertex->colour = vertex->sourceVertex->colour;
    }
}

/* WHAT IT DOES: Finishes a vertex inside the viewport, for a triangle without texture, with one
 *      colour and without the depth test: position and the colour as one word.
 * HOW: Hand-written assembly in the original. A vertex that has the mark is left alone. The
 *      whole parts of x and y become floats through a table.
 * Entry: the vertex on the screen and the drawing data. Reached through a table of vertex
 *        routines.
 * Exit: the vertex is changed. */
/* @behaves 0x006A5535 ff7 FinishFlatVisibleVertex */
void FinishFlatVisibleVertex(VisibleFlatVertex *vertex, int *drawData)
{
    if (!vertex->converted) {
        vertex->screenX = drawData[vertex->pixelX + 2542];
        vertex->screenY = drawData[vertex->pixelY + 2542];
        vertex->colour = vertex->sourceVertex->colour;
    }
}

/* WHAT IT DOES: Finishes a vertex inside the viewport, for a triangle with texture and with the
 *      depth test: position, depth and texture place.
 * HOW: Hand-written assembly in the original. A vertex that has the mark is left alone. The
 *      whole parts of x and y become floats through a table. The depth is multiplied by the
 *      depth scale. The texture place is multiplied by the size of the texture.
 * Entry: the vertex on the screen and the drawing data. Reached through a table of vertex
 *        routines.
 * Exit: the vertex is changed. */
/* @behaves 0x006A5572 ff7 FinishTexturedDepthVisibleVertex */
void FinishTexturedDepthVisibleVertex(VisibleTexturedDepthVertex *vertex, int *drawData)
{
    if (!vertex->converted) {
        vertex->screenX = drawData[vertex->pixelX + 2542];
        vertex->screenY = drawData[vertex->pixelY + 2542];
        vertex->depth *= *(float *)((char *)drawData[99] + 56);
        vertex->textureU = vertex->sourceVertex->textureU * *(float *)((char *)drawData[99] + 60);
        vertex->textureV = vertex->sourceVertex->textureV * *(float *)((char *)drawData[99] + 64);
    }
}

/* WHAT IT DOES: Finishes a vertex inside the viewport, for a triangle with texture and without
 *      the depth test: position and texture place.
 * HOW: Hand-written assembly in the original. A vertex that has the mark is left alone. The
 *      whole parts of x and y become floats through a table. The texture place is multiplied by
 *      the size of the texture.
 * Entry: the vertex on the screen and the drawing data. Reached through a table of vertex
 *        routines.
 * Exit: the vertex is changed. */
/* @behaves 0x006A55C4 ff7 FinishTexturedVisibleVertex */
void FinishTexturedVisibleVertex(VisibleTexturedVertex *vertex, int *drawData)
{
    if (!vertex->converted) {
        vertex->screenX = drawData[vertex->pixelX + 2542];
        vertex->screenY = drawData[vertex->pixelY + 2542];
        vertex->textureU = vertex->sourceVertex->textureU * *(float *)((char *)drawData[99] + 60);
        vertex->textureV = vertex->sourceVertex->textureV * *(float *)((char *)drawData[99] + 64);
    }
}

/* WHAT IT DOES: Finishes a vertex inside the viewport, for a triangle with texture and with the
 *      depth test: position, depth and texture place. Nothing is known to reach it; it is the
 *      same as FinishTexturedDepthVisibleVertex.
 * HOW: Hand-written assembly in the original. A vertex that has the mark is left alone. The
 *      whole parts of x and y become floats through a table. The depth is multiplied by the
 *      depth scale. The texture place is multiplied by the size of the texture.
 * Entry: the vertex on the screen and the drawing data.
 * Exit: the vertex is changed. */
/* @behaves 0x006A560D ff7 FinishTexturedDepthVertexAgain */
void FinishTexturedDepthVertexAgain(VisibleTexturedDepthVertex *vertex, int *graphics)
{
    if (!vertex->converted) {
        vertex->screenX = graphics[vertex->pixelX + 2542];
        vertex->screenY = graphics[vertex->pixelY + 2542];
        vertex->depth *= *(float *)((char *)graphics[99] + 56);
        vertex->textureU = vertex->sourceVertex->textureU * *(float *)((char *)graphics[99] + 60);
        vertex->textureV = vertex->sourceVertex->textureV * *(float *)((char *)graphics[99] + 64);
    }
}

/* WHAT IT DOES: Finishes a vertex inside the viewport, for a triangle without texture, with
 *      smooth shading and with the depth test: position, depth and colour.
 * HOW: Hand-written assembly in the original. A vertex that has the mark is left alone. The
 *      whole parts of x and y become floats through a table. The depth is multiplied by the
 *      depth scale. Red, green and blue become floats through the same table, and the colour is
 *      also kept as one word.
 * Entry: the vertex on the screen and the drawing data. Reached through a table of vertex
 *        routines.
 * Exit: the vertex is changed. */
/* @behaves 0x006A5661 ff7 FinishSmoothDepthVisibleVertex */
void FinishSmoothDepthVisibleVertex(VisibleSmoothDepthVertex *vertex, int *drawData)
{
    if (!vertex->converted) {
        vertex->screenX = drawData[vertex->pixelX + 2542];
        vertex->screenY = drawData[vertex->pixelY + 2542];
        vertex->depth *= *(float *)((char *)drawData[99] + 56);
        vertex->red = drawData[*(u8 *)((char *)vertex->sourceVertex + 18) + 2542];
        vertex->green = drawData[*(u8 *)((char *)vertex->sourceVertex + 17) + 2542];
        vertex->blue = drawData[*(u8 *)((char *)vertex->sourceVertex + 16) + 2542];
        vertex->colour = vertex->sourceVertex->colour;
    }
}

/* WHAT IT DOES: Finishes a vertex inside the viewport, for a triangle without texture, with
 *      smooth shading and without the depth test: position and colour.
 * HOW: Hand-written assembly in the original. A vertex that has the mark is left alone. The
 *      whole parts of x and y become floats through a table. Red, green and blue become floats
 *      through the same table, and the colour is also kept as one word.
 * Entry: the vertex on the screen and the drawing data. Reached through a table of vertex
 *        routines.
 * Exit: the vertex is changed. */
/* @behaves 0x006A56C4 ff7 FinishSmoothVisibleVertex */
void FinishSmoothVisibleVertex(VisibleSmoothVertex *vertex, int *drawData)
{
    if (!vertex->converted) {
        vertex->screenX = drawData[vertex->pixelX + 2542];
        vertex->screenY = drawData[vertex->pixelY + 2542];
        vertex->red = drawData[*(u8 *)((char *)vertex->sourceVertex + 18) + 2542];
        vertex->green = drawData[*(u8 *)((char *)vertex->sourceVertex + 17) + 2542];
        vertex->blue = drawData[*(u8 *)((char *)vertex->sourceVertex + 16) + 2542];
        vertex->colour = vertex->sourceVertex->colour;
    }
}
