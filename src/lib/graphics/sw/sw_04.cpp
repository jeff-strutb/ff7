#include "game.h"

/* WHAT IT DOES: Sorts the edges of a triangle into those on its left and those on its right.
 * HOW: A table gives the number of the middle corner for the top and the bottom one, two more
 *      tables the next corner on the left and on the right. With a flat top or a flat bottom
 *      each side has one edge. Otherwise the side of the middle corner has two, one down to it
 *      and one from it. A triangle whose top is a single point of two corners has no edges. The
 *      heights and slopes of the edges are worked out by SetupTriangleEdge.
 * Entry: number of the top corner, number of the bottom corner, the triangle, and the drawing
 *        data.
 * Exit: the triangle has the number of left and right edges and the edges. */
/* @implements 0x006A5FD0 ff7 SortTriangleEdges */
void SortTriangleEdges(int topCorner, int bottomCorner, int *triangle, SoftwareDrawData *drawData)
{
    int rightNext;
    int leftCorner;
    EdgeSortCorner *bottomVertex;
    EdgeSortCorner *topVertex;
    EdgeSortCorner *middleVertexHere;
    int myMiddleCorner;

    topVertex = (EdgeSortCorner *)triangle[topCorner];
    bottomVertex = (EdgeSortCorner *)triangle[bottomCorner];
    myMiddleCorner = *(int *)((char *)drawData + (topCorner + bottomCorner * 4) * 4 + 24);
    middleVertexHere = (EdgeSortCorner *)triangle[myMiddleCorner];
    if (topVertex->pixelY != middleVertexHere->pixelY) {
        if (bottomVertex->pixelY == middleVertexHere->pixelY) {
            leftCorner = *(int *)((char *)drawData + topCorner * 4);
            rightNext = *(int *)((char *)drawData + topCorner * 4 + 12);
            triangle[3] = 1;
            triangle[5] = topCorner;
            triangle[6] = leftCorner;
            SetupTriangleEdge(topCorner, leftCorner, (TriangleEdge *)((int)triangle + 20), triangle, drawData);
            triangle[4] = 1;
            triangle[23] = topCorner;
            triangle[24] = rightNext;
            SetupTriangleEdge(topCorner, rightNext, (TriangleEdge *)((int)triangle + 92), triangle, drawData);
        } else {
            leftCorner = *(int *)((char *)drawData + topCorner * 4);
            if (myMiddleCorner == leftCorner) {
                triangle[3] = 2;
                triangle[5] = topCorner;
                triangle[6] = myMiddleCorner;
                triangle[14] = myMiddleCorner;
                triangle[15] = bottomCorner;
                SetupTriangleEdge(topCorner, myMiddleCorner, (TriangleEdge *)((int)triangle + 20), triangle, drawData);
                SetupTriangleEdge(myMiddleCorner, bottomCorner, (TriangleEdge *)((int)triangle + 56), triangle, drawData);
                triangle[4] = 1;
                triangle[23] = topCorner;
                triangle[24] = bottomCorner;
                SetupTriangleEdge(topCorner, bottomCorner, (TriangleEdge *)((int)triangle + 92), triangle, drawData);
            } else {
                triangle[3] = 1;
                triangle[5] = topCorner;
                triangle[6] = bottomCorner;
                SetupTriangleEdge(topCorner, bottomCorner, (TriangleEdge *)((int)triangle + 20), triangle, drawData);
                triangle[4] = 2;
                triangle[23] = topCorner;
                triangle[24] = myMiddleCorner;
                triangle[32] = myMiddleCorner;
                triangle[33] = bottomCorner;
                SetupTriangleEdge(topCorner, myMiddleCorner, (TriangleEdge *)((int)triangle + 92), triangle, drawData);
                SetupTriangleEdge(myMiddleCorner, bottomCorner, (TriangleEdge *)((int)triangle + 128), triangle, drawData);
            }
        }
    } else if (topVertex->pixelX == middleVertexHere->pixelX) {
        triangle[3] = 0;
        triangle[4] = 0;
    } else if (topVertex->pixelX < middleVertexHere->pixelX) {
        triangle[3] = 1;
        triangle[5] = topCorner;
        triangle[6] = bottomCorner;
        SetupTriangleEdge(topCorner, bottomCorner, (TriangleEdge *)((int)triangle + 20), triangle, drawData);
        triangle[4] = 1;
        triangle[23] = myMiddleCorner;
        triangle[24] = bottomCorner;
        SetupTriangleEdge(myMiddleCorner, bottomCorner, (TriangleEdge *)((int)triangle + 92), triangle, drawData);
    } else {
        triangle[3] = 1;
        triangle[5] = myMiddleCorner;
        triangle[6] = bottomCorner;
        SetupTriangleEdge(myMiddleCorner, bottomCorner, (TriangleEdge *)((int)triangle + 20), triangle, drawData);
        triangle[4] = 1;
        triangle[23] = topCorner;
        triangle[24] = bottomCorner;
        SetupTriangleEdge(topCorner, bottomCorner, (TriangleEdge *)((int)triangle + 92), triangle, drawData);
    }
}

/* WHAT IT DOES: Gives the raster record the picture and the tables it works with.
 * HOW: The picture is the one in memory or the locked surface. The tables are the bits of red,
 *      green and blue in a pixel from the graphics record, and from the renderer the third of a
 *      sum, the row of texel offsets, the colours of the pixels and the shades of a byte.
 * Entry: the raster record and the graphics record.
 * Exit: the raster record is ready but for the depth buffer. */
/* @implements 0x006A6364 ff7 SetRasterTables */
void SetRasterTables(SoftwareRasterState *rasterState, GraphicsState *graphics)
{
    void *renderer;

    renderer = GetSoftwareRenderer(graphics);
    if (renderer) {
        if (*(int *)((char *)renderer + 16)) {
            rasterState->pictureLineLength = *(int *)((char *)renderer + 36);
            rasterState->picturePixels = *(int *)((char *)renderer + 40);
        } else if (*(int *)((char *)renderer + 8)) {
            rasterState->pictureLineLength = *(int *)((char *)renderer + 36);
            rasterState->picturePixels = *(int *)((char *)renderer + 40);
        } else {
            rasterState->pictureLineLength = graphics->surfacePitch;
            rasterState->picturePixels = graphics->surfacePixels;
        }
    }
    rasterState->redPixels = graphics->redPixels;
    rasterState->greenPixels = graphics->greenPixels;
    rasterState->bluePixels = graphics->bluePixels;
    rasterState->thirdOfSum = (int)renderer + 0x45fc;
    rasterState->texelOffsets = (int)renderer + 0x3bf8;
    rasterState->unpackedColours = (int)renderer + 0x48fc;
    rasterState->shadeTables = (int)renderer + 0x448fc;
}

/* WHAT IT DOES: Gives the raster record the depth buffer.
 * HOW: Copies the row length and the address.
 * Entry: the depth buffer and the raster record.
 * Exit: the raster record has both. */
/* @implements 0x006A6461 ff7 SetRasterDepthBuffer */
void SetRasterDepthBuffer(int depthBuffer, SoftwareRasterState *rasterState)
{
    rasterState->depthLineLength = *(int *)((char *)depthBuffer + 20);
    rasterState->depthValues = *(int *)((char *)depthBuffer + 28);
}

