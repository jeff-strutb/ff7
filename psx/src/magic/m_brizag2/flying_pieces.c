/* Moving and drawing the pieces of a model of ice that has come apart. The pieces stand in the order of the model's faces, so the lists of faces
 * are gone through as for the whole model, with the next piece beside the next face. */
#include "ice3_all.h"

#define PIECE_TURN(piece) ((SVECTOR *)&(piece)->turnX)

/* A corner seen from the middle of its piece. */
#define SUBTRACT(v, middle) ((v).vx -= (middle).vx, (v).vy -= (middle).vy, (v).vz -= (middle).vz)

/* Where the piece is now. */
#define PLACE_PIECE(work, piece) \
    (work)->piece.t[0] = (work)->middle.vx + (piece)->movedX; \
    (work)->piece.t[1] = (work)->middle.vy + (piece)->movedY; \
    (work)->piece.t[2] = (work)->middle.vz + (piece)->movedZ

/* One frame of a piece's turn and flight. It falls faster and faster. */
#define MOVE_PIECE(piece) \
    (piece)->turnX += (piece)->turnStepX; \
    (piece)->turnZ += (piece)->turnStepZ; \
    (piece)->movedX += (piece)->speedX; \
    (piece)->movedY += (piece)->speedY; \
    (piece)->movedZ += (piece)->speedZ; \
    (piece)->speedY += (piece)->fall; \
    (piece)->fall += (piece)->fall >> 4

/*
 * @routine m_brizag2 801B1B68 DrawIce3AllTexturedTrianglePieces
 * WHAT IT DOES: Moves and draws the pieces made of triangles with a texture.
 * HOW: The corners are taken from the piece's middle, so that it turns about itself. It is drawn half clear, from both sides, at a brightness of its
 *      own. A piece that comes too near to the camera is marked as gone and left out from then on.
 * Entry: the work area with the next piece, the points, the list of faces, a fade that is not used. Exit: where the list ends; the piece pointer and
 *        the packet pointer in the work area move on.
 */
void *DrawIce3AllTexturedTrianglePieces(IceWork *work, u8 *points, s32 *list, s32 fade)
{
    s32 count;
    s32 i;
    PsxTexturedTriangle *packet;
    TexturedTriangle *face;
    s32 shift;
    IcePiece *piece;

    count = *list & 0xFFFF;
    shift = 14 - work->depthShift;
    face = (TexturedTriangle *)(list + 1);
    piece = work->pieces;
    packet = work->packet;
    for (i = 0; i < count; i++, face++, piece++) {
        if (piece->gone) {
            continue;
        }
        work->middle = piece->middle;
        work->corners[0] = *CORNER(points, face, 0);
        SUBTRACT(work->corners[0], work->middle);
        work->corners[1] = *CORNER(points, face, 1);
        SUBTRACT(work->corners[1], work->middle);
        work->corners[2] = *CORNER(points, face, 2);
        SUBTRACT(work->corners[2], work->middle);
        PLACE_PIECE(work, piece);
        if (!battle_paused) {
            MOVE_PIECE(piece);
        }
        RotMatrix(PIECE_TURN(piece), &work->piece);
        CompMatrix(&work->camera, &work->piece, &work->piece);
        gte_SetRotMatrix(&work->piece);
        gte_SetTransMatrix(&work->piece);
        gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_rtpt();
        setlen(packet, 7);
        packet->colour = 0x26686868;
        packet->uv1 = face->uv1 | work->texturePage;
        packet->uv0 = face->uv0;
        gte_stflg(&work->flag);
        if (work->flag & TOO_FAR_OUT) {
            piece->gone = 1;
            continue;
        }
        gte_nclip();
        packet->uv2 = face->uv2;
        gte_stopz(&work->facing);
        if (work->facing) {
            gte_stsxy3(&packet->point0, &packet->point1, &packet->point2);
            gte_avsz3();
            gte_stotz(&work->depth);
            addPrim(&work->order[work->depth >> shift], packet);
            packet++;
        }
    }
    work->pieces = piece;
    work->packet = packet;
    return face;
}

