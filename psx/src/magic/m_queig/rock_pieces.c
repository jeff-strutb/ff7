/* The rock of the spell Quake 3 as it breaks: every face of its model becomes a piece that turns and falls on its own. */
#include "quake.h"

extern GroundPiece quake3_pieces[];

extern MATRIX *BuildQuake3PieceMatrix(SVECTOR *turn, MATRIX *matrix, VECTOR *scale);

/*
 * @routine m_queig 801B0074 PrepareQuake3Triangles
 * WHAT IT DOES: Makes a piece of every triangle of the rock.
 * HOW: The middle of the three corners is the piece's place. The nearer it lies to the ground the sooner it starts: the delay grows with the square
 *      of its height, and so does its speed. A random number gives the turns about x and z, forwards or backwards, and a fourth part more speed.
 * Entry: the setup, the points, the list of triangles. Exit: where the next list begins; the number of pieces grows.
 */
u16 *PrepareQuake3Triangles(PieceSetup *setup, u8 *points, u16 *list)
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
    TriangleFace *face;

    count = *list;
    piece = setup->pieceCount;
    firstSpeed = setup->firstSpeed;
    face = (TriangleFace *)(list + 2);
    delayStep = 7000 * 7000 / setup->longestDelay;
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
        quake3_pieces[piece].x = x;
        quake3_pieces[piece].y = y;
        quake3_pieces[piece].z = z;
        y = y * y / delayStep;
        quake3_pieces[piece].delay = y;
        quake3_pieces[piece].turnX = quake3_pieces[piece].turnY = quake3_pieces[piece].turnZ = quake3_pieces[piece].age = 0;
        chance = rand();
        if (chance & 0x800) {
            quake3_pieces[piece].turnStepX = (chance & 7) * 16;
        } else {
            quake3_pieces[piece].turnStepX = -((chance & 7) * 16);
        }
        quake3_pieces[piece].height = 0;
        if (chance & 0x204080) {
            quake3_pieces[piece].turnStepZ = (chance >> 3 & 7) * 16;
        } else {
            quake3_pieces[piece].turnStepZ = -((chance >> 3 & 7) * 16);
        }
        quake3_pieces[piece].speed = (y + firstSpeed) * ((chance & 1) + 3);
        piece++;
        face++;
    }
    setup->pieceCount = piece;
    return (u16 *)face;
}

/*
 * @routine m_queig 801B034C PrepareQuake3Quads
 * WHAT IT DOES: Makes a piece of every face with four corners of the rock.
 * HOW: As the triangles, with the middle of four corners and a delay that grows more quickly with the height.
 * Entry: the setup, the points, the list of faces. Exit: where the list ends; the number of pieces grows.
 */
u16 *PrepareQuake3Quads(PieceSetup *setup, u8 *points, u16 *list)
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
    QuadFace *face;

    count = *list;
    piece = setup->pieceCount;
    firstSpeed = setup->firstSpeed;
    face = (QuadFace *)(list + 2);
    delayStep = 3250 * 3250 / setup->longestDelay;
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
        quake3_pieces[piece].x = x;
        quake3_pieces[piece].y = y;
        quake3_pieces[piece].z = z;
        y = y * y / delayStep;
        quake3_pieces[piece].delay = y;
        quake3_pieces[piece].turnX = quake3_pieces[piece].turnY = quake3_pieces[piece].turnZ = quake3_pieces[piece].age = 0;
        chance = rand();
        if (chance & 0x800) {
            quake3_pieces[piece].turnStepX = (chance & 7) * 16;
        } else {
            quake3_pieces[piece].turnStepX = -((chance & 7) * 16);
        }
        quake3_pieces[piece].height = 0;
        if (chance & 0x204080) {
            quake3_pieces[piece].turnStepZ = (chance >> 3 & 7) * 16;
        } else {
            quake3_pieces[piece].turnStepZ = -((chance >> 3 & 7) * 16);
        }
        quake3_pieces[piece].speed = (y + firstSpeed) * ((chance & 1) + 3);
        piece++;
        face++;
    }
    setup->pieceCount = piece;
    return (u16 *)face;
}

/*
 * @routine m_queig 801B0638 PrepareQuake3Pieces
 * WHAT IT DOES: Makes the pieces the rock will break into.
 * HOW: The lists of faces stand behind the model's points. The places come from the points of the shape that is given, not from the model's own.
 *      The stack lies in the fast RAM while the two lists are read.
 * Entry: the setup. Exit: nothing.
 */
void PrepareQuake3Pieces(PieceSetup *setup)
{
    u8 *points;
    u16 *list;

    points = setup->shape;
    list = (u16 *)(*setup->model + ((s32)setup->model + 4));
    setup->pieceCount = 0;
    SetFastStack(FAST_STACK_TOP);
    list = PrepareQuake3Triangles(setup, points, list);
    PrepareQuake3Quads(setup, points, list);
    ResetStack();
}

/*
 * @routine m_queig 801B06B8 DrawQuake3Triangles
 * WHAT IT DOES: Moves and draws the pieces that were triangles.
 * HOW: The corners are taken from the piece's middle, so that it turns about itself. Once its delay is over a piece turns and falls, faster and
 *      faster with its speed, and grows older. From fadeAge on it is half clear and gets darker until it is gone; then it is left out.
 * Entry: the drawing work, the points, the list of triangles, frames since the rock broke. Exit: where the next list begins; packets are added.
 */
