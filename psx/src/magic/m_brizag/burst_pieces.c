/* The block of ice as it bursts over several targets: every triangle flies off the way its face looks. */
#include "ice3.h"

#define OUTER_FACES 128                 /* the triangles after these are wound the other way round */

extern BurstPiece ice3_pieces[];

/*
 * @routine m_brizag 801B0E48 SetUpIce3BurstPieces
 * WHAT IT DOES: Gives every triangle of the block its speed.
 * HOW: The speed goes along the triangle's normal, with a random length for each. The drag has the same way and a random length of its own.
 * Entry: the setup, the points, the list of triangles. Exit: where the list ends; the number of pieces grows.
 */
IceFace *SetUpIce3BurstPieces(IceSetup *setup, u8 *points, s32 *list)
{
    IceFace *face;
    s32 count;
    s32 piece;
    s32 i;
    s32 speed;
    SVECTOR *a;
    SVECTOR *b;
    SVECTOR *c;

    face = (IceFace *)(list + 1);
    count = *list;
    piece = setup->pieceCount;
    for (i = 0; i < count; i++) {
        a = CORNER(points, face, 0);
        b = CORNER(points, face, 1);
        c = CORNER(points, face, 2);
        setup->edgeA.vx = b->vx - c->vx;
        setup->edgeA.vy = b->vy - c->vy;
        setup->edgeA.vz = b->vz - c->vz;
        setup->edgeB.vx = a->vx - b->vx;
        setup->edgeB.vy = a->vy - b->vy;
        setup->edgeB.vz = a->vz - b->vz;
        OuterProduct12(&setup->edgeA, &setup->edgeB, &setup->normal);
        VectorNormal(&setup->normal, &setup->normal);
        ice3_pieces[piece].x = ice3_pieces[piece].y = ice3_pieces[piece].z = 0;
        if (i < OUTER_FACES) {
            setup->normal.vx = -setup->normal.vx;
            setup->normal.vy = -setup->normal.vy;
            setup->normal.vz = -setup->normal.vz;
        }
        speed = rand() % 120 + 280;
        ice3_pieces[piece].speedX = speed * setup->normal.vx >> 12;
        ice3_pieces[piece].speedY = speed * setup->normal.vy >> 12;
        ice3_pieces[piece].speedZ = speed * setup->normal.vz >> 12;
        speed = rand() % 12 + 9;
        ice3_pieces[piece].dragX = speed * setup->normal.vx >> 12;
        ice3_pieces[piece].dragY = speed * setup->normal.vy >> 12;
        ice3_pieces[piece].dragZ = speed * setup->normal.vz >> 12;
        piece++;
        face++;
    }
    setup->pieceCount = piece;
    return face;
}

/*
 * @routine m_brizag 801B1114 SetUpIce3Burst
 * WHAT IT DOES: Makes the pieces the block will burst into over several targets.
 * HOW: The list of triangles stands behind the model's points. The stack lies in the fast RAM while it is read.
 * Entry: the setup. Exit: nothing.
 */
void SetUpIce3Burst(IceSetup *setup)
{
    u8 *points;
    s32 *list;

    points = (u8 *)(setup->model + 1);
    list = (s32 *)(points + *setup->model);
    setup->pieceCount = 0;
    SetFastStack(FAST_STACK_TOP);
    SetUpIce3BurstPieces(setup, points, list + 2);
    ResetStack();
}

/*
 * @routine m_brizag 801B116C DrawIce3BurstPieces
 * WHAT IT DOES: Moves and draws the pieces of the block that bursts.
 * HOW: A piece does not turn: what it has moved is added to its three corners. Its speed loses the drag in each frame. After six frames the colours
 *      go to the far colour, an eighth part a frame.
 * Entry: the drawing work, the points, the list of triangles, frames since the burst. Exit: where the list ends; packets are added.
 */