/*
 * @routine m_brizag2 801B200C DrawIce3AllTexturedQuadPieces
 * WHAT IT DOES: Moves and draws the pieces made of quads with a texture.
 * HOW: As for the triangles; the fourth corner is projected only when the piece is drawn.
 * Entry: the work area with the next piece, the points, the list of faces, a fade that is not used. Exit: where the list ends; the piece pointer and
 *        the packet pointer in the work area move on.
 */
void *DrawIce3AllTexturedQuadPieces(IceWork *work, u8 *points, s32 *list, s32 fade)
{
    s32 count;
    s32 i;
    PsxTexturedQuad *packet;
    s32 shift;
    TexturedQuad *face;
    IcePiece *piece;

    count = *list;
    shift = 14 - work->depthShift;
    face = (TexturedQuad *)(list + 1);
    piece = work->pieces;
    packet = work->packet;
    for (i = 0; i < count; i++, face++, piece++) {
        if (piece->gone) {
            continue;
        }
        work->middle = piece->middle;
        work->corners[0] = *CORNER(points, face, 0);
        SUBTRACT(work->corners[0], work->middle);
        work->corners[1] = *CORNER(points, face, 1);
        SUBTRACT(work->corners[1], work->middle);
        work->corners[2] = *CORNER(points, face, 2);
        SUBTRACT(work->corners[2], work->middle);
        work->corners[3] = *CORNER(points, face, 3);
        SUBTRACT(work->corners[3], work->middle);
        PLACE_PIECE(work, piece);
        if (!battle_paused) {
            MOVE_PIECE(piece);
        }
        RotMatrix(PIECE_TURN(piece), &work->piece);
        CompMatrix(&work->camera, &work->piece, &work->piece);
        gte_SetRotMatrix(&work->piece);
        gte_SetTransMatrix(&work->piece);
        gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_rtpt();
        setlen(packet, 9);
        packet->colour = 0x2E686868;
        packet->uv1 = face->uv1 | work->texturePage;
        packet->uv0 = face->uv0;
        gte_stflg(&work->flag);
        if (work->flag & TOO_FAR_OUT) {
            piece->gone = 1;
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
            addPrim(&work->order[work->depth >> shift], packet);
            packet++;
        }
    }
    work->pieces = piece;
    work->packet = packet;
    return face;
}

/*
 * @routine m_brizag2 801B2548 DrawIce3AllShadedTrianglePieces
 * WHAT IT DOES: Moves and draws the pieces made of triangles with a colour at each corner.
 * HOW: As for those with a texture, with the colours of the model.
 * Entry: the work area with the next piece, the points, the list of faces, a fade that is not used. Exit: where the list ends; the piece pointer and
 *        the packet pointer in the work area move on.
 */
void *DrawIce3AllShadedTrianglePieces(IceWork *work, u8 *points, s32 *list, s32 fade)
{
    s32 count;
    s32 i;
    PsxShadedTriangle *packet;
    ShadedTriangle *face;
    s32 shift;
    IcePiece *piece;

    count = *list;
    shift = 14 - work->depthShift;
    face = (ShadedTriangle *)(list + 1);
    piece = work->pieces;
    packet = work->packet;
    for (i = 0; i < count; i++, face++, piece++) {
        if (piece->gone) {
            continue;
        }
        work->middle = piece->middle;
        work->corners[0] = *CORNER(points, face, 0);
        SUBTRACT(work->corners[0], work->middle);
        work->corners[1] = *CORNER(points, face, 1);
        SUBTRACT(work->corners[1], work->middle);
        work->corners[2] = *CORNER(points, face, 2);
        SUBTRACT(work->corners[2], work->middle);
        PLACE_PIECE(work, piece);
        if (!battle_paused) {
            MOVE_PIECE(piece);
        }
        RotMatrix(PIECE_TURN(piece), &work->piece);
        CompMatrix(&work->camera, &work->piece, &work->piece);
        gte_SetRotMatrix(&work->piece);
        gte_SetTransMatrix(&work->piece);
        gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_rtpt();
        packet->colour0 = face->colours[0];
        packet->colour1 = face->colours[1];
        packet->colour2 = face->colours[2];
        setlen(packet, 6);
        setcode(packet, 0x32);
        gte_stflg(&work->flag);
        if (work->flag & TOO_FAR_OUT) {
            piece->gone = 1;
            continue;
        }
        gte_nclip();
        gte_stopz(&work->facing);
        if (work->facing) {
            gte_stsxy3(&packet->point0, &packet->point1, &packet->point2);
            gte_avsz3();
            gte_stotz(&work->depth);
            addPrim(&work->order[work->depth >> shift], packet);
            packet++;
        }
    }
    work->pieces = piece;
    work->packet = packet;
    return face;
}

