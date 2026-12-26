/* Finding the face of the ground under an actor. The ground is divided into squares, and each square has a list of its faces. */
#include "satan_slam.h"

extern GroundFace *satan_squares[SQUARE_ROWS][SQUARE_COLUMNS];
extern s32 satan_square_face_count;
extern GroundFace satan_square_faces[GROUND_PIECES * 2];

extern s32 VectorNormal(VECTOR *v, VECTOR *unit);
extern void OuterProduct12(VECTOR *a, VECTOR *b, VECTOR *cross);

/* Puts a face in front of the list of its square. */
#define ADD_FACE(quad) \
    if (satan_squares[z][x] != LIST_END) { \
        satan_square_faces[satan_square_face_count].next = satan_squares[z][x]; \
    } \
    satan_squares[z][x] = &satan_square_faces[satan_square_face_count]; \
    satan_square_faces[satan_square_face_count].points = face->points; \
    satan_square_faces[satan_square_face_count].isQuad = (quad); \
    satan_square_face_count++

/*
 * @routine m_satan 801B1E60 SortSatanSlamTriangles
 * WHAT IT DOES: Puts the triangles of the ground into the lists of their squares.
 * HOW: The middle of the three corners tells the square.
 * Entry: the work record, the points, the list with its count in front. Exit: the place behind the list.
 */
s32 *SortSatanSlamTriangles(GroundWork *work, u8 *points, s32 *list)
{
    s32 count;
    s32 i;
    s32 z;
    s32 x;
    GroundTriangle *face;

    count = *(u16 *)list;
    face = (GroundTriangle *)(list + 1);
    for (i = 0; i < count; i++, face++) {
        COPY_PLACE(&work->corners[0], points + face->points[0]);
        COPY_PLACE(&work->corners[1], points + face->points[1]);
        COPY_PLACE(&work->corners[2], points + face->points[2]);
        x = work->corners[0].vx + work->corners[1].vx + work->corners[2].vx;
        x /= 3;
        z = work->corners[0].vz + work->corners[1].vz + work->corners[2].vz;
        z /= 3;
        x += GROUND_BEYOND;
        z += GROUND_BEHIND;
        x /= SQUARE;
        z /= SQUARE;
        ADD_FACE(0);
    }
    return (s32 *)face;
}

/*
 * @routine m_satan 801B2048 SortSatanSlamQuads
 * WHAT IT DOES: Puts the quads of the ground into the lists of their squares.
 * HOW: The same as for the triangles, with the middle of four corners.
 * Entry: the work record, the points, the list with its count in front. Exit: the place behind the list.
 */
s32 *SortSatanSlamQuads(GroundWork *work, u8 *points, s32 *list)
{
    s32 count;
    s32 i;
    s32 z;
    s32 x;
    GroundQuad *face;

    count = *(u16 *)list;
    face = (GroundQuad *)(list + 1);
    for (i = 0; i < count; i++, face++) {
        COPY_PLACE(&work->corners[0], points + face->points[0]);
        COPY_PLACE(&work->corners[1], points + face->points[1]);
        COPY_PLACE(&work->corners[2], points + face->points[2]);
        COPY_PLACE(&work->corners[3], points + face->points[3]);
        x = work->corners[0].vx + work->corners[1].vx + work->corners[2].vx + work->corners[3].vx;
        x /= 4;
        z = work->corners[0].vz + work->corners[1].vz + work->corners[2].vz + work->corners[3].vz;
        z /= 4;
        x += GROUND_BEYOND;
        z += GROUND_BEHIND;
        x /= SQUARE;
        z /= SQUARE;
        ADD_FACE(1);
    }
    return (s32 *)face;
}

/*
 * @routine m_satan 801B226C BuildSatanSlamGrid
 * WHAT IT DOES: Makes the lists of faces for all squares of the ground.
 * HOW: Empties the squares, ends every list record and puts in the triangles and the quads of the mesh.
 * Entry: the work record with the mesh. Exit: nothing.
 */
void BuildSatanSlamGrid(GroundWork *work)
{
    u8 *points;
    s32 *list;
    s32 column;
    s32 row;

    satan_square_face_count = 0;
    for (row = 0; row < SQUARE_ROWS; row++) {
        for (column = 0; column < SQUARE_COLUMNS; column++) {
            satan_squares[row][column] = LIST_END;
        }
    }
    for (row = 0; row < GROUND_PIECES * 2; row++) {
        satan_square_faces[row].next = LIST_END;
    }
    points = (u8 *)(work->model + 1);
    list = (s32 *)(points + *work->model);
    list = SortSatanSlamTriangles(work, points, list);
    SortSatanSlamQuads(work, points, list);
}

/*
 * @routine m_satan 801B2328 IsInSatanSlamTriangle
 * WHAT IT DOES: Tells whether a point lies in a triangle, seen from above.
 * HOW: For each side it works out on which side of it the point lies. A point on a side counts as inside. Only one of the two ways
 *      round a triangle can be gives a yes.
 * Entry: the point, the three corners. Exit: 1 when it is inside.
 */
