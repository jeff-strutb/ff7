/* The mesh of the rings that go round the targets of the summon Hades. */
#include "hades.h"
#include "gte.h"

typedef struct {
    u16 points[4];              /* 00: in bytes from the first point */
    CVECTOR shades[4];          /* 08: red says how bright the corner is, 128 is all */
} RingQuad;

typedef struct {
    u32 tag;
    u32 colour0, point0;
    u32 colour1, point1;
    u32 colour2, point2;
    u32 colour3, point3;
} RingQuadPacket;

#define MESH_POINT(place) (*(SVECTOR *)(points + (place)))

/* The colour of a corner: the ring's own, made as dark as the corner asks for, then on its way to the next colour. */
#define MIX_CORNER(brightness, colour) \
    shade = (brightness); \
    if (shade) { \
        dark = 0x1000 - shade * 32; \
        SetFarColor(0, 0, 0); \
        gte_ldrgb(&work->ringColour); \
        gte_lddp(dark); \
        gte_dpcs(); \
        gte_strgb(&work->outer.now); \
        SetFarColor(work->nextRingColour.part.r, work->nextRingColour.part.g, work->nextRingColour.part.b); \
        gte_ldrgb(&work->outer.now); \
        gte_lddp(part); \
        gte_dpcs(); \
        gte_strgb(&(colour)); \
    } else { \
        (colour) = 0; \
    }

/*
 * @routine m_hades 801B14A0 DrawHadesRingQuads
 * WHAT IT DOES: Draws the shaded quads of a ring.
 * HOW: The colours come from the ring, not from the mesh, which only says how bright each corner is. Both sides are drawn, half
 *      clear. Nothing is left out for being too far away.
 * Entry: the working memory with the ring's two colours, the points, the list of quads, how far the first colour goes to the
 *        second. Exit: the end of the list; the packet pointer in the working memory moves on.
 */
s32 *DrawHadesRingQuads(HadesWork *work, u8 *points, s32 *list, s32 part)
{
    RingQuadPacket *packet;
    s32 count;
    s32 dark;
    s32 shade;
    s32 i;
    s32 shift;
    RingQuad *face;

    count = *list;
    shift = 14 - work->shift;
    face = (RingQuad *)(list + 1);
    packet = work->packet;
    for (i = 0; i < count; i++, face++) {
        work->corners[0] = MESH_POINT(face->points[0]);
        work->corners[1] = MESH_POINT(face->points[1]);
        work->corners[2] = MESH_POINT(face->points[2]);
        work->corners[3] = MESH_POINT(face->points[3]);
        gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_rtpt();
        gte_nclip();
        gte_stopz(&work->facing);
        if (work->facing) {
            gte_stsxy3(&packet->point0, &packet->point1, &packet->point2);
            gte_ldv0(&work->corners[3]);
            gte_rtps();
            gte_stsxy(&packet->point3);
            gte_avsz4();
            gte_stotz(&work->depth);
            MIX_CORNER(face->shades[0].r, packet->colour0);
            MIX_CORNER(face->shades[1].r, packet->colour1);
            MIX_CORNER(face->shades[2].r, packet->colour2);
            MIX_CORNER(face->shades[3].r, packet->colour3);
            setlen(packet, 8);
            setcode(packet, 0x3A);
            addPrim(&work->order[work->depth >> shift], packet);
            packet++;
        }
    }
    work->packet = packet;
    return (s32 *)face;
}

/*
 * @routine m_hades 801B1940 DrawHadesRing
 * WHAT IT DOES: Draws a ring.
 * HOW: The mesh has shaded quads only, so the three empty lists before them are skipped. The stack is in the fast RAM
 *      while they are drawn.
 * Entry: the working memory with model, order table, shift, packet pointer and the two colours; how far the first colour goes to
 *        the second. Exit: the place behind the last packet.
 */
void *DrawHadesRing(HadesWork *work, s32 part)
{
    u8 *points;
    s32 *list;

    points = (u8 *)(work->model + 1);
    list = (s32 *)(points + *work->model);
    work->texturePage = *list & ~0xFFFF;
    SetFastStack(FAST_STACK_TOP);
    DrawHadesRingQuads(work, points, list + 3, part);
    ResetStack();
    return work->packet;
}
