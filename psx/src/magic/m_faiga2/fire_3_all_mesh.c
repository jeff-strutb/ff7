/* Drawing the blast of Fire 3 on all targets. A model is the size of its corners in bytes, the corners, and four lists of faces: triangles and quads
 * with a texture, then the same with colours. Each list begins with its count. A face names its corners by their distance in bytes from the first
 * one. All faces go to the far colour together. */
#include "fire_3_all.h"
#include "gte.h"

typedef struct {
    u16 points[3];              /* 00 */
    u16 shade;                  /* 06: the lower byte is the brightness */
    u32 uv0;                    /* 08: with the palette */
    u16 uv1, uv2;               /* 0C */
} TexturedTriangle;

typedef struct {
    u16 points[4];              /* 00 */
    u32 uv0;                    /* 08: with the palette */
    u16 uv1, uv2, uv3;          /* 0C */
    u16 shade;                  /* 12 */
} TexturedQuad;

typedef struct {
    u16 points[3];              /* 00 */
    u16 unk06;                  /* 06 */
    u32 colours[3];             /* 08 */
} ShadedTriangle;

typedef struct {
    u16 points[4];              /* 00 */
    u32 colours[4];             /* 08 */
} ShadedQuad;

/* The drawing commands, with colours and texture places as words. */
typedef struct {
    u32 tag, colour;
    u32 point0, uv0;
    u32 point1, uv1;
    u32 point2;
    u16 uv2, pad2;
} PsxTexturedTriangle;

typedef struct {
    u32 tag, colour;
    u32 point0, uv0;
    u32 point1, uv1;
    u32 point2;
    u16 uv2, pad2;
    u32 point3;
    u16 uv3, pad3;
} PsxTexturedQuad;

typedef struct {
    u32 tag;
    u32 colour0, point0;
    u32 colour1, point1;
    u32 colour2, point2;
} PsxShadedTriangle;

typedef struct {
    u32 tag;
    u32 colour0, point0;
    u32 colour1, point1;
    u32 colour2, point2;
    u32 colour3, point3;
} PsxShadedQuad;

/* Three colours at once; the kind of the packet comes from the last. */
#define gte_ldrgb3(a, b, c) __asm__ volatile("lwc2 $20,0(%0);lwc2 $21,0(%1);lwc2 $22,0(%2);lwc2 $6,0(%2)" : : "r"(a), "r"(b), "r"(c))

#define CORNER(offset) (*(SVECTOR *)(corners + (offset)))

/*
 * @routine m_faiga2 801B00A4 DrawFire3AllTexturedTriangles
 * WHAT IT DOES: Draws the triangles with a texture of the blast.
 * HOW: For each face copies its corners to the work area and projects them. A face that shows its front gets its brightness, brought nearer to the
 *      far colour, and is drawn half clear; its middle depth gives its place in the order.
 * Entry: the work area, the corners of the model, the list of the faces, how far the colours go to the far colour. Exit: the list that follows; the
 *        packet pointer in the work area moves on.
 */
void *DrawFire3AllTexturedTriangles(BlastDrawWork *work, u8 *corners, s32 *list, s32 fade)
{
    s32 count;
    s32 i;
    PsxTexturedTriangle *packet;
    TexturedTriangle *face;
    s32 shift;
    s32 shade;

    count = *list & 0xFFFF;
    shift = 14 - work->depthShift;
    face = (TexturedTriangle *)(list + 1);
    packet = work->packet;
    for (i = 0; i < count; i++, face++) {
        work->corner0 = CORNER(face->points[0]);
        work->corner1 = CORNER(face->points[1]);
        work->corner2 = CORNER(face->points[2]);
        gte_ldv3(&work->corner0, &work->corner1, &work->corner2);
        gte_rtpt();
        setlen(packet, 7);
        packet->uv1 = face->uv1 | work->textureBits;
        packet->uv0 = face->uv0;
        gte_nclip();
        packet->uv2 = face->uv2;
        gte_stopz(&work->facing);
        if (work->facing > 0) {
            gte_stsxy3(&packet->point0, &packet->point1, &packet->point2);
            gte_avsz3();
            gte_stotz(&work->depth);
            shade = face->shade & 0xFF;
            work->shade = shade << 16 | shade << 8 | shade;
            gte_ldrgb(&work->shade);
            gte_lddp(fade);
            gte_dpcs();
            gte_strgb(&packet->colour);
            setcode(packet, 0x26);
            addPrim(&work->order[work->depth >> shift], packet);
            packet++;
        }
    }
    work->packet = packet;
    return face;
}

