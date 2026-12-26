/* The ground and the pillars of the summon Hades. Both are textured meshes that are drawn only up to a limit, so that they
 * can grow into view: the ground from its middle outwards, a pillar from its top downwards. */
#include "hades.h"
#include "gte.h"

typedef struct {
    u16 points[3];              /* 00: in bytes from the first point */
    u8 shade;                   /* 06 */
    u8 unk07;                   /* 07 */
    u16 uv0, palette;           /* 08 */
    u16 uv1, uv2;               /* 0C */
} CutTriangle;

typedef struct {
    u16 points[4];              /* 00: in bytes from the first point */
    u16 uv0, palette;           /* 08 */
    u16 uv1, uv2, uv3;          /* 0C */
    u8 shade;                   /* 12 */
    u8 unk13;                   /* 13 */
} CutQuad;

/* The drawing commands, with points and texture places in one piece each. */
typedef struct {
    u32 tag, colour;
    u32 point0;
    u16 uv0, palette;
    u32 point1;
    u16 uv1, texturePage;
    u32 point2;
    u16 uv2, pad2;
} CutTrianglePacket;

typedef struct {
    u32 tag, colour;
    u32 point0;
    u16 uv0, palette;
    u32 point1;
    u16 uv1, texturePage;
    u32 point2;
    u16 uv2, pad2;
    u32 point3;
    u16 uv3, pad3;
} CutQuadPacket;

#define MESH_POINT(place) (*(SVECTOR *)(points + (place)))

/*
 * @routine m_hades 801B0480 DrawHadesPillarTriangles
 * WHAT IT DOES: Draws the textured triangles of a pillar.
 * HOW: A triangle whose first corner lies at the limit or below it is left out; it is not cut. So is one with a corner too
 *      far out or one that shows its back.
 * Entry: the working memory, the points, the list of triangles, the limit. Exit: the end of the list; the packet pointer
 *        in the working memory moves on.
 */
s32 *DrawHadesPillarTriangles(HadesWork *work, u8 *points, s32 *list, s32 limit)
{
    s32 count;
    s32 i;
    CutTrianglePacket *packet;
    CutTriangle *face;
    s32 shift;
    s32 shade;

    count = *list & 0xFFFF;
    shift = 14 - work->shift;
    face = (CutTriangle *)(list + 1);
    packet = work->packet;
    for (i = 0; i < count; i++, face++) {
        work->corners[0] = MESH_POINT(face->points[0]);
        if (work->corners[0].vy >= limit) {
            continue;
        }
        work->corners[1] = MESH_POINT(face->points[1]);
        work->corners[2] = MESH_POINT(face->points[2]);
        gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_rtpt();
        shade = face->shade;
        packet->colour = shade << 16 | shade << 8 | shade;
        packet->texturePage = work->texturePage;
        packet->palette = face->palette;
        packet->uv0 = face->uv0;
        packet->uv1 = face->uv1;
        packet->uv2 = face->uv2;
        setPolyFT3(packet);
        gte_stflg(&work->flag);
        if (work->flag & TOO_FAR_OUT) {
            continue;
        }
        gte_nclip();
        gte_stopz(&work->facing);
        if (work->facing > 0) {
            gte_stsxy3(&packet->point0, &packet->point1, &packet->point2);
            gte_avsz3();
            gte_stotz(&work->depth);
            addPrim(&work->order[work->depth >> shift], packet);
            packet++;
        }
    }
    work->packet = packet;
    return (s32 *)face;
}

/*
 * @routine m_hades 801B0708 DrawHadesPillarQuads
 * WHAT IT DOES: Draws the textured quads of a pillar.
 * HOW: The first two corners are one end of a quad, the last two the other. When one end lies at the limit or below it, it
 *      is brought to one step below the limit and its texture places go with it. A quad with both ends there is left out.
 * Entry: the working memory, the points, the list of quads, the limit. Exit: the end of the list; the packet pointer in
 *        the working memory moves on.
 */
