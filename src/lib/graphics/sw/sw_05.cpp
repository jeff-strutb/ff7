#include "game.h"

/* WHAT IT DOES: Draws a list of triangles given by the numbers of their corners.
 * HOW: The vertices are transformed first, or taken over when they stand on the screen already.
 *      When all of them lie beyond one side nothing is drawn. A triangle seen from its front
 *      goes to the routine for triangles; one seen from behind only when both sides are drawn,
 *      with two of its corners exchanged. A triangle with a corner beyond a side goes to
 *      DrawClippedTriangle. When no vertex lies beyond a side, a shorter loop leaves that test
 *      out.
 * Entry: 1 for vertices of a model and 0 for vertices on the screen, number of vertices, the
 *        corner numbers, number of triangles, the vertices, and the graphics record.
 * Exit: the triangles are in the picture. */
/* @implements 0x006AAC20 ff7 DrawIndexedTriangles */
void DrawIndexedTriangles(int inSpace, int vertexCount, u16 *cornerNumbers, int triangleCount, DrawVertex *vertices, GraphicsState *graphics)
{
    SoftScreenVertex *secondVertex;
    SoftScreenVertex *firstVertex;
    int theTrianglesLeft;
    ClippedTriangleRoutines *routineSet;
    SoftScreenVertex *cornerThree;
    int secondNumber;
    int bothSides;
    int thirdNumber;
    int thisFirstNumber;
    SoftScreenVertex *screenVerticesAt;
    SoftwareRasterState *rasterStateRef;
    VertexRenderData *vertexDataAt;
    SoftwareRenderState *drawingState;
    SoftwareRendererData *thisRenderer;
    int *drawData;

    thisRenderer = graphics->softwareRenderer;
    drawData = (int *)((int)thisRenderer + 56);
    vertexDataAt = thisRenderer->vertexData;
    rasterStateRef = thisRenderer->rasterState;
    rasterStateRef->constantDepth = vertexDataAt->wholeDepthOffset;
    if (inSpace) {
        TransformModelVertices(vertexCount, (int)vertices, (int)vertexDataAt, (int)drawData);
    } else {
        LoadScreenVertices(vertexCount, vertices, vertexDataAt, (int)drawData);
    }
    if (vertexDataAt->clipFlagsAll) {
    } else {
        routineSet = (ClippedTriangleRoutines *)((int)drawData + 340);
        screenVerticesAt = vertexDataAt->screenVertices;
        drawingState = graphics->featureStates;
        bothSides = drawingState->bothSidesDrawn;
        if (vertexDataAt->clipFlagsAny) {
            for (theTrianglesLeft = triangleCount; theTrianglesLeft > 0; theTrianglesLeft--) {
                thisFirstNumber = *cornerNumbers;
                cornerNumbers++;
                firstVertex = (SoftScreenVertex *)((int)screenVerticesAt + thisFirstNumber * 96);
                secondNumber = *cornerNumbers;
                cornerNumbers++;
                secondVertex = (SoftScreenVertex *)((int)screenVerticesAt + secondNumber * 96);
                thirdNumber = *cornerNumbers;
                cornerNumbers++;
                cornerThree = (SoftScreenVertex *)((int)screenVerticesAt + thirdNumber * 96);
                if (firstVertex->visible && (secondVertex->visible && cornerThree->visible)) {
                    if ((firstVertex->screenX - secondVertex->screenX) * (cornerThree->screenY - secondVertex->screenY) < (firstVertex->screenY - secondVertex->screenY) * (cornerThree->screenX - secondVertex->screenX)) {
                        ((int (*)(int, int, int, int, int))routineSet->drawTriangle)((int)firstVertex, (int)secondVertex, (int)cornerThree, (int)routineSet, (int)drawData);
                    } else if (bothSides) {
                        ((int (*)(int, int, int, int, int))routineSet->drawTriangle)((int)cornerThree, (int)secondVertex, (int)firstVertex, (int)routineSet, (int)drawData);
                    }
                } else {
                    DrawClippedTriangle(inSpace, bothSides, firstVertex, secondVertex, cornerThree, (int)routineSet, drawData);
                }
            }
        } else {
            for (theTrianglesLeft = triangleCount; theTrianglesLeft > 0; theTrianglesLeft--) {
                thisFirstNumber = *cornerNumbers;
                cornerNumbers++;
                firstVertex = (SoftScreenVertex *)((int)screenVerticesAt + thisFirstNumber * 96);
                secondNumber = *cornerNumbers;
                cornerNumbers++;
                secondVertex = (SoftScreenVertex *)((int)screenVerticesAt + secondNumber * 96);
                thirdNumber = *cornerNumbers;
                cornerNumbers++;
                cornerThree = (SoftScreenVertex *)((int)screenVerticesAt + thirdNumber * 96);
                if ((firstVertex->screenX - secondVertex->screenX) * (cornerThree->screenY - secondVertex->screenY) < (firstVertex->screenY - secondVertex->screenY) * (cornerThree->screenX - secondVertex->screenX)) {
                    ((int (*)(int, int, int, int, int))routineSet->drawTriangle)((int)firstVertex, (int)secondVertex, (int)cornerThree, (int)routineSet, (int)drawData);
                } else if (bothSides) {
                    ((int (*)(int, int, int, int, int))routineSet->drawTriangle)((int)firstVertex, (int)cornerThree, (int)secondVertex, (int)routineSet, (int)drawData);
                }
            }
        }
    }
}

