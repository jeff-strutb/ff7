/* The sky of the world map: its coloured ground, the clouds and the picture that stands in it. */
#include "world_models.h"
#include "gte.h"
#include "world_gte.h"

#define GetTPage(tp, abr, x, y) \
    ((GetGraphType() == 1 || GetGraphType() == 2) \
        ? ((((tp) & 3) << 9) | (((abr) & 3) << 7) | (((y) & 0x300) >> 3) | (((x) & 0x3FF) >> 6)) \
        : ((((tp) & 3) << 7) | (((abr) & 3) << 5) | (((y) & 0x100) >> 4) | (((x) & 0x3FF) >> 6) | (((y) & 0x200) << 2)))
#define GetClut(x, y) (((y) << 6) | ((x) >> 4))

typedef struct {
    u32 tag;
    u32 code[2];
} DrawMode;

extern CVECTOR sky_colour_top;
extern CVECTOR sky_colour_bottom;
extern POLY_G4 sky_colour_polys[2];
extern POLY_FT4 sky_picture_polys[2];
extern DrawMode sky_colour_draw_modes[2];
extern s32 sky_horizon;
extern POLY_FT4 sky_cloud_polys[2][3];
extern s32 sky_picture_on;
extern s32 sky_clouds_shift;
extern s32 sky_clouds_turn;

s32 GetWorldBufferIndex(void);
void SetDrawMode(DrawMode *, s32, s32, s32, RECT *);
void RotateWorldOffset(SVECTOR *, s16);
void SetWorldPointMatrix(SVECTOR *);
s32 GetWorldViewRoll(void);
void RotMatrix(SVECTOR *, MATRIX *);
void SetRotMatrix(MATRIX *);
void TransMatrix(MATRIX *, VECTOR *);
void SetTransMatrix(MATRIX *);
s32 GetGraphType(void);
P_TAG *GetWorldSkyOrderEntry(void);
s32 GetWorldCurveStart(void);

/*
 * @routine world 800AE4B8 ResetWorldSky
 * WHAT IT DOES: Makes the polygon that fills the sky with colour, for both picture buffers.
 * HOW: The upper two corners have the colour of sky_colour_top, the lower two that of sky_colour_bottom.
 * Entry: nothing. Exit: the polygons and their draw modes are ready; the horizon is at 0.
 */
void ResetWorldSky(void)
{
    POLY_G4 *poly;
    s32 i;

    for (i = 0; i < 2; i++) {
        poly = &sky_colour_polys[i];
        poly->r0 = poly->r1 = sky_colour_top.r;
        poly->g0 = poly->g1 = sky_colour_top.g;
        poly->b0 = poly->b1 = sky_colour_top.b;
        poly->r2 = poly->r3 = sky_colour_bottom.r;
        poly->g2 = poly->g3 = sky_colour_bottom.g;
        poly->b2 = poly->b3 = sky_colour_bottom.b;
        setPolyG4(poly);
        SetDrawMode(&sky_colour_draw_modes[i], 0, 1, 0, NULL);
    }
    sky_horizon = 0;
}

/*
 * @routine world 800AE5B8 GetWorldSkyPolygon
 * WHAT IT DOES: Gives the polygon of the sky's colour for this frame.
 * HOW: Takes the one of the current picture buffer.
 * Entry: nothing. Exit: its address.
 */
POLY_G4 *GetWorldSkyPolygon(void)
{
    return &sky_colour_polys[GetWorldBufferIndex()];
}

/*
 * @routine world 800AE5F0 SkyColourDrawMode
 * WHAT IT DOES: Gives the draw mode that goes with the sky's colour in this frame.
 * HOW: Takes the one of the current picture buffer.
 * Entry: nothing. Exit: its address.
 */
DrawMode *SkyColourDrawMode(void)
{
    return &sky_colour_draw_modes[GetWorldBufferIndex()];
}

/*
 * @routine world 800AE628 GetWorldHorizon
 * WHAT IT DOES: Gives the line on the screen where the horizon is.
 * HOW: Reads what PlaceWorldSky worked out.
 * Entry: nothing. Exit: the line.
 */
s32 GetWorldHorizon(void)
{
    return sky_horizon;
}

/*
 * @routine world 800AE638 PlaceWorldSky
 * WHAT IT DOES: Finds the horizon and lays the polygon of the sky's colour above it.
 * HOW: Brings a point 0x4000 ahead on the ground to the screen; the horizon is 26 lines below it. The four corners
 *      are 360 wide, reach 24 lines over the top of the screen and are turned with the view's roll.
 * Entry: the view's turn. Exit: the horizon in sky_horizon.
 */
