#include "game.h"

/* WHAT IT DOES: Works out the depth of a corner that the clipping has made.
 * HOW: The depth of the first corner plus the way in x and in y times the steps.
 * Entry: the way from the first corner in x and in y, the steps of the triangle, its first
 *        corner, the new corner, and the vertex data, which are not used.
 * Exit: the corner has its depth. */
/* @implements 0x006AD9B0 ff7 WorkOutCornerDepth */
void WorkOutCornerDepth(float deltaX, float deltaY, ClipCornerSteps *steps, ClipReferenceCorner *firstCorner, NewClipCorner *newCorner, int vertexData)
{
    newCorner->depth = deltaX * steps->depthPerX + firstCorner->depth + deltaY * steps->depthPerY;
}

/* WHAT IT DOES: Works out the texture place of a corner that the clipping has made.
 * HOW: u and v of the first corner plus the way in x and in y times the steps.
 * Entry: the way from the first corner in x and in y, the steps of the triangle, its first
 *        corner, the new corner, and the vertex data, which are not used.
 * Exit: the corner has its texture place. */
/* @implements 0x006AD9D5 ff7 WorkOutCornerTexturePlace */
void WorkOutCornerTexturePlace(float deltaX, float deltaY, ClipCornerSteps *steps, ClipReferenceCorner *firstCorner, NewClipCorner *newCorner, int vertexData)
{
    newCorner->textureU = deltaX * steps->uPerX + firstCorner->textureU + deltaY * steps->uPerY;
    newCorner->textureV = deltaX * steps->vPerX + firstCorner->textureV + deltaY * steps->vPerY;
}

/* WHAT IT DOES: Works out the colour of a corner that the clipping has made.
 * HOW: Red, green and blue of the first corner plus the way in x and in y times the steps; each
 *      is held between 0 and 255.
 * Entry: the way from the first corner in x and in y, the steps of the triangle, its first
 *        corner, the new corner, and the vertex data, which are not used.
 * Exit: the corner has its colour. */
/* @implements 0x006ADA1A ff7 WorkOutCornerColour */
void WorkOutCornerColour(float deltaX, float deltaY, ClipCornerSteps *steps, ClipReferenceCorner *firstCorner, NewClipCorner *newCorner, int vertexData)
{
    newCorner->red = deltaX * steps->redPerX + firstCorner->red + deltaY * steps->redPerY;
    if (newCorner->red < 0.0f) {
        newCorner->red = 0.0f;
    }
    if (newCorner->red > 255.0f) {
        newCorner->red = 255.0f;
    }
    newCorner->green = deltaX * steps->greenPerX + firstCorner->green + deltaY * steps->greenPerY;
    if (newCorner->green < 0.0f) {
        newCorner->green = 0.0f;
    }
    if (newCorner->green > 255.0f) {
        newCorner->green = 255.0f;
    }
    newCorner->blue = deltaX * steps->bluePerX + firstCorner->blue + deltaY * steps->bluePerY;
    if (newCorner->blue < 0.0f) {
        newCorner->blue = 0.0f;
    }
    if (newCorner->blue > 255.0f) {
        newCorner->blue = 255.0f;
    }
}

/* WHAT IT DOES: Finishes a corner that the clipping has made with all it can have: position,
 *      depth, texture place and colour. Nothing is known to use it.
 * HOW: Turns x and y into fixed point numbers and holds them at 0 or above; the whole parts
 *      become the new x and y through a table of floats. It also notes whether the corner lies
 *      outside the viewport. Depth, texture place and colour are worked out from the first
 *      corner of the triangle by the steps. The colour word is written twice; that of the first
 *      corner stays.
 * Entry: the steps of the triangle, the raster record, the first corner of the triangle, the
 *        new corner, and the drawing data.
 * Exit: returns 1 when the corner lies outside the viewport; the corner is ready to draw. */
/* @implements 0x006ADB2D ff7 FinishFullClipCorner */
int FinishFullClipCorner(ClipCornerSteps *steps, FullClipRaster *rasterState, ClipReferenceCorner *firstCorner, NewClipCorner *newCorner, int *drawData)
{
    float theWayX;
    float deltaY;
    GraphicsState *graphics;
    int outside;

    FloatToFixed64(*(int *)newCorner, (int)newCorner + 40);
    FloatToFixed64(*(int *)((char *)newCorner + 4), (int)newCorner + 48);
    if (newCorner->pixelX < 0) {
        newCorner->pixelX = 0;
    }
    if (newCorner->pixelY < 0) {
        newCorner->pixelY = 0;
    }
    graphics = GetGraphicsState();
    outside = 0;
    if (newCorner->pixelX < graphics->viewportX) {
        outside = 1;
    }
    if (newCorner->pixelX > graphics->viewportRight) {
        outside = 1;
    }
    if (newCorner->pixelY < graphics->viewportY) {
        outside = 1;
    }
    if (newCorner->pixelY > graphics->viewportBottom) {
        outside = 1;
    }
    *(int *)newCorner = drawData[newCorner->pixelX + 2542];
    *(int *)((char *)newCorner + 4) = drawData[newCorner->pixelY + 2542];
    theWayX = newCorner->screenX - firstCorner->screenX;
    deltaY = newCorner->screenY - firstCorner->screenY;
    ((int (*)(int, int, int, int, int, int))WorkOutCornerDepth)(*(int *)&theWayX, *(int *)&deltaY, (int)steps, (int)firstCorner, (int)newCorner, drawData[99]);
    ((int (*)(int, int, int, int, int, int))WorkOutCornerTexturePlace)(*(int *)&theWayX, *(int *)&deltaY, (int)steps, (int)firstCorner, (int)newCorner, drawData[99]);
    ((int (*)(int, int, int, int, int, int))WorkOutCornerColour)(*(int *)&theWayX, *(int *)&deltaY, (int)steps, (int)firstCorner, (int)newCorner, drawData[99]);
    newCorner->colour = rasterState->packedColour;
    newCorner->colour = firstCorner->colour;
    newCorner->converted = 1;
    return outside;
}

/* WHAT IT DOES: Finishes a corner that the clipping has made, for a triangle without texture,
 *      with one colour and with the depth test: position and depth.
 * HOW: Turns x and y into fixed point numbers and holds them at 0 or above; the whole parts
 *      become the new x and y through a table of floats. The depth is worked out from the first
 *      corner by the steps. The colour word is that of the first corner, and the corner is
 *      marked as finished.
 * Entry: the steps of the triangle, the raster record, the first corner of the triangle, the
 *        new corner, and the drawing data.
 * Exit: the corner is ready to draw. */