IceFace *DrawIce3BurstPieces(IceWork *work, u8 *points, s32 *list, s32 frame)
{
    s32 shift;
    s32 part;
    s32 count;
    s32 piece;
    s32 i;
    s32 x;
    s32 y;
    s32 z;
    POLY_G3 *packet;
    IceFace *face;

    shift = 14 - work->depthShift;
    piece = work->pieceCount;
    count = *list;
    if (frame <= 6) {
        part = 0;
    } else {
        part = (frame - 6) * 512;
    }
    face = (IceFace *)(list + 1);
    packet = work->packet;
    for (i = 0; i < count; i++, piece++, face++) {
        work->corners[0] = *CORNER(points, face, 0);
        work->corners[1] = *CORNER(points, face, 1);
        work->corners[2] = *CORNER(points, face, 2);
        x = ice3_pieces[piece].x;
        y = ice3_pieces[piece].y;
        z = ice3_pieces[piece].z;
        if (!battle_paused) {
            ice3_pieces[piece].x += ice3_pieces[piece].speedX;
            ice3_pieces[piece].y += ice3_pieces[piece].speedY;
            ice3_pieces[piece].z += ice3_pieces[piece].speedZ;
            ice3_pieces[piece].speedX -= ice3_pieces[piece].dragX;
            ice3_pieces[piece].speedY -= ice3_pieces[piece].dragY;
            ice3_pieces[piece].speedZ -= ice3_pieces[piece].dragZ;
        }
        work->corners[0].vx += x;
        work->corners[0].vy += y;
        work->corners[0].vz += z;
        work->corners[1].vx += x;
        work->corners[1].vy += y;
        work->corners[1].vz += z;
        work->corners[2].vx += x;
        work->corners[2].vy += y;
        work->corners[2].vz += z;
        gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_rtpt();
        gte_nclip();
        gte_stopz(&work->facing);
        if (work->facing > 0) {
            gte_stsxy3(&packet->x0, &packet->x1, &packet->x2);
            gte_avsz3();
            gte_stotz(&work->depth);
            gte_ldrgb3(&face->colours[0], &face->colours[1], &face->colours[2]);
            gte_lddp(part);
            gte_dpct();
            gte_strgb3(&packet->r0, &packet->r1, &packet->r2);
            setlen(packet, 6);
            setcode(packet, 0x32);
            addPrim(&work->order[work->depth >> shift], packet);
            packet++;
        }
    }
    work->pieceCount = piece;
    work->packet = packet;
    return face;
}

/*
 * @routine m_brizag 801B15A8 DrawIce3BurstBlock
 * WHAT IT DOES: Draws the block of ice in its pieces while it bursts.
 * HOW: All pieces are drawn with one matrix, the block's size and place seen by the camera. The stack lies in the fast RAM meanwhile.
 * Entry: the drawing work, frames since the burst. Exit: the packet pointer after the last packet.
 */
POLY_G3 *DrawIce3BurstBlock(IceWork *work, s32 frame)
{
    u8 *points;
    s32 *list;

    points = (u8 *)(work->model + 1);
    list = (s32 *)(points + *work->model);
    work->texturePage = *list & 0xFFFF0000;
    work->pieceCount = 0;
    work->piece.m[0][0] = work->piece.m[1][1] = work->piece.m[2][2] = work->scale.vx;
    work->piece.m[0][1] = work->piece.m[0][2] = work->piece.m[1][0] = work->piece.m[1][2] = work->piece.m[2][0] = work->piece.m[2][1] = 0;
    work->piece.t[0] = work->origin.vx;
    work->piece.t[1] = work->origin.vy;
    work->piece.t[2] = work->origin.vz;
    CompMatrix(&work->camera, &work->piece, &work->piece);
    SetRotMatrix(&work->piece);
    SetTransMatrix(&work->piece);
    SetFastStack(FAST_STACK_TOP);
    list += 2;
    DrawIce3BurstPieces(work, points, list, frame);
    ResetStack();
    return work->packet;
}