/* WHAT IT DOES: Works the opacity of a flat colour into it.
 * HOW: Red, green and blue go through the table for that opacity, which gives the product as
 *      parts of 255. The three are packed for the screen and the bits of the opacity in the
 *      pixel are turned over, so that the pixel can be added to the one in the picture. The
 *      number of the shade table for the picture is 255 less the opacity.
 * Entry: the raster record with the four bytes of the colour.
 * Exit: the packed colour and the number of the shade table are set. */
/* @implements 0x006A647E ff7 ApplyRasterOpacity */
void ApplyRasterOpacity(OpacityRaster *rasterState)
{
    GraphicsState *theGraphics;
    u8 *shadeTable;

    shadeTable = (u8 *)(rasterState->shadeTables + rasterState->opacityByte * 256);
    rasterState->redByte = shadeTable[rasterState->redByte];
    rasterState->greenByte = shadeTable[rasterState->greenByte];
    rasterState->blueByte = shadeTable[rasterState->blueByte];
    rasterState->packedColour = rasterState->redPixels[rasterState->redByte] | rasterState->greenPixels[rasterState->greenByte] | rasterState->bluePixels[rasterState->blueByte];
    theGraphics = GetGraphicsState();
    rasterState->packedColour ^= theGraphics->screenOpacityMask;
    rasterState->shadeNumber = 255 - rasterState->opacityByte;
}

/* WHAT IT DOES: Makes the colour of a triangle in one colour. This is the case without texture,
 *      without shading and without the depth test.
 * HOW: The first corner has the colour for the whole triangle.
 * Entry: the steps, which are not used; the raster record; the triangle.
 * Exit: the packed colour is set. */
/* @implements 0x006A6574 ff7 StartFlatTriangle */
void StartFlatTriangle(int steps, FlatRaster *rasterState, int *triangle)
{
    rasterState->packedColour = PackScreenColour(*(int *)((char *)*triangle + 84), GetGraphicsState());
}

/* WHAT IT DOES: Makes the colour and the steps of a triangle in one colour. This is the case
 *      without texture and without shading, with the depth test.
 * HOW: The first corner has the colour for the whole triangle. The differences of the depth
 *      between the corners give its change per pixel and per row; the change per pixel is kept
 *      as a fixed point number in the raster record.
 * Entry: the steps, the raster record, and the triangle with its three corners.
 * Exit: the packed colour and the steps of the depth are set. */
/* @implements 0x006A6596 ff7 StartFlatDepthTriangle */
void StartFlatDepthTriangle(TriangleGradient *steps, FlatDepthRaster *rasterState, FlatDepthCorners *triangle)
{
    GradientSecondCorner *curSecondCorner;
    float myThirdDelta;
    SoftScreenVertex *firstCorner;
    GradientThirdCorner *thirdCorner;
    float secondDelta;

    firstCorner = triangle->firstCorner;
    curSecondCorner = triangle->secondCorner;
    thirdCorner = triangle->thirdCorner;
    SetupTriangleGradient(firstCorner, curSecondCorner, thirdCorner, steps);
    rasterState->packedColour = PackScreenColour(firstCorner->colour, GetGraphicsState());
    secondDelta = curSecondCorner->depth - firstCorner->depth;
    myThirdDelta = thirdCorner->depth - firstCorner->depth;
    steps->depthPerX = ((float (*)(int, int, int))CalcGradientPerX)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    steps->depthPerY = ((float (*)(int, int, int))CalcGradientPerY)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    FloatToFixed64(*(int *)((char *)steps + 32), (int)rasterState + 92);
}

/* WHAT IT DOES: Makes the colour and the steps of a triangle in one colour that is mixed by its
 *      opacity. This is the case without texture and without shading, with the depth test and
 *      with the opacity of the colour.
 * HOW: The same as StartFlatDepthTriangle, but the four bytes of the colour are kept too, and
 *      ApplyRasterOpacity works the opacity into them.
 * Entry: the steps, the raster record, and the triangle with its three corners.
 * Exit: the packed colour, the number of the shade table and the steps of the depth are set. */
/* @implements 0x006A6655 ff7 StartSeeThroughTriangle */
void StartSeeThroughTriangle(TriangleGradient *steps, SeeThroughRaster *rasterState, SeeThroughCorners *triangle)
{
    GradientSecondCorner *curSecondCorner;
    float myThirdDelta;
    SoftScreenVertex *firstCorner;
    GradientThirdCorner *thirdCorner;
    float secondDelta;

    firstCorner = triangle->firstCorner;
    curSecondCorner = triangle->secondCorner;
    thirdCorner = triangle->thirdCorner;
    SetupTriangleGradient(firstCorner, curSecondCorner, thirdCorner, steps);
    rasterState->packedColour = PackScreenColour(firstCorner->colour, GetGraphicsState());
    secondDelta = curSecondCorner->depth - firstCorner->depth;
    myThirdDelta = thirdCorner->depth - firstCorner->depth;
    steps->depthPerX = ((float (*)(int, int, int))CalcGradientPerX)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    steps->depthPerY = ((float (*)(int, int, int))CalcGradientPerY)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    FloatToFixed64(*(int *)((char *)steps + 32), (int)rasterState + 92);
    rasterState->colourWord = firstCorner->colour;
    ApplyRasterOpacity((OpacityRaster *)rasterState);
}

/* WHAT IT DOES: Makes the mean colour of a triangle. This is the case without texture, with one
 *      colour from three corners and without the depth test.
 * HOW: The bytes of each colour are added over the three corners and a table turns the sum into
 *      its third. PackScreenColour packs the result for the screen.
 * Entry: the steps, which are not used; the raster record; the triangle with its three corners.
 * Exit: the packed colour is set. */
/* @implements 0x006A672F ff7 StartMeanTriangle */
void StartMeanTriangle(int steps, MeanRaster *rasterState, MeanCorners *triangle)
{
    MeanSecondCorner *thisSecondCorner;
    MeanFirstCorner *firstCorner;
    MeanThirdCorner *thirdCorner;
    u8 meanColour[4];

    firstCorner = triangle->firstCorner;
    thisSecondCorner = triangle->secondCorner;
    thirdCorner = triangle->thirdCorner;
    meanColour[2] = (rasterState->thirdOfSum)[firstCorner->redByte + thisSecondCorner->redByte + thirdCorner->redByte];
    meanColour[1] = (rasterState->thirdOfSum)[firstCorner->greenByte + thisSecondCorner->greenByte + thirdCorner->greenByte];
    meanColour[0] = (rasterState->thirdOfSum)[firstCorner->blueByte + thisSecondCorner->blueByte + thirdCorner->blueByte];
    meanColour[3] = 255;
    rasterState->packedColour = PackScreenColour(*(int *)meanColour, GetGraphicsState());
}

/* WHAT IT DOES: Makes the mean colour and the steps of a triangle. This is the case without
 *      texture, with one colour from three corners and with the depth test.
 * HOW: The bytes of each colour are added over the three corners and a table turns the sum into
 *      its third. The differences of the depth between the corners give its change per pixel
 *      and per row; the change per pixel is kept as a fixed point number in the raster record.
 * Entry: the steps, the raster record, and the triangle with its three corners.
 * Exit: the packed colour and the steps of the depth are set. */