/*
 * @routine m_faiga2 801B0308 DrawFire3AllTexturedQuads
 * WHAT IT DOES: Draws the quads with a texture of the blast.
 * HOW: As for the triangles; the fourth corner is projected only when the face is drawn.
 * Entry: the work area, the corners of the model, the list of the faces, how far the colours go to the far colour. Exit: the list that follows; the
 *        packet pointer in the work area moves on.
 */
void *DrawFire3AllTexturedQuads(BlastDrawWork *work, u8 *corners, s32 *list, s32 fade)
{
    s32 count;
    s32 i;
    PsxTexturedQuad *packet;
    TexturedQuad *face;
    s32 shift;
    s32 shade;

    count = *list & 0xFFFF;
    shift = 14 - work->depthShift;
    face = (TexturedQuad *)(list + 1);
    packet = work->packet;
    for (i = 0; i < count; i++, face++) {
        work->corner0 = CORNER(face->points[0]);
        work->corner1 = CORNER(face->points[1]);
        work->corner2 = CORNER(face->points[2]);
        work->corner3 = CORNER(face->points[3]);
        gte_ldv3(&work->corner0, &work->corner1, &work->corner2);
        gte_rtpt();
        setlen(packet, 9);
        packet->uv1 = face->uv1 | work->textureBits;
        packet->uv0 = face->uv0;
        gte_nclip();
        packet->uv2 = face->uv2;
        packet->uv3 = face->uv3;
        gte_stopz(&work->facing);
        if (work->facing > 0) {
            gte_stsxy3(&packet->point0, &packet->point1, &packet->point2);
            gte_ldv0(&work->corner3);
            gte_rtps();
            gte_stsxy(&packet->point3);
            gte_avsz4();
            gte_stotz(&work->depth);
            shade = face->shade & 0xFF;
            work->shade = shade << 16 | shade << 8 | shade;
            gte_ldrgb(&work->shade);
            gte_lddp(fade);
            gte_dpcs();
            gte_strgb(&packet->colour);
            setcode(packet, 0x2E);
            addPrim(&work->order[work->depth >> shift], packet);
            packet++;
        }
    }
    work->packet = packet;
    return face;
}

/*
 * @routine m_faiga2 801B05CC DrawFire3AllShadedTriangles
 * WHAT IT DOES: Draws the triangles with a colour at each corner of the blast.
 * HOW: As for those with a texture; the three colours go to the far colour at once. The count of this list is a whole word.
 * Entry: the work area, the corners of the model, the list of the faces, how far the colours go to the far colour. Exit: the list that follows; the
 *        packet pointer in the work area moves on.
 */
void *DrawFire3AllShadedTriangles(BlastDrawWork *work, u8 *corners, s32 *list, s32 fade)
{
    s32 count;
    s32 i;
    PsxShadedTriangle *packet;
    ShadedTriangle *face;
    s32 shift;

    count = *list;
    shift = 14 - work->depthShift;
    face = (ShadedTriangle *)(list + 1);
    packet = work->packet;
    for (i = 0; i < count; i++, face++) {
        work->corner0 = CORNER(face->points[0]);
        work->corner1 = CORNER(face->points[1]);
        work->corner2 = CORNER(face->points[2]);
        gte_ldv3(&work->corner0, &work->corner1, &work->corner2);
        gte_rtpt();
        packet->colour0 = face->colours[0];
        packet->colour1 = face->colours[1];
        packet->colour2 = face->colours[2];
        gte_nclip();
        gte_stopz(&work->facing);
        if (work->facing > 0) {
            gte_stsxy3(&packet->point0, &packet->point1, &packet->point2);
            gte_avsz3();
            gte_stotz(&work->depth);
            gte_ldrgb3(&face->colours[0], &face->colours[1], &face->colours[2]);
            gte_lddp(fade);
            gte_dpct();
            gte_strgb3(&packet->colour0, &packet->colour1, &packet->colour2);
            setlen(packet, 6);
            setcode(packet, 0x32);
            addPrim(&work->order[work->depth >> shift], packet);
            packet++;
        }
    }
    work->packet = packet;
    return face;
}

