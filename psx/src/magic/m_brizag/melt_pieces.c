/* The block of ice as it goes from a single target: its triangles come loose from the top downwards, turn and rise. */
#include "ice3.h"

#define MODEL_LOWEST 2200               /* added to a height, so that all are above 0 */
#define FADE_FRAMES 7

extern MeltPiece ice3_pieces[];

/* The middle and the turn of a piece as vectors. */
#define PIECE_MIDDLE(piece) (*(SVECTOR *)&(piece).x)
#define PIECE_TURN(piece) ((SVECTOR *)&(piece).turnX)

/* Takes the middle of a piece from one of its corners. */
#define SUBTRACT(v, middle) ((v).vx -= (middle).vx, (v).vy -= (middle).vy, (v).vz -= (middle).vz)

extern void MakeIce3PieceMatrix(SVECTOR *turn, MATRIX *matrix, VECTOR *scale);

/*
 * @routine m_brizag 801B0074 SetUpIce3MeltPieces
 * WHAT IT DOES: Makes a piece of every triangle of the block.
 * HOW: The middle of the three corners is the piece's place. The upper ones start first: the delay grows with the square of the distance from the
 *      top, and so does the speed. A random number gives the turns about x and z, forwards or backwards, and makes the speed two to
 *      five times as high.
 * Entry: the setup, the points, the list of triangles. Exit: where the list ends; the number of pieces grows.
 */
IceFace *SetUpIce3MeltPieces(IceSetup *setup, u8 *points, s32 *list)
{
    s32 count;
    s32 firstSpeed;
    s32 delayStep;
    s32 chance;
    s32 piece;
    s32 i;
    SVECTOR *corner;
    s32 z;
    s32 y;
    s32 x;
    IceFace *face;

    count = *list;
    piece = setup->pieceCount;
    firstSpeed = setup->firstSpeed;
    face = (IceFace *)(list + 1);
    delayStep = MODEL_LOWEST * MODEL_LOWEST / setup->longestDelay;
    for (i = 0; i < count; i++) {
        corner = CORNER(points, face, 0);
        x = corner->vx;
        y = corner->vy;
        z = corner->vz;
        corner = CORNER(points, face, 1);
        x += corner->vx;
        y += corner->vy;
        z += corner->vz;
        corner = CORNER(points, face, 2);
        x += corner->vx;
        y += corner->vy;
        z += corner->vz;
        x /= 3;
        y /= 3;
        z /= 3;
        ice3_pieces[piece].x = x;
        ice3_pieces[piece].y = y;
        ice3_pieces[piece].z = z;
        y += MODEL_LOWEST;
        y = y * y / delayStep;
        ice3_pieces[piece].delay = y;
        ice3_pieces[piece].turnX = ice3_pieces[piece].turnY = ice3_pieces[piece].turnZ = ice3_pieces[piece].age = 0;
        chance = rand();
        if (chance & 0x800) {
            ice3_pieces[piece].turnStepX = (chance & 7) * 12;
        } else {
            ice3_pieces[piece].turnStepX = -((chance & 7) * 12);
        }
        ice3_pieces[piece].height = 0;
        if (chance & 0x204080) {
            ice3_pieces[piece].turnStepZ = (chance >> 3 & 7) * 12;
        } else {
            ice3_pieces[piece].turnStepZ = -((chance >> 3 & 7) * 12);
        }
        ice3_pieces[piece].speed = -((y + firstSpeed) * ((chance & 3) + 2));
        piece++;
        face++;
    }
    setup->pieceCount = piece;
    return face;
}

/*
 * @routine m_brizag 801B0368 SetUpIce3Melt
 * WHAT IT DOES: Makes the pieces the block will come apart into over a single target.
 * HOW: The list of triangles stands behind the model's points. The stack lies in the fast RAM while it is read.
 * Entry: the setup. Exit: nothing.
 */
