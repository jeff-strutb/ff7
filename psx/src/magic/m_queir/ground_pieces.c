/* The ground of the spell Quake 2 as it breaks: every face of its model becomes a piece that is thrown up and turns on its own. */
#include "../m_queig/quake.h"

#define FADE_AGE 7                      /* how old a piece is when it begins to go */

extern GroundPiece quake2_pieces[];

extern s32 GetQuake2Sine(s32 angle);
extern s32 GetQuake2Cosine(s32 angle);
extern MATRIX *BuildQuake2PieceTurn(SVECTOR *turn, MATRIX *matrix);

/*
 * @routine m_queir 801B0094 PrepareQuake2Triangles
 * WHAT IT DOES: Makes a piece of every triangle of the ground.
 * HOW: The middle of the three corners is the piece's place. The nearer it lies to the middle of the ground the sooner it starts and the faster it
 *      goes. A random number gives the turns about x and z, forwards or backwards, and one third more speed or none.
 * Entry: the setup, the points, the list of triangles. Exit: where the next list begins; the number of pieces grows.
 */
u16 *PrepareQuake2Triangles(PieceSetup *setup, u8 *points, u16 *list)
{
    s32 count;
    s32 delayStep;
    s32 chance;
    s32 piece;
    s32 i;
    SVECTOR *corner;
    s32 z;
    s32 y;
    s32 x;
    TriangleFace *face;

    count = *list;
    piece = setup->pieceCount;
    face = (TriangleFace *)(list + 2);
    delayStep = 0x24B90;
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
        quake2_pieces[piece].x = x;
        quake2_pieces[piece].y = y;
        quake2_pieces[piece].z = z;
        y = (x * x + z * z) / delayStep;
        quake2_pieces[piece].delay = y;
        quake2_pieces[piece].turnX = quake2_pieces[piece].turnY = quake2_pieces[piece].turnZ = quake2_pieces[piece].age = 0;
        chance = rand();
        if (chance & 0x800) {
            quake2_pieces[piece].turnStepX = (chance & 7) * 16;
        } else {
            quake2_pieces[piece].turnStepX = -((chance & 7) * 16);
        }
        quake2_pieces[piece].height = 0;
        if (chance & 0x204080) {
            quake2_pieces[piece].turnStepZ = (chance >> 3 & 7) * 16;
        } else {
            quake2_pieces[piece].turnStepZ = -((chance >> 3 & 7) * 16);
        }
        quake2_pieces[piece].speed = (28 - y) * ((chance & 1) + 3);
        piece++;
        face++;
    }
    setup->pieceCount = piece;
    return (u16 *)face;
}

/*
 * @routine m_queir 801B033C PrepareQuake2Quads
 * WHAT IT DOES: Makes a piece of every face with four corners of the ground.
 * HOW: As the triangles, with the middle of four corners.
 * Entry: the setup, the points, the list of faces. Exit: where the list ends; the number of pieces grows.
 */
u16 *PrepareQuake2Quads(PieceSetup *setup, u8 *points, u16 *list)
{
    s32 count;
    s32 delayStep;
    s32 chance;
    s32 piece;
    s32 i;
    SVECTOR *corner;
    s32 z;
    s32 y;
    s32 x;
    QuadFace *face;

    count = *list;
    piece = setup->pieceCount;
    face = (QuadFace *)(list + 2);
    delayStep = 0x24B90;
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
        corner = CORNER(points, face, 3);
        x += corner->vx;
        y += corner->vy;
        z += corner->vz;
        x /= 4;
        y /= 4;
        z /= 4;
        quake2_pieces[piece].x = x;
        quake2_pieces[piece].y = y;
        quake2_pieces[piece].z = z;
        y = (x * x + z * z) / delayStep;
        quake2_pieces[piece].delay = y;
        quake2_pieces[piece].turnX = quake2_pieces[piece].turnY = quake2_pieces[piece].turnZ = quake2_pieces[piece].age = 0;
        chance = rand();
        if (chance & 0x800) {
            quake2_pieces[piece].turnStepX = (chance & 7) * 16;
        } else {
            quake2_pieces[piece].turnStepX = -((chance & 7) * 16);
        }
        quake2_pieces[piece].height = 0;
        if (chance & 0x204080) {
            quake2_pieces[piece].turnStepZ = (chance >> 3 & 7) * 16;
        } else {
            quake2_pieces[piece].turnStepZ = -((chance >> 3 & 7) * 16);
        }
        quake2_pieces[piece].speed = (28 - y) * ((chance & 1) + 3);
        piece++;
        face++;
    }
    setup->pieceCount = piece;
    return (u16 *)face;
}

