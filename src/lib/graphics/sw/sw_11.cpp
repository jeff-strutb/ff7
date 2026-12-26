#include "game.h"

/* WHAT IT DOES: Works out the height and the slope of one edge of a triangle from the exact x
 *      of its corners. Nothing is known to use it; SetupTriangleEdge took its place.
 * HOW: The difference of x is taken from the floats, that of y from the whole rows. A table
 *      gives 1 divided by the rows. An edge along a row is not treated apart.
 * Entry: number of the upper corner, number of the lower corner, the edge, the corners, and the
 *        drawing data with the table.
 * Exit: the edge has its height, its number of rows and its slope, as a float and as a fixed
 *        point number. */
/* @implements 0x006B1F80 ff7 SetupExactTriangleEdge */
void SetupExactTriangleEdge(int topCorner, int bottomCorner, ExactTriangleEdge *edge, int *corners, float *drawData)
{
    edge->exactDeltaX = *(float *)corners[bottomCorner] - *(float *)corners[topCorner];
    edge->deltaY = *(int *)((char *)corners[bottomCorner] + 52) - *(int *)((char *)corners[topCorner] + 52);
    edge->rowTotal = edge->deltaY;
    edge->slope = edge->exactDeltaX * drawData[edge->deltaY + 3183];
    FloatToFixed64(*(int *)((char *)edge + 20), (int)edge + 24);
}

/* WHAT IT DOES: Works out the height and the slope of one edge of a triangle.
 * HOW: Both differences are taken from the whole pixels. The slope is the columns times 1
 *      divided by the rows, each from a table that has no negative numbers, so the sign is
 *      worked out apart. An edge straight down has the slope 0.
 * Entry: number of the upper corner, number of the lower corner, the edge, the corners, and the
 *        drawing data with the tables.
 * Exit: the edge has its height, its number of rows and its slope, as a float and as a fixed
 *        point number. */
/* @implements 0x006B1FFD ff7 SetupTriangleEdge */
void SetupTriangleEdge(int topCorner, int bottomCorner, TriangleEdge *edge, int *corners, SoftwareDrawData *drawData)
{
    edge->deltaX = *(int *)((char *)corners[bottomCorner] + 44) - *(int *)((char *)corners[topCorner] + 44);
    edge->deltaY = *(int *)((char *)corners[bottomCorner] + 52) - *(int *)((char *)corners[topCorner] + 52);
    edge->rowTotal = edge->deltaY;
    if (!edge->deltaX) {
        edge->slope = 0.0f;
        edge->stepWhole = 0;
        edge->stepFraction = 0;
    } else {
        if (edge->deltaX >= 0) {
            edge->slope = *(float *)((char *)drawData + edge->deltaX * 4 + 0x27b8) * *(float *)((char *)drawData + edge->deltaY * 4 + 0x31bc);
        } else {
            edge->slope = -(*(float *)((char *)drawData + -edge->deltaX * 4 + 0x27b8) * *(float *)((char *)drawData + edge->deltaY * 4 + 0x31bc));
        }
        FloatToFixed64(*(int *)((char *)edge + 20), (int)edge + 24);
    }
}

/* WHAT IT DOES: Sets the first depth of the left edge of a triangle and its step from row to
 *      row.
 * HOW: The step from row to row is the change per pixel times the slope of the edge plus the
 *      change per row. Start and step are kept as fixed point numbers of 64 bits, and the
 *      present pixel begins with the start. The depth of the frame is added to the start.
 * Entry: the slope of the edge, the depth at its first corner as a float, the steps of the
 *        triangle, and the raster record.
 * Exit: the raster record has start and step. */
/* @implements 0x006B20E6 ff7 StartLeftEdgeDepth */
void StartLeftEdgeDepth(float slope, int startDepth, TriangleGradient *steps, RasterTriangle *rasterState)
{
    float depthPerRow;

    depthPerRow = steps->depthPerX * slope + steps->depthPerY;
    FloatToFixed64(startDepth, (int)rasterState + 68);
    rasterState->leftDepth += rasterState->constantDepth;
    *(Block8 *)((char *)rasterState + 84) = *(Block8 *)((char *)rasterState + 68);
    FloatToFixed64(*(int *)&depthPerRow, (int)rasterState + 76);
}

/* WHAT IT DOES: Sets the first red of the left edge of a triangle and its step from row to row.
 * HOW: The step from row to row is the change per pixel times the slope of the edge plus the
 *      change per row. Start and step are kept as fixed point numbers of 64 bits, and the
 *      present pixel begins with the start.
 * Entry: the slope of the edge, the red at its first corner as a float, the steps of the
 *        triangle, and the raster record.
 * Exit: the raster record has start and step. */
