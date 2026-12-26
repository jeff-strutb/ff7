/* The ground of Satan Slam breaks: each face of its mesh becomes a piece that turns and flies off on its own. */
#include "satan_slam.h"
#include "gte.h"

#define LAST_FRAME 12                   /* a piece is gone after this many */
#define SOLID_FRAMES 4
#define WAIT_DIVISOR 0x4D85C            /* gives the nearest pieces the shortest wait */

/* Sets out what the pieces have in common, from the middle of a face and a number of rand. The two arms of a turn differ in their sign only. */
#define SET_UP_PIECE() \
    satan_pieces[piece].x = x; \
    satan_pieces[piece].y = y; \
    satan_pieces[piece].z = z; \
    y += 0x8CE; \
    y = y * y / divisor; \
    satan_pieces[piece].wait = y; \
    y >>= 1; \
    satan_pieces[piece].turnX = satan_pieces[piece].turnY = satan_pieces[piece].turnZ = satan_pieces[piece].frame = 0; \
    chance = rand(); \
    if (chance & 0x800) { \
        satan_pieces[piece].turnStepX = (chance & 7) * 12; \
    } else { \
        satan_pieces[piece].turnStepX = -((chance & 7) * 12); \
    } \
    satan_pieces[piece].lift = 0; \
    if (chance & 0x204080) { \
        satan_pieces[piece].turnStepZ = (chance >> 3 & 7) * 12; \
    } else { \
        satan_pieces[piece].turnStepZ = -((chance >> 3 & 7) * 12); \
    } \
    satan_pieces[piece].liftStep = -((y + 28) * ((chance & 7) + 2))

/*
 * @routine m_satan 801B0BF8 PrepareSatanSlamTrianglePieces
 * WHAT IT DOES: Makes a piece ready for each triangle of the ground.
 * HOW: The piece turns round the middle of its three corners. The deeper that lies the longer it waits, and the faster it goes then.
 *      The turns and part of the speed are by chance.
 * Entry: the work record, the points, the list with its count in front. Exit: the place behind the list; the work record's piece number
 *        moves on.
 */
s32 *PrepareSatanSlamTrianglePieces(GroundWork *work, u8 *points, s32 *list)
{
    s32 count;
    s32 divisor;
    s32 chance;
    s32 piece;
    s32 i;
    SVECTOR *point;
    s32 z;
    s32 y;
    s32 x;
    GroundTriangle *face;

    count = *(u16 *)list;
    piece = work->piece;
    face = (GroundTriangle *)(list + 1);
    divisor = WAIT_DIVISOR;
    for (i = 0; i < count; i++) {
        point = (SVECTOR *)(points + face->points[0]);
        x = point->vx;
        y = point->vy;
        z = point->vz;
        point = (SVECTOR *)(points + face->points[1]);
        x += point->vx;
        y += point->vy;
        z += point->vz;
        point = (SVECTOR *)(points + face->points[2]);
        x += point->vx;
        y += point->vy;
        z += point->vz;
        x /= 3;
        y /= 3;
        z /= 3;
        SET_UP_PIECE();
        piece++;
        face++;
    }
    work->piece = piece;
    return (s32 *)face;
}

/*
 * @routine m_satan 801B0EA8 PrepareSatanSlamQuadPieces
 * WHAT IT DOES: Makes a piece ready for each quad of the ground.
 * HOW: The same as for the triangles, with the middle of four corners.
 * Entry: the work record, the points, the list with its count in front. Exit: the place behind the list; the work record's piece number
 *        moves on.
 */
s32 *PrepareSatanSlamQuadPieces(GroundWork *work, u8 *points, s32 *list)
{
    s32 count;
    s32 divisor;
    s32 chance;
    s32 piece;
    s32 i;
    SVECTOR *point;
    s32 z;
    s32 y;
    s32 x;
    GroundQuad *face;

    count = *list;
    piece = work->piece;
    face = (GroundQuad *)(list + 1);
    divisor = WAIT_DIVISOR;
    for (i = 0; i < count; i++) {
        point = (SVECTOR *)(points + face->points[0]);
        x = point->vx;
        y = point->vy;
        z = point->vz;
        point = (SVECTOR *)(points + face->points[1]);
        x += point->vx;
        y += point->vy;
        z += point->vz;
        point = (SVECTOR *)(points + face->points[2]);
        x += point->vx;
        y += point->vy;
        z += point->vz;
        point = (SVECTOR *)(points + face->points[3]);
        x += point->vx;
        y += point->vy;
        z += point->vz;
        x /= 4;
        y /= 4;
        z /= 4;
        SET_UP_PIECE();
        piece++;
        face++;
    }
    work->piece = piece;
    return (s32 *)face;
}