/* @implements 0x006ADCD5 ff7 FinishFlatDepthClipCorner */
void FinishFlatDepthClipCorner(ClipCornerSteps *steps, int rasterState, ClipReferenceCorner *firstCorner, NewClipCorner *newCorner, int *drawData)
{
    float deltaX;
    float wayY;

    FloatToFixed64(*(int *)newCorner, (int)newCorner + 40);
    FloatToFixed64(*(int *)((char *)newCorner + 4), (int)newCorner + 48);
    if (newCorner->pixelX < 0) {
        newCorner->pixelX = 0;
    }
    if (newCorner->pixelY < 0) {
        newCorner->pixelY = 0;
    }
    *(int *)newCorner = drawData[newCorner->pixelX + 2542];
    *(int *)((char *)newCorner + 4) = drawData[newCorner->pixelY + 2542];
    deltaX = newCorner->screenX - firstCorner->screenX;
    wayY = newCorner->screenY - firstCorner->screenY;
    ((int (*)(int, int, int, int, int, int))WorkOutCornerDepth)(*(int *)&deltaX, *(int *)&wayY, (int)steps, (int)firstCorner, (int)newCorner, drawData[99]);
    newCorner->colour = firstCorner->colour;
    newCorner->converted = 1;
}

/* WHAT IT DOES: Finishes a corner that the clipping has made, for a triangle without texture,
 *      with one colour and without the depth test: position alone.
 * HOW: Turns x and y into fixed point numbers and holds them at 0 or above; the whole parts
 *      become the new x and y through a table of floats. Nothing else is worked out. The colour
 *      word is that of the first corner, and the corner is marked as finished.
 * Entry: the steps of the triangle, the raster record, the first corner of the triangle, the
 *        new corner, and the drawing data.
 * Exit: the corner is ready to draw. */
/* @implements 0x006ADDB3 ff7 FinishFlatClipCorner */
void FinishFlatClipCorner(int steps, int rasterState, FlatReferenceCorner *firstCorner, NewFlatClipCorner *newCorner, int *drawData)
{
    FloatToFixed64(newCorner->screenX, (int)newCorner + 40);
    FloatToFixed64(newCorner->screenY, (int)newCorner + 48);
    if (newCorner->pixelX < 0) {
        newCorner->pixelX = 0;
    }
    if (newCorner->pixelY < 0) {
        newCorner->pixelY = 0;
    }
    newCorner->screenX = drawData[newCorner->pixelX + 2542];
    newCorner->screenY = drawData[newCorner->pixelY + 2542];
    newCorner->colour = firstCorner->colour;
    newCorner->converted = 1;
}

/* WHAT IT DOES: Finishes a corner that the clipping has made, for a triangle without texture,
 *      with the mean colour of its corners and with the depth test: position, depth and colour.
 * HOW: Turns x and y into fixed point numbers and holds them at 0 or above; the whole parts
 *      become the new x and y through a table of floats. Depth and colour are worked out from
 *      the first corner by the steps. The colour word is that of the first corner, and the
 *      corner is marked as finished. The colour word is first set to the packed colour, which
 *      is written over at once.
 * Entry: the steps of the triangle, the raster record, the first corner of the triangle, the
 *        new corner, and the drawing data.
 * Exit: the corner is ready to draw. */
/* @implements 0x006ADE4A ff7 FinishMeanDepthClipCorner */
void FinishMeanDepthClipCorner(ClipCornerSteps *steps, MeanDepthClipRaster *rasterState, ClipReferenceCorner *firstCorner, NewClipCorner *newCorner, int *drawData)
{
    float deltaX;
    float wayY;

    FloatToFixed64(*(int *)newCorner, (int)newCorner + 40);
    FloatToFixed64(*(int *)((char *)newCorner + 4), (int)newCorner + 48);
    if (newCorner->pixelX < 0) {
        newCorner->pixelX = 0;
    }
    if (newCorner->pixelY < 0) {
        newCorner->pixelY = 0;
    }
    *(int *)newCorner = drawData[newCorner->pixelX + 2542];
    *(int *)((char *)newCorner + 4) = drawData[newCorner->pixelY + 2542];
    deltaX = newCorner->screenX - firstCorner->screenX;
    wayY = newCorner->screenY - firstCorner->screenY;
    ((int (*)(int, int, int, int, int, int))WorkOutCornerDepth)(*(int *)&deltaX, *(int *)&wayY, (int)steps, (int)firstCorner, (int)newCorner, drawData[99]);
    ((int (*)(int, int, int, int, int, int))WorkOutCornerColour)(*(int *)&deltaX, *(int *)&wayY, (int)steps, (int)firstCorner, (int)newCorner, drawData[99]);
    newCorner->colour = rasterState->packedColour;
    newCorner->colour = firstCorner->colour;
    newCorner->converted = 1;
}

/* WHAT IT DOES: Finishes a corner that the clipping has made, for a triangle without texture,
 *      with the mean colour of its corners and without the depth test: position and colour.
 * HOW: Turns x and y into fixed point numbers and holds them at 0 or above; the whole parts
 *      become the new x and y through a table of floats. The colour is worked out from the
 *      first corner by the steps. The colour word is that of the first corner, and the corner
 *      is marked as finished. The colour word is first set to the packed colour, which is
 *      written over at once.
 * Entry: the steps of the triangle, the raster record, the first corner of the triangle, the
 *        new corner, and the drawing data.
 * Exit: the corner is ready to draw. */
/* @implements 0x006ADF5A ff7 FinishMeanClipCorner */
void FinishMeanClipCorner(ClipCornerSteps *steps, MeanClipRaster *rasterState, ClipReferenceCorner *firstCorner, NewClipCorner *newCorner, int *drawData)
{
    float deltaX;
    float wayY;

    FloatToFixed64(*(int *)newCorner, (int)newCorner + 40);
    FloatToFixed64(*(int *)((char *)newCorner + 4), (int)newCorner + 48);
    if (newCorner->pixelX < 0) {
        newCorner->pixelX = 0;
    }
    if (newCorner->pixelY < 0) {
        newCorner->pixelY = 0;
    }
    *(int *)newCorner = drawData[newCorner->pixelX + 2542];
    *(int *)((char *)newCorner + 4) = drawData[newCorner->pixelY + 2542];
    deltaX = newCorner->screenX - firstCorner->screenX;
    wayY = newCorner->screenY - firstCorner->screenY;
    ((int (*)(int, int, int, int, int, int))WorkOutCornerColour)(*(int *)&deltaX, *(int *)&wayY, (int)steps, (int)firstCorner, (int)newCorner, drawData[99]);
    newCorner->colour = rasterState->packedColour;
    newCorner->colour = firstCorner->colour;
    newCorner->converted = 1;
}

