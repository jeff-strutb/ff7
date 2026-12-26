/* Drawing meshes without the battle's own routine: the shaded dolphin, and the stage's ground with its colour set for each face. A face names
   its points by their distance in bytes from the first one. */
#include "tifa.h"

typedef struct {
    u16 points[3];              /* 00 */
    u16 unk06;                  /* 06 */
    u32 colours[3];             /* 08 */
} ShadedTriangle;

typedef struct {
    u16 points[3];              /* 00 */
    u8 shade;                   /* 06 */
    u8 unk07;                   /* 07 */
    u32 uv0;                    /* 08: with the palette */
    u16 uv1, uv2;               /* 0C */
} TexturedTriangle;

typedef struct {
    u16 points[4];              /* 00 */
    u32 uv0;                    /* 08: with the palette */
    u16 uv1, uv2, uv3;          /* 0C */
    u8 shade;                   /* 12 */
    u8 unk13;                   /* 13 */
} TexturedQuad;

/* The drawing commands, with texture places as words. */
typedef struct {
    u32 tag;
    u8 red, green, blue, code;
    u32 point0, uv0;
    u32 point1, uv1;
    u32 point2;
    u16 uv2, pad2;
} PsxTexturedTriangle;

typedef struct {
    u32 tag;
    u8 red, green, blue, code;
    u32 point0, uv0;
    u32 point1, uv1;
    u32 point2;
    u16 uv2, pad2;
    u32 point3;
    u16 uv3, pad3;
} PsxTexturedQuad;

extern s32 *DrawDolphinFaces(ModelDrawWork *work, u8 *points, s32 *list, s32 fade);
extern s32 *TifaMeshTrianglesDraw(ModelDrawWork *work, u8 *points, s32 *list, s32 fade);
extern s32 *TifaMeshQuadsDraw(ModelDrawWork *work, u8 *points, s32 *list, s32 fade);

/*
 * @routine m_tifa 801B05A8 DrawDolphinFaces
 * WHAT IT DOES: Draws the faces of the dolphin: triangles with a colour at each corner.
 * HOW: A face that shows its back is left out. The colours go towards the far colour by the fade, and a face that fades is half
 *      clear. The depth of its middle gives its place in the order.
 * Entry: the work record, the points, the list with its count in front, the fade. Exit: the place behind the list; the work
 *        record's packet pointer moves on.
 */
s32 *DrawDolphinFaces(ModelDrawWork *work, u8 *points, s32 *list, s32 fade)
{
    ShadedTriangle *face;
    POLY_G3 *packet;
    s32 count;
    s32 shift;
    s32 i;

    face = (ShadedTriangle *)(list + 1);
    packet = work->packet;
    shift = 14 - work->shift;
    count = *list;
    for (i = 0; i < count; i++, face++) {
        gte_ldv3(points + face->points[0], points + face->points[1], points + face->points[2]);
        gte_rtpt();
        gte_nclip();
        gte_stopz(&work->facing);
        if (work->facing > 0) {
            gte_stsxy3(&packet->x0, &packet->x1, &packet->x2);
            gte_avsz3();
            gte_stotz(&work->depth);
            gte_ldrgb3(&face->colours[0], &face->colours[1], &face->colours[2]);
            gte_lddp(fade);
            gte_dpct();
            gte_strgb3(&packet->r0, &packet->r1, &packet->r2);
            setlen(packet, 6);
            if (fade) {
                setcode(packet, 0x32);
            } else {
                setcode(packet, 0x30);
            }
            addPrim(&work->order[work->depth >> shift], packet);
            packet++;
        }
    }
    work->packet = packet;
    return (s32 *)face;
}

/*
 * @routine m_tifa 801B0750 DrawDolphinModel
 * WHAT IT DOES: Draws one shape of the dolphin.
 * HOW: Finds the list of faces behind the model's own points, which are not used: the points come from the shape that the caller
 *      chose. The stack goes to the fast RAM while the faces are drawn.
 * Entry: the work record, the fade. Exit: the place behind the last packet.
 */
void *DrawDolphinModel(ModelDrawWork *work, s32 fade)
{
    u8 *points;
    s32 *list;

    list = (s32 *)(*work->model + 4 + (u8 *)work->model);
    work->texturePage = *list & 0xFFFF0000;
    points = work->points;
    SetSpadStack(SPAD_STACK);
    DrawDolphinFaces(work, points, list + 2, fade);
    ResetSpadStack();
    return work->packet;
}

/*
 * @routine m_tifa 801B07C8 TifaMeshTrianglesDraw
 * WHAT IT DOES: Draws the textured triangles of a mesh.
 * HOW: A face is left out when a corner lies too far out, or when it shows its back and not both sides are wanted. Its grey either is mixed
 *      with the far colour or, by an option, becomes the far colour itself. The depth of its middle gives its place in the
 *      order.
 * Entry: the work record, the points, the list with its count in front, the fade. Exit: the place behind the list; the work
 *        record's packet pointer moves on.
 */