void SetUpIce3Melt(IceSetup *setup)
{
    u8 *points;
    s32 *list;

    points = (u8 *)(setup->model + 1);
    list = (s32 *)(points + *setup->model);
    setup->pieceCount = 0;
    SetFastStack(FAST_STACK_TOP);
    SetUpIce3MeltPieces(setup, points, list + 2);
    ResetStack();
}

/*
 * @routine m_brizag 801B03C0 DrawIce3MeltPieces
 * WHAT IT DOES: Moves and draws the pieces of the block that comes apart.
 * HOW: The corners are taken from the piece's middle, so that it turns about itself. Once its delay is over a piece turns and rises, faster and
 *      faster, and grows older. From fadeAge on its colours go to the far colour in seven frames; after that it is left out.
 * Entry: the drawing work, the points, the list of triangles, frames since the block broke. Exit: where the list ends; packets are added.
 */
IceFace *DrawIce3MeltPieces(IceWork *work, u8 *points, s32 *list, s32 frame)
{
    s32 count;
    s32 shift;
    s32 part;
    s32 i;
    s32 piece;
    s32 scale;
    POLY_G3 *packet;
    s32 fadeAge;
    IceFace *face;

    face = (IceFace *)(list + 1);
    piece = work->pieceCount;
    packet = work->packet;
    shift = 14 - work->depthShift;
    count = *list;
    scale = work->scale.vx;
    fadeAge = work->fadeAge;
    for (i = 0; i < count; i++, piece++, face++) {
        if (ice3_pieces[piece].age >= fadeAge + FADE_FRAMES) {
            continue;
        }
        work->middle = PIECE_MIDDLE(ice3_pieces[piece]);
        work->corners[0] = *CORNER(points, face, 0);
        SUBTRACT(work->corners[0], work->middle);
        work->corners[1] = *CORNER(points, face, 1);
        SUBTRACT(work->corners[1], work->middle);
        work->corners[2] = *CORNER(points, face, 2);
        SUBTRACT(work->corners[2], work->middle);
        work->piece.t[0] = (work->middle.vx * scale >> 12) + work->origin.vx;
        work->piece.t[1] = (work->middle.vy * scale >> 12) + work->origin.vy;
        work->piece.t[2] = (work->middle.vz * scale >> 12) + work->origin.vz;
        if (ice3_pieces[piece].delay < frame) {
            work->piece.t[1] += ice3_pieces[piece].height;
            if (!battle_paused) {
                ice3_pieces[piece].turnX += ice3_pieces[piece].turnStepX;
                ice3_pieces[piece].turnZ += ice3_pieces[piece].turnStepZ;
                ice3_pieces[piece].height += ice3_pieces[piece].speed;
                ice3_pieces[piece].age++;
            }
        }
        MakeIce3PieceMatrix(PIECE_TURN(ice3_pieces[piece]), &work->piece, &work->scale);
        gte_CompMatrix(&work->camera, &work->piece, &work->piece);
        gte_SetRotMatrix(&work->piece);
        gte_SetTransMatrix(&work->piece);
        gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_rtpt();
        setPolyG3(packet);
        if (ice3_pieces[piece].age <= fadeAge) {
            part = 0;
        } else {
            part = (ice3_pieces[piece].age - fadeAge) * 585;
        }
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
 * @routine m_brizag 801B0DD0 DrawIce3MeltBlock
 * WHAT IT DOES: Draws the block of ice in its pieces while it melts away.
 * HOW: Finds the list behind the points and has all triangles drawn, with the stack in the fast RAM.
 * Entry: the drawing work, frames since the block broke. Exit: the packet pointer after the last packet.
 */
POLY_G3 *DrawIce3MeltBlock(IceWork *work, s32 frame)
{
    u8 *points;
    s32 *list;

    points = (u8 *)(work->model + 1);
    list = (s32 *)(points + *work->model);
    work->texturePage = *list & 0xFFFF0000;
    work->pieceCount = 0;
    SetFastStack(FAST_STACK_TOP);
    DrawIce3MeltPieces(work, points, list + 2, frame);
    ResetStack();
    return work->packet;
}