/* @implements 0x006A67F0 ff7 StartMeanDepthTriangle */
void StartMeanDepthTriangle(TriangleGradient *steps, MeanDepthRaster *rasterState, MeanDepthCorners *triangle)
{
    GradientSecondCorner *curSecondCorner;
    float myThirdDelta;
    MeanDepthFirstCorner *firstCorner;
    GradientThirdCorner *thirdCorner;
    float secondDelta;
    u8 meanColour[4];

    firstCorner = triangle->firstCorner;
    curSecondCorner = triangle->secondCorner;
    thirdCorner = triangle->thirdCorner;
    SetupTriangleGradient((SoftScreenVertex *)firstCorner, curSecondCorner, thirdCorner, steps);
    meanColour[2] = (rasterState->thirdOfSum)[firstCorner->redByte + curSecondCorner->redByte + thirdCorner->redByte];
    meanColour[1] = (rasterState->thirdOfSum)[firstCorner->greenByte + curSecondCorner->greenByte + thirdCorner->greenByte];
    meanColour[0] = (rasterState->thirdOfSum)[firstCorner->blueByte + curSecondCorner->blueByte + thirdCorner->blueByte];
    meanColour[3] = 255;
    rasterState->packedColour = PackScreenColour(*(int *)meanColour, GetGraphicsState());
    secondDelta = curSecondCorner->depth - firstCorner->depth;
    myThirdDelta = thirdCorner->depth - firstCorner->depth;
    steps->depthPerX = ((float (*)(int, int, int))CalcGradientPerX)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    steps->depthPerY = ((float (*)(int, int, int))CalcGradientPerY)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    FloatToFixed64(*(int *)((char *)steps + 32), (int)rasterState + 92);
}

/* WHAT IT DOES: Makes the steps of a triangle with a texture. This is the case with texture,
 *      without shading and without the depth test.
 * HOW: The differences of u and v between the corners give their change per pixel and per row;
 *      the changes per pixel are kept as fixed point numbers in the raster record. The texel
 *      that is left out is taken over from the triangle.
 * Entry: the steps, the raster record, and the triangle with its three corners.
 * Exit: the steps of the texture place are set. */
/* @implements 0x006A6931 ff7 StartTexturedTriangle */
void StartTexturedTriangle(TriangleGradient *steps, TexturedRaster *rasterState, TexturedCorners *triangle)
{
    GradientSecondCorner *curSecondCorner;
    float myThirdDelta;
    SoftScreenVertex *firstCorner;
    GradientThirdCorner *thirdCorner;
    float secondDelta;

    firstCorner = triangle->firstCorner;
    curSecondCorner = triangle->secondCorner;
    thirdCorner = triangle->thirdCorner;
    SetupTriangleGradient(firstCorner, curSecondCorner, thirdCorner, steps);
    secondDelta = curSecondCorner->textureU - firstCorner->textureU;
    myThirdDelta = thirdCorner->textureU - firstCorner->textureU;
    steps->uPerX = ((float (*)(int, int, int))CalcGradientPerX)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    steps->uPerY = ((float (*)(int, int, int))CalcGradientPerY)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    secondDelta = curSecondCorner->textureV - firstCorner->textureV;
    myThirdDelta = thirdCorner->textureV - firstCorner->textureV;
    steps->vPerX = ((float (*)(int, int, int))CalcGradientPerX)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    steps->vPerY = ((float (*)(int, int, int))CalcGradientPerY)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    FloatToFixed64(*(int *)((char *)steps + 52), (int)rasterState + 116);
    FloatToFixed64(*(int *)((char *)steps + 56), (int)rasterState + 132);
    rasterState->keyTexel = triangle->keyTexel;
}

/* WHAT IT DOES: Makes the steps of a triangle with a texture. This is the case with texture,
 *      without shading and with the depth test.
 * HOW: The differences of the depth between the corners give its change per pixel and per row;
 *      the change per pixel is kept as a fixed point number in the raster record. The same is
 *      done for u and v. The texel that is left out is taken over from the triangle.
 * Entry: the steps, the raster record, and the triangle with its three corners.
 * Exit: the steps of depth and texture place are set. */
/* @implements 0x006A6A52 ff7 StartTexturedDepthTriangle */
void StartTexturedDepthTriangle(TriangleGradient *steps, TexturedDepthRaster *rasterState, TexturedDepthCorners *triangle)
{
    GradientSecondCorner *curSecondCorner;
    float myThirdDelta;
    SoftScreenVertex *firstCorner;
    GradientThirdCorner *thirdCorner;
    float secondDelta;

    firstCorner = triangle->firstCorner;
    curSecondCorner = triangle->secondCorner;
    thirdCorner = triangle->thirdCorner;
    SetupTriangleGradient(firstCorner, curSecondCorner, thirdCorner, steps);
    secondDelta = curSecondCorner->depth - firstCorner->depth;
    myThirdDelta = thirdCorner->depth - firstCorner->depth;
    steps->depthPerX = ((float (*)(int, int, int))CalcGradientPerX)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    steps->depthPerY = ((float (*)(int, int, int))CalcGradientPerY)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    FloatToFixed64(*(int *)((char *)steps + 32), (int)rasterState + 92);
    secondDelta = curSecondCorner->textureU - firstCorner->textureU;
    myThirdDelta = thirdCorner->textureU - firstCorner->textureU;
    steps->uPerX = ((float (*)(int, int, int))CalcGradientPerX)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    steps->uPerY = ((float (*)(int, int, int))CalcGradientPerY)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    secondDelta = curSecondCorner->textureV - firstCorner->textureV;
    myThirdDelta = thirdCorner->textureV - firstCorner->textureV;
    steps->vPerX = ((float (*)(int, int, int))CalcGradientPerX)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    steps->vPerY = ((float (*)(int, int, int))CalcGradientPerY)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    FloatToFixed64(*(int *)((char *)steps + 52), (int)rasterState + 116);
    FloatToFixed64(*(int *)((char *)steps + 56), (int)rasterState + 132);
    rasterState->keyTexel = triangle->keyTexel;
}

/* WHAT IT DOES: Makes the steps of a triangle with a texture whose texels are found by a table
 *      of offsets. This is the case with texture, without shading and with the depth test.
 *      Nothing is known to use it.
 * HOW: The same as StartTexturedDepthTriangle; FillTexelOffsetRow then works out for the widest
 *      row how far each pixel lies from the first one in the texture. The one span routine that
 *      reads this table stands in a place of its list that is never chosen.
 * Entry: the steps, the raster record, and the triangle with its three corners.
 * Exit: the steps of depth and texture place and the table of offsets are set. */
/* @implements 0x006A6BDB ff7 StartOffsetRowTriangle */
void StartOffsetRowTriangle(TriangleGradient *steps, OffsetRowRaster *rasterState, OffsetRowCorners *triangle)
{
    GradientSecondCorner *curSecondCorner;
    float myThirdDelta;
    SoftScreenVertex *firstCorner;
    GradientThirdCorner *thirdCorner;
    float secondDelta;

    firstCorner = triangle->firstCorner;
    curSecondCorner = triangle->secondCorner;
    thirdCorner = triangle->thirdCorner;
    SetupTriangleGradient(firstCorner, curSecondCorner, thirdCorner, steps);
    secondDelta = curSecondCorner->depth - firstCorner->depth;
    myThirdDelta = thirdCorner->depth - firstCorner->depth;
    steps->depthPerX = ((float (*)(int, int, int))CalcGradientPerX)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    steps->depthPerY = ((float (*)(int, int, int))CalcGradientPerY)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    FloatToFixed64(*(int *)((char *)steps + 32), (int)rasterState + 92);
    secondDelta = curSecondCorner->textureU - firstCorner->textureU;
    myThirdDelta = thirdCorner->textureU - firstCorner->textureU;
    steps->uPerX = ((float (*)(int, int, int))CalcGradientPerX)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    steps->uPerY = ((float (*)(int, int, int))CalcGradientPerY)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    secondDelta = curSecondCorner->textureV - firstCorner->textureV;
    myThirdDelta = thirdCorner->textureV - firstCorner->textureV;
    steps->vPerX = ((float (*)(int, int, int))CalcGradientPerX)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    steps->vPerY = ((float (*)(int, int, int))CalcGradientPerY)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    FloatToFixed64(*(int *)((char *)steps + 52), (int)rasterState + 116);
    FloatToFixed64(*(int *)((char *)steps + 56), (int)rasterState + 132);
    FillTexelOffsetRow(triangle->widestRow, rasterState->texelOffsets, (int)rasterState);
    rasterState->keyTexel = triangle->keyTexel;
}