s32 *TifaMeshTrianglesDraw(ModelDrawWork *work, u8 *points, s32 *list, s32 fade)
{
    TexturedTriangle *face;
    PsxTexturedTriangle *packet;
    s32 options;
    s32 count;
    s32 shift;
    s32 shade;
    s32 i;

    face = (TexturedTriangle *)(list + 1);
    packet = work->packet;
    shift = 14 - work->shift;
    count = *(u16 *)list;
    options = work->options;
    for (i = 0; i < count; i++, face++) {
        gte_ldv3(points + face->points[0], points + face->points[1], points + face->points[2]);
        gte_rtpt();
        setlen(packet, 7);
        packet->uv1 = face->uv1 | work->texturePage;
        packet->uv0 = face->uv0;
        gte_stflg(&work->flag);
        if (!(work->flag & TOO_FAR_OUT)) {
            gte_nclip();
            packet->uv2 = face->uv2;
            gte_stopz(&work->facing);
            if (work->facing > 0 || options & DRAW_BOTH_SIDES) {
                gte_stsxy3(&packet->point0, &packet->point1, &packet->point2);
                gte_avsz3();
                gte_stotz(&work->depth);
                shade = face->shade;
                if (options & DRAW_FAR_COLOUR_FROM_FACE) {
                    gte_SetFarColor(shade, shade, shade);
                } else {
                    work->colour = shade << 16 | shade << 8 | shade;
                }
                gte_ldrgb(&work->colour);
                gte_lddp(fade);
                gte_dpcs();
                gte_strgb(&packet->red);
                setcode(packet, 0x24);
                addPrim(&work->order[work->depth >> shift], packet);
                packet++;
            }
        }
    }
    work->packet = packet;
    return (s32 *)face;
}

/*
 * @routine m_tifa 801B09FC TifaMeshQuadsDraw
 * WHAT IT DOES: Draws the textured quads of a mesh.
 * HOW: The same as for the triangles. The fourth corner is copied to the work record and goes through the view on its own.
 * Entry: the work record, the points, the list with its count in front, the fade. Exit: the place behind the list; the work
 *        record's packet pointer moves on.
 */
s32 *TifaMeshQuadsDraw(ModelDrawWork *work, u8 *points, s32 *list, s32 fade)
{
    TexturedQuad *face;
    PsxTexturedQuad *packet;
    s32 options;
    s32 count;
    s32 shift;
    s32 shade;
    s32 i;

    face = (TexturedQuad *)(list + 1);
    packet = work->packet;
    shift = 14 - work->shift;
    count = *list;
    options = work->options;
    for (i = 0; i < count; i++, face++) {
        gte_ldv3(points + face->points[0], points + face->points[1], points + face->points[2]);
        gte_rtpt();
        COPY_PLACE(&work->corner, points + face->points[3]);
        setlen(packet, 9);
        packet->uv1 = face->uv1 | work->texturePage;
        packet->uv0 = face->uv0;
        gte_stflg(&work->flag);
        if (!(work->flag & TOO_FAR_OUT)) {
            gte_nclip();
            packet->uv2 = face->uv2;
            packet->uv3 = face->uv3;
            gte_stopz(&work->facing);
            if (work->facing > 0 || options & DRAW_BOTH_SIDES) {
                gte_stsxy3(&packet->point0, &packet->point1, &packet->point2);
                gte_ldv0(&work->corner);
                gte_rtps();
                gte_stsxy(&packet->point3);
                gte_avsz4();
                gte_stotz(&work->depth);
                shade = face->shade;
                if (options & DRAW_FAR_COLOUR_FROM_FACE) {
                    gte_SetFarColor(shade, shade, shade);
                } else {
                    work->colour = shade << 16 | shade << 8 | shade;
                }
                gte_ldrgb(&work->colour);
                gte_lddp(fade);
                gte_dpcs();
                gte_strgb(&packet->red);
                setcode(packet, 0x2C);
                addPrim(&work->order[work->depth >> shift], packet);
                packet++;
            }
        }
    }
    work->packet = packet;
    return (s32 *)face;
}

/*
 * @routine m_tifa 801B0CA4 TifaMeshDraw
 * WHAT IT DOES: Draws a mesh of textured triangles and quads.
 * HOW: The points come first in the model, then the triangles with the texture page, then the quads. The stack goes to the
 *      fast RAM while the faces are drawn.
 * Entry: the work record, the fade. Exit: the place behind the last packet.
 */
void *TifaMeshDraw(ModelDrawWork *work, s32 fade)
{
    u8 *points;
    s32 *list;
    s32 size;

    points = (u8 *)work->model;
    size = *(s32 *)points;
    points += 4;
    list = (s32 *)&points[size];
    work->texturePage = *list & 0xFFFF0000;
    SetSpadStack(SPAD_STACK);
    list = TifaMeshTrianglesDraw(work, points, list, fade);
    TifaMeshQuadsDraw(work, points, list, fade);
    ResetSpadStack();
    return work->packet;
}