/*
 * @routine m_brizag2 801B29DC DrawIce3AllShadedQuadPieces
 * WHAT IT DOES: Moves and draws the pieces made of quads with a colour at each corner.
 * HOW: As for the triangles; the fourth corner is projected only when the piece is drawn.
 * Entry: the work area with the next piece, the points, the list of faces, a fade that is not used. Exit: where the list ends; the piece pointer and
 *        the packet pointer in the work area move on.
 */
void *DrawIce3AllShadedQuadPieces(IceWork *work, u8 *points, s32 *list, s32 fade)
{
    s32 count;
    s32 i;
    PsxShadedQuad *packet;
    s32 shift;
    ShadedQuad *face;
    IcePiece *piece;

    count = *list;
    shift = 14 - work->depthShift;
    face = (ShadedQuad *)(list + 1);
    piece = work->pieces;
    packet = work->packet;
    for (i = 0; i < count; i++, face++, piece++) {
        if (piece->gone) {
            continue;
        }
        work->middle = piece->middle;
        work->corners[0] = *CORNER(points, face, 0);
        SUBTRACT(work->corners[0], work->middle);
        work->corners[1] = *CORNER(points, face, 1);
        SUBTRACT(work->corners[1], work->middle);
        work->corners[2] = *CORNER(points, face, 2);
        SUBTRACT(work->corners[2], work->middle);
        work->corners[3] = *CORNER(points, face, 3);
        SUBTRACT(work->corners[3], work->middle);
        PLACE_PIECE(work, piece);
        if (!battle_paused) {
            MOVE_PIECE(piece);
        }
        RotMatrix(PIECE_TURN(piece), &work->piece);
        CompMatrix(&work->camera, &work->piece, &work->piece);
        gte_SetRotMatrix(&work->piece);
        gte_SetTransMatrix(&work->piece);
        gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_rtpt();
        packet->colour0 = face->colours[0];
        packet->colour1 = face->colours[1];
        packet->colour2 = face->colours[2];
        packet->colour3 = face->colours[3];
        setlen(packet, 8);
        setcode(packet, 0x3A);
        gte_stflg(&work->flag);
        if (work->flag & TOO_FAR_OUT) {
            piece->gone = 1;
            continue;
        }
        gte_nclip();
        gte_stopz(&work->facing);
        if (work->facing) {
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
    work->pieces = piece;
    work->packet = packet;
    return face;
}

/*
 * @routine m_brizag2 801B2F08 DrawIce3AllPieces
 * WHAT IT DOES: Moves and draws a model of ice in its pieces.
 * HOW: As for the whole model: the texture page comes from the first list, and the stack stands in the fast RAM while the four lists are drawn.
 * Entry: the work area with the model, the pieces, the camera, the order, the shift and the packet pointer; a fade that is not used. Exit: the place
 *        behind the last packet.
 */
void *DrawIce3AllPieces(IceWork *work, s32 fade)
{
    u8 *points;
    s32 *list;

    points = (u8 *)(work->model + 1);
    list = (s32 *)(points + *work->model);
    work->texturePage = *list & ~0xFFFF;
    SetFastStack(FAST_STACK_TOP);
    list = DrawIce3AllTexturedTrianglePieces(work, points, list, fade);
    list = DrawIce3AllTexturedQuadPieces(work, points, list, fade);
    list = DrawIce3AllShadedTrianglePieces(work, points, list, fade);
    list = DrawIce3AllShadedQuadPieces(work, points, list, fade);
    ResetStack();
    return work->packet;
}