/* WHAT IT DOES: Draws one part of a polygon set with its vertices in space.
 * HOW: When a texture is in use, its texels, its palette and its size are handed on first; the
 *      sizes are turned into floats by a table. ChooseTriangleRoutines then picks the routines
 *      by the flags of the set. The counts come from the record of the part, or from that of
 *      the whole set when there is none. The world matrix is multiplied with a matrix of the
 *      graphics record to the one that takes vertices to the screen.
 * Entry: the world matrix, the batch of the part, the polygon set, the render state, which is
 *        not used, the record of the part or 0, and the graphics record.
 * Exit: the part is in the picture. */
/* @implements 0x006AAF34 ff7 DrawSoftwarePartInSpace */
void DrawSoftwarePartInSpace(int worldMatrix, void *batch, DrawnPolygonSet *polygonSet, int renderState, int partRecord, GraphicsState *graphics)
{
    int verticesUsed;
    SoftwareRasterState *raster_state_here;
    GraphicsPools *oneTextureImage;
    SoftwareTexture *texture;
    int heightValue;
    int widthValue;
    int cornerCount;
    VertexRenderData *vertexData;
    int myTriangleCount;
    SoftwareRenderState *state;
    WholeSetCounts *setCounts;
    SoftwareRendererData *renderer;
    int *drawData;

    renderer = graphics->softwareRenderer;
    drawData = (int *)((int)renderer + 56);
    vertexData = renderer->vertexData;
    state = graphics->featureStates;
    texture = state->texture;
    if (texture) {
        raster_state_here = renderer->rasterState;
        oneTextureImage = texture->image;
        widthValue = drawData[oneTextureImage->imageWidth + 2542];
        heightValue = drawData[oneTextureImage->imageHeight + 2542];
        if (*(int *)((char *)texture->pixelFormat + 16)) {
            SetRasterPaletteTexture(texture, raster_state_here);
        } else {
            SetRasterTexture(texture, raster_state_here);
        }
        SetVertexTextureSize(widthValue, (MemoryBlock *)heightValue, vertexData);
    }
    ChooseTriangleRoutines(polygonSet->drawFlags, state, (TriangleRoutineSet *)((int)drawData + 340));
    if (partRecord) {
        myTriangleCount = *(int *)((char *)partRecord + 8);
        cornerCount = *(int *)((char *)partRecord + 16);
    } else {
        setCounts = polygonSet->polygonFile;
        myTriangleCount = setCounts->triangleCount;
        cornerCount = setCounts->vertexCount;
    }
    verticesUsed = *(int *)((char *)batch + 16);
    MultiplyByTransposedMatrix(worldMatrix, (int)graphics + 0x8d0, (int)renderer + 0x27b0);
    SetVertexMatrices(worldMatrix, (int)renderer + 0x27b0, vertexData);
    DrawIndexedTriangles(1, cornerCount, (u16 *)*(int *)((char *)batch + 24), myTriangleCount, (DrawVertex *)verticesUsed, graphics);
}

/* WHAT IT DOES: Draws one part of a polygon set whose vertices stand on the screen already.
 * HOW: When a texture is in use, its texels, its palette and its size are handed on first; the
 *      sizes are turned into floats by a table. ChooseTriangleRoutines then picks the routines
 *      by the flags of the set. The counts come from the record of the part, or from that of
 *      the whole set when there is none.
 * Entry: the batch of the part, the polygon set, the render state, which is not used, the
 *        record of the part or 0, and the graphics record.
 * Exit: the part is in the picture. */