/* WHAT IT DOES: Finishes a corner that the clipping has made, for a triangle with texture and
 *      with the depth test: position, depth and texture place.
 * HOW: Turns x and y into fixed point numbers and holds them at 0 or above; the whole parts
 *      become the new x and y through a table of floats. Depth and texture place are worked out
 *      from the first corner by the steps. The colour word is that of the first corner, and the
 *      corner is marked as finished. This is the way without rounding, used when the flags do
 *      not ask for it.
 * Entry: the steps of the triangle, the raster record, the first corner of the triangle, the
 *        new corner, and the drawing data.
 * Exit: the corner is ready to draw. */
/* @implements 0x006AE044 ff7 FinishTexturedDepthClipCorner */
void FinishTexturedDepthClipCorner(ClipCornerSteps *steps, int rasterState, ClipReferenceCorner *firstCorner, NewClipCorner *newCorner, int *drawData)
{
    float deltaX;
    float wayY;

    FloatToFixed64(*(int *)newCorner, (int)newCorner + 40);
    FloatToFixed64(*(int *)((char *)newCorner + 4), (int)newCorner + 48);
    if (newCorner->pixelX < 0) {
        newCorner->pixelX = 0;
    }
    if (newCorner->pixelY < 0) {
        newCorner->pixelY = 0;
    }
    *(int *)newCorner = drawData[newCorner->pixelX + 2542];
    *(int *)((char *)newCorner + 4) = drawData[newCorner->pixelY + 2542];
    deltaX = newCorner->screenX - firstCorner->screenX;
    wayY = newCorner->screenY - firstCorner->screenY;
    ((int (*)(int, int, int, int, int, int))WorkOutCornerDepth)(*(int *)&deltaX, *(int *)&wayY, (int)steps, (int)firstCorner, (int)newCorner, drawData[99]);
    ((int (*)(int, int, int, int, int, int))WorkOutCornerTexturePlace)(*(int *)&deltaX, *(int *)&wayY, (int)steps, (int)firstCorner, (int)newCorner, drawData[99]);
    newCorner->colour = firstCorner->colour;
    newCorner->converted = 1;
}

/* WHAT IT DOES: Finishes a corner that the clipping has made, for a triangle with texture and
 *      without the depth test: position and texture place.
 * HOW: Turns x and y into fixed point numbers and holds them at 0 or above; the whole parts
 *      become the new x and y through a table of floats. The texture place is worked out from
 *      the first corner by the steps. The colour word is that of the first corner, and the
 *      corner is marked as finished. This is the way without rounding, used when the flags do
 *      not ask for it.
 * Entry: the steps of the triangle, the raster record, the first corner of the triangle, the
 *        new corner, and the drawing data.
 * Exit: the corner is ready to draw. */
/* @implements 0x006AE148 ff7 FinishTexturedClipCorner */
void FinishTexturedClipCorner(ClipCornerSteps *steps, int rasterState, ClipReferenceCorner *firstCorner, NewClipCorner *newCorner, int *drawData)
{
    float deltaX;
    float wayY;

    FloatToFixed64(*(int *)newCorner, (int)newCorner + 40);
    FloatToFixed64(*(int *)((char *)newCorner + 4), (int)newCorner + 48);
    if (newCorner->pixelX < 0) {
        newCorner->pixelX = 0;
    }
    if (newCorner->pixelY < 0) {
        newCorner->pixelY = 0;
    }
    *(int *)newCorner = drawData[newCorner->pixelX + 2542];
    *(int *)((char *)newCorner + 4) = drawData[newCorner->pixelY + 2542];
    deltaX = newCorner->screenX - firstCorner->screenX;
    wayY = newCorner->screenY - firstCorner->screenY;
    ((int (*)(int, int, int, int, int, int))WorkOutCornerTexturePlace)(*(int *)&deltaX, *(int *)&wayY, (int)steps, (int)firstCorner, (int)newCorner, drawData[99]);
    newCorner->colour = firstCorner->colour;
    newCorner->converted = 1;
}

/* WHAT IT DOES: Finishes a corner that the clipping has made, for a triangle with texture and
 *      with the depth test: position, depth and texture place.
 * HOW: Turns x and y into fixed point numbers, rounds them to the nearest pixel and holds them
 *      at 0 or above; the whole parts become the new x and y through a table of floats. Depth
 *      and texture place are worked out from the first corner by the steps, from the rounded
 *      place. The colour word is that of the first corner, and the corner is marked as
 *      finished. It is used with the flag 0x10000.
 * Entry: the steps of the triangle, the raster record, the first corner of the triangle, the
 *        new corner, and the drawing data.
 * Exit: the corner is ready to draw. */
/* @implements 0x006AE226 ff7 FinishRoundedDepthClipCorner */
void FinishRoundedDepthClipCorner(ClipCornerSteps *steps, int rasterState, ClipReferenceCorner *firstCorner, NewClipCorner *newCorner, int *drawData)
{
    float deltaX;
    float wayY;

    FloatToFixed64(*(int *)newCorner, (int)newCorner + 40);
    FloatToFixed64(*(int *)((char *)newCorner + 4), (int)newCorner + 48);
    if (newCorner->pixelXFraction & ~0x7fffffff) {
        newCorner->pixelX++;
    }
    if (newCorner->pixelYFraction & ~0x7fffffff) {
        newCorner->pixelY++;
    }
    if (newCorner->pixelX < 0) {
        newCorner->pixelX = 0;
    }
    if (newCorner->pixelY < 0) {
        newCorner->pixelY = 0;
    }
    *(int *)newCorner = drawData[newCorner->pixelX + 2542];
    *(int *)((char *)newCorner + 4) = drawData[newCorner->pixelY + 2542];
    deltaX = newCorner->screenX - firstCorner->screenX;
    wayY = newCorner->screenY - firstCorner->screenY;
    ((int (*)(int, int, int, int, int, int))WorkOutCornerDepth)(*(int *)&deltaX, *(int *)&wayY, (int)steps, (int)firstCorner, (int)newCorner, drawData[99]);
    ((int (*)(int, int, int, int, int, int))WorkOutCornerTexturePlace)(*(int *)&deltaX, *(int *)&wayY, (int)steps, (int)firstCorner, (int)newCorner, drawData[99]);
    newCorner->colour = firstCorner->colour;
    newCorner->converted = 1;
}

