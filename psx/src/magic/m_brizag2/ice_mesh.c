/* Drawing a model of ice while it is whole. A model is the length of its points in bytes, the points, and four lists of faces: triangles and quads
 * with a texture, then the same with colours. Each list begins with its count. All faces go to the far colour together. */
#include "ice3_all.h"

/* Three colours at once; the kind of the packet comes from the last. */
#define gte_ldrgb3(a, b, c) __asm__ volatile("lwc2 $20,0(%0);lwc2 $21,0(%1);lwc2 $22,0(%2);lwc2 $6,0(%2)" : : "r"(a), "r"(b), "r"(c))

/*
 * @routine m_brizag2 801B048C DrawIce3AllTexturedTriangles
 * WHAT IT DOES: Draws the triangles with a texture of a model of ice.
 * HOW: Copies the corners of each face to the work area and projects them. A face that is turned to the camera gets its brightness, brought nearer to
 *      the far colour. The depth of its middle gives its place in the order.
 * Entry: the work area, the points, the list of faces, how far the colours go to the far colour. Exit: where the list ends; the packet pointer in the
 *        work area moves on.
 */
void *DrawIce3AllTexturedTriangles(IceWork *work, u8 *points, s32 *list, s32 fade)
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
        work->corners[0] = *CORNER(points, face, 0);
        work->corners[1] = *CORNER(points, face, 1);
        work->corners[2] = *CORNER(points, face, 2);
        gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_rtpt();
        setlen(packet, 7);
        packet->uv1 = face->uv1 | work->texturePage;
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
            setcode(packet, face->shade >> 8 | 0x24);
            addPrim(&work->order[work->depth >> shift], packet);
            packet++;
        }
    }
    work->packet = packet;
    return face;
}

/*
 * @routine m_brizag2 801B06F8 DrawIce3AllTexturedQuads
 * WHAT IT DOES: Draws the quads with a texture of a model of ice.
 * HOW: As for the triangles; the fourth corner is projected only when the face is drawn.
 * Entry: the work area, the points, the list of faces, how far the colours go to the far colour. Exit: where the list ends; the packet pointer in the
 *        work area moves on.
 */
void *DrawIce3AllTexturedQuads(IceWork *work, u8 *points, s32 *list, s32 fade)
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
        work->corners[0] = *CORNER(points, face, 0);
        work->corners[1] = *CORNER(points, face, 1);
        work->corners[2] = *CORNER(points, face, 2);
        work->corners[3] = *CORNER(points, face, 3);
        gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_rtpt();
        setlen(packet, 9);
        packet->uv1 = face->uv1 | work->texturePage;
        packet->uv0 = face->uv0;
        gte_nclip();
        packet->uv2 = face->uv2;
        packet->uv3 = face->uv3;
        gte_stopz(&work->facing);
        if (work->facing > 0) {
            gte_stsxy3(&packet->point0, &packet->point1, &packet->point2);
            gte_ldv0(&work->corners[3]);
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
            setcode(packet, face->shade >> 8 | 0x2C);
            addPrim(&work->order[work->depth >> shift], packet);
            packet++;
        }
    }
    work->packet = packet;
    return face;
}

/*
 * @routine m_brizag2 801B09C4 DrawIce3AllShadedTriangles
 * WHAT IT DOES: Draws the triangles with a colour at each corner of a model of ice.
 * HOW: As for those with a texture; the three colours go to the far colour at once. The count of this list is a whole word.
 * Entry: the work area, the points, the list of faces, how far the colours go to the far colour. Exit: where the list ends; the packet pointer in the
 *        work area moves on.
 */
void *DrawIce3AllShadedTriangles(IceWork *work, u8 *points, s32 *list, s32 fade)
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
        work->corners[0] = *CORNER(points, face, 0);
        work->corners[1] = *CORNER(points, face, 1);
        work->corners[2] = *CORNER(points, face, 2);
        gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_rtpt();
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
            setcode(packet, face->colours[0] >> 24 | 0x30);
            addPrim(&work->order[work->depth >> shift], packet);
            packet++;
        }
    }
    work->packet = packet;
    return face;
}

/*
 * @routine m_brizag2 801B0C04 DrawIce3AllShadedQuads
 * WHAT IT DOES: Draws the quads with a colour at each corner of a model of ice.
 * HOW: As for the triangles; the fourth colour goes to the far colour by itself.
 * Entry: the work area, the points, the list of faces, how far the colours go to the far colour. Exit: where the list ends; the packet pointer in the
 *        work area moves on.
 */
void *DrawIce3AllShadedQuads(IceWork *work, u8 *points, s32 *list, s32 fade)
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
        work->corners[0] = *CORNER(points, face, 0);
        work->corners[1] = *CORNER(points, face, 1);
        work->corners[2] = *CORNER(points, face, 2);
        work->corners[3] = *CORNER(points, face, 3);
        gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_rtpt();
        gte_nclip();
        gte_stopz(&work->facing);
        if (work->facing > 0) {
            gte_stsxy3(&packet->point0, &packet->point1, &packet->point2);
            gte_ldv0(&work->corners[3]);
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
            setcode(packet, face->colours[0] >> 24 | 0x38);
            addPrim(&work->order[work->depth >> shift], packet);
            packet++;
        }
    }
    work->packet = packet;
    return face;
}

/*
 * @routine m_brizag2 801B0EB4 DrawIce3AllMesh
 * WHAT IT DOES: Draws a whole model of ice.
 * HOW: The first list also holds the texture page, in the upper half of its count. The stack stands at the end of the fast RAM while the four lists
 *      are drawn.
 * Entry: the work area with the model, the order, the shift and the packet pointer; how far the colours go to the far colour. Exit: the place behind
 *        the last packet.
 */
void *DrawIce3AllMesh(IceWork *work, s32 fade)
{
    u8 *points;
    s32 *list;

    points = (u8 *)(work->model + 1);
    list = (s32 *)(points + *work->model);
    work->texturePage = *list & ~0xFFFF;
    SetFastStack(FAST_STACK_TOP);
    list = DrawIce3AllTexturedTriangles(work, points, list, fade);
    list = DrawIce3AllTexturedQuads(work, points, list, fade);
    list = DrawIce3AllShadedTriangles(work, points, list, fade);
    list = DrawIce3AllShadedQuads(work, points, list, fade);
    ResetStack();
    return work->packet;
}
