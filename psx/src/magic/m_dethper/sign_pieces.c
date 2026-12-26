/* The large sign of the spell DeSpell as it breaks: every face of its model becomes a piece that flies off along its normal. */
#include "despell.h"

extern SignPiece despell_pieces[][PIECES];

/*
 * @routine m_dethper 801B048C BreakDeSpellTriangles
 * WHAT IT DOES: Makes a piece of every triangle of the large sign.
 * HOW: The piece starts where it lies. Its step is 384 along the normal, the cross product of two edges brought to length one.
 * Entry: the work, the points, the list of triangles. Exit: where the next list begins; the number of pieces grows.
 */
u16 *BreakDeSpellTriangles(PieceWork *work, u8 *points, u16 *list)
{
    s32 count;
    s32 set;
    s32 i;
    s32 piece;
    SVECTOR *corner0;
    SVECTOR *corner1;
    SVECTOR *corner2;
    TriangleFace *face;

    piece = work->pieceCount;
    count = *list;
    set = work->pieceSet;
    face = (TriangleFace *)(list + 2);
    for (i = 0; i < count; i++) {
        corner0 = CORNER(points, face, 0);
        corner1 = CORNER(points, face, 1);
        corner2 = CORNER(points, face, 2);
        work->edgeA.vx = corner1->vx - corner2->vx;
        work->edgeA.vy = corner1->vy - corner2->vy;
        work->edgeA.vz = corner1->vz - corner2->vz;
        work->edgeB.vx = corner0->vx - corner1->vx;
        work->edgeB.vy = corner0->vy - corner1->vy;
        work->edgeB.vz = corner0->vz - corner1->vz;
        despell_pieces[set][piece].way.vx = despell_pieces[set][piece].way.vy = despell_pieces[set][piece].way.vz = 0;
        OuterProduct12(&work->edgeA, &work->edgeB, &work->normal);
        VectorNormal(&work->normal, &work->normal);
        despell_pieces[set][piece].step.vx = work->normal.vx * 384 >> 12;
        despell_pieces[set][piece].step.vy = work->normal.vy * 384 >> 12;
        despell_pieces[set][piece].step.vz = work->normal.vz * 384 >> 12;
        piece++;
        face++;
    }
    work->pieceCount = piece;
    return (u16 *)face;
}

/*
 * @routine m_dethper 801B0670 BreakDeSpellQuads
 * WHAT IT DOES: Makes a piece of every face with four corners of the large sign.
 * HOW: As the triangles; the first three corners give the normal.
 * Entry: the work, the points, the list of faces. Exit: where the list ends; the number of pieces grows.
 */
u16 *BreakDeSpellQuads(PieceWork *work, u8 *points, u16 *list)
{
    s32 count;
    s32 set;
    s32 i;
    s32 piece;
    SVECTOR *corner0;
    SVECTOR *corner1;
    SVECTOR *corner2;
    QuadFace *face;

    face = (QuadFace *)(list + 2);
    piece = work->pieceCount;
    count = *list;
    set = work->pieceSet;
    for (i = 0; i < count; i++) {
        corner0 = CORNER(points, face, 0);
        corner1 = CORNER(points, face, 1);
        corner2 = CORNER(points, face, 2);
        work->edgeA.vx = corner1->vx - corner2->vx;
        work->edgeA.vy = corner1->vy - corner2->vy;
        work->edgeA.vz = corner1->vz - corner2->vz;
        work->edgeB.vx = corner0->vx - corner1->vx;
        work->edgeB.vy = corner0->vy - corner1->vy;
        work->edgeB.vz = corner0->vz - corner1->vz;
        despell_pieces[set][piece].way.vx = despell_pieces[set][piece].way.vy = despell_pieces[set][piece].way.vz = 0;
        OuterProduct12(&work->edgeA, &work->edgeB, &work->normal);
        VectorNormal(&work->normal, &work->normal);
        despell_pieces[set][piece].step.vx = work->normal.vx * 384 >> 12;
        despell_pieces[set][piece].step.vy = work->normal.vy * 384 >> 12;
        despell_pieces[set][piece].step.vz = work->normal.vz * 384 >> 12;
        piece++;
        face++;
    }
    work->pieceCount = piece;
    return (u16 *)face;
}

/*
 * @routine m_dethper 801B0854 BreakDeSpellModel
 * WHAT IT DOES: Makes the pieces the large sign will break into.
 * HOW: The lists of faces stand behind the model's points. The stack lies in the fast RAM while the two lists are read.
 * Entry: the work, with the model and the set of pieces. Exit: nothing.
 */
void BreakDeSpellModel(PieceWork *work)
{
    u8 *points;
    u16 *list;

    points = (u8 *)(work->model + 1);
    list = (u16 *)(points + *work->model);
    work->pieceCount = 0;
    SetFastStack(FAST_STACK_TOP);
    list = BreakDeSpellTriangles(work, points, list);
    BreakDeSpellQuads(work, points, list);
    ResetStack();
}

/*
 * @routine m_dethper 801B08D0 DrawDeSpellTrianglePieces
 * WHAT IT DOES: Moves and draws the pieces that were triangles.
 * HOW: Each piece is moved by its way, which grows by the step while the battle is not paused. All are half clear; from the fourth frame on they get
 *      darker until nothing is left.
 * Entry: the work, the points, the list of triangles, frames since the sign broke. Exit: where the next list begins; packets are added.
 */