/* WHAT IT DOES: Finishes a corner that the clipping has made, for a triangle with texture and
 *      without the depth test: position and texture place.
 * HOW: Turns x and y into fixed point numbers, rounds them to the nearest pixel and holds them
 *      at 0 or above; the whole parts become the new x and y through a table of floats. The
 *      texture place is worked out from the first corner by the steps, from the rounded place.
 *      The colour word is that of the first corner, and the corner is marked as finished. It is
 *      used with the flag 0x10000.
 * Entry: the steps of the triangle, the raster record, the first corner of the triangle, the
 *        new corner, and the drawing data.
 * Exit: the corner is ready to draw. */
/* @implements 0x006AE367 ff7 FinishRoundedClipCorner */
void FinishRoundedClipCorner(ClipCornerSteps *steps, int rasterState, ClipReferenceCorner *firstCorner, NewClipCorner *newCorner, int *drawData)
{
    float deltaX;
    float wayY;

    FloatToFixed64(*(int *)newCorner, (int)newCorner + 40);
    FloatToFixed64(*(int *)((char *)newCorner + 4), (int)newCorner + 48);
    if (newCorner->pixelXFraction & ~0x7fffffff) {
        newCorner->pixelX++;
    }
    if (newCorner->pixelYFraction & ~0x7fffffff) {
        newCorner->pixelY++;
    }
    if (newCorner->pixelX < 0) {
        newCorner->pixelX = 0;
    }
    if (newCorner->pixelY < 0) {
        newCorner->pixelY = 0;
    }
    *(int *)newCorner = drawData[newCorner->pixelX + 2542];
    *(int *)((char *)newCorner + 4) = drawData[newCorner->pixelY + 2542];
    deltaX = newCorner->screenX - firstCorner->screenX;
    wayY = newCorner->screenY - firstCorner->screenY;
    ((int (*)(int, int, int, int, int, int))WorkOutCornerTexturePlace)(*(int *)&deltaX, *(int *)&wayY, (int)steps, (int)firstCorner, (int)newCorner, drawData[99]);
    newCorner->colour = firstCorner->colour;
    newCorner->converted = 1;
}

/* WHAT IT DOES: Finishes a corner that the clipping has made, for a triangle with texture and
 *      with the depth test: position, depth and texture place.
 * HOW: Turns x and y into fixed point numbers, rounds them to the nearest pixel and holds them
 *      at 0 or above; the whole parts become the new x and y through a table of floats. Depth
 *      and texture place are worked out from the first corner by the steps, from the exact
 *      place before the rounding. The colour word is that of the first corner, and the corner
 *      is marked as finished. It is used with the flag 0x8000.
 * Entry: the steps of the triangle, the raster record, the first corner of the triangle, the
 *        new corner, and the drawing data.
 * Exit: the corner is ready to draw. */
/* @implements 0x006AE482 ff7 FinishExactDepthClipCorner */
void FinishExactDepthClipCorner(ClipCornerSteps *steps, int rasterState, ClipReferenceCorner *firstCorner, NewClipCorner *newCorner, int *drawData)
{
    float deltaX;
    float wayY;

    FloatToFixed64(*(int *)newCorner, (int)newCorner + 40);
    FloatToFixed64(*(int *)((char *)newCorner + 4), (int)newCorner + 48);
    deltaX = newCorner->screenX - firstCorner->screenX;
    wayY = newCorner->screenY - firstCorner->screenY;
    if (newCorner->pixelXFraction & ~0x7fffffff) {
        newCorner->pixelX++;
    }
    if (newCorner->pixelYFraction & ~0x7fffffff) {
        newCorner->pixelY++;
    }
    if (newCorner->pixelX < 0) {
        newCorner->pixelX = 0;
    }
    if (newCorner->pixelY < 0) {
        newCorner->pixelY = 0;
    }
    *(int *)newCorner = drawData[newCorner->pixelX + 2542];
    *(int *)((char *)newCorner + 4) = drawData[newCorner->pixelY + 2542];
    ((int (*)(int, int, int, int, int, int))WorkOutCornerDepth)(*(int *)&deltaX, *(int *)&wayY, (int)steps, (int)firstCorner, (int)newCorner, drawData[99]);
    ((int (*)(int, int, int, int, int, int))WorkOutCornerTexturePlace)(*(int *)&deltaX, *(int *)&wayY, (int)steps, (int)firstCorner, (int)newCorner, drawData[99]);
    newCorner->colour = firstCorner->colour;
    newCorner->converted = 1;
}

/* WHAT IT DOES: Finishes a corner that the clipping has made, for a triangle with texture and
 *      without the depth test: position and texture place.
 * HOW: Turns x and y into fixed point numbers, rounds them to the nearest pixel and holds them
 *      at 0 or above; the whole parts become the new x and y through a table of floats. The
 *      texture place is worked out from the first corner by the steps, from the exact place
 *      before the rounding. The colour word is that of the first corner, and the corner is
 *      marked as finished. It is used with the flag 0x8000.
 * Entry: the steps of the triangle, the raster record, the first corner of the triangle, the
 *        new corner, and the drawing data.
 * Exit: the corner is ready to draw. */
/* @implements 0x006AE5C4 ff7 FinishExactClipCorner */
void FinishExactClipCorner(ClipCornerSteps *steps, int rasterState, ClipReferenceCorner *firstCorner, NewClipCorner *newCorner, int *drawData)
{
    float deltaX;
    float wayY;

    FloatToFixed64(*(int *)newCorner, (int)newCorner + 40);
    FloatToFixed64(*(int *)((char *)newCorner + 4), (int)newCorner + 48);
    deltaX = newCorner->screenX - firstCorner->screenX;
    wayY = newCorner->screenY - firstCorner->screenY;
    if (newCorner->pixelXFraction & ~0x7fffffff) {
        newCorner->pixelX++;
    }
    if (newCorner->pixelYFraction & ~0x7fffffff) {
        newCorner->pixelY++;
    }
    if (newCorner->pixelX < 0) {
        newCorner->pixelX = 0;
    }
    if (newCorner->pixelY < 0) {
        newCorner->pixelY = 0;
    }
    *(int *)newCorner = drawData[newCorner->pixelX + 2542];
    *(int *)((char *)newCorner + 4) = drawData[newCorner->pixelY + 2542];
    ((int (*)(int, int, int, int, int, int))WorkOutCornerTexturePlace)(*(int *)&deltaX, *(int *)&wayY, (int)steps, (int)firstCorner, (int)newCorner, drawData[99]);
    newCorner->colour = firstCorner->colour;
    newCorner->converted = 1;
}