/* @implements 0x006AB0B9 ff7 DrawSoftwarePartOnScreen */
void DrawSoftwarePartOnScreen(void *batch, DrawnPolygonSet *polygonSet, int renderState, int partRecord, GraphicsState *graphics)
{
    int verticesUsed;
    SoftwareRasterState *raster_state_here;
    GraphicsPools *oneTextureImage;
    SoftwareTexture *texture;
    int heightValue;
    int widthValue;
    int cornerCount;
    VertexRenderData *vertexData;
    int myTriangleCount;
    SoftwareRenderState *state;
    WholeSetCounts *setCounts;
    SoftwareRendererData *renderer;
    int *drawData;

    renderer = graphics->softwareRenderer;
    drawData = (int *)((int)renderer + 56);
    vertexData = renderer->vertexData;
    state = graphics->featureStates;
    texture = state->texture;
    if (texture) {
        raster_state_here = renderer->rasterState;
        oneTextureImage = texture->image;
        widthValue = drawData[oneTextureImage->imageWidth + 2542];
        heightValue = drawData[oneTextureImage->imageHeight + 2542];
        if (*(int *)((char *)texture->pixelFormat + 16)) {
            SetRasterPaletteTexture(texture, raster_state_here);
        } else {
            SetRasterTexture(texture, raster_state_here);
        }
        SetVertexTextureSize(widthValue, (MemoryBlock *)heightValue, vertexData);
    }
    ChooseTriangleRoutines(polygonSet->drawFlags, state, (TriangleRoutineSet *)((int)drawData + 340));
    if (partRecord) {
        myTriangleCount = *(int *)((char *)partRecord + 8);
        cornerCount = *(int *)((char *)partRecord + 16);
    } else {
        setCounts = polygonSet->polygonFile;
        myTriangleCount = setCounts->triangleCount;
        cornerCount = setCounts->vertexCount;
    }
    verticesUsed = *(int *)((char *)batch + 16);
    DrawIndexedTriangles(0, cornerCount, (u16 *)*(int *)((char *)batch + 24), myTriangleCount, (DrawVertex *)verticesUsed, graphics);
}

/* WHAT IT DOES: Draws one triangle of a model that is drawn with an effect.
 * HOW: The three corners are copied, and moved by the way in the drawing state of the model
 *      when that is asked for. Texture place and colour stay. DrawIndexedTriangles then draws
 *      the copy. A depth mode above 2 draws nothing.
 * Entry: the three corners, the drawing state of the model, and the graphics record.
 * Exit: the triangle is in the picture. */
/* @implements 0x006AB204 ff7 DrawSoftwareEffectFace */
void DrawSoftwareEffectFace(EffectFaceVertex *firstCorner, int secondCorner, int thirdCorner, MemoryBlock *drawState, GraphicsState *graphics)
{
    int copiedCorners[24];
    DrawVertex *copies;
    int cornerIndex;
    DrawVertex *copy;
    EffectFaceVertex *sourceCorner;
    EffectFaceVertex *myFirstPlace;
    int secondPlaceWord;
    int thirdPlaceKept;

    myFirstPlace = firstCorner;
    secondPlaceWord = secondCorner;
    thirdPlaceKept = thirdCorner;
    copy = (DrawVertex *)copiedCorners;
    copies = (DrawVertex *)copiedCorners;
    switch (drawState->depthMode) {
    case 0:
    case 1:
    case 2:
        for (cornerIndex = 0; cornerIndex < 3; cornerIndex++) {
            sourceCorner = (EffectFaceVertex *)*(int *)((char *)&myFirstPlace + cornerIndex * 4);
            if (drawState->cornersMoved) {
                copy->positionX = sourceCorner->positionX + *(float *)&drawState->worldMatrix;
                copy->positionY = sourceCorner->positionY + drawState->viewMatrix;
                copy->positionZ = sourceCorner->positionZ + *(float *)&drawState->projectionMatrix;
            } else {
                copy->positionX = sourceCorner->positionX;
                copy->positionY = sourceCorner->positionY;
                copy->positionZ = sourceCorner->positionZ;
            }
            copy->colour = sourceCorner->colour;
            *(int *)&copy->textureU = sourceCorner->textureU;
            *(int *)&copy->textureV = sourceCorner->textureV;
            copy++;
        }
        DrawIndexedTriangles(1, 3, (u16 *)singleTriangleCorners, 1, copies, graphics);
    }
}