u16 *DrawQuake3Triangles(RockPieceWork *work, u8 *points, u16 *list, s32 frame)
{
    s32 count;
    s32 shift;
    s32 colour;
    s32 dark;
    s32 piece;
    s32 i;
    s32 scale;
    POLY_FT3 *packet;
    s32 fadeAge;
    TriangleFace *face;

    dark = 0;
    colour = TRIANGLE_COLOUR;
    face = (TriangleFace *)(list + 2);
    piece = work->pieceCount;
    packet = work->packet;
    shift = 14 - work->depthShift;
    count = *list;
    scale = work->scale.vx;
    fadeAge = work->fadeAge;
    for (i = 0; i < count; i++, piece++, face++) {
        if (quake3_pieces[piece].age >= fadeAge && (dark = (quake3_pieces[piece].age - fadeAge) * 0xA0A0A) > COLOUR_ALL_GONE) {
            continue;
        }
        work->middle = PIECE_MIDDLE(quake3_pieces[piece]);
        work->corners[0] = *CORNER(points, face, 0);
        SUBTRACT(work->corners[0], work->middle);
        work->corners[1] = *CORNER(points, face, 1);
        SUBTRACT(work->corners[1], work->middle);
        work->corners[2] = *CORNER(points, face, 2);
        SUBTRACT(work->corners[2], work->middle);
        work->piece.t[0] = (work->middle.vx * scale >> 12) + work->origin.vx;
        work->piece.t[1] = (work->middle.vy * scale >> 12) + work->origin.vy;
        work->piece.t[2] = (work->middle.vz * scale >> 12) + work->origin.vz;
        if (quake3_pieces[piece].delay < frame) {
            work->piece.t[1] += quake3_pieces[piece].height;
            if (!battle_paused) {
                quake3_pieces[piece].turnX += quake3_pieces[piece].turnStepX;
                quake3_pieces[piece].turnZ += quake3_pieces[piece].turnStepZ;
                quake3_pieces[piece].height += quake3_pieces[piece].speed;
                quake3_pieces[piece].age++;
            }
        }
        BuildQuake3PieceMatrix(PIECE_TURN(quake3_pieces[piece]), &work->piece, &work->scale);
        gte_CompMatrix(&work->camera, &work->piece, &work->piece);
        gte_SetRotMatrix(&work->piece);
        gte_SetTransMatrix(&work->piece);
        gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_rtpt();
        setPolyFT3(packet);
        if (quake3_pieces[piece].age < fadeAge) {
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
 * @routine m_queig 801B1100 DrawQuake3Quads
 * WHAT IT DOES: Moves and draws the pieces that were faces with four corners.
 * HOW: As the triangles. The fourth corner is worked out on its own, and only for a face that is turned to the camera.
 * Entry: the drawing work, the points, the list of faces, frames since the rock broke. Exit: where the list ends; packets are added.
 */
u16 *DrawQuake3Quads(RockPieceWork *work, u8 *points, u16 *list, s32 frame)
{
    s32 count;
    s32 shift;
    s32 colour;
    s32 dark;
    s32 piece;
    s32 i;
    s32 scale;
    POLY_FT4 *packet;
    s32 fadeAge;
    QuadFace *face;

    dark = 0;
    colour = QUAD_COLOUR;
    face = (QuadFace *)(list + 2);
    piece = work->pieceCount;
    packet = work->packet;
    shift = 14 - work->depthShift;
    count = *list;
    scale = work->scale.vx;
    fadeAge = work->fadeAge;
    for (i = 0; i < count; i++, piece++, face++) {
        if (quake3_pieces[piece].age >= fadeAge && (dark = (quake3_pieces[piece].age - fadeAge) * 0xA0A0A) > COLOUR_ALL_GONE) {
            continue;
        }
        work->middle = PIECE_MIDDLE(quake3_pieces[piece]);
        work->corners[0] = *CORNER(points, face, 0);
        SUBTRACT(work->corners[0], work->middle);
        work->corners[1] = *CORNER(points, face, 1);
        SUBTRACT(work->corners[1], work->middle);
        work->corners[2] = *CORNER(points, face, 2);
        SUBTRACT(work->corners[2], work->middle);
        work->corners[3] = *CORNER(points, face, 3);
        SUBTRACT(work->corners[3], work->middle);
        work->piece.t[0] = (work->middle.vx * scale >> 12) + work->origin.vx;
        work->piece.t[1] = (work->middle.vy * scale >> 12) + work->origin.vy;
        work->piece.t[2] = (work->middle.vz * scale >> 12) + work->origin.vz;
        if (quake3_pieces[piece].delay < frame) {
            work->piece.t[1] += quake3_pieces[piece].height;
            if (!battle_paused) {
                quake3_pieces[piece].turnX += quake3_pieces[piece].turnStepX;
                quake3_pieces[piece].turnZ += quake3_pieces[piece].turnStepZ;
                quake3_pieces[piece].height += quake3_pieces[piece].speed;
                quake3_pieces[piece].age++;
            }
        }
        BuildQuake3PieceMatrix(PIECE_TURN(quake3_pieces[piece]), &work->piece, &work->scale);
        gte_CompMatrix(&work->camera, &work->piece, &work->piece);
        gte_SetRotMatrix(&work->piece);
        gte_SetTransMatrix(&work->piece);
        gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_rtpt();
        setPolyFT4(packet);
        if (quake3_pieces[piece].age < fadeAge) {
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