/* WHAT IT DOES: Makes the steps of a triangle whose colour runs between the corners. This is
 *      the case without texture, with smooth shading and without the depth test.
 * HOW: The differences of red, green and blue between the corners give their change per pixel
 *      and per row; the changes per pixel are kept as fixed point numbers in the raster record.
 * Entry: the steps, the raster record, and the triangle with its three corners.
 * Exit: the steps of the colour are set. */
/* @implements 0x006A6D84 ff7 StartSmoothTriangle */
void StartSmoothTriangle(TriangleGradient *steps, int rasterState, SmoothCorners *triangle)
{
    GradientSecondCorner *curSecondCorner;
    float myThirdDelta;
    SoftScreenVertex *firstCorner;
    GradientThirdCorner *thirdCorner;
    float secondDelta;

    firstCorner = triangle->firstCorner;
    curSecondCorner = triangle->secondCorner;
    thirdCorner = triangle->thirdCorner;
    SetupTriangleGradient(firstCorner, curSecondCorner, thirdCorner, steps);
    secondDelta = curSecondCorner->red - firstCorner->red;
    myThirdDelta = thirdCorner->red - firstCorner->red;
    steps->redPerX = ((float (*)(int, int, int))CalcGradientPerX)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    steps->redPerY = ((float (*)(int, int, int))CalcGradientPerY)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    secondDelta = curSecondCorner->green - firstCorner->green;
    myThirdDelta = thirdCorner->green - firstCorner->green;
    steps->greenPerX = ((float (*)(int, int, int))CalcGradientPerX)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    steps->greenPerY = ((float (*)(int, int, int))CalcGradientPerY)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    secondDelta = curSecondCorner->blue - firstCorner->blue;
    myThirdDelta = thirdCorner->blue - firstCorner->blue;
    steps->bluePerX = ((float (*)(int, int, int))CalcGradientPerX)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    steps->bluePerY = ((float (*)(int, int, int))CalcGradientPerY)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    FloatToFixed64(*(int *)((char *)steps + 40), rasterState + 148);
    FloatToFixed64(*(int *)((char *)steps + 44), rasterState + 164);
    FloatToFixed64(*(int *)((char *)steps + 48), rasterState + 180);
}

/* WHAT IT DOES: Makes the steps of a triangle whose colour runs between the corners. This is
 *      the case without texture, with smooth shading and with the depth test.
 * HOW: The differences of the depth between the corners give its change per pixel and per row;
 *      the change per pixel is kept as a fixed point number in the raster record. The
 *      differences of red, green and blue between the corners give their change per pixel and
 *      per row; the changes per pixel are kept as fixed point numbers in the raster record.
 * Entry: the steps, the raster record, and the triangle with its three corners.
 * Exit: the steps of depth and colour are set. */
/* @implements 0x006A6F01 ff7 StartSmoothDepthTriangle */
void StartSmoothDepthTriangle(TriangleGradient *steps, int rasterState, SmoothDepthCorners *triangle)
{
    GradientSecondCorner *curSecondCorner;
    float myThirdDelta;
    SoftScreenVertex *firstCorner;
    GradientThirdCorner *thirdCorner;
    float secondDelta;

    firstCorner = triangle->firstCorner;
    curSecondCorner = triangle->secondCorner;
    thirdCorner = triangle->thirdCorner;
    SetupTriangleGradient(firstCorner, curSecondCorner, thirdCorner, steps);
    secondDelta = curSecondCorner->depth - firstCorner->depth;
    myThirdDelta = thirdCorner->depth - firstCorner->depth;
    steps->depthPerX = ((float (*)(int, int, int))CalcGradientPerX)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    steps->depthPerY = ((float (*)(int, int, int))CalcGradientPerY)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    FloatToFixed64(*(int *)((char *)steps + 32), rasterState + 92);
    secondDelta = curSecondCorner->red - firstCorner->red;
    myThirdDelta = thirdCorner->red - firstCorner->red;
    steps->redPerX = ((float (*)(int, int, int))CalcGradientPerX)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    steps->redPerY = ((float (*)(int, int, int))CalcGradientPerY)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    secondDelta = curSecondCorner->green - firstCorner->green;
    myThirdDelta = thirdCorner->green - firstCorner->green;
    steps->greenPerX = ((float (*)(int, int, int))CalcGradientPerX)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    steps->greenPerY = ((float (*)(int, int, int))CalcGradientPerY)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    secondDelta = curSecondCorner->blue - firstCorner->blue;
    myThirdDelta = thirdCorner->blue - firstCorner->blue;
    steps->bluePerX = ((float (*)(int, int, int))CalcGradientPerX)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    steps->bluePerY = ((float (*)(int, int, int))CalcGradientPerY)(*(int *)&secondDelta, *(int *)&myThirdDelta, (int)steps);
    FloatToFixed64(*(int *)((char *)steps + 40), rasterState + 148);
    FloatToFixed64(*(int *)((char *)steps + 44), rasterState + 164);
    FloatToFixed64(*(int *)((char *)steps + 48), rasterState + 180);
}

/* WHAT IT DOES: Sets up the rows of a triangle from its top corner. This is the case without
 *      texture, with one colour and without the depth test.
 * HOW: The edge that ends first, the left or the right one, gives the number of rows. Both
 *      edges then start at the x of their first corner with their own step from row to row.
 * Entry: the raster record, the triangle.
 * Exit: returns 0 when both sides have one edge of the same height, 1 when a second left edge
 *        follows, 2 when a second right edge follows. The raster record is ready for the rows. */
/* @implements 0x006A70E6 ff7 StartUpperFlatPart */
int StartUpperFlatPart(UpperFlatRaster *rasterState, int *triangle)
{
    UpperFlatLeftEdge *leftEdge;
    UpperFlatRightEdge *theRightEdge;
    int whatNext;
    UpperFlatCorner *topVertex;

    leftEdge = (UpperFlatLeftEdge *)((int)triangle + 20);
    theRightEdge = (UpperFlatRightEdge *)((int)triangle + 92);
    if (leftEdge->rowTotal == theRightEdge->rowTotal) {
        rasterState->rowsLeft = leftEdge->rowTotal;
        whatNext = 0;
    } else if (leftEdge->rowTotal > theRightEdge->rowTotal) {
        rasterState->rowsLeft = theRightEdge->rowTotal;
        whatNext = 2;
    } else {
        rasterState->rowsLeft = leftEdge->rowTotal;
        whatNext = 1;
    }
    topVertex = (UpperFlatCorner *)triangle[leftEdge->topCorner];
    rasterState->firstRow = topVertex->pixelY;
    rasterState->leftXFraction = 0;
    rasterState->leftX = topVertex->pixelX;
    rasterState->leftXStepFraction = leftEdge->stepFraction;
    rasterState->leftXStep = leftEdge->stepWhole;
    topVertex = (UpperFlatCorner *)triangle[theRightEdge->topCorner];
    rasterState->rightXFraction = 0;
    rasterState->rightX = topVertex->pixelX;
    rasterState->rightXStepFraction = theRightEdge->stepFraction;
    rasterState->rightXStep = theRightEdge->stepWhole;
    return whatNext;
}