void PlaceWorldSky(s16 turn)
{
    SVECTOR corner;
    SVECTOR roll;
    VECTOR place;
    MATRIX matrix;
    s32 horizon;
    POLY_G4 *poly;

    poly = &sky_colour_polys[GetWorldBufferIndex()];
    corner.vx = 0;
    corner.vy = -worldViewHeight;
    corner.vz = -0x4000;
    RotateWorldOffset(&corner, -turn);
    SetWorldPointMatrix(&corner);
    corner.vx = corner.vy = corner.vz = 0;
    gte_LoadV0(&corner);
    gte_rtps();
    gte_StoreXY(&horizon);
    horizon = ((u32)horizon >> 16) + 26;
    sky_horizon = horizon;
    roll.vx = roll.vy = 0;
    roll.vz = GetWorldViewRoll();
    RotMatrix(&roll, &matrix);
    SetRotMatrix(&matrix);
    place.vx = 160;
    place.vy = horizon;
    place.vz = 0;
    TransMatrix(&matrix, &place);
    SetTransMatrix(&matrix);
    corner.vz = 0;
    corner.vx = -180;
    corner.vy = -horizon - 24;
    gte_LoadV0(&corner);
    gte_rt();
    gte_StoreVector(&place);
    poly->x0 = place.vx;
    poly->y0 = place.vy;
    corner.vx = 180;
    corner.vy = -horizon - 24;
    gte_LoadV0(&corner);
    gte_rt();
    gte_StoreVector(&place);
    poly->x1 = place.vx;
    poly->y1 = place.vy;
    corner.vx = -180;
    corner.vy = 0;
    gte_LoadV0(&corner);
    gte_rt();
    gte_StoreVector(&place);
    poly->x2 = place.vx;
    poly->y2 = place.vy;
    corner.vx = 180;
    corner.vy = 0;
    gte_LoadV0(&corner);
    gte_rt();
    gte_StoreVector(&place);
    poly->x3 = place.vx;
    poly->y3 = place.vy;
}

/*
 * @routine world 800AE8AC SkyCloudsInit
 * WHAT IT DOES: Makes the polygons of the clouds and of the picture in the sky, for both picture buffers.
 * HOW: Three for the clouds, half through, from the texture at 576,256 with the colours at 240,492, and one
 *      for the picture, from the texture at 704,256. The picture is off.
 * Entry: nothing. Exit: the polygons are ready.
 */
void SkyCloudsInit(void)
{
    POLY_FT4 *poly;
    s32 i;

    for (i = 0; i < 2; i++) {
        for (poly = sky_cloud_polys[i]; poly < sky_cloud_polys[i] + 3; poly++) {
            setPolyFT4(poly);
            poly->r0 = poly->g0 = poly->b0 = 64;
            poly->v0 = poly->v1 = 192;
            poly->v2 = poly->v3 = 255;
            poly->clut = GetClut(240, 492);
            setSemiTrans(poly, 1);
            poly->tpage = GetTPage(0, 1, 576, 256);
        }
        setlen(&sky_picture_polys[i], 9);
        setcode(&sky_picture_polys[i], 0x2C | 2);
        sky_picture_polys[i].tpage = GetTPage(0, 1, 704, 256);
    }
    sky_picture_on = 0;
}

/*
 * @routine world 800AEA48 DrawWorldClouds
 * WHAT IT DOES: Draws the clouds above the horizon of the world map, and the picture in the sky.
 * HOW: The clouds are a band 64 high that repeats every 256 and goes sideways when the view turns, faster from a
 *      greater distance. Eight points give its two or three pieces: one more when the seam is on the screen. The
 *      picture stays at angle 0 and is drawn only when command 848 has turned it on. All is turned with
 *      the view's roll.
 * Entry: the view's turn. Exit: nothing.
 */