s32 *DrawHadesPillarQuads(HadesWork *work, u8 *points, s32 *list, s32 limit)
{
    s32 count;
    s32 cut;
    s32 bottom;
    s32 top;
    s32 i;
    CutQuadPacket *packet;
    CutQuad *face;
    s32 shift;
    s32 amount;

    count = *list;
    shift = 14 - work->shift;
    face = (CutQuad *)(list + 1);
    packet = work->packet;
    for (i = 0; i < count; i++, face++) {
        work->corners[0] = MESH_POINT(face->points[0]);
        work->corners[1] = MESH_POINT(face->points[1]);
        work->corners[2] = MESH_POINT(face->points[2]);
        work->corners[3] = MESH_POINT(face->points[3]);
        cut = 0;
        top = work->corners[0].vy;
        bottom = work->corners[2].vy;
        if (top >= limit) {
            cut |= 1;
        }
        if (bottom >= limit) {
            cut |= 2;
        }
        if (cut == 3) {
            continue;
        }
        work->uv[0].word = face->uv0;
        work->uv[1].word = face->uv1;
        work->uv[2].word = face->uv2;
        work->uv[3].word = face->uv3;
        if (cut == 1) {
            work->corners[0].vy = work->corners[1].vy = limit + 1;
            amount = (limit - bottom) * (work->uv[0].at.v - work->uv[2].at.v) / (top - bottom);
            work->uv[0].at.v = work->uv[2].at.v + amount;
            amount = (limit - bottom) * (work->uv[1].at.v - work->uv[3].at.v) / (top - bottom);
            work->uv[1].at.v = work->uv[3].at.v + amount;
        } else if (cut == 2) {
            work->corners[2].vy = work->corners[3].vy = limit + 1;
            amount = (limit - top) * (work->uv[2].at.v - work->uv[0].at.v) / (bottom - top);
            work->uv[2].at.v = work->uv[0].at.v + amount;
            amount = (limit - top) * (work->uv[3].at.v - work->uv[1].at.v) / (bottom - top);
            work->uv[3].at.v = work->uv[1].at.v + amount;
        }
        gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_rtpt();
        amount = face->shade;
        packet->colour = amount << 16 | amount << 8 | amount;
        packet->texturePage = work->texturePage;
        packet->palette = face->palette;
        packet->uv0 = work->uv[0].word;
        packet->uv1 = work->uv[1].word;
        packet->uv2 = work->uv[2].word;
        packet->uv3 = work->uv[3].word;
        setPolyFT4(packet);
        gte_stflg(&work->flag);
        if (work->flag & TOO_FAR_OUT) {
            continue;
        }
        gte_nclip();
        gte_stopz(&work->facing);
        if (work->facing > 0) {
            gte_stsxy3(&packet->point0, &packet->point1, &packet->point2);
            gte_ldv0(&work->corners[3]);
            gte_rtps();
            gte_stsxy(&packet->point3);
            gte_avsz4();
            gte_stotz(&work->depth);
            addPrim(&work->order[work->depth >> shift], packet);
            packet++;
        }
    }
    work->packet = packet;
    return (s32 *)face;
}

/*
 * @routine m_hades 801B0B90 DrawHadesPillar
 * WHAT IT DOES: Draws a pillar down to a limit.
 * HOW: Finds the points and the lists of the mesh and draws triangles and quads with the stack in the fast RAM.
 * Entry: the working memory with model, order table, shift and packet pointer; the limit as a height. Exit: the place
 *        behind the last packet.
 */
void *DrawHadesPillar(HadesWork *work, s32 limit)
{
    u8 *points;
    s32 *list;

    points = (u8 *)(work->model + 1);
    list = (s32 *)(points + *work->model);
    work->texturePage = (u32)(*list & ~0xFFFF) >> 16;
    SetFastStack(FAST_STACK_TOP);
    list = DrawHadesPillarTriangles(work, points, list, limit);
    list = DrawHadesPillarQuads(work, points, list, limit);
    ResetStack();
    return work->packet;
}

/*
 * @routine m_hades 801B0C24 DrawHadesGroundTriangles
 * WHAT IT DOES: Draws the textured triangles of the ground.
 * HOW: Each points at the middle with its last corner. When its first side is longer than the limit, both sides that
 *      leave that corner are cut to the limit, and their texture places with them. A triangle too far out or seen from
 *      behind is left out.
 * Entry: the working memory, the points, the list of triangles, the limit as a length. Exit: the end of the list; the
 *        packet pointer in the working memory moves on.
 */
