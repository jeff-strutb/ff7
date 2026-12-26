/* Drawing the ground of Satan Slam in one piece: a mesh of textured triangles and quads. */
#include "satan_slam.h"
#include "gte.h"

#define gte_SetFarColor(r, g, b) __asm__ volatile("sll $12,%0,4;sll $13,%1,4;sll $14,%2,4;ctc2 $12,$21;ctc2 $13,$22;ctc2 $14,$23" : : "r"(r), "r"(g), "r"(b) : "$12", "$13", "$14")

/*
 * @routine m_satan 801B0540 DrawSatanSlamTriangles
 * WHAT IT DOES: Draws the textured triangles of the ground.
 * HOW: A face is left out when a corner lies too far out, or when it shows its back and not both sides are wanted. Its grey either is
 *      mixed with the far colour or, by an option, becomes the far colour itself. The depth of its middle gives its place in the order.
 * Entry: the work record, the points, the list with its count in front, the fade. Exit: the place behind the list; the work record's
 *        packet pointer moves on.
 */
s32 *DrawSatanSlamTriangles(GroundWork *work, u8 *points, s32 *list, s32 fade)
{
    GroundTriangle *face;
    GroundTrianglePacket *packet;
    s32 options;
    s32 count;
    s32 shift;
    s32 shade;
    s32 i;

    face = (GroundTriangle *)(list + 1);
    packet = work->packet;
    shift = 14 - work->shift;
    count = *(u16 *)list;
    options = work->options;
    for (i = 0; i < count; i++, face++) {
        COPY_PLACE(&work->corners[0], points + face->points[0]);
        COPY_PLACE(&work->corners[1], points + face->points[1]);
        COPY_PLACE(&work->corners[2], points + face->points[2]);
        gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_rtpt();
        setlen(packet, 7);
        packet->uv1 = face->uv1 | work->texturePage;
        packet->uv0 = face->uv0;
        gte_stflg(&work->flag);
        if (!(work->flag & TOO_FAR_OUT)) {
            gte_nclip();
            packet->uv2 = face->uv2;
            gte_stopz(&work->facing);
            if (work->facing > 0 || options & DRAW_BOTH_SIDES_TOO) {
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
                addPrim(&((u32 *)work->order)[work->depth >> shift], packet);
                packet++;
            }
        }
    }
    work->packet = packet;
    return (s32 *)face;
}

/*
 * @routine m_satan 801B0818 DrawSatanSlamQuads
 * WHAT IT DOES: Draws the textured quads of the ground.
 * HOW: The same as for the triangles. The fourth corner goes through the view on its own. A quad whose depth comes out as 0 is left out
 *      too.
 * Entry: the work record, the points, the list with its count in front, the fade. Exit: the place behind the list; the work record's
 *        packet pointer moves on.
 */
s32 *DrawSatanSlamQuads(GroundWork *work, u8 *points, s32 *list, s32 fade)
{
    GroundQuad *face;
    GroundQuadPacket *packet;
    s32 options;
    s32 count;
    s32 shift;
    s32 shade;
    s32 i;

    face = (GroundQuad *)(list + 1);
    packet = work->packet;
    shift = 14 - work->shift;
    count = *list;
    options = work->options;
    for (i = 0; i < count; i++, face++) {
        COPY_PLACE(&work->corners[0], points + face->points[0]);
        COPY_PLACE(&work->corners[1], points + face->points[1]);
        COPY_PLACE(&work->corners[2], points + face->points[2]);
        COPY_PLACE(&work->corners[3], points + face->points[3]);
        gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_rtpt();
        setlen(packet, 9);
        packet->uv1 = face->uv1 | work->texturePage;
        packet->uv0 = face->uv0;
        gte_stflg(&work->flag);
        if (!(work->flag & TOO_FAR_OUT)) {
            gte_nclip();
            packet->uv2 = face->uv2;
            packet->uv3 = face->uv3;
            gte_stopz(&work->facing);
            if (work->facing > 0 || options & DRAW_BOTH_SIDES_TOO) {
                gte_stsxy3(&packet->point0, &packet->point1, &packet->point2);
                gte_ldv0(&work->corners[3]);
                gte_rtps();
                gte_stsxy(&packet->point3);
                gte_avsz4();
                gte_stotz(&work->depth);
                if (work->depth > 0) {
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
                    addPrim(&((u32 *)work->order)[work->depth >> shift], packet);
                    packet++;
                }
            }
        }
    }
    work->packet = packet;
    return (s32 *)face;
}

/*
 * @routine m_satan 801B0B5C DrawSatanSlamGround
 * WHAT IT DOES: Draws the ground in one piece.
 * HOW: Finds the points and the lists of the mesh and draws triangles and quads with the stack in the fast RAM.
 * Entry: the work record with model, order table, shift, options and packet pointer; the fade. Exit: the place behind the last packet.
 */
void *DrawSatanSlamGround(GroundWork *work, s32 fade)
{
    u8 *points;
    s32 *list;

    points = (u8 *)(work->model + 1);
    list = (s32 *)(points + *work->model);
    work->texturePage = *list & 0xFFFF0000;
    SetFastStack(FAST_STACK_TOP);
    list = DrawSatanSlamTriangles(work, points, list, fade);
    DrawSatanSlamQuads(work, points, list, fade);
    ResetStack();
    return work->packet;
}