/*
 * @routine m_queir 801B0668 DrawQuake2Triangles
 * WHAT IT DOES: Moves and draws the pieces that were triangles.
 * HOW: The corners are taken from the piece's middle, so that it turns about itself. Once its delay is over a piece turns and rises at a steady
 *      speed, and grows older. From its seventh frame on it is half clear and gets darker until it is gone; then it is left out. The place of the
 *      whole ground is turned by the camera and added last.
 * Entry: the drawing work, the points, the list of triangles, the frame the delays are measured with. Exit: where the next list begins; packets
 *      are added.
 */
u16 *DrawQuake2Triangles(GroundPieceWork *work, u8 *points, u16 *list, s32 frame)
{
    s32 count;
    s32 shift;
    s32 colour;
    s32 dark;
    s32 piece;
    s32 i;
    POLY_FT3 *packet;
    TriangleFace *face;

    dark = 0;
    colour = TRIANGLE_COLOUR;
    face = (TriangleFace *)(list + 2);
    piece = work->pieceCount;
    packet = work->packet;
    shift = 14 - work->depthShift;
    count = *list;
    for (i = 0; i < count; i++, piece++, face++) {
        if (quake2_pieces[piece].age >= FADE_AGE && (dark = (quake2_pieces[piece].age - FADE_AGE) * 0x60606) > COLOUR_ALL_GONE) {
            continue;
        }
        work->middle = PIECE_MIDDLE(quake2_pieces[piece]);
        work->corners[0] = *CORNER(points, face, 0);
        SUBTRACT(work->corners[0], work->middle);
        work->corners[1] = *CORNER(points, face, 1);
        SUBTRACT(work->corners[1], work->middle);
        work->corners[2] = *CORNER(points, face, 2);
        SUBTRACT(work->corners[2], work->middle);
        work->piece.t[0] = work->middle.vx;
        work->piece.t[2] = work->middle.vz;
        if (quake2_pieces[piece].delay < frame) {
            work->piece.t[1] = work->middle.vy + quake2_pieces[piece].height;
            if (!battle_paused) {
                quake2_pieces[piece].turnX += quake2_pieces[piece].turnStepX;
                quake2_pieces[piece].turnZ += quake2_pieces[piece].turnStepZ;
                quake2_pieces[piece].height -= quake2_pieces[piece].speed;
                quake2_pieces[piece].age++;
            }
        } else {
            work->piece.t[1] = work->middle.vy;
        }
        BuildQuake2PieceTurn(PIECE_TURN(quake2_pieces[piece]), &work->piece);
        gte_CompMatrix(&work->camera, &work->piece, &work->piece);
        gte_ApplyMatrix(&work->camera, &work->origin, &work->originSeen);
        work->piece.t[0] += work->originSeen.vx;
        work->piece.t[1] += work->originSeen.vy;
        work->piece.t[2] += work->originSeen.vz;
        gte_SetRotMatrix(&work->piece);
        gte_SetTransMatrix(&work->piece);
        gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_rtpt();
        setPolyFT3(packet);
        if (quake2_pieces[piece].age < FADE_AGE) {
            setColour0(packet, colour);
        } else {
            setColour0(packet, colour - dark | TRIANGLE_HALF_CLEAR);
        }
        setUV1Page(packet, face->uv1 | work->texturePage);
        setUV0Palette(packet, face->uv0Palette);
        gte_nclip();
        setUV2(packet, face->uv2);
        gte_stopz(&work->facing);
        if (work->facing > 0) {
            gte_stsxy3(&packet->x0, &packet->x1, &packet->x2);
            gte_avsz3();
            gte_stotz(&work->depth);
            addPrim(&work->order[work->depth >> shift], packet);
            packet++;
        }
    }
    work->pieceCount = piece;
    work->packet = packet;
    return (u16 *)face;
}

/*
 * @routine m_queir 801B0ECC BuildQuake2PieceTurn
 * WHAT IT DOES: Makes the matrix of a piece from its three angles.
 * HOW: The products of the sines and cosines written out, without the library.
 * Entry: the angles, the matrix. Exit: the matrix; its place is not touched.
 */