s32 *DrawHadesGroundTriangles(HadesWork *work, u8 *points, s32 *list, s32 limit)
{
    s32 count;
    s32 secondLength;
    s32 firstLength;
    s32 i;
    CutTrianglePacket *packet;
    CutTriangle *face;
    s32 shift;
    s32 amount;

    count = *list & 0xFFFF;
    shift = 14 - work->shift;
    face = (CutTriangle *)(list + 1);
    packet = work->packet;
    for (i = 0; i < count; i++, face++) {
        work->corners[0] = MESH_POINT(face->points[0]);
        work->corners[1] = MESH_POINT(face->points[1]);
        work->corners[2] = MESH_POINT(face->points[2]);
        work->uv[0].word = face->uv0;
        work->uv[1].word = face->uv1;
        work->uv[2].word = face->uv2;
        work->sides[0].vx = work->corners[0].vx - work->corners[2].vx;
        work->sides[0].vy = 0;
        work->sides[0].vz = work->corners[0].vz - work->corners[2].vz;
        firstLength = SquareRoot0(VectorNormal(&work->sides[0], &work->sides[0]));
        work->sides[1].vx = work->corners[1].vx - work->corners[2].vx;
        work->sides[1].vy = 0;
        work->sides[1].vz = work->corners[1].vz - work->corners[2].vz;
        secondLength = SquareRoot0(VectorNormal(&work->sides[1], &work->sides[1]));
        if (firstLength > limit) {
            work->corners[0].vx = work->corners[2].vx + (limit * work->sides[0].vx >> 12);
            work->corners[0].vz = work->corners[2].vz + (limit * work->sides[0].vz >> 12);
            work->corners[1].vx = work->corners[2].vx + (limit * work->sides[1].vx >> 12);
            work->corners[1].vz = work->corners[2].vz + (limit * work->sides[1].vz >> 12);
            amount = limit * (work->uv[0].at.u - work->uv[2].at.u) / firstLength;
            work->uv[0].at.u = work->uv[2].at.u + amount;
            amount = limit * (work->uv[0].at.v - work->uv[2].at.v) / firstLength;
            work->uv[0].at.v = work->uv[2].at.v + amount;
            amount = limit * (work->uv[1].at.u - work->uv[2].at.u) / secondLength;
            work->uv[1].at.u = work->uv[2].at.u + amount;
            amount = limit * (work->uv[1].at.v - work->uv[2].at.v) / secondLength;
            work->uv[1].at.v = work->uv[2].at.v + amount;
        }
        gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_rtpt();
        amount = face->shade;
        packet->colour = amount << 16 | amount << 8 | amount;
        packet->texturePage = work->texturePage;
        packet->palette = face->palette;
        packet->uv0 = work->uv[0].word;
        packet->uv1 = work->uv[1].word;
        packet->uv2 = work->uv[2].word;
        setPolyFT3(packet);
        gte_stflg(&work->flag);
        if (work->flag & TOO_FAR_OUT) {
            continue;
        }
        gte_nclip();
        gte_stopz(&work->facing);
        if (work->facing > 0) {
            gte_stsxy3(&packet->point0, &packet->point1, &packet->point2);
            gte_avsz3();
            gte_stotz(&work->depth);
            addPrim(&work->order[work->depth >> shift], packet);
            packet++;
        }
    }
    work->packet = packet;
    return (s32 *)face;
}

/*
 * @routine m_hades 801B1144 DrawHadesGroundQuads
 * WHAT IT DOES: Draws the textured quads of the ground.
 * HOW: They are never cut: the limit is not looked at. One that is too far out or seen from behind is left out.
 * Entry: the working memory, the points, the list of quads, the limit. Exit: the end of the list; the packet pointer in
 *        the working memory moves on.
 */
s32 *DrawHadesGroundQuads(HadesWork *work, u8 *points, s32 *list, s32 limit)
{
    s32 count;
    s32 i;
    CutQuadPacket *packet;
    CutQuad *face;
    s32 shift;
    s32 shade;

    count = *list;
    shift = 14 - work->shift;
    face = (CutQuad *)(list + 1);
    packet = work->packet;
    for (i = 0; i < count; i++, face++) {
        work->corners[0] = MESH_POINT(face->points[0]);
        work->corners[1] = MESH_POINT(face->points[1]);
        work->corners[2] = MESH_POINT(face->points[2]);
        work->corners[3] = MESH_POINT(face->points[3]);
        gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_rtpt();
        shade = face->shade;
        packet->colour = shade << 16 | shade << 8 | shade;
        packet->texturePage = work->texturePage;
        packet->palette = face->palette;
        packet->uv0 = face->uv0;
        packet->uv1 = face->uv1;
        packet->uv2 = face->uv2;
        packet->uv3 = face->uv3;
        setPolyFT4(packet);
        gte_stflg(&work->flag);
        if (work->flag & TOO_FAR_OUT) {
            continue;
        }
        gte_nclip();
        gte_stopz(&work->facing);
        if (work->facing > 0) {
            gte_stsxy3(&packet->point0, &packet->point1, &packet->point2);
            gte_ldv0(&work->corners[3]);
            gte_rtps();
            gte_stsxy(&packet->point3);
            gte_avsz4();
            gte_stotz(&work->depth);
            addPrim(&work->order[work->depth >> shift], packet);
            packet++;
        }
    }
    work->packet = packet;
    return (s32 *)face;
}

/*
 * @routine m_hades 801B140C DrawHadesGround
 * WHAT IT DOES: Draws the ground out to a limit.
 * HOW: Finds the points and the lists of the mesh and draws triangles and quads with the stack in the fast RAM.
 * Entry: the working memory with model, order table, shift and packet pointer; the limit as a length. Exit: the place
 *        behind the last packet.
 */
void *DrawHadesGround(HadesWork *work, s32 limit)
{
    u8 *points;
    s32 *list;

    points = (u8 *)(work->model + 1);
    list = (s32 *)(points + *work->model);
    work->texturePage = (u32)(*list & ~0xFFFF) >> 16;
    SetFastStack(FAST_STACK_TOP);
    list = DrawHadesGroundTriangles(work, points, list, limit);
    list = DrawHadesGroundQuads(work, points, list, limit);
    ResetStack();
    return work->packet;
}