u16 *DrawDeSpellTrianglePieces(PieceWork *work, u8 *points, u16 *list, s32 age)
{
    s32 count;
    s32 set;
    s32 piece;
    s32 i;
    s32 shift;
    s32 colour;
    s32 y;
    s32 z;
    s32 x;
    POLY_FT3 *packet;
    TriangleFace *face;

    count = *list;
    piece = work->pieceCount;
    set = work->pieceSet;
    shift = 14 - work->depthShift;
    if (age >= 4) {
        colour = (age - 4) * 0xA0A0A;
        if (colour > 0x808080) {
            colour = 0x808080;
        }
        colour = 0x808080 - colour | 0x26000000;
    } else {
        colour = 0x26808080;
    }
    face = (TriangleFace *)(list + 2);
    packet = work->packet;
    for (i = 0; i < count; i++, piece++, face++) {
        work->corners[0] = *CORNER(points, face, 0);
        work->corners[1] = *CORNER(points, face, 1);
        work->corners[2] = *CORNER(points, face, 2);
        x = despell_pieces[set][piece].way.vx;
        y = despell_pieces[set][piece].way.vy;
        z = despell_pieces[set][piece].way.vz;
        if (!battle_paused) {
            despell_pieces[set][piece].way.vx += despell_pieces[set][piece].step.vx;
            despell_pieces[set][piece].way.vy += despell_pieces[set][piece].step.vy;
            despell_pieces[set][piece].way.vz += despell_pieces[set][piece].step.vz;
        }
        MOVE_CORNER(work->corners[0], x, y, z);
        MOVE_CORNER(work->corners[1], x, y, z);
        MOVE_CORNER(work->corners[2], x, y, z);
        gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_rtpt();
        setPolyFT3(packet);
        setColour0(packet, colour);
        setUV1Page(packet, face->uv1 | work->texturePage);
        setUV0Palette(packet, face->uv0Palette);
        gte_nclip();
        setUV2(packet, face->uv2);
        gte_stopz(&work->facing);
        gte_stsxy3(&packet->x0, &packet->x1, &packet->x2);
        gte_avsz3();
        gte_stotz(&work->depth);
        addPrim(&work->order[work->depth >> shift], packet);
        packet++;
    }
    work->pieceCount = piece;
    work->packet = packet;
    return (u16 *)face;
}

/*
 * @routine m_dethper 801B0CD4 DrawDeSpellQuadPieces
 * WHAT IT DOES: Moves and draws the pieces that were faces with four corners.
 * HOW: As the triangles. The fourth corner is worked out on its own.
 * Entry: the work, the points, the list of faces, frames since the sign broke. Exit: where the list ends; packets are added.
 */
u16 *DrawDeSpellQuadPieces(PieceWork *work, u8 *points, u16 *list, s32 age)
{
    s32 count;
    s32 set;
    s32 piece;
    s32 i;
    s32 shift;
    s32 colour;
    s32 y;
    s32 z;
    s32 x;
    POLY_FT4 *packet;
    QuadFace *face;

    count = *list;
    piece = work->pieceCount;
    set = work->pieceSet;
    shift = 14 - work->depthShift;
    if (age >= 4) {
        colour = (age - 4) * 0xA0A0A;
        if (colour > 0x808080) {
            colour = 0x808080;
        }
        colour = 0x808080 - colour | 0x2E000000;
    } else {
        colour = 0x2E808080;
    }
    face = (QuadFace *)(list + 2);
    packet = work->packet;
    for (i = 0; i < count; i++, piece++, face++) {
        work->corners[0] = *CORNER(points, face, 0);
        work->corners[1] = *CORNER(points, face, 1);
        work->corners[2] = *CORNER(points, face, 2);
        work->corners[3] = *CORNER(points, face, 3);
        x = despell_pieces[set][piece].way.vx;
        y = despell_pieces[set][piece].way.vy;
        z = despell_pieces[set][piece].way.vz;
        if (!battle_paused) {
            despell_pieces[set][piece].way.vx += despell_pieces[set][piece].step.vx;
            despell_pieces[set][piece].way.vy += despell_pieces[set][piece].step.vy;
            despell_pieces[set][piece].way.vz += despell_pieces[set][piece].step.vz;
        }
        MOVE_CORNER(work->corners[0], x, y, z);
        MOVE_CORNER(work->corners[1], x, y, z);
        MOVE_CORNER(work->corners[2], x, y, z);
        MOVE_CORNER(work->corners[3], x, y, z);
        gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_rtpt();
        setPolyFT4(packet);
        setColour0(packet, colour);
        setUV1Page(packet, face->uv1 | work->texturePage);
        setUV0Palette(packet, face->uv0Palette);
        gte_nclip();
        setUV2(packet, face->uv2);
        setUV3(packet, face->uv3);
        gte_stopz(&work->facing);
        gte_stsxy3(&packet->x0, &packet->x1, &packet->x2);
        gte_ldv0(&work->corners[3]);
        gte_rtps();
        gte_stsxy(&packet->x3);
        gte_avsz4();
        gte_stotz(&work->depth);
        addPrim(&work->order[work->depth >> shift], packet);
        packet++;
    }
    work->pieceCount = piece;
    work->packet = packet;
    return (u16 *)face;
}

/*
 * @routine m_dethper 801B115C DrawDeSpellPieces
 * WHAT IT DOES: Moves and draws all pieces of the large sign.
 * HOW: The texture page is the upper half of the word in front of the triangles. The stack lies in the fast RAM while the pieces are drawn.
 * Entry: the work, frames since the sign broke. Exit: where the next packet goes.
 */
void *DrawDeSpellPieces(PieceWork *work, s32 age)
{
    u8 *points;
    u16 *list;

    points = (u8 *)(work->model + 1);
    list = (u16 *)(points + *work->model);
    work->texturePage = *(s32 *)list & 0xFFFF0000;
    work->pieceCount = 0;
    SetFastStack(FAST_STACK_TOP);
    list = DrawDeSpellTrianglePieces(work, points, list, age);
    DrawDeSpellQuadPieces(work, points, list, age);
    ResetStack();
    return work->packet;
}