/* WHAT IT DOES: Finishes a corner that the clipping has made, for a triangle without texture,
 *      with smooth shading and with the depth test: position, depth and colour.
 * HOW: Turns x and y into fixed point numbers and holds them at 0 or above; the whole parts
 *      become the new x and y through a table of floats. Depth and colour are worked out from
 *      the first corner by the steps. The colour word is that of the first corner, and the
 *      corner is marked as finished.
 * Entry: the steps of the triangle, the raster record, the first corner of the triangle, the
 *        new corner, and the drawing data.
 * Exit: the corner is ready to draw. */
/* @implements 0x006AE6E0 ff7 FinishSmoothDepthClipCorner */
void FinishSmoothDepthClipCorner(ClipCornerSteps *steps, int rasterState, ClipReferenceCorner *firstCorner, NewClipCorner *newCorner, int *drawData)
{
    float deltaX;
    float wayY;

    FloatToFixed64(*(int *)newCorner, (int)newCorner + 40);
    FloatToFixed64(*(int *)((char *)newCorner + 4), (int)newCorner + 48);
    if (newCorner->pixelX < 0) {
        newCorner->pixelX = 0;
    }
    if (newCorner->pixelY < 0) {
        newCorner->pixelY = 0;
    }
    *(int *)newCorner = drawData[newCorner->pixelX + 2542];
    *(int *)((char *)newCorner + 4) = drawData[newCorner->pixelY + 2542];
    deltaX = newCorner->screenX - firstCorner->screenX;
    wayY = newCorner->screenY - firstCorner->screenY;
    ((int (*)(int, int, int, int, int, int))WorkOutCornerDepth)(*(int *)&deltaX, *(int *)&wayY, (int)steps, (int)firstCorner, (int)newCorner, drawData[99]);
    ((int (*)(int, int, int, int, int, int))WorkOutCornerColour)(*(int *)&deltaX, *(int *)&wayY, (int)steps, (int)firstCorner, (int)newCorner, drawData[99]);
    newCorner->colour = firstCorner->colour;
    newCorner->converted = 1;
}

/* WHAT IT DOES: Finishes a corner that the clipping has made, for a triangle without texture,
 *      with smooth shading and without the depth test: position and colour.
 * HOW: Turns x and y into fixed point numbers and holds them at 0 or above; the whole parts
 *      become the new x and y through a table of floats. The colour is worked out from the
 *      first corner by the steps. The colour word is that of the first corner, and the corner
 *      is marked as finished.
 * Entry: the steps of the triangle, the raster record, the first corner of the triangle, the
 *        new corner, and the drawing data.
 * Exit: the corner is ready to draw. */
/* @implements 0x006AE7E4 ff7 FinishSmoothClipCorner */
void FinishSmoothClipCorner(ClipCornerSteps *steps, int rasterState, ClipReferenceCorner *firstCorner, NewClipCorner *newCorner, int *drawData)
{
    float deltaX;
    float wayY;

    FloatToFixed64(*(int *)newCorner, (int)newCorner + 40);
    FloatToFixed64(*(int *)((char *)newCorner + 4), (int)newCorner + 48);
    if (newCorner->pixelX < 0) {
        newCorner->pixelX = 0;
    }
    if (newCorner->pixelY < 0) {
        newCorner->pixelY = 0;
    }
    *(int *)newCorner = drawData[newCorner->pixelX + 2542];
    *(int *)((char *)newCorner + 4) = drawData[newCorner->pixelY + 2542];
    deltaX = newCorner->screenX - firstCorner->screenX;
    wayY = newCorner->screenY - firstCorner->screenY;
    ((int (*)(int, int, int, int, int, int))WorkOutCornerColour)(*(int *)&deltaX, *(int *)&wayY, (int)steps, (int)firstCorner, (int)newCorner, drawData[99]);
    newCorner->colour = firstCorner->colour;
    newCorner->converted = 1;
}

/* WHAT IT DOES: Finishes a vertex that lies beyond a side of the viewport, for a triangle with
 *      all it can have: depth, texture place and colour. Nothing is known to use it.
 * HOW: A vertex that has the mark is left alone. The depth is multiplied by the depth scale.
 *      The texture place is multiplied by the size of the texture. Red, green and blue become
 *      floats through a table. The colour is also kept as one word. x and y stay as they are,
 *      since the clipping still needs them.
 * Entry: the vertex and the drawing data.
 * Exit: the vertex has its values and the mark. */
/* @implements 0x006AE8C2 ff7 FinishFullOutsideVertex */
void FinishFullOutsideVertex(OutsideFullVertex *vertex, int *drawData)
{
    OutsideFullColour *theSourceColour;
    OutsideFullTexture *sourceVertex;
    OutsideFullScales *vertexData;

    if (!vertex->converted) {
        vertexData = (OutsideFullScales *)drawData[99];
        vertex->converted = 1;
        sourceVertex = vertex->sourceVertex;
        vertex->depth *= vertexData->depthScale;
        vertex->textureU = sourceVertex->textureU * vertexData->textureWidth;
        vertex->textureV = sourceVertex->textureV * vertexData->textureHeight;
        theSourceColour = (OutsideFullColour *)((int)sourceVertex + 16);
        vertex->red = drawData[*(u8 *)((char *)theSourceColour + 2) + 2542];
        vertex->green = drawData[*(u8 *)((char *)theSourceColour + 1) + 2542];
        vertex->blue = drawData[*(u8 *)theSourceColour + 2542];
        vertex->colour = theSourceColour->colourWord;
    }
}

/* WHAT IT DOES: Finishes a vertex that lies beyond a side of the viewport, for a triangle
 *      without texture, with one colour and with the depth test: depth and the colour as one
 *      word.
 * HOW: A vertex that has the mark is left alone. The depth is multiplied by the depth scale.
 *      The colour is copied as one word. x and y stay as they are, since the clipping still
 *      needs them.
 * Entry: the vertex and the drawing data.
 * Exit: the vertex has its values and the mark. */
