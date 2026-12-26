/* The ground and the slab as loose pieces: every face of the mesh turns and flies on its own. The matrices are put together with the geometry
 * processor right in the loops. */
#include "titan.h"

#define PIECE_WORK ((PieceWork *)0x1F800200)
#define LOOSE_TRIANGLE ((LooseTriangle *)face)

/* The speed of a piece of the ground, 200 along its face's normal. */
#define AWAY_FROM_FACE(n) (-(n) * 200 >> 12)

/*
 * @routine m_titan 801B0830 DrawTitanGroundPieces
 * WHAT IT DOES: Draws the textured triangles of the broken ground as loose pieces.
 * HOW: Takes each triangle apart into its middle and its corners seen from there. The piece's own turn and way are put on it, and the matrix of the
 *      view over both. A piece that would sink below the ground is held there and loses its speed. It is drawn half clear and faded once its fade
 *      reaches 0x800, and not at all from 0x1000 on.
 * Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets, the matrix of the view,
 *        the pieces, one for each triangle. Exit: the place behind the last packet.
 */
void *DrawTitanGroundPieces(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, MATRIX *view, FlyingPiece *piece)
{
    s32 flag;
    s32 depth;
    s32 colour;
    PieceWork *work;
    MATRIX *matrix;
    SVECTOR **corners;
    u8 *points;
    u8 *face;
    s32 i;
    s32 count;
    s32 k;
    u16 texturePage;
    PsxTexturedTriangle *triangle;

    work = PIECE_WORK;
    matrix = &work->matrix;
    corners = (SVECTOR **)(matrix + 1);
    points = (u8 *)(request->model + 1);
    face = points + *request->model;
    triangle = packet;
    count = *(s16 *)face;
    face += 2;
    texturePage = request->texturePage | (*(u16 *)face & 0x19F);
    face += 2;
    corners[0] = (SVECTOR *)(points + LOOSE_TRIANGLE->points[0]);
    corners[1] = (SVECTOR *)(points + LOOSE_TRIANGLE->points[1]);
    corners[2] = (SVECTOR *)(points + LOOSE_TRIANGLE->points[2]);
    for (i = 0; i < count; i++) {
        work->center.vx = (corners[0]->vx + corners[1]->vx + corners[2]->vx) / 3;
        work->center.vy = (corners[0]->vy + corners[1]->vy + corners[2]->vy) / 3;
        work->center.vz = (corners[0]->vz + corners[1]->vz + corners[2]->vz) / 3;
        for (k = 0; k < 3; k++) {
            work->corners[k].vx = corners[k]->vx - work->center.vx;
            work->corners[k].vy = corners[k]->vy - work->center.vy;
            work->corners[k].vz = corners[k]->vz - work->center.vz;
        }
        RotMatrixYXZ(&piece->turn, matrix);
        matrix->t[0] = work->center.vx + piece->place.vx;
        matrix->t[1] = work->center.vy + piece->place.vy;
        matrix->t[2] = work->center.vz + piece->place.vz;
        if (matrix->t[1] > 0) {
            piece->step.vx = 0;
            piece->step.vy = 0;
            matrix->t[1] = 0;
        }
        ScaleMatrix(matrix, &titan_piece_scale);
        gte_CompMatrix(view, matrix, matrix);
        gte_SetTurn(matrix);
        gte_SetPlace(matrix);
        gte_LoadCorners(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_TransformThree();
        corners[0] = (SVECTOR *)(points + LOOSE_TRIANGLE[1].points[0]);
        corners[1] = (SVECTOR *)(points + LOOSE_TRIANGLE[1].points[1]);
        corners[2] = (SVECTOR *)(points + LOOSE_TRIANGLE[1].points[2]);
        gte_StoreFlag(&flag);
        if (!(flag & TOO_FAR_OUT) && piece->fade < 0x1000) {
            gte_AverageThree();
            triangle->tag = 0x07000000;
            gte_StoreAverageDepth(&depth);
            addPrim(&order[depth >> (14 - shift)], triangle);
            gte_StorePoints(&triangle->point0, &triangle->point1, &triangle->point2);
            triangle->uv0 = LOOSE_TRIANGLE->uv0;
            triangle->uv1 = LOOSE_TRIANGLE->uv1;
            triangle->uv2 = LOOSE_TRIANGLE->uv2;
            triangle->texturePage = texturePage;
            colour = LOOSE_TRIANGLE->shade;
            colour = colour << 16 | colour << 8 | colour;
            if (piece->fade < 0x800) {
                triangle->colour = colour | 0x24000000;
            } else {
                gte_LoadColour(&colour);
                gte_LoadFade(piece->fade);
                gte_FadeOne();
                gte_StoreColour(&triangle->colour);
                setcode(triangle, 0x26);
            }
            triangle++;
        }
        piece++;
        face += sizeof(LooseTriangle);
    }
    return triangle;
}

/*
 * @routine m_titan 801B0E64 DrawTitanSlabPieces
 * WHAT IT DOES: Draws the textured triangles and quads of the slab as loose pieces, once it bursts.
 * HOW: As the routine before, without the ground as a floor and without a scale. The quads' middle is taken from four corners, and they are drawn
 *      even when their fade is over.
 * Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets, the matrix of the view,
 *        the pieces, first one for each triangle and then one for each quad. Exit: the place behind the last packet.
 */
void *DrawTitanSlabPieces(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, MATRIX *view, FlyingPiece *piece)
{
    s32 flag;
    s32 depth;
    s32 colour;
    PieceWork *work;
    MATRIX *matrix;
    SVECTOR **corners;
    u8 *points;
    u8 *face;
    s32 count;
    s32 i;
    s32 k;
    u16 texturePage;
    PsxTexturedTriangle *triangle;
    PsxTexturedQuad *quad;

    work = PIECE_WORK;
    matrix = &work->matrix;
    corners = (SVECTOR **)(matrix + 1);
    points = (u8 *)(request->model + 1);
    face = points + *request->model;
    triangle = packet;
    count = *(s16 *)face;
    face += 2;
    texturePage = request->texturePage | (*(u16 *)face & 0x19F);
    face += 2;
    corners[0] = (SVECTOR *)(points + LOOSE_TRIANGLE->points[0]);
    corners[1] = (SVECTOR *)(points + LOOSE_TRIANGLE->points[1]);
    corners[2] = (SVECTOR *)(points + LOOSE_TRIANGLE->points[2]);
    for (i = 0; i < count; i++) {
        work->center.vx = (corners[0]->vx + corners[1]->vx + corners[2]->vx) / 3;
        work->center.vy = (corners[0]->vy + corners[1]->vy + corners[2]->vy) / 3;
        work->center.vz = (corners[0]->vz + corners[1]->vz + corners[2]->vz) / 3;
        for (k = 0; k < 3; k++) {
            work->corners[k].vx = corners[k]->vx - work->center.vx;
            work->corners[k].vy = corners[k]->vy - work->center.vy;
            work->corners[k].vz = corners[k]->vz - work->center.vz;
        }
        RotMatrixYXZ(&piece->turn, matrix);
        matrix->t[0] = work->center.vx + piece->place.vx;
        matrix->t[1] = work->center.vy + piece->place.vy;
        matrix->t[2] = work->center.vz + piece->place.vz;
        gte_CompMatrix(view, matrix, matrix);
        gte_SetTurn(matrix);
        gte_SetPlace(matrix);
        gte_LoadCorners(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_TransformThree();
        corners[0] = (SVECTOR *)(points + LOOSE_TRIANGLE[1].points[0]);
        corners[1] = (SVECTOR *)(points + LOOSE_TRIANGLE[1].points[1]);
        corners[2] = (SVECTOR *)(points + LOOSE_TRIANGLE[1].points[2]);
        gte_StoreFlag(&flag);
        if (!(flag & TOO_FAR_OUT) && piece->fade < 0x1000) {
            gte_AverageThree();
            triangle->tag = 0x07000000;
            gte_StoreAverageDepth(&depth);
            addPrim(&order[depth >> (14 - shift)], triangle);
            gte_StorePoints(&triangle->point0, &triangle->point1, &triangle->point2);
            triangle->uv0 = LOOSE_TRIANGLE->uv0;
            triangle->uv1 = LOOSE_TRIANGLE->uv1;
            triangle->uv2 = LOOSE_TRIANGLE->uv2;
            triangle->texturePage = texturePage;
            colour = LOOSE_TRIANGLE->shade;
            colour = colour << 16 | colour << 8 | colour;
            if (piece->fade < 0x800) {
                triangle->colour = colour | 0x24000000;
            } else {
                gte_LoadColour(&colour);
                gte_LoadFade(piece->fade);
                gte_FadeOne();
                gte_StoreColour(&triangle->colour);
                setcode(triangle, 0x26);
            }
            triangle++;
        }
        piece++;
        face += sizeof(LooseTriangle);
    }
    count = *(s16 *)face;
    face += 4;
    quad = (PsxTexturedQuad *)triangle;
    corners[0] = (SVECTOR *)(points + TEXTURED_QUAD->points[0]);
    corners[1] = (SVECTOR *)(points + TEXTURED_QUAD->points[1]);
    corners[2] = (SVECTOR *)(points + TEXTURED_QUAD->points[2]);
    corners[3] = (SVECTOR *)(points + TEXTURED_QUAD->points[3]);
    for (i = 0; i < count; i++) {
        work->center.vx = (corners[0]->vx + corners[1]->vx + corners[2]->vx + corners[3]->vx) / 4;
        work->center.vy = (corners[0]->vy + corners[1]->vy + corners[2]->vy + corners[3]->vy) / 4;
        k = 0;
        work->center.vz = (corners[0]->vz + corners[1]->vz + corners[2]->vz + corners[3]->vz) / 4;
        do {
            work->corners[k].vx = corners[k]->vx - work->center.vx;
            work->corners[k].vy = corners[k]->vy - work->center.vy;
            work->corners[k].vz = corners[k]->vz - work->center.vz;
            k++;
        } while (k < 4);
        RotMatrixYXZ(&piece->turn, matrix);
        matrix->t[0] = work->center.vx + piece->place.vx;
        matrix->t[1] = work->center.vy + piece->place.vy;
        matrix->t[2] = work->center.vz + piece->place.vz;
        gte_CompMatrix(view, matrix, matrix);
        gte_SetTurn(matrix);
        gte_SetPlace(matrix);
        gte_LoadCorners(&work->corners[0], &work->corners[1], &work->corners[2]);
        gte_TransformThree();
        corners[0] = (SVECTOR *)(points + TEXTURED_QUAD[1].points[0]);
        corners[1] = (SVECTOR *)(points + TEXTURED_QUAD[1].points[1]);
        corners[2] = (SVECTOR *)(points + TEXTURED_QUAD[1].points[2]);
        corners[3] = (SVECTOR *)(points + TEXTURED_QUAD[1].points[3]);
        gte_StoreFlag(&flag);
        if (!(flag & TOO_FAR_OUT)) {
            gte_StorePoints(&quad->point0, &quad->point1, &quad->point2);
            gte_LoadCorner(&work->corners[3]);
            gte_TransformOne();
            gte_StorePoint(&quad->point3);
            gte_AverageFour();
            gte_StoreAverageDepth(&depth);
            quad->tag = 0x09000000;
            addPrim(&order[depth >> (14 - shift)], quad);
            quad->uv0 = TEXTURED_QUAD->uv0;
            quad->uv1 = TEXTURED_QUAD->uv1;
            quad->uv2 = TEXTURED_QUAD->uv2;
            quad->uv3 = TEXTURED_QUAD->uv3;
            quad->texturePage = texturePage;
            colour = TEXTURED_QUAD->shade;
            colour = colour << 16 | colour << 8 | colour;
            if (piece->fade < 0x800) {
                quad->colour = colour | 0x2C000000;
            } else {
                gte_LoadColour(&colour);
                gte_LoadFade(piece->fade);
                gte_FadeOne();
                gte_StoreColour(&quad->colour);
                setcode(quad, 0x2E);
            }
            quad++;
        }
        face += sizeof(TexturedQuad);
        piece++;
    }
    return quad;
}

/*
 * @routine m_titan 801B4CC4 PrepareTitanGroundPieces
 * WHAT IT DOES: Gets the pieces of the ground ready.
 * HOW: Each piece begins in its place, solid and not turned. It will fly off along the normal of its triangle, as the triangle stands when the
 *      ground bulges. The normal is halved until the library can take it. The three turns get random speeds.
 * Entry: nothing. Exit: the pieces of the ground.
 */
void PrepareTitanGroundPieces(void)
{
    FlyingPiece *piece;
    VECTOR *edges;
    s32 i;
    u8 *face;
    s32 count;
    u8 *points;
    SVECTOR *a;
    SVECTOR *b;
    SVECTOR *c;

    edges = (VECTOR *)0x1F800000;
    points = (u8 *)titan_bulge_corners;
    face = (u8 *)(&titan_ground_mesh[1] + titan_ground_mesh[0] / 4);
    piece = titan_ground_pieces;
    count = *(s16 *)face;
    face += 4;
    for (i = 0; i < count; i++) {
        piece->place.vx = piece->place.vy = piece->place.vz = 0;
        a = (SVECTOR *)(points + LOOSE_TRIANGLE->points[0]);
        b = (SVECTOR *)(points + LOOSE_TRIANGLE->points[1]);
        c = (SVECTOR *)(points + LOOSE_TRIANGLE->points[2]);
        edges[0].vx = b->vx - a->vx;
        edges[0].vy = b->vy - a->vy;
        edges[0].vz = b->vz - a->vz;
        edges[1].vx = c->vx - b->vx;
        edges[1].vy = c->vy - b->vy;
        edges[1].vz = c->vz - b->vz;
        OuterProduct0(&edges[0], &edges[1], &edges[2]);
        while (edges[2].vx < -0x4000 || edges[2].vx > 0x4000 || edges[2].vy < -0x4000 || edges[2].vy > 0x4000 || edges[2].vz < -0x4000
            || edges[2].vz > 0x4000) {
            edges[2].vx >>= 1;
            edges[2].vy >>= 1;
            edges[2].vz >>= 1;
        }
        VectorNormal(&edges[2], &edges[2]);
        piece->step.vx = AWAY_FROM_FACE(edges[2].vx);
        piece->step.vy = AWAY_FROM_FACE(edges[2].vy);
        piece->step.vz = AWAY_FROM_FACE(edges[2].vz);
        piece->fade = 0;
        piece->turn.vx = piece->turn.vy = piece->turn.vz = 0;
        piece->turnStep.vx = rand() & 0xFF;
        piece->turnStep.vy = rand() & 0xFF;
        piece->turnStep.vz = rand() & 0xFF;
        piece++;
        face += sizeof(LooseTriangle);
    }
}

/*
 * @routine m_titan 801B4F68 PrepareTitanSlabPieces
 * WHAT IT DOES: Gets the pieces of the slab ready.
 * HOW: Goes through its triangles and then its quads. Each piece begins in its place, solid and not turned. It will fly outwards, by a 32nd or a
 *      16th of its first corner's distance in each frame, and sink by 10 to 199. The three turns get random speeds.
 * Entry: nothing. Exit: the pieces of the slab.
 */
void PrepareTitanSlabPieces(void)
{
    FlyingPiece *piece;
    s32 i;
    s16 *face;
    s32 count;
    u8 *points;
    SVECTOR *corner;

    points = (u8 *)titan_slab_corners;
    face = (s16 *)(points + titan_slab_mesh);
    piece = titan_slab_pieces;
    count = *face;
    face += 2;
    for (i = 0; i < count; i++) {
        corner = (SVECTOR *)(points + face[0]);
        piece->place.vx = piece->place.vy = piece->place.vz = 0;
        piece->step.vx = corner->vx >> 5;
        piece->step.vy = rand() % 190 + 10;
        piece->step.vz = corner->vz >> 5;
        piece->turn.vx = piece->turn.vy = piece->turn.vz = 0;
        piece->turnStep.vx = rand() & 0xFF;
        piece->turnStep.vy = rand() & 0xFF;
        piece->turnStep.vz = rand() & 0xFF;
        piece->fade = 0;
        piece++;
        face += sizeof(LooseTriangle) / 2;
    }
    count = *face;
    face += 2;
    for (i = 0; i < count; i++) {
        corner = (SVECTOR *)(points + face[0]);
        piece->place.vx = piece->place.vy = piece->place.vz = 0;
        piece->step.vx = corner->vx >> 4;
        piece->step.vy = rand() % 190 + 10;
        piece->step.vz = corner->vz >> 4;
        piece->turn.vx = piece->turn.vy = piece->turn.vz = 0;
        piece->turnStep.vx = rand() & 0xFF;
        piece->turnStep.vy = rand() & 0xFF;
        piece->turnStep.vz = rand() & 0xFF;
        piece->fade = 0;
        piece++;
        face += sizeof(TexturedQuad) / 2;
    }
}