/* WHAT IT DOES: Sets up the second part of a triangle, from its middle corner down. This is the
 *      case without texture, with one colour and without the depth test.
 * HOW: The part starts at the middle corner. A new left edge takes over its x and its step; a
 *      new right edge does the same on its side.
 * Entry: 1 for a new left edge and 2 for a new right one; the raster record; the triangle.
 * Exit: the raster record is ready for the rest of the rows. */
/* @implements 0x006A71E2 ff7 StartLowerFlatPart */
void StartLowerFlatPart(int newSide, LowerFlatRaster *rasterState, int *triangle)
{
    LowerFlatRightEdge *rightEdge;
    LowerFlatLeftEdge *leftEdge;
    LowerFlatCorner *startVertex;

    if (newSide == 1) {
        leftEdge = (LowerFlatLeftEdge *)((int)triangle + 56);
        rasterState->rowsLeft = leftEdge->rowTotal;
        startVertex = (LowerFlatCorner *)triangle[leftEdge->topCorner];
        rasterState->firstRow = startVertex->pixelY;
        rasterState->leftXFraction = 0;
        rasterState->leftX = startVertex->pixelX;
        rasterState->leftXStepFraction = leftEdge->stepFraction;
        rasterState->leftXStep = leftEdge->stepWhole;
    } else {
        rightEdge = (LowerFlatRightEdge *)((int)triangle + 128);
        rasterState->rowsLeft = rightEdge->rowTotal;
        startVertex = (LowerFlatCorner *)triangle[rightEdge->topCorner];
        rasterState->firstRow = startVertex->pixelY;
        rasterState->rightXFraction = 0;
        rasterState->rightX = startVertex->pixelX;
        rasterState->rightXStepFraction = rightEdge->stepFraction;
        rasterState->rightXStep = rightEdge->stepWhole;
    }
}

/* WHAT IT DOES: Sets up the rows of a triangle from its top corner. This is the case without
 *      texture, with smooth shading and without the depth test.
 * HOW: The edge that ends first, the left or the right one, gives the number of rows. Both
 *      edges then start at the x of their first corner. Red, green and blue start at the corner
 *      of the left edge.
 * Entry: the raster record, the triangle and the steps.
 * Exit: returns 0 when both sides have one edge of the same height, 1 when a second left edge
 *        follows, 2 when a second right edge follows. The raster record is ready for the rows. */
/* @implements 0x006A72B0 ff7 StartUpperSmoothPart */
int StartUpperSmoothPart(UpperSmoothRaster *rasterState, int *triangle, TriangleGradient *steps)
{
    UpperSmoothLeftEdge *leftEdge;
    UpperSmoothRightEdge *theRightEdge;
    int whatNext;
    UpperSmoothCorner *topVertex;

    leftEdge = (UpperSmoothLeftEdge *)((int)triangle + 20);
    theRightEdge = (UpperSmoothRightEdge *)((int)triangle + 92);
    if (leftEdge->rowTotal == theRightEdge->rowTotal) {
        rasterState->rowsLeft = leftEdge->rowTotal;
        whatNext = 0;
    } else if (leftEdge->rowTotal > theRightEdge->rowTotal) {
        rasterState->rowsLeft = theRightEdge->rowTotal;
        whatNext = 2;
    } else {
        rasterState->rowsLeft = leftEdge->rowTotal;
        whatNext = 1;
    }
    topVertex = (UpperSmoothCorner *)triangle[leftEdge->topCorner];
    ((int (*)(int, int, int, int))StartLeftEdgeRed)(leftEdge->slope, topVertex->red, (int)steps, (int)rasterState);
    ((int (*)(int, int, int, int))StartLeftEdgeGreen)(leftEdge->slope, topVertex->green, (int)steps, (int)rasterState);
    ((int (*)(int, int, int, int))StartLeftEdgeBlue)(leftEdge->slope, topVertex->blue, (int)steps, (int)rasterState);
    rasterState->firstRow = topVertex->pixelY;
    rasterState->leftXFraction = 0;
    rasterState->leftX = topVertex->pixelX;
    rasterState->leftXStepFraction = leftEdge->stepFraction;
    rasterState->leftXStep = leftEdge->stepWhole;
    topVertex = (UpperSmoothCorner *)triangle[theRightEdge->topCorner];
    rasterState->rightXFraction = 0;
    rasterState->rightX = topVertex->pixelX;
    rasterState->rightXStepFraction = theRightEdge->stepFraction;
    rasterState->rightXStep = theRightEdge->stepWhole;
    return whatNext;
}

/* WHAT IT DOES: Sets up the second part of a triangle, from its middle corner down. This is the
 *      case without texture, with smooth shading and without the depth test.
 * HOW: The part starts at the middle corner. A new left edge takes over its x and its step; a
 *      new right edge does the same on its side. On the left red, green and blue start again
 *      there, and the depth too, although this case does not compare it.
 * Entry: 1 for a new left edge and 2 for a new right one; the raster record; the triangle and
 *        the steps.
 * Exit: the raster record is ready for the rest of the rows. */
/* @implements 0x006A7406 ff7 StartLowerSmoothPart */
void StartLowerSmoothPart(int newSide, RasterTriangle *rasterState, int *triangle, TriangleGradient *steps)
{
    LowerSmoothRightEdge *rightEdge;
    LowerSmoothLeftEdge *leftEdge;
    LowerSmoothCorner *startVertex;

    if (newSide == 1) {
        leftEdge = (LowerSmoothLeftEdge *)((int)triangle + 56);
        rasterState->rowsLeft = leftEdge->rowTotal;
        startVertex = (LowerSmoothCorner *)triangle[leftEdge->topCorner];
        rasterState->firstRow = startVertex->pixelY;
        rasterState->leftXFraction = 0;
        rasterState->leftX = startVertex->pixelX;
        rasterState->leftXStepFraction = leftEdge->stepFraction;
        rasterState->leftXStep = leftEdge->stepWhole;
        ((int (*)(int, int, int, int))StartLeftEdgeDepth)(leftEdge->slope, startVertex->depth, (int)steps, (int)rasterState);
        ((int (*)(int, int, int, int))StartLeftEdgeRed)(leftEdge->slope, startVertex->red, (int)steps, (int)rasterState);
        ((int (*)(int, int, int, int))StartLeftEdgeGreen)(leftEdge->slope, startVertex->green, (int)steps, (int)rasterState);
        ((int (*)(int, int, int, int))StartLeftEdgeBlue)(leftEdge->slope, startVertex->blue, (int)steps, (int)rasterState);
    } else {
        rightEdge = (LowerSmoothRightEdge *)((int)triangle + 128);
        rasterState->rowsLeft = rightEdge->rowTotal;
        startVertex = (LowerSmoothCorner *)triangle[rightEdge->topCorner];
        rasterState->firstRow = startVertex->pixelY;
        rasterState->rightXFraction = 0;
        rasterState->rightX = startVertex->pixelX;
        rasterState->rightXStepFraction = rightEdge->stepFraction;
        rasterState->rightXStep = rightEdge->stepWhole;
    }
}