/*
 * @routine m_faiga2 801B082C DrawFire3AllShadedQuads
 * WHAT IT DOES: Draws the quads with a colour at each corner of the blast.
 * HOW: As for the triangles; the fourth colour goes to the far colour by itself.
 * Entry: the work area, the corners of the model, the list of the faces, how far the colours go to the far colour. Exit: the list that follows; the
 *        packet pointer in the work area moves on.
 */
void *DrawFire3AllShadedQuads(BlastDrawWork *work, u8 *corners, s32 *list, s32 fade)
{
    s32 count;
    s32 i;
    PsxShadedQuad *packet;
    ShadedQuad *face;
    s32 shift;

    count = *list & 0xFFFF;
    shift = 14 - work->depthShift;
    face = (ShadedQuad *)(list + 1);
    packet = work->packet;
    for (i = 0; i < count; i++, face++) {
        work->corner0 = CORNER(face->points[0]);
        work->corner1 = CORNER(face->points[1]);
        work->corner2 = CORNER(face->points[2]);
        work->corner3 = CORNER(face->points[3]);
        gte_ldv3(&work->corner0, &work->corner1, &work->corner2);
        gte_rtpt();
        packet->colour0 = face->colours[0];
        packet->colour1 = face->colours[1];
        packet->colour2 = face->colours[2];
        packet->colour3 = face->colours[3];
        gte_nclip();
        gte_stopz(&work->facing);
        if (work->facing > 0) {
            gte_stsxy3(&packet->point0, &packet->point1, &packet->point2);
            gte_ldv0(&work->corner3);
            gte_rtps();
            gte_stsxy(&packet->point3);
            gte_avsz4();
            gte_stotz(&work->depth);
            gte_ldrgb3(&face->colours[0], &face->colours[1], &face->colours[2]);
            gte_lddp(fade);
            gte_dpct();
            gte_strgb3(&packet->colour0, &packet->colour1, &packet->colour2);
            gte_ldrgb(&face->colours[3]);
            gte_lddp(fade);
            gte_dpcs();
            gte_strgb(&packet->colour3);
            setlen(packet, 8);
            setcode(packet, 0x3A);
            addPrim(&work->order[work->depth >> shift], packet);
            packet++;
        }
    }
    work->packet = packet;
    return face;
}

/*
 * @routine m_faiga2 801B0B08 DrawFire3AllModel
 * WHAT IT DOES: Draws all faces of the blast.
 * HOW: The first list also holds the texture page, in the upper half of its count. The stack stands at the end of the fast RAM while the four lists
 *      are drawn.
 * Entry: the work area, with the model, the order, the shift and the packet pointer; how far the colours go to the far colour. Exit: the place behind
 *        the last packet.
 */
void *DrawFire3AllModel(BlastDrawWork *work, s32 fade)
{
    u8 *corners;
    s32 *list;

    corners = (u8 *)(work->model + 1);
    list = (s32 *)(corners + *work->model);
    work->textureBits = *list & ~0xFFFF;
    work->alwaysZero = 0;
    SetFastStack(FAST_STACK_TOP);
    list = DrawFire3AllTexturedTriangles(work, corners, list, fade);
    list = DrawFire3AllTexturedQuads(work, corners, list, fade);
    list = DrawFire3AllShadedTriangles(work, corners, list, fade);
    list = DrawFire3AllShadedQuads(work, corners, list, fade);
    ResetStack();
    return work->packet;
}