/* @implements 0x006AE989 ff7 FinishFlatDepthOutsideVertex */
void FinishFlatDepthOutsideVertex(OutsideFlatDepthVertex *vertex, OutsideFlatDepthData *drawData)
{
    int *theSourceColour;
    int sourceVertex;
    OutsideFlatDepthScales *vertexData;

    if (!vertex->converted) {
        vertexData = drawData->vertexData;
        vertex->converted = 1;
        sourceVertex = vertex->sourceVertex;
        vertex->depth *= vertexData->depthScale;
        theSourceColour = (int *)(sourceVertex + 16);
        vertex->colour = *theSourceColour;
    }
}

/* WHAT IT DOES: Finishes a vertex that lies beyond a side of the viewport, for a triangle
 *      without texture, with one colour and without the depth test: the colour as one word.
 * HOW: A vertex that has the mark is left alone. The colour is copied as one word. x and y stay
 *      as they are, since the clipping still needs them.
 * Entry: the vertex and the drawing data.
 * Exit: the vertex has its values and the mark. */
/* @implements 0x006AE9E1 ff7 FinishFlatOutsideVertex */
void FinishFlatOutsideVertex(OutsideFlatVertex *vertex, OutsideFlatData *drawData)
{
    int *theSourceColour;
    int sourceVertex;
    int vertexData;

    if (!vertex->converted) {
        vertexData = drawData->vertexData;
        vertex->converted = 1;
        sourceVertex = vertex->sourceVertex;
        theSourceColour = (int *)(sourceVertex + 16);
        vertex->colour = *theSourceColour;
    }
}

/* WHAT IT DOES: Finishes a vertex that lies beyond a side of the viewport, for a triangle with
 *      texture and with the depth test: depth and texture place.
 * HOW: A vertex that has the mark is left alone. The depth is multiplied by the depth scale.
 *      The texture place is multiplied by the size of the texture. The colour is also kept as
 *      one word. x and y stay as they are, since the clipping still needs them.
 * Entry: the vertex and the drawing data.
 * Exit: the vertex has its values and the mark. */
/* @implements 0x006AEA27 ff7 FinishTexturedDepthOutsideVertex */
void FinishTexturedDepthOutsideVertex(OutsideTexturedDepthVertex *vertex, OutsideTexturedDepthData *drawData)
{
    int *theSourceColour;
    OutsideTexturedDepthTexture *sourceVertex;
    OutsideTexturedDepthScales *vertexData;

    if (!vertex->converted) {
        vertexData = drawData->vertexData;
        vertex->converted = 1;
        sourceVertex = vertex->sourceVertex;
        vertex->depth *= vertexData->depthScale;
        vertex->textureU = sourceVertex->textureU * vertexData->textureWidth;
        vertex->textureV = sourceVertex->textureV * vertexData->textureHeight;
        theSourceColour = (int *)((int)sourceVertex + 16);
        vertex->colour = *theSourceColour;
    }
}

/* WHAT IT DOES: Finishes a vertex that lies beyond a side of the viewport, for a triangle with
 *      texture and without the depth test: the texture place.
 * HOW: A vertex that has the mark is left alone. The texture place is multiplied by the size of
 *      the texture. The colour is also kept as one word. x and y stay as they are, since the
 *      clipping still needs them.
 * Entry: the vertex and the drawing data.
 * Exit: the vertex has its values and the mark. */
/* @implements 0x006AEAA3 ff7 FinishTexturedOutsideVertex */
void FinishTexturedOutsideVertex(OutsideTexturedVertex *vertex, OutsideTexturedData *drawData)
{
    int *theSourceColour;
    OutsideTexturedTexture *sourceVertex;
    OutsideTexturedScales *vertexData;

    if (!vertex->converted) {
        vertexData = drawData->vertexData;
        vertex->converted = 1;
        sourceVertex = vertex->sourceVertex;
        vertex->textureU = sourceVertex->textureU * vertexData->textureWidth;
        vertex->textureV = sourceVertex->textureV * vertexData->textureHeight;
        theSourceColour = (int *)((int)sourceVertex + 16);
        vertex->colour = *theSourceColour;
    }
}

/* WHAT IT DOES: Finishes a vertex that lies beyond a side of the viewport, for a triangle
 *      without texture, with smooth shading and with the depth test: depth and colour.
 * HOW: A vertex that has the mark is left alone. The depth is multiplied by the depth scale.
 *      Red, green and blue become floats through a table. The colour is also kept as one word.
 *      x and y stay as they are, since the clipping still needs them.
 * Entry: the vertex and the drawing data.
 * Exit: the vertex has its values and the mark. */
/* @implements 0x006AEB0D ff7 FinishSmoothDepthOutsideVertex */
void FinishSmoothDepthOutsideVertex(OutsideSmoothDepthVertex *vertex, int *drawData)
{
    OutsideSmoothDepthColour *theSourceColour;
    int sourceVertex;
    OutsideSmoothDepthScales *vertexData;

    if (!vertex->converted) {
        vertexData = (OutsideSmoothDepthScales *)drawData[99];
        vertex->converted = 1;
        sourceVertex = vertex->sourceVertex;
        vertex->depth *= vertexData->depthScale;
        theSourceColour = (OutsideSmoothDepthColour *)(sourceVertex + 16);
        vertex->red = drawData[*(u8 *)((char *)theSourceColour + 2) + 2542];
        vertex->green = drawData[*(u8 *)((char *)theSourceColour + 1) + 2542];
        vertex->blue = drawData[*(u8 *)theSourceColour + 2542];
        vertex->colour = theSourceColour->colourWord;
    }
}

/* WHAT IT DOES: Finishes a vertex that lies beyond a side of the viewport, for a triangle
 *      without texture, with smooth shading and without the depth test: the colour.
 * HOW: A vertex that has the mark is left alone. Red, green and blue become floats through a
 *      table. The colour is also kept as one word. x and y stay as they are, since the clipping
 *      still needs them.
 * Entry: the vertex and the drawing data.
 * Exit: the vertex has its values and the mark. */
/* @implements 0x006AEBB0 ff7 FinishSmoothOutsideVertex */
void FinishSmoothOutsideVertex(OutsideSmoothVertex *vertex, int *drawData)
{
    OutsideSmoothColour *theSourceColour;
    int sourceVertex;
    int vertexData;

    if (!vertex->converted) {
        vertexData = drawData[99];
        vertex->converted = 1;
        sourceVertex = vertex->sourceVertex;
        theSourceColour = (OutsideSmoothColour *)(sourceVertex + 16);
        vertex->red = drawData[*(u8 *)((char *)theSourceColour + 2) + 2542];
        vertex->green = drawData[*(u8 *)((char *)theSourceColour + 1) + 2542];
        vertex->blue = drawData[*(u8 *)theSourceColour + 2542];
        vertex->colour = theSourceColour->colourWord;
    }
}