s32 IsInSatanSlamTriangle(SVECTOR *point, SVECTOR *a, SVECTOR *b, SVECTOR *c)
{
    s32 sideC;
    s32 sideB;
    s32 sideA;

    sideA = (point->vx - a->vx) * -(b->vz - a->vz) + (point->vz - a->vz) * (b->vx - a->vx);
    sideB = (point->vx - b->vx) * -(c->vz - b->vz) + (point->vz - b->vz) * (c->vx - b->vx);
    sideC = (point->vx - c->vx) * -(a->vz - c->vz) + (point->vz - c->vz) * (a->vx - c->vx);
    if (!sideA) {
        sideA = -1;
    }
    if (!sideB) {
        sideB = -1;
    }
    if (!sideC) {
        sideC = -1;
    }
    sideA = sideA & sideB & sideC;
    return sideA < 0;
}

#define LIMIT(n, most) ((n) < 0 ? 0 : (n) > (most) ? (most) : (n))

/*
 * @routine m_satan 801B23E0 FindSatanSlamGroundUnder
 * WHAT IT DOES: Finds the highest face of the ground over or under a place.
 * HOW: Goes through the lists of the place's square and those beside it. A quad is tested as two triangles, and the mean height of the
 *      corners tells which face is highest. Only a face that looks upwards counts. The number of faces looked at and taken goes into
 *      two counters of the battle.
 * Entry: the work record with the mesh and, as its options, whether the ground is turned round; the place. Exit: in the work record how
 *        many faces were taken, and of the last one a corner and the normal.
 */
void FindSatanSlamGroundUnder(GroundWork *work, SVECTOR *place)
{
    u8 *points;
    s32 height;
    s32 inside;
    s32 column;
    s32 row;
    s32 z;
    s32 best;
    s32 x;
    u16 *corner;
    s32 left;
    s32 right;
    s32 bottom;
    s32 top;
    GroundFace *face;

    points = (u8 *)(work->model + 1);
    x = place->vx - satan_ground_space.t[0];
    best = 1;
    z = place->vz - satan_ground_space.t[2];
    if (work->options) {
        x *= -1;
        z *= -1;
    }
    work->place.vx = x;
    work->place.vy = place->vy;
    work->place.vz = z;
    x += GROUND_BEYOND;
    z += GROUND_BEHIND;
    x /= SQUARE;
    z /= SQUARE;
    left = x - 1;
    right = x + 2;
    top = z - 1;
    bottom = z + 2;
    left = LIMIT(left, SQUARE_COLUMNS - 1);
    right = LIMIT(right, SQUARE_COLUMNS - 1);
    top = LIMIT(top, SQUARE_ROWS - 1);
    bottom = LIMIT(bottom, SQUARE_ROWS - 1);
    work->squaresSearched = 0;
    work->facesFound = 0;
    for (row = top; row < bottom; row++) {
        for (column = left; column < right; column++) {
            if (satan_squares[row][column] == LIST_END) {
                continue;
            }
            work->squaresSearched++;
            face = satan_squares[row][column];
            while (1) {
                corner = face->points;
                COPY_PLACE(&work->corners[0], points + corner[0]);
                COPY_PLACE(&work->corners[1], points + corner[1]);
                COPY_PLACE(&work->corners[2], points + corner[2]);
                COPY_PLACE(&work->corners[3], points + corner[3]);
                inside = IsInSatanSlamTriangle(&work->place, &work->corners[0], &work->corners[1], &work->corners[2]);
                height = work->corners[0].vy + work->corners[1].vy + work->corners[2].vy;
                if (face->isQuad) {
                    if (!inside) {
                        inside = IsInSatanSlamTriangle(&work->place, &work->corners[1], &work->corners[3], &work->corners[2]);
                    }
                    height += work->corners[3].vy;
                    height /= 4;
                } else {
                    height /= 3;
                }
                if (inside == 1 && height < best) {
                    work->secondSide.vx = work->corners[1].vx - work->corners[2].vx;
                    work->secondSide.vy = work->corners[1].vy - work->corners[2].vy;
                    work->secondSide.vz = work->corners[1].vz - work->corners[2].vz;
                    work->firstSide.vx = work->corners[0].vx - work->corners[1].vx;
                    work->firstSide.vy = work->corners[0].vy - work->corners[1].vy;
                    work->firstSide.vz = work->corners[0].vz - work->corners[1].vz;
                    OuterProduct12(&work->secondSide, &work->firstSide, &work->normal);
                    if (work->normal.vy <= 0) {
                        VectorNormal(&work->normal, &work->normal);
                        best = height;
                        work->planePoint = work->corners[0];
                        work->facesFound++;
                        model_faces_drawn++;
                    }
                }
                model_faces_read++;
                if (face->next == LIST_END) {
                    break;
                }
                face = face->next;
            }
        }
    }
}