/*
 * @routine m_satan 801B1178 PrepareSatanSlamPieces
 * WHAT IT DOES: Makes all pieces of the ground ready.
 * HOW: The faces come from the mesh, the places of their corners from the points given beside it. The stack goes to the fast RAM
 *      meanwhile.
 * Entry: the work record with the mesh and, in place of the order table, the points. Exit: nothing.
 */
void PrepareSatanSlamPieces(GroundWork *work)
{
    u8 *points;
    s32 *list;

    points = work->order;
    list = (s32 *)(*work->model + 4 + (u8 *)work->model);
    work->piece = 0;
    SetFastStack(FAST_STACK_TOP);
    list = PrepareSatanSlamTrianglePieces(work, points, list);
    PrepareSatanSlamQuadPieces(work, points, list);
    ResetStack();
}

/* Loads a corner as seen from the middle of its piece. */
#define LOAD_CORNER(n) \
    COPY_PLACE(&work->corners[n], points + face->points[n]); \
    work->corners[n].vx -= work->middle.vx; \
    work->corners[n].vy -= work->middle.vy; \
    work->corners[n].vz -= work->middle.vz

/* Puts the matrix of a piece together and moves the piece on once its wait is over. */
#define MOVE_PIECE() \
    work->matrix.t[0] = work->middle.vx; \
    work->matrix.t[1] = work->middle.vy + satan_pieces[piece].lift; \
    work->matrix.t[2] = work->middle.vz; \
    if (satan_pieces[piece].wait < frame && !battle_paused) { \
        satan_pieces[piece].turnX += satan_pieces[piece].turnStepX; \
        satan_pieces[piece].turnZ += satan_pieces[piece].turnStepZ; \
        satan_pieces[piece].lift += satan_pieces[piece].liftStep; \
        satan_pieces[piece].frame++; \
    } \
    RotMatrix((SVECTOR *)&satan_pieces[piece].turnX, &work->matrix); \
    CompMatrix(&work->view, &work->matrix, &work->matrix); \
    gte_SetRotMatrix(&work->matrix); \
    gte_SetTransMatrix(&work->matrix)

/*
 * @routine m_satan 801B11F8 DrawSatanSlamTrianglePieces
 * WHAT IT DOES: Draws the pieces the ground's triangles have become, and moves them.
 * HOW: A piece is solid for four frames, then half clear and nearer to the far colour in each frame, and gone after twelve. One with a
 *      corner too far out is given up for good. Both sides are drawn.
 * Entry: the work record, the points, the list with its count in front, the frame since the ground broke. Exit: the place behind the
 *        list; the work record's packet pointer and piece number move on.
 */
s32 *DrawSatanSlamTrianglePieces(GroundWork *work, u8 *points, s32 *list, s32 frame)
{
    s32 count;
    s32 fade;
    s32 piece;
    s32 i;
    GroundTrianglePacket *packet;
    s32 code;
    s32 shift;
    GroundTriangle *face;
    s32 shade;

    count = *(u16 *)list;
    piece = work->piece;
    shift = 14 - work->shift;
    face = (GroundTriangle *)(list + 1);
    packet = work->packet;
    for (i = 0; i < count; i++, piece++, face++) {
        if (satan_pieces[piece].frame >= LAST_FRAME) {
            continue;
        }
        COPY_PLACE(&work->middle, &satan_pieces[piece]);
        LOAD_CORNER(0);
        LOAD_CORNER(1);
        LOAD_CORNER(2);
        MOVE_PIECE();
        gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_rtpt();
        setlen(packet, 7);
        packet->uv1 = face->uv1 | work->texturePage;
        packet->uv0 = face->uv0;
        if (satan_pieces[piece].frame <= SOLID_FRAMES) {
            fade = 0;
            code = 0x24;
        } else {
            fade = (satan_pieces[piece].frame - SOLID_FRAMES) * 512;
            code = 0x26;
        }
        gte_stflg(&work->flag);
        if (work->flag & TOO_FAR_OUT) {
            satan_pieces[piece].frame = LAST_FRAME;
            continue;
        }
        gte_nclip();
        packet->uv2 = face->uv2;
        gte_stopz(&work->facing);
        if (work->facing) {
            gte_stsxy3(&packet->point0, &packet->point1, &packet->point2);
            gte_avsz3();
            gte_stotz(&work->depth);
            shade = face->shade;
            work->colour = shade << 16 | shade << 8 | shade;
            gte_ldrgb(&work->colour);
            gte_lddp(fade);
            gte_dpcs();
            gte_strgb(&packet->red);
            setcode(packet, code);
            addPrim(&((u32 *)work->order)[work->depth >> shift], packet);
            packet++;
        }
    }
    work->piece = piece;
    work->packet = packet;
    return (s32 *)face;
}