/* WHAT IT DOES: Sets up the rows of a triangle from its top corner. This is the case with
 *      texture and without the depth test.
 * HOW: The edge that ends first, the left or the right one, gives the number of rows. Both
 *      edges then start at the x of their first corner. The texture place starts at the corner
 *      of the left edge.
 * Entry: the raster record, the triangle and the steps.
 * Exit: returns 0 when both sides have one edge of the same height, 1 when a second left edge
 *        follows, 2 when a second right edge follows. The raster record is ready for the rows. */
/* @implements 0x006A7550 ff7 StartUpperTexturedPart */
int StartUpperTexturedPart(UpperTexturedRaster *rasterState, int *triangle, TriangleGradient *steps)
{
    UpperTexturedLeftEdge *leftEdge;
    UpperTexturedRightEdge *theRightEdge;
    int whatNext;
    UpperTexturedCorner *topVertex;

    leftEdge = (UpperTexturedLeftEdge *)((int)triangle + 20);
    theRightEdge = (UpperTexturedRightEdge *)((int)triangle + 92);
    if (leftEdge->rowTotal == theRightEdge->rowTotal) {
        rasterState->rowsLeft = leftEdge->rowTotal;
        whatNext = 0;
    } else if (leftEdge->rowTotal > theRightEdge->rowTotal) {
        rasterState->rowsLeft = theRightEdge->rowTotal;
        whatNext = 2;
    } else {
        rasterState->rowsLeft = leftEdge->rowTotal;
        whatNext = 1;
    }
    topVertex = (UpperTexturedCorner *)triangle[leftEdge->topCorner];
    ((int (*)(int, int, int, int))StartLeftEdgeU)(leftEdge->slope, topVertex->textureU, (int)steps, (int)rasterState);
    ((int (*)(int, int, int, int))StartLeftEdgeV)(leftEdge->slope, topVertex->textureV, (int)steps, (int)rasterState);
    rasterState->firstRow = topVertex->pixelY;
    rasterState->leftXFraction = 0;
    rasterState->leftX = topVertex->pixelX;
    rasterState->leftXStepFraction = leftEdge->stepFraction;
    rasterState->leftXStep = leftEdge->stepWhole;
    topVertex = (UpperTexturedCorner *)triangle[theRightEdge->topCorner];
    rasterState->rightXFraction = 0;
    rasterState->rightX = topVertex->pixelX;
    rasterState->rightXStepFraction = theRightEdge->stepFraction;
    rasterState->rightXStep = theRightEdge->stepWhole;
    return whatNext;
}

/* WHAT IT DOES: Sets up the second part of a triangle, from its middle corner down. This is the
 *      case with texture and without the depth test.
 * HOW: The part starts at the middle corner. A new left edge takes over its x and its step; a
 *      new right edge does the same on its side. On the left the texture place starts again
 *      there.
 * Entry: 1 for a new left edge and 2 for a new right one; the raster record; the triangle and
 *        the steps.
 * Exit: the raster record is ready for the rest of the rows. */
/* @implements 0x006A7688 ff7 StartLowerTexturedPart */
void StartLowerTexturedPart(int newSide, LowerTexturedRaster *rasterState, int *triangle, TriangleGradient *steps)
{
    LowerTexturedRightEdge *rightEdge;
    LowerTexturedLeftEdge *leftEdge;
    LowerTexturedCorner *startVertex;

    if (newSide == 1) {
        leftEdge = (LowerTexturedLeftEdge *)((int)triangle + 56);
        rasterState->rowsLeft = leftEdge->rowTotal;
        startVertex = (LowerTexturedCorner *)triangle[leftEdge->topCorner];
        rasterState->firstRow = startVertex->pixelY;
        rasterState->leftXFraction = 0;
        rasterState->leftX = startVertex->pixelX;
        rasterState->leftXStepFraction = leftEdge->stepFraction;
        rasterState->leftXStep = leftEdge->stepWhole;
        ((int (*)(int, int, int, int))StartLeftEdgeU)(leftEdge->slope, startVertex->textureU, (int)steps, (int)rasterState);
        ((int (*)(int, int, int, int))StartLeftEdgeV)(leftEdge->slope, startVertex->textureV, (int)steps, (int)rasterState);
    } else {
        rightEdge = (LowerTexturedRightEdge *)((int)triangle + 128);
        rasterState->rowsLeft = rightEdge->rowTotal;
        startVertex = (LowerTexturedCorner *)triangle[rightEdge->topCorner];
        rasterState->firstRow = startVertex->pixelY;
        rasterState->rightXFraction = 0;
        rasterState->rightX = startVertex->pixelX;
        rasterState->rightXStepFraction = rightEdge->stepFraction;
        rasterState->rightXStep = rightEdge->stepWhole;
    }
}

/* WHAT IT DOES: Sets up the rows of a triangle from its top corner. This is the case without
 *      texture, with one colour and with the depth test.
 * HOW: The edge that ends first, the left or the right one, gives the number of rows. Both
 *      edges then start at the x of their first corner. The depth starts at the corner of the
 *      left edge.
 * Entry: the raster record, the triangle and the steps.
 * Exit: returns 0 when both sides have one edge of the same height, 1 when a second left edge
 *        follows, 2 when a second right edge follows. The raster record is ready for the rows. */
/* @implements 0x006A7796 ff7 StartUpperFlatDepthPart */
int StartUpperFlatDepthPart(RasterTriangle *rasterState, int *triangle, TriangleGradient *steps)
{
    UpperFlatDepthLeftEdge *leftEdge;
    UpperFlatDepthRightEdge *theRightEdge;
    int whatNext;
    UpperFlatDepthCorner *topVertex;

    leftEdge = (UpperFlatDepthLeftEdge *)((int)triangle + 20);
    theRightEdge = (UpperFlatDepthRightEdge *)((int)triangle + 92);
    if (leftEdge->rowTotal == theRightEdge->rowTotal) {
        rasterState->rowsLeft = leftEdge->rowTotal;
        whatNext = 0;
    } else if (leftEdge->rowTotal > theRightEdge->rowTotal) {
        rasterState->rowsLeft = theRightEdge->rowTotal;
        whatNext = 2;
    } else {
        rasterState->rowsLeft = leftEdge->rowTotal;
        whatNext = 1;
    }
    topVertex = (UpperFlatDepthCorner *)triangle[leftEdge->topCorner];
    ((int (*)(int, int, int, int))StartLeftEdgeDepth)(leftEdge->slope, topVertex->depth, (int)steps, (int)rasterState);
    rasterState->firstRow = topVertex->pixelY;
    rasterState->leftXFraction = 0;
    rasterState->leftX = topVertex->pixelX;
    rasterState->leftXStepFraction = leftEdge->stepFraction;
    rasterState->leftXStep = leftEdge->stepWhole;
    topVertex = (UpperFlatDepthCorner *)triangle[theRightEdge->topCorner];
    rasterState->rightXFraction = 0;
    rasterState->rightX = topVertex->pixelX;
    rasterState->rightXStepFraction = theRightEdge->stepFraction;
    rasterState->rightXStep = theRightEdge->stepWhole;
    return whatNext;
}

