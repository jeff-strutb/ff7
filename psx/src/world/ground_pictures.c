/* Pictures that lie flat on the ground of the world map: the shadows of the models and the pieces of the snake. */
#include "world_models.h"
#include "gte.h"
#include "gpu_values.h"
#include "world_gte.h"
#include "picture_gte.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))

extern u32 *world_ordering_table;

void SetWorldPointMatrix(SVECTOR *);
void RotMatrix(SVECTOR *, MATRIX *);
void MulRotMatrix0(MATRIX *, MATRIX *);
void SetRotMatrix(MATRIX *);

/*
 * @routine world 800B58F8 GroundPictureMakeShadow
 * WHAT IT DOES: Makes the shadow of a model, for both picture buffers.
 * HOW: A polygon that is taken from the picture, with the colours at 64,499 and a part of the texture at 576,256.
 * Entry: the two polygons, the part of the texture. Exit: nothing.
 */
void GroundPictureMakeShadow(POLY_FT4 *poly, RECT *part)
{
    s32 i;

    if (poly && part) {
        for (i = 0; i < 2; i++) {
            setlen(poly, 9);
            setcode(poly, 0x2C | 2);
            poly->r0 = poly->g0 = poly->b0 = 32;
            poly->clut = GetClut(64, 499);
            poly->tpage = GetTPage(0, 2, 576, 256);
            poly->u0 = poly->u2 = part->x;
            poly->v0 = poly->v1 = part->y;
            poly->u1 = poly->u3 = part->x + part->w;
            poly->v2 = poly->v3 = part->y + part->h;
            poly++;
        }
    }
}

/*
 * @routine world 800B59F4 DrawWorldGroundQuad
 * WHAT IT DOES: Draws a picture flat on the ground.
 * HOW: Turns the four corners by the angle and by the view and brings them to the screen. The place, from the middle
 *      of the view, stands in the free halves of the polygon. It is laid at the depth of its nearest corner.
 * Entry: half the width, half the length, the height, the angle, the polygon, what is added to its lines on the
 *        screen. Exit: nothing.
 */
void DrawWorldGroundQuad(s16 w, s16 h, s16 height, s16 turn, POLY_FT4 *poly, s16 lower)
{
    SVECTOR corner0;
    SVECTOR corner1;
    SVECTOR corner2;
    SVECTOR corner3;
    SVECTOR angles;
    SVECTOR place;
    MATRIX own;
    MATRIX both;
    s32 depth;
    s32 depth1;
    s32 depth2;

    place.vx = poly->pad1;
    place.vy = -worldViewHeight;
    place.vz = poly->pad2;
    SetWorldPointMatrix(&place);
    corner1.vx = corner3.vx = w;
    corner2.vz = corner3.vz = h;
    corner0.vx = corner2.vx = -w;
    corner0.vz = corner1.vz = -h;
    corner0.vy = corner1.vy = corner2.vy = corner3.vy = height;
    angles.vx = angles.vz = 0;
    angles.vy = turn;
    RotMatrix(&angles, &own);
    MulRotMatrix0(&own, &both);
    SetRotMatrix(&both);
    gte_LoadV3(&corner0, &corner1, &corner2);
    gte_rtpt();
    gte_StoreXY3(&poly->x0, &poly->x1, &poly->x2);
    gte_StoreZ3(&depth, &depth1, &depth2);
    depth = MIN(MIN(depth, depth1), depth2);
    gte_LoadV0(&corner3);
    gte_rtps();
    gte_StoreXY(&poly->x3);
    poly->y0 += lower;
    poly->y1 += lower;
    poly->y2 += lower;
    poly->y3 += lower;
    gte_StoreZ(&depth1);
    depth = MIN(depth, depth1) >> 4;
    if (depth >= 0 && depth < 0x1000) {
        addPrim(world_ordering_table + depth, poly);
    }
}