/* WHAT IT DOES: Brings a corner that was cut at the near or the far side to the screen.
 * HOW: A corner that is finished or visible is left alone. The place in front of the camera
 *      goes through the projection and is divided. The whole x and y are compared with the
 *      sides of the viewport, which gives the clip flags left, right, above and below; a corner
 *      inside all of them gets its whole x and y back as floats and counts as visible. Depth
 *      and texture place are multiplied by the depth scale and by the size of the texture.
 * Entry: the corner, the vertex data, the routines, which are not used, and the drawing data.
 * Exit: the corner is on the screen. */
/* @implements 0x006AEC3D ff7 ProjectDepthClippedCorner */
void ProjectDepthClippedCorner(SoftScreenVertex *corner, DepthClipViewData *vertexData, int routines, int *drawData)
{
    int clipPoint[4];
    GraphicsState *graphics;

    if (!corner->visible && !corner->converted) {
        graphics = GetGraphicsState();
        TransformPointToClip((int)graphics + 0x890, (int)corner + 20, (int)clipPoint);
        ProjectPointKeepW((ClipPoint *)clipPoint, corner);
        corner->visible = 0;
        corner->converted = 0;
        corner->clipFlags = 0;
        FloatToFixed64(*(int *)corner, (int)corner + 40);
        FloatToFixed64(*(int *)((char *)corner + 4), (int)corner + 48);
        if (corner->pixelX < vertexData->leftColumn) {
            corner->clipFlags |= 1;
        }
        if (corner->pixelX > vertexData->rightColumn) {
            corner->clipFlags |= 2;
        }
        if (corner->pixelY < vertexData->topRow) {
            corner->clipFlags |= 4;
        }
        if (corner->pixelY > vertexData->bottomRow) {
            corner->clipFlags |= 8;
        }
        if (!corner->clipFlags) {
            *(int *)corner = drawData[corner->pixelX + 2542];
            *(int *)((char *)corner + 4) = drawData[corner->pixelY + 2542];
            corner->visible = 1;
        }
        corner->converted = 1;
        corner->depth *= vertexData->depthScale;
        corner->textureU *= vertexData->textureWidth;
        corner->textureV *= vertexData->textureHeight;
    }
}

/* WHAT IT DOES: Draws a triangle that has corners beyond a side of the view.
 * HOW: A triangle with all corners beyond one side is left out. When a corner lies nearer than
 *      the near side, beyond the far side or behind the camera (flags 0x130), the triangle is
 *      first cut in space: its corners get their texture place and colour from the vertices of
 *      the model, ClipTriangleToDepth cuts them, the corners that are left go to the screen,
 *      and the function calls itself for each triangle of the fan they make. Vertices that
 *      stood on the screen from the start are not drawn in that case. Otherwise the triangle is
 *      turned round when it is seen from behind and both sides are drawn, cut at the sides of
 *      the viewport, and drawn as a fan; the steps are worked out once from the whole triangle
 *      and give the new corners their values. A debug outline of the triangle is switched off.
 *      Each empty if (0) is a test the compiler left out: no code of it is left, only a gap in
 *      the order the registers are used.
 * Entry: 1 for vertices of a model and 0 for those on the screen, whether both sides are drawn,
 *        the three corners, the routines, and the drawing data.
 * Exit: what is seen of the triangle is in the picture. */