/* @implements 0x006B214D ff7 StartLeftEdgeRed */
void StartLeftEdgeRed(float slope, int startRed, TriangleGradient *steps, int rasterState)
{
    float redPerRow;

    redPerRow = steps->redPerX * slope + steps->redPerY;
    FloatToFixed64(startRed, rasterState + 188);
    *(Block8 *)((char *)rasterState + 140) = *(Block8 *)((char *)rasterState + 188);
    FloatToFixed64(*(int *)&redPerRow, rasterState + 196);
}

/* WHAT IT DOES: Sets the first green of the left edge of a triangle and its step from row to
 *      row.
 * HOW: The step from row to row is the change per pixel times the slope of the edge plus the
 *      change per row. Start and step are kept as fixed point numbers of 64 bits, and the
 *      present pixel begins with the start.
 * Entry: the slope of the edge, the green at its first corner as a float, the steps of the
 *        triangle, and the raster record.
 * Exit: the raster record has start and step. */
/* @implements 0x006B21B1 ff7 StartLeftEdgeGreen */
void StartLeftEdgeGreen(float slope, int startGreen, TriangleGradient *steps, int rasterState)
{
    float greenPerRow;

    greenPerRow = steps->greenPerX * slope + steps->greenPerY;
    FloatToFixed64(startGreen, rasterState + 204);
    *(Block8 *)((char *)rasterState + 156) = *(Block8 *)((char *)rasterState + 204);
    FloatToFixed64(*(int *)&greenPerRow, rasterState + 212);
}

/* WHAT IT DOES: Sets the first blue of the left edge of a triangle and its step from row to
 *      row.
 * HOW: The step from row to row is the change per pixel times the slope of the edge plus the
 *      change per row. Start and step are kept as fixed point numbers of 64 bits, and the
 *      present pixel begins with the start.
 * Entry: the slope of the edge, the blue at its first corner as a float, the steps of the
 *        triangle, and the raster record.
 * Exit: the raster record has start and step. */
/* @implements 0x006B2215 ff7 StartLeftEdgeBlue */
void StartLeftEdgeBlue(float slope, int startBlue, TriangleGradient *steps, int rasterState)
{
    float bluePerRow;

    bluePerRow = steps->bluePerX * slope + steps->bluePerY;
    FloatToFixed64(startBlue, rasterState + 220);
    *(Block8 *)((char *)rasterState + 172) = *(Block8 *)((char *)rasterState + 220);
    FloatToFixed64(*(int *)&bluePerRow, rasterState + 228);
}

/* WHAT IT DOES: Sets the first place across the texture of the left edge of a triangle and its
 *      step from row to row.
 * HOW: The step from row to row is the change per pixel times the slope of the edge plus the
 *      change per row. Start and step are kept as fixed point numbers of 64 bits, and the
 *      present pixel begins with the start.
 * Entry: the slope of the edge, the place across the texture at its first corner as a float,
 *        the steps of the triangle, and the raster record.
 * Exit: the raster record has start and step. */
/* @implements 0x006B2279 ff7 StartLeftEdgeU */
void StartLeftEdgeU(float slope, int startU, TriangleGradient *steps, int rasterState)
{
    float uPerRow;

    uPerRow = steps->uPerX * slope + steps->uPerY;
    FloatToFixed64(startU, rasterState + 236);
    *(Block8 *)((char *)rasterState + 108) = *(Block8 *)((char *)rasterState + 236);
    FloatToFixed64(*(int *)&uPerRow, rasterState + 244);
}

/* WHAT IT DOES: Sets the first place down the texture of the left edge of a triangle and its
 *      step from row to row.
 * HOW: The step from row to row is the change per pixel times the slope of the edge plus the
 *      change per row. Start and step are kept as fixed point numbers of 64 bits, and the
 *      present pixel begins with the start.
 * Entry: the slope of the edge, the place down the texture at its first corner as a float, the
 *        steps of the triangle, and the raster record.
 * Exit: the raster record has start and step. */
/* @implements 0x006B22D7 ff7 StartLeftEdgeV */
void StartLeftEdgeV(float slope, int startV, TriangleGradient *steps, int rasterState)
{
    float vPerRow;

    vPerRow = steps->vPerX * slope + steps->vPerY;
    FloatToFixed64(startV, rasterState + 252);
    *(Block8 *)((char *)rasterState + 124) = *(Block8 *)((char *)rasterState + 252);
    FloatToFixed64(*(int *)&vPerRow, rasterState + 260);
}