void DrawWorldClouds(s16 turn)
{
    SVECTOR points[12];
    SVECTOR roll;
    VECTOR places[12];
    MATRIX matrix;
    POLY_FT4 *poly;
    POLY_FT4 *picture;
    P_TAG *order;
    s32 buffer;
    s32 distance;
    s32 top;
    s32 step;
    s32 x;
    s32 i;

    buffer = GetWorldBufferIndex();
    poly = sky_cloud_polys[buffer];
    order = GetWorldSkyOrderEntry();
    if (order) {
        distance = GetWorldCurveStart();
        if (!distance) {
            distance = 1;
        }
        top = GetWorldHorizon() - 44 - (distance >> 8);
        if (turn - sky_clouds_turn > 0x800) {
            turn -= 0x1000;
        } else if (sky_clouds_turn - turn > 0x800) {
            turn += 0x1000;
        }
        step = (turn - sky_clouds_turn) * distance / 10000;
        sky_clouds_shift -= step;
        if (sky_clouds_shift < 0) {
            sky_clouds_shift += 256;
        } else if (sky_clouds_shift >= 256) {
            sky_clouds_shift -= 256;
        }
        sky_clouds_turn = (sky_clouds_turn + step * 10000 / distance) & 0xFFF;
        points[0].vx = points[1].vx = -160;
        points[2].vx = points[3].vx = sky_clouds_shift - 352;
        points[4].vx = points[5].vx = sky_clouds_shift - 96;
        points[6].vx = points[7].vx = 160;
        points[0].vy = points[2].vy = points[4].vy = points[6].vy = top - 64;
        points[1].vy = points[3].vy = points[5].vy = points[7].vy = top;
        x = (-(turn << 20) >> 20) * (distance - 500) / 10000;
        points[8].vx = points[9].vx = x - 72;
        points[10].vx = points[11].vx = x + 72;
        points[8].vy = points[10].vy = top - 112;
        points[9].vy = points[11].vy = top - 48;
        roll.vx = roll.vy = 0;
        roll.vz = GetWorldViewRoll();
        RotMatrix(&roll, &matrix);
        SetRotMatrix(&matrix);
        matrix.t[0] = 160;
        matrix.t[1] = 40;
        SetTransMatrix(&matrix);
        for (i = 0; i < 12; i++) {
            gte_LoadV0(&points[i]);
            gte_rt();
            gte_StoreVector(&places[i]);
        }
        if (sky_clouds_shift < 192) {
            poly->x0 = places[0].vx;
            poly->x2 = places[1].vx;
            poly->x1 = places[4].vx;
            poly->x3 = places[5].vx;
            poly->y0 = places[0].vy;
            poly->y2 = places[1].vy;
            poly->y1 = places[4].vy;
            poly->y3 = places[5].vy;
            poly->u0 = poly->u2 = 192 - sky_clouds_shift;
            poly->u1 = poly->u3 = 255;
            addPrim(order, poly);
        } else {
            poly->x0 = places[0].vx;
            poly->x2 = places[1].vx;
            poly->x1 = places[2].vx;
            poly->x3 = places[3].vx;
            poly->y0 = places[0].vy;
            poly->y2 = places[1].vy;
            poly->y1 = places[2].vy;
            poly->y3 = places[3].vy;
            poly->u0 = poly->u2 = 255 - sky_clouds_shift + 192;
            poly->u1 = poly->u3 = 255;
            addPrim(order, poly);
            poly++;
            poly->x0 = places[2].vx;
            poly->x2 = places[3].vx;
            poly->x1 = places[4].vx;
            poly->x3 = places[5].vx;
            poly->y0 = places[2].vy;
            poly->y2 = places[3].vy;
            poly->y1 = places[4].vy;
            poly->y3 = places[5].vy;
            poly->u0 = poly->u2 = 0;
            poly->u1 = poly->u3 = 255;
            addPrim(order, poly);
        }
        poly++;
        poly->x0 = places[4].vx;
        poly->x2 = places[5].vx;
        poly->x1 = places[6].vx;
        poly->x3 = places[7].vx;
        poly->y0 = places[4].vy;
        poly->y2 = places[5].vy;
        poly->y1 = places[6].vy;
        poly->y3 = places[7].vy;
        poly->u0 = poly->u2 = 0;
        poly->u1 = poly->u3 = 255 - sky_clouds_shift;
        addPrim(order, poly);
        if (sky_picture_on && places[10].vx > 0 && places[8].vx < 320) {
            picture = &sky_picture_polys[buffer];
            picture->x0 = places[8].vx;
            picture->y0 = places[8].vy;
            picture->x2 = places[9].vx;
            picture->y2 = places[9].vy;
            picture->x1 = places[10].vx;
            picture->y1 = places[10].vy;
            picture->x3 = places[11].vx;
            picture->y3 = places[11].vy;
            addPrim(order, picture);
        }
    }
}