/* @implements 0x006AEDD1 ff7 DrawClippedTriangle */
void DrawClippedTriangle(int inSpace, int bothSides, SoftScreenVertex *firstCornerArg, SoftScreenVertex *secondCornerArg, SoftScreenVertex *thirdCornerArg, int routineSet, int *drawData)
{
    TriangleFanEntry *myFanEntry;
    SoftScreenVertex *cutCorner;
    int thisCornerIndex;
    int finishedCornersBuffer[8];
    int curPictureCorners;
    TriangleClipper *pictureClipper;
    SoftScreenVertex *swapped;
    int oneSeen;
    TriangleFanEntry *spaceFan;
    int theDepthIndex;
    SoftScreenVertex *curDepthCorner;
    ClippedThirdColour *thirdColourPointer;
    ClippedSecondColour *secondColour;
    ClippedFirstColour *firstColour;
    TriangleClipper *thisDepthClipper;
    int depthCorners;
    int rasterState;
    ClippedTriangleRoutines *routinesPtr;
    ScreenTriangle *oneTriangle;
    DepthClipViewData *viewData;
    int gradient;
    int myFlagsAny;
    GraphicsState *this_graphics;
    int allFlagsNow;

    this_graphics = GetGraphicsState();
    allFlagsNow = firstCornerArg->clipFlags & secondCornerArg->clipFlags & thirdCornerArg->clipFlags;
    if (allFlagsNow) {
    } else {
        gradient = (int)drawData + 244;
        oneTriangle = (ScreenTriangle *)((int)drawData + 72);
        routinesPtr = (ClippedTriangleRoutines *)((int)drawData + 340);
        rasterState = drawData[98];
        viewData = (DepthClipViewData *)drawData[99];
        myFlagsAny = firstCornerArg->clipFlags | secondCornerArg->clipFlags | thirdCornerArg->clipFlags;
        if (myFlagsAny & 0x130) {
            if (inSpace) {
                thisDepthClipper = (TriangleClipper *)((int)drawData + 0x1484);
                if (!firstCornerArg->visible) {
                    *(int *)((char *)firstCornerArg + 64) = *(int *)&firstCornerArg->sourceVertex->textureU;
                    *(int *)((char *)firstCornerArg + 68) = *(int *)&firstCornerArg->sourceVertex->textureV;
                    firstColour = (ClippedFirstColour *)((int)firstCornerArg->sourceVertex + 16);
                    *(int *)((char *)firstCornerArg + 72) = drawData[*(u8 *)((char *)firstColour + 2) + 2542];
                    *(int *)((char *)firstCornerArg + 76) = drawData[*(u8 *)((char *)firstColour + 1) + 2542];
                    *(int *)((char *)firstCornerArg + 80) = drawData[*(u8 *)firstColour + 2542];
                    firstCornerArg->colour = firstColour->colourWord;
                    firstCornerArg->converted = 0;
                }
                if (!secondCornerArg->visible) {
                    *(int *)((char *)secondCornerArg + 64) = *(int *)&secondCornerArg->sourceVertex->textureU;
                    *(int *)((char *)secondCornerArg + 68) = *(int *)&secondCornerArg->sourceVertex->textureV;
                    secondColour = (ClippedSecondColour *)((int)secondCornerArg->sourceVertex + 16);
                    *(int *)((char *)secondCornerArg + 72) = drawData[*(u8 *)((char *)secondColour + 2) + 2542];
                    *(int *)((char *)secondCornerArg + 76) = drawData[*(u8 *)((char *)secondColour + 1) + 2542];
                    *(int *)((char *)secondCornerArg + 80) = drawData[*(u8 *)secondColour + 2542];
                    secondCornerArg->colour = secondColour->colourWord;
                    secondCornerArg->converted = 0;
                }
                if (!thirdCornerArg->visible) {
                    *(int *)((char *)thirdCornerArg + 64) = *(int *)&thirdCornerArg->sourceVertex->textureU;
                    *(int *)((char *)thirdCornerArg + 68) = *(int *)&thirdCornerArg->sourceVertex->textureV;
                    thirdColourPointer = (ClippedThirdColour *)((int)thirdCornerArg->sourceVertex + 16);
                    *(int *)((char *)thirdCornerArg + 72) = drawData[*(u8 *)((char *)thirdColourPointer + 2) + 2542];
                    *(int *)((char *)thirdCornerArg + 76) = drawData[*(u8 *)((char *)thirdColourPointer + 1) + 2542];
                    *(int *)((char *)thirdCornerArg + 80) = drawData[*(u8 *)thirdColourPointer + 2542];
                    thirdCornerArg->colour = thirdColourPointer->colourWord;
                    thirdCornerArg->converted = 0;
                }
                if (myFlagsAny & 0x100) {
                    ClipTriangleToDepth(firstCornerArg, secondCornerArg, thirdCornerArg, 4, thisDepthClipper, drawData);
                } else if (myFlagsAny & 0x20) {
                    ClipTriangleToDepth(firstCornerArg, secondCornerArg, thirdCornerArg, 5, thisDepthClipper, drawData);
                } else {
                    ClipTriangleToDepth(firstCornerArg, secondCornerArg, thirdCornerArg, 4, thisDepthClipper, drawData);
                }
                depthCorners = thisDepthClipper->cornerTotal;
                if (depthCorners >= 3) {
                    for (theDepthIndex = 0; theDepthIndex < depthCorners; theDepthIndex++) {
                        curDepthCorner = (SoftScreenVertex *)thisDepthClipper->cornerList[theDepthIndex];
                        ProjectDepthClippedCorner(curDepthCorner, viewData, (int)drawData + 340, drawData);
                    }
                    spaceFan = (TriangleFanEntry *)triangleFanCorners;
                    for (theDepthIndex = depthCorners - 2; theDepthIndex > 0; theDepthIndex--) {
                        DrawClippedTriangle(0, bothSides, (SoftScreenVertex *)thisDepthClipper->cornerList[spaceFan->firstNumber], (SoftScreenVertex *)thisDepthClipper->cornerList[spaceFan->secondNumber], (SoftScreenVertex *)thisDepthClipper->cornerList[spaceFan->thirdNumber], (int)routinesPtr, drawData);
                        spaceFan++;
                    }
                }
            }
        } else {
            if ((firstCornerArg->screenX - secondCornerArg->screenX) * (thirdCornerArg->screenY - secondCornerArg->screenY) < (firstCornerArg->screenY - secondCornerArg->screenY) * (thirdCornerArg->screenX - secondCornerArg->screenX)) {
                oneSeen = 1;
            } else if (bothSides) {
                swapped = firstCornerArg;
                firstCornerArg = thirdCornerArg;
                thirdCornerArg = swapped;
                oneSeen = 1;
            } else {
                oneSeen = 0;
            }
            if (oneSeen) {
                if (0) {
                    oneTriangle->firstCorner = firstCornerArg;
                    oneTriangle->secondCorner = secondCornerArg;
                    oneTriangle->thirdCorner = thirdCornerArg;
                    DrawTriangleOutline(0xffff, oneTriangle, this_graphics);
                }
                pictureClipper = (TriangleClipper *)((int)drawData + 400);
                ClipTriangleToPicture(myFlagsAny, firstCornerArg, secondCornerArg, thirdCornerArg, 3, pictureClipper);
                curPictureCorners = pictureClipper->cornerTotal;
                if (curPictureCorners >= 3) {
                    oneTriangle->firstCorner = firstCornerArg;
                    oneTriangle->secondCorner = secondCornerArg;
                    oneTriangle->thirdCorner = thirdCornerArg;
                    if (!firstCornerArg->visible) {
                        ((int (*)(int, int))routinesPtr->finishVertex)((int)firstCornerArg, (int)drawData);
                    }
                    if (!secondCornerArg->visible) {
                        ((int (*)(int, int))routinesPtr->finishVertex)((int)secondCornerArg, (int)drawData);
                    }
                    if (!thirdCornerArg->visible) {
                        ((int (*)(int, int))routinesPtr->finishVertex)((int)thirdCornerArg, (int)drawData);
                    }
                    ((int (*)(int, int, int))routinesPtr->startTriangle)(gradient, rasterState, (int)oneTriangle);
                    for (thisCornerIndex = 0; thisCornerIndex < curPictureCorners; thisCornerIndex++) {
                        cutCorner = (SoftScreenVertex *)pictureClipper->cornerList[thisCornerIndex];
                        if (cutCorner->visible) {
                            finishedCornersBuffer[thisCornerIndex] = (int)cutCorner;
                        } else {
                            ((int (*)(int, int, int, int, int))routinesPtr->finishClipCorner)(gradient, rasterState, (int)firstCornerArg, (int)cutCorner, (int)drawData);
                            finishedCornersBuffer[thisCornerIndex] = (int)cutCorner;
                        }
                    }
                    myFanEntry = (TriangleFanEntry *)triangleFanCorners;
                    for (thisCornerIndex = curPictureCorners - 2; thisCornerIndex > 0; thisCornerIndex--) {
                        ((int (*)(int, int, int, int, int))routinesPtr->drawTriangle)(finishedCornersBuffer[myFanEntry->firstNumber], finishedCornersBuffer[myFanEntry->secondNumber], finishedCornersBuffer[myFanEntry->thirdNumber], (int)routinesPtr, (int)drawData);
                        myFanEntry++;
                    }
                }
            }
        }
    }
}