MATRIX *BuildQuake2PieceTurn(SVECTOR *turn, MATRIX *matrix)
{
    s32 cosX;
    s32 sinX;
    s32 cosY;
    s32 minusSinY;
    s32 cosZ;
    s32 sinZ;

    cosX = GetQuake2Cosine(turn->vx);
    cosY = GetQuake2Cosine(turn->vy);
    cosZ = GetQuake2Cosine(turn->vz);
    sinX = GetQuake2Sine(turn->vx);
    minusSinY = -GetQuake2Sine(turn->vy);
    sinZ = GetQuake2Sine(turn->vz);
    matrix->m[0][0] = cosZ * cosY >> 12;
    matrix->m[1][0] = (sinZ * cosX >> 12) - ((cosZ * minusSinY >> 12) * sinX >> 12);
    matrix->m[2][0] = (sinZ * sinX >> 12) + ((cosZ * minusSinY >> 12) * cosX >> 12);
    matrix->m[0][1] = -sinZ * cosY >> 12;
    matrix->m[1][1] = (cosZ * cosX >> 12) + ((sinZ * minusSinY >> 12) * sinX >> 12);
    matrix->m[2][1] = (cosZ * sinX >> 12) - ((sinZ * minusSinY >> 12) * cosX >> 12);
    matrix->m[0][2] = -minusSinY;
    matrix->m[1][2] = -cosY * sinX >> 12;
    matrix->m[2][2] = cosY * cosX >> 12;
    return matrix;
}

/*
 * @routine m_queir 801B104C DrawQuake2Quads
 * WHAT IT DOES: Moves and draws the pieces that were faces with four corners.
 * HOW: As the triangles. The fourth corner is worked out on its own, and only for a face that is turned to the camera.
 * Entry: the drawing work, the points, the list of faces, the frame the delays are measured with. Exit: where the list ends; packets are added.
 */
u16 *DrawQuake2Quads(GroundPieceWork *work, u8 *points, u16 *list, s32 frame)
{
    s32 count;
    s32 shift;
    s32 colour;
    s32 dark;
    s32 piece;
    s32 i;
    POLY_FT4 *packet;
    QuadFace *face;

    dark = 0;
    colour = QUAD_COLOUR;
    face = (QuadFace *)(list + 2);
    piece = work->pieceCount;
    packet = work->packet;
    shift = 14 - work->depthShift;
    count = *list;
    for (i = 0; i < count; i++, piece++, face++) {
        if (quake2_pieces[piece].age >= FADE_AGE && (dark = (quake2_pieces[piece].age - FADE_AGE) * 0x60606) > COLOUR_ALL_GONE) {
            continue;
        }
        work->middle = PIECE_MIDDLE(quake2_pieces[piece]);
        work->corners[0] = *CORNER(points, face, 0);
        SUBTRACT(work->corners[0], work->middle);
        work->corners[1] = *CORNER(points, face, 1);
        SUBTRACT(work->corners[1], work->middle);
        work->corners[2] = *CORNER(points, face, 2);
        SUBTRACT(work->corners[2], work->middle);
        work->corners[3] = *CORNER(points, face, 3);
        SUBTRACT(work->corners[3], work->middle);
        work->piece.t[0] = work->middle.vx;
        work->piece.t[2] = work->middle.vz;
        if (quake2_pieces[piece].delay < frame) {
            work->piece.t[1] = work->middle.vy + quake2_pieces[piece].height;
            if (!battle_paused) {
                quake2_pieces[piece].turnX += quake2_pieces[piece].turnStepX;
                quake2_pieces[piece].turnZ += quake2_pieces[piece].turnStepZ;
                quake2_pieces[piece].height -= quake2_pieces[piece].speed;
                quake2_pieces[piece].age++;
            }
        } else {
            work->piece.t[1] = work->middle.vy;
        }
        BuildQuake2PieceTurn(PIECE_TURN(quake2_pieces[piece]), &work->piece);
        gte_CompMatrix(&work->camera, &work->piece, &work->piece);
        gte_ApplyMatrix(&work->camera, &work->origin, &work->originSeen);
        work->piece.t[0] += work->originSeen.vx;
        work->piece.t[1] += work->originSeen.vy;
        work->piece.t[2] += work->originSeen.vz;
        gte_SetRotMatrix(&work->piece);
        gte_SetTransMatrix(&work->piece);
        gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_rtpt();
        setPolyFT4(packet);
        if (quake2_pieces[piece].age < FADE_AGE) {
            setColour0(packet, colour);
        } else {
            setColour0(packet, colour - dark | QUAD_HALF_CLEAR);
        }
        setUV1Page(packet, face->uv1 | work->texturePage);
        setUV0Palette(packet, face->uv0Palette);
        gte_nclip();
        setUV2(packet, face->uv2);
        setUV3(packet, face->uv3);
        gte_stopz(&work->facing);
        if (work->facing > 0) {
            gte_stsxy3(&packet->x0, &packet->x1, &packet->x2);
            gte_ldv0(&work->corners[3]);
            gte_rtps();
            gte_stsxy(&packet->x3);
            gte_avsz4();
            gte_stotz(&work->depth);
            addPrim(&work->order[work->depth >> shift], packet);
            packet++;
        }
    }
    work->pieceCount = piece;
    work->packet = packet;
    return (u16 *)face;
}