/* WHAT IT DOES: Draws one part of a polygon set with an effect of its model: all corners moved,
 *      or one depth for all.
 * HOW: When a texture is in use, its texels, its palette and its size are handed on first; the
 *      sizes are turned into floats by a table. ChooseTriangleRoutines then picks the routines
 *      by the flags of the set. The counts come from the record of the part, or from that of
 *      the whole set when there is none. The routine for triangles is set to
 *      DrawSoftwareEffectTriangle for this time, and every triangle is drawn alone by
 *      DrawSoftwareEffectFace.
 * Entry: the world matrix, the batch of the part, the polygon set, the render state, which is
 *        not used, the record of the part or 0, the drawing state of the model, and the
 *        graphics record.
 * Exit: the part is in the picture and the routine for triangles is the old one again. */
/* @implements 0x006AB324 ff7 DrawSoftwareEffectPart */
void DrawSoftwareEffectPart(int worldMatrix, void *batch, DrawnPolygonSet *polygonSet, int renderState, int partRecord, MemoryBlock *drawState, GraphicsState *graphics)
{
    int verticesUsed;
    int mySecondCorner;
    int curTrianglesLeft;
    EffectFaceVertex *firstCorner;
    u16 *cornerNumbersHere;
    int numberTwo;
    int theThirdNumber;
    int firstNumber;
    int thirdCorner;
    GraphicsPools *image;
    SoftwareTexture *activeTexture;
    SoftwareRasterState *rasterStatePtr;
    int cornerCount;
    int textureHeightHere;
    VertexRenderData *myVertexData;
    int theTriangleCount;
    int textureWidth;
    SoftwareRenderState *state;
    int curOldRoutine;
    WholeSetCounts *setCounts;
    SoftwareRendererData *renderer;
    int *drawData;

    renderer = graphics->softwareRenderer;
    drawData = (int *)((int)renderer + 56);
    myVertexData = renderer->vertexData;
    state = graphics->featureStates;
    rasterStatePtr = renderer->rasterState;
    rasterStatePtr->constantDepth = myVertexData->wholeDepthOffset;
    activeTexture = state->texture;
    if (activeTexture) {
        image = activeTexture->image;
        textureWidth = drawData[image->imageWidth + 2542];
        textureHeightHere = drawData[image->imageHeight + 2542];
        if (*(int *)((char *)activeTexture->pixelFormat + 16)) {
            SetRasterPaletteTexture(activeTexture, rasterStatePtr);
        } else {
            SetRasterTexture(activeTexture, rasterStatePtr);
        }
        SetVertexTextureSize(textureWidth, (MemoryBlock *)textureHeightHere, myVertexData);
    }
    ChooseTriangleRoutines(polygonSet->drawFlags, state, (TriangleRoutineSet *)((int)drawData + 340));
    if (partRecord) {
        theTriangleCount = *(int *)((char *)partRecord + 8);
        cornerCount = *(int *)((char *)partRecord + 16);
    } else {
        setCounts = polygonSet->polygonFile;
        theTriangleCount = setCounts->triangleCount;
        cornerCount = setCounts->vertexCount;
    }
    MultiplyByTransposedMatrix(worldMatrix, (int)graphics + 0x8d0, (int)renderer + 0x27b0);
    SetVertexWorldMatrix(worldMatrix, myVertexData);
    SetVertexScreenMatrix((int)renderer + 0x27b0, myVertexData);
    curOldRoutine = drawData[96];
    drawData[96] = (int)DrawSoftwareEffectTriangle;
    drawData[97] = (int)drawState;
    verticesUsed = *(int *)((char *)batch + 16);
    cornerNumbersHere = (u16 *)*(int *)((char *)batch + 24);
    for (curTrianglesLeft = theTriangleCount; curTrianglesLeft > 0; (*(&curTrianglesLeft))--) {
        firstNumber = *cornerNumbersHere;
        cornerNumbersHere++;
        firstCorner = (EffectFaceVertex *)(verticesUsed + firstNumber * 32);
        numberTwo = *cornerNumbersHere;
        cornerNumbersHere++;
        mySecondCorner = verticesUsed + numberTwo * 32;
        theThirdNumber = *cornerNumbersHere;
        cornerNumbersHere++;
        thirdCorner = verticesUsed + theThirdNumber * 32;
        DrawSoftwareEffectFace(firstCorner, mySecondCorner, thirdCorner, drawState, graphics);
    }
    drawData[96] = curOldRoutine;
}