/*
 * @routine m_satan 801B1790 DrawSatanSlamQuadPieces
 * WHAT IT DOES: Draws the pieces the ground's quads have become, and moves them.
 * HOW: The same as for the triangles. The fourth corner goes through the view on its own.
 * Entry: the work record, the points, the list with its count in front, the frame since the ground broke. Exit: the place behind the
 *        list; the work record's packet pointer and piece number move on.
 */
s32 *DrawSatanSlamQuadPieces(GroundWork *work, u8 *points, s32 *list, s32 frame)
{
    s32 count;
    s32 fade;
    s32 piece;
    s32 i;
    GroundQuadPacket *packet;
    s32 code;
    s32 shift;
    GroundQuad *face;
    s32 shade;

    count = *list;
    piece = work->piece;
    shift = 14 - work->shift;
    face = (GroundQuad *)(list + 1);
    packet = work->packet;
    for (i = 0; i < count; i++, piece++, face++) {
        if (satan_pieces[piece].frame >= LAST_FRAME) {
            continue;
        }
        COPY_PLACE(&work->middle, &satan_pieces[piece]);
        LOAD_CORNER(0);
        LOAD_CORNER(1);
        LOAD_CORNER(2);
        LOAD_CORNER(3);
        MOVE_PIECE();
        gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_rtpt();
        setlen(packet, 9);
        packet->uv1 = face->uv1 | work->texturePage;
        packet->uv0 = face->uv0;
        if (satan_pieces[piece].frame <= SOLID_FRAMES) {
            fade = 0;
            code = 0x2C;
        } else {
            fade = (satan_pieces[piece].frame - SOLID_FRAMES) * 512;
            code = 0x2E;
        }
        gte_stflg(&work->flag);
        if (work->flag & TOO_FAR_OUT) {
            satan_pieces[piece].frame = LAST_FRAME;
            continue;
        }
        gte_nclip();
        packet->uv2 = face->uv2;
        packet->uv3 = face->uv3;
        gte_stopz(&work->facing);
        if (work->facing) {
            gte_stsxy3(&packet->point0, &packet->point1, &packet->point2);
            gte_ldv0(&work->corners[3]);
            gte_rtps();
            gte_stsxy(&packet->point3);
            gte_avsz4();
            gte_stotz(&work->depth);
            shade = face->shade;
            work->colour = shade << 16 | shade << 8 | shade;
            gte_ldrgb(&work->colour);
            gte_lddp(fade);
            gte_dpcs();
            gte_strgb(&packet->red);
            setcode(packet, code);
            addPrim(&((u32 *)work->order)[work->depth >> shift], packet);
            packet++;
        }
    }
    work->piece = piece;
    work->packet = packet;
    return (s32 *)face;
}

/*
 * @routine m_satan 801B1DC0 DrawSatanSlamPieces
 * WHAT IT DOES: Draws the broken ground and moves its pieces.
 * HOW: Finds the points and the lists of the mesh and draws the pieces of both lists with the stack in the fast RAM.
 * Entry: the work record with model, order table, shift, view and packet pointer; the frame since the ground broke. Exit: the place
 *        behind the last packet.
 */
void *DrawSatanSlamPieces(GroundWork *work, s32 frame)
{
    u8 *points;
    s32 *list;

    points = (u8 *)(work->model + 1);
    list = (s32 *)(points + *work->model);
    work->texturePage = *list & 0xFFFF0000;
    work->piece = 0;
    SetFastStack(FAST_STACK_TOP);
    list = DrawSatanSlamTrianglePieces(work, points, list, frame);
    DrawSatanSlamQuadPieces(work, points, list, frame);
    ResetStack();
    return work->packet;
}
