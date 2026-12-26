/* Making the pieces a model of ice comes apart into: one of every face. */
#include "ice3_all.h"

/*
 * How a piece turns and flies. A random number gives its turns about x and z, forwards or backwards. It flies straight away from the source, the
 * faster the farther its middle is from there, and starts to fall.
 */
#define SET_PIECE_MOTION(setup, piece, x, y, z) \
    (piece)->turnX = (piece)->turnY = (piece)->turnZ = (piece)->gone = 0; \
    chance = rand(); \
    (piece)->turnStepX = (chance & 7) * 16; \
    (piece)->turnStepZ = (chance >> 3 & 7) * 16; \
    if (chance & 0x800) { \
        (piece)->turnStepX *= -1; \
    } \
    if (chance & 0x204080) { \
        (piece)->turnStepZ *= -1; \
    } \
    (piece)->movedX = (piece)->movedY = (piece)->movedZ = 0; \
    (setup)->way.vx = (x) - (setup)->source.vx; \
    (setup)->way.vy = (y) - (setup)->source.vy; \
    (setup)->way.vz = (z) - (setup)->source.vz; \
    speed = VectorNormal(&(setup)->way, &(setup)->way); \
    speed >>= 12; \
    speed += rand() % 160 + 132; \
    (piece)->speedX = speed * (setup)->way.vx >> 12; \
    (piece)->speedY = speed * (setup)->way.vy >> 12; \
    (piece)->speedZ = speed * (setup)->way.vz >> 12; \
    (piece)->fall = rand() % 100 + 72

/*
 * @routine m_brizag2 801B0F78 SetUpIce3AllTexturedTrianglePieces
 * WHAT IT DOES: Makes a piece of every triangle with a texture.
 * HOW: The middle of the corners is the place of the piece; the rest is in the macro above.
 * Entry: the setup with the next free piece, the points, the list of faces. Exit: where the list ends; the piece pointer in the setup moves on.
 */
void *SetUpIce3AllTexturedTrianglePieces(IceWork *setup, u8 *points, s32 *list)
{
    s32 count;
    s32 speed;
    s32 chance;
    s32 i;
    SVECTOR *corner;
    s32 z;
    s32 y;
    s32 x;
    TexturedTriangle *face;
    IcePiece *piece;

    count = *list & 0xFFFF;
    face = (TexturedTriangle *)(list + 1);
    piece = setup->pieces;
    for (i = 0; i < count; i++, face++, piece++) {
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
        piece->middle.vx = x;
        piece->middle.vy = y;
        piece->middle.vz = z;
        SET_PIECE_MOTION(setup, piece, x, y, z);
    }
    setup->pieces = piece;
    return face;
}

/*
 * @routine m_brizag2 801B123C SetUpIce3AllTexturedQuadPieces
 * WHAT IT DOES: Makes a piece of every quad with a texture.
 * HOW: As for the triangles, with the middle of four corners.
 * Entry: the setup with the next free piece, the points, the list of faces. Exit: where the list ends; the piece pointer in the setup moves on.
 */
void *SetUpIce3AllTexturedQuadPieces(IceWork *setup, u8 *points, s32 *list)
{
    s32 count;
    s32 speed;
    s32 chance;
    s32 i;
    SVECTOR *corner;
    s32 y;
    s32 z;
    s32 x;
    TexturedQuad *face;
    IcePiece *piece;

    count = *list & 0xFFFF;
    face = (TexturedQuad *)(list + 1);
    piece = setup->pieces;
    for (i = 0; i < count; i++, face++, piece++) {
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
        piece->middle.vx = x;
        piece->middle.vy = y;
        piece->middle.vz = z;
        SET_PIECE_MOTION(setup, piece, x, y, z);
    }
    setup->pieces = piece;
    return face;
}

/*
 * @routine m_brizag2 801B1524 SetUpIce3AllShadedTrianglePieces
 * WHAT IT DOES: Makes a piece of every triangle with a colour at each corner.
 * HOW: As for those with a texture; only the length of a face differs.
 * Entry: the setup with the next free piece, the points, the list of faces. Exit: where the list ends; the piece pointer in the setup moves on.
 */
void *SetUpIce3AllShadedTrianglePieces(IceWork *setup, u8 *points, s32 *list)
{
    s32 count;
    s32 speed;
    s32 chance;
    s32 i;
    SVECTOR *corner;
    s32 z;
    s32 y;
    s32 x;
    ShadedTriangle *face;
    IcePiece *piece;

    count = *list & 0xFFFF;
    face = (ShadedTriangle *)(list + 1);
    piece = setup->pieces;
    for (i = 0; i < count; i++, face++, piece++) {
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
        piece->middle.vx = x;
        piece->middle.vy = y;
        piece->middle.vz = z;
        SET_PIECE_MOTION(setup, piece, x, y, z);
    }
    setup->pieces = piece;
    return face;
}

/*
 * @routine m_brizag2 801B17E8 SetUpIce3AllShadedQuadPieces
 * WHAT IT DOES: Makes a piece of every quad with a colour at each corner.
 * HOW: As for those with a texture; only the length of a face differs.
 * Entry: the setup with the next free piece, the points, the list of faces. Exit: where the list ends; the piece pointer in the setup moves on.
 */
void *SetUpIce3AllShadedQuadPieces(IceWork *setup, u8 *points, s32 *list)
{
    s32 count;
    s32 speed;
    s32 chance;
    s32 i;
    SVECTOR *corner;
    s32 y;
    s32 z;
    s32 x;
    ShadedQuad *face;
    IcePiece *piece;

    count = *list & 0xFFFF;
    face = (ShadedQuad *)(list + 1);
    piece = setup->pieces;
    for (i = 0; i < count; i++, face++, piece++) {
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
        piece->middle.vx = x;
        piece->middle.vy = y;
        piece->middle.vz = z;
        SET_PIECE_MOTION(setup, piece, x, y, z);
    }
    setup->pieces = piece;
    return face;
}

/*
 * @routine m_brizag2 801B1AD0 SetUpIce3AllPieces
 * WHAT IT DOES: Makes the pieces a model of ice will come apart into.
 * HOW: The four lists of faces stand behind the model's points, one after the other. The stack lies in the fast RAM while they are read.
 * Entry: the setup with the model, the table of the pieces and the source. Exit: nothing.
 */
void SetUpIce3AllPieces(IceWork *setup)
{
    u8 *points;
    s32 *list;

    points = (u8 *)(setup->model + 1);
    list = (s32 *)(points + *setup->model);
    SetFastStack(FAST_STACK_TOP);
    list = SetUpIce3AllTexturedTrianglePieces(setup, points, list);
    list = SetUpIce3AllTexturedQuadPieces(setup, points, list);
    list = SetUpIce3AllShadedTrianglePieces(setup, points, list);
    list = SetUpIce3AllShadedQuadPieces(setup, points, list);
    ResetStack();
}