/* WHAT IT DOES: Sets up the second part of a triangle, from its middle corner down. This is the
 *      case without texture, with one colour and with the depth test.
 * HOW: The part starts at the middle corner. A new left edge takes over its x and its step; a
 *      new right edge does the same on its side. On the left the depth starts again there.
 * Entry: 1 for a new left edge and 2 for a new right one; the raster record; the triangle and
 *        the steps.
 * Exit: the raster record is ready for the rest of the rows. */
/* @implements 0x006A78B0 ff7 StartLowerFlatDepthPart */
void StartLowerFlatDepthPart(int newSide, RasterTriangle *rasterState, int *triangle, TriangleGradient *steps)
{
    LowerFlatDepthRightEdge *rightEdge;
    LowerFlatDepthLeftEdge *leftEdge;
    LowerFlatDepthCorner *startVertex;

    if (newSide == 1) {
        leftEdge = (LowerFlatDepthLeftEdge *)((int)triangle + 56);
        rasterState->rowsLeft = leftEdge->rowTotal;
        startVertex = (LowerFlatDepthCorner *)triangle[leftEdge->topCorner];
        rasterState->firstRow = startVertex->pixelY;
        rasterState->leftXFraction = 0;
        rasterState->leftX = startVertex->pixelX;
        rasterState->leftXStepFraction = leftEdge->stepFraction;
        rasterState->leftXStep = leftEdge->stepWhole;
        ((int (*)(int, int, int, int))StartLeftEdgeDepth)(leftEdge->slope, startVertex->depth, (int)steps, (int)rasterState);
    } else {
        rightEdge = (LowerFlatDepthRightEdge *)((int)triangle + 128);
        rasterState->rowsLeft = rightEdge->rowTotal;
        startVertex = (LowerFlatDepthCorner *)triangle[rightEdge->topCorner];
        rasterState->firstRow = startVertex->pixelY;
        rasterState->rightXFraction = 0;
        rasterState->rightX = startVertex->pixelX;
        rasterState->rightXStepFraction = rightEdge->stepFraction;
        rasterState->rightXStep = rightEdge->stepWhole;
    }
}

/* WHAT IT DOES: Sets up the rows of a triangle from its top corner. This is the case without
 *      texture, with smooth shading and with the depth test.
 * HOW: The edge that ends first, the left or the right one, gives the number of rows. Both
 *      edges then start at the x of their first corner. Depth, red, green and blue start at the
 *      corner of the left edge.
 * Entry: the raster record, the triangle and the steps.
 * Exit: returns 0 when both sides have one edge of the same height, 1 when a second left edge
 *        follows, 2 when a second right edge follows. The raster record is ready for the rows. */
/* @implements 0x006A799C ff7 StartUpperSmoothDepthPart */
int StartUpperSmoothDepthPart(RasterTriangle *rasterState, int *triangle, TriangleGradient *steps)
{
    UpperSmoothDepthLeftEdge *leftEdge;
    UpperSmoothDepthRightEdge *theRightEdge;
    int whatNext;
    UpperSmoothDepthCorner *topVertex;

    leftEdge = (UpperSmoothDepthLeftEdge *)((int)triangle + 20);
    theRightEdge = (UpperSmoothDepthRightEdge *)((int)triangle + 92);
    if (leftEdge->rowTotal == theRightEdge->rowTotal) {
        rasterState->rowsLeft = leftEdge->rowTotal;
        whatNext = 0;
    } else if (leftEdge->rowTotal > theRightEdge->rowTotal) {
        rasterState->rowsLeft = theRightEdge->rowTotal;
        whatNext = 2;
    } else {
        rasterState->rowsLeft = leftEdge->rowTotal;
        whatNext = 1;
    }
    topVertex = (UpperSmoothDepthCorner *)triangle[leftEdge->topCorner];
    ((int (*)(int, int, int, int))StartLeftEdgeDepth)(leftEdge->slope, topVertex->depth, (int)steps, (int)rasterState);
    ((int (*)(int, int, int, int))StartLeftEdgeRed)(leftEdge->slope, topVertex->red, (int)steps, (int)rasterState);
    ((int (*)(int, int, int, int))StartLeftEdgeGreen)(leftEdge->slope, topVertex->green, (int)steps, (int)rasterState);
    ((int (*)(int, int, int, int))StartLeftEdgeBlue)(leftEdge->slope, topVertex->blue, (int)steps, (int)rasterState);
    rasterState->firstRow = topVertex->pixelY;
    rasterState->leftXFraction = 0;
    rasterState->leftX = topVertex->pixelX;
    rasterState->leftXStepFraction = leftEdge->stepFraction;
    rasterState->leftXStep = leftEdge->stepWhole;
    topVertex = (UpperSmoothDepthCorner *)triangle[theRightEdge->topCorner];
    rasterState->rightXFraction = 0;
    rasterState->rightX = topVertex->pixelX;
    rasterState->rightXStepFraction = theRightEdge->stepFraction;
    rasterState->rightXStep = theRightEdge->stepWhole;
    return whatNext;
}

/* WHAT IT DOES: Sets up the second part of a triangle, from its middle corner down. This is the
 *      case without texture, with smooth shading and with the depth test.
 * HOW: The part starts at the middle corner. A new left edge takes over its x and its step; a
 *      new right edge does the same on its side. On the left depth, red, green and blue start
 *      again there.
 * Entry: 1 for a new left edge and 2 for a new right one; the raster record; the triangle and
 *        the steps.
 * Exit: the raster record is ready for the rest of the rows. */
/* @implements 0x006A7B10 ff7 StartLowerSmoothDepthPart */
void StartLowerSmoothDepthPart(int newSide, RasterTriangle *rasterState, int *triangle, TriangleGradient *steps)
{
    LowerSmoothDepthRightEdge *rightEdge;
    LowerSmoothDepthLeftEdge *leftEdge;
    LowerSmoothDepthCorner *startVertex;

    if (newSide == 1) {
        leftEdge = (LowerSmoothDepthLeftEdge *)((int)triangle + 56);
        rasterState->rowsLeft = leftEdge->rowTotal;
        startVertex = (LowerSmoothDepthCorner *)triangle[leftEdge->topCorner];
        rasterState->firstRow = startVertex->pixelY;
        rasterState->leftXFraction = 0;
        rasterState->leftX = startVertex->pixelX;
        rasterState->leftXStepFraction = leftEdge->stepFraction;
        rasterState->leftXStep = leftEdge->stepWhole;
        ((int (*)(int, int, int, int))StartLeftEdgeDepth)(leftEdge->slope, startVertex->depth, (int)steps, (int)rasterState);
        ((int (*)(int, int, int, int))StartLeftEdgeRed)(leftEdge->slope, startVertex->red, (int)steps, (int)rasterState);
        ((int (*)(int, int, int, int))StartLeftEdgeGreen)(leftEdge->slope, startVertex->green, (int)steps, (int)rasterState);
        ((int (*)(int, int, int, int))StartLeftEdgeBlue)(leftEdge->slope, startVertex->blue, (int)steps, (int)rasterState);
    } else {
        rightEdge = (LowerSmoothDepthRightEdge *)((int)triangle + 128);
        rasterState->rowsLeft = rightEdge->rowTotal;
        startVertex = (LowerSmoothDepthCorner *)triangle[rightEdge->topCorner];
        rasterState->firstRow = startVertex->pixelY;
        rasterState->rightXFraction = 0;
        rasterState->rightX = startVertex->pixelX;
        rasterState->rightXStepFraction = rightEdge->stepFraction;
        rasterState->rightXStep = rightEdge->stepWhole;
    }
}

/* WHAT IT DOES: Sets up the rows of a triangle from its top corner. This is the case with
 *      texture and with the depth test.
 * HOW: The edge that ends first, the left or the right one, gives the number of rows. Both
 *      edges then start at the x of their first corner. Depth and texture place start at the
 *      corner of the left edge.
 * Entry: the raster record, the triangle and the steps.
 * Exit: returns 0 when both sides have one edge of the same height, 1 when a second left edge
 *        follows, 2 when a second right edge follows. The raster record is ready for the rows. */
/* @implements 0x006A7C5A ff7 StartUpperTexturedDepthPart */
int StartUpperTexturedDepthPart(RasterTriangle *rasterState, int *triangle, TriangleGradient *steps)
{
    UpperTexturedDepthLeftEdge *leftEdge;
    UpperTexturedDepthRightEdge *theRightEdge;
    int whatNext;
    UpperTexturedDepthCorner *topVertex;

    leftEdge = (UpperTexturedDepthLeftEdge *)((int)triangle + 20);
    theRightEdge = (UpperTexturedDepthRightEdge *)((int)triangle + 92);
    if (leftEdge->rowTotal == theRightEdge->rowTotal) {
        rasterState->rowsLeft = leftEdge->rowTotal;
        whatNext = 0;
    } else if (leftEdge->rowTotal > theRightEdge->rowTotal) {
        rasterState->rowsLeft = theRightEdge->rowTotal;
        whatNext = 2;
    } else {
        rasterState->rowsLeft = leftEdge->rowTotal;
        whatNext = 1;
    }
    topVertex = (UpperTexturedDepthCorner *)triangle[leftEdge->topCorner];
    ((int (*)(int, int, int, int))StartLeftEdgeDepth)(leftEdge->slope, topVertex->depth, (int)steps, (int)rasterState);
    ((int (*)(int, int, int, int))StartLeftEdgeU)(leftEdge->slope, topVertex->textureU, (int)steps, (int)rasterState);
    ((int (*)(int, int, int, int))StartLeftEdgeV)(leftEdge->slope, topVertex->textureV, (int)steps, (int)rasterState);
    rasterState->firstRow = topVertex->pixelY;
    rasterState->leftXFraction = 0;
    rasterState->leftX = topVertex->pixelX;
    rasterState->leftXStepFraction = leftEdge->stepFraction;
    rasterState->leftXStep = leftEdge->stepWhole;
    topVertex = (UpperTexturedDepthCorner *)triangle[theRightEdge->topCorner];
    rasterState->rightXFraction = 0;
    rasterState->rightX = topVertex->pixelX;
    rasterState->rightXStepFraction = theRightEdge->stepFraction;
    rasterState->rightXStep = theRightEdge->stepWhole;
    return whatNext;
}

/* WHAT IT DOES: Sets up the second part of a triangle, from its middle corner down. This is the
 *      case with texture and with the depth test.
 * HOW: The part starts at the middle corner. A new left edge takes over its x and its step; a
 *      new right edge does the same on its side. On the left depth and texture place start
 *      again there.
 * Entry: 1 for a new left edge and 2 for a new right one; the raster record; the triangle and
 *        the steps.
 * Exit: the raster record is ready for the rest of the rows. */
/* @implements 0x006A7DB0 ff7 StartLowerTexturedDepthPart */
void StartLowerTexturedDepthPart(int newSide, RasterTriangle *rasterState, int *triangle, TriangleGradient *steps)
{
    LowerTexturedDepthRightEdge *rightEdge;
    LowerTexturedDepthLeftEdge *leftEdge;
    LowerTexturedDepthCorner *startVertex;

    if (newSide == 1) {
        leftEdge = (LowerTexturedDepthLeftEdge *)((int)triangle + 56);
        rasterState->rowsLeft = leftEdge->rowTotal;
        startVertex = (LowerTexturedDepthCorner *)triangle[leftEdge->topCorner];
        rasterState->firstRow = startVertex->pixelY;
        rasterState->leftXFraction = 0;
        rasterState->leftX = startVertex->pixelX;
        rasterState->leftXStepFraction = leftEdge->stepFraction;
        rasterState->leftXStep = leftEdge->stepWhole;
        ((int (*)(int, int, int, int))StartLeftEdgeDepth)(leftEdge->slope, startVertex->depth, (int)steps, (int)rasterState);
        ((int (*)(int, int, int, int))StartLeftEdgeU)(leftEdge->slope, startVertex->textureU, (int)steps, (int)rasterState);
        ((int (*)(int, int, int, int))StartLeftEdgeV)(leftEdge->slope, startVertex->textureV, (int)steps, (int)rasterState);
    } else {
        rightEdge = (LowerTexturedDepthRightEdge *)((int)triangle + 128);
        rasterState->rowsLeft = rightEdge->rowTotal;
        startVertex = (LowerTexturedDepthCorner *)triangle[rightEdge->topCorner];
        rasterState->firstRow = startVertex->pixelY;
        rasterState->rightXFraction = 0;
        rasterState->rightX = startVertex->pixelX;
        rasterState->rightXStepFraction = rightEdge->stepFraction;
        rasterState->rightXStep = rightEdge->stepWhole;
    }
}

/* WHAT IT DOES: Hands a texture without a palette to the raster record.
 * HOW: The width of the image becomes a shift, width and height less 1 become masks, so that
 *      the texture repeats; both have to be powers of two. The texels are the converted ones
 *      when the image has them.
 * Entry: the texture and the raster record.
 * Exit: the raster record has the texture. */
/* @implements 0x006A7EDC ff7 SetRasterTexture */
void SetRasterTexture(SoftwareTexture *texture, SoftwareRasterState *rasterState)
{
    GraphicsPools *image;

    image = texture->image;
    rasterState->texelRowShift = GetLowestSetBit(image->imageWidth);
    rasterState->texelUMask = image->imageWidth - 1;
    rasterState->texelVMask = image->imageHeight - 1;
    if (image->convertedPixels) {
        rasterState->texels = image->convertedPixels;
    } else {
        rasterState->texels = image->imagePixels;
    }
}

/* WHAT IT DOES: Hands a texture with a palette to the raster record.
 * HOW: The width of the image becomes a shift, width and height less 1 become masks, so that
 *      the texture repeats; both have to be powers of two. The packed colours and those at half
 *      light start at the palette in use; a number below 0 counts as 0.
 * Entry: the texture and the raster record.
 * Exit: the raster record has the texture and the palette. */
/* @implements 0x006A7F5E ff7 SetRasterPaletteTexture */
void SetRasterPaletteTexture(SoftwareTexture *texture, SoftwareRasterState *rasterState)
{
    int thisPaletteNumber;
    GraphicsPools *image;
    SoftwareTexturePalette *myPalette;
    int firstColour;

    myPalette = texture->palette;
    image = texture->image;
    rasterState->texelRowShift = GetLowestSetBit(image->imageWidth);
    rasterState->texelUMask = image->imageWidth - 1;
    rasterState->texelVMask = image->imageHeight - 1;
    rasterState->texels = image->imagePixels;
    thisPaletteNumber = (int)texture->paletteNumber;
    if (thisPaletteNumber < 0) {
        thisPaletteNumber = 0;
    }
    firstColour = thisPaletteNumber * *(int *)((char *)myPalette + 16);
    rasterState->paletteColours = (int)myPalette->packedColours + firstColour * 4;
    rasterState->halfPaletteColours = (int)myPalette->halfColours + firstColour * 4;
}
