/* The same code as mini/snobo/ground_search.c, with the addresses of snobo2 (tools/clone.py). */
#include "ff7.h"
#include "gte.h"
typedef struct { s32 x, y, z; } Place;
typedef struct {
    s16 kind;                   /* 3: here the way parts in two */
    s16 slope;
    s16 bendCentre;             /* the sign gives the side a bend goes to, 0 is a straight piece */
    s16 bendAngle;
    SVECTOR corner[49];
    u32 colour[49];
    u8 face[72][4];             /* three corners of a triangle, then the kind of ground */
} CoursePiece;
typedef struct {
    s16 pieceCount;
    u8 isClosed;
    u8 before;                  /* the part before this one, 255 is none */
    u8 next;
    u8 otherNext;               /* the other way behind a parting */
    u8 *pieces;                 /* which piece each one is */
    u8 *pieceFlags;             /* 4: other sound, 0x80: end of the race */
    u8 *piecesAhead;            /* how many pieces are drawn before the rider */
    u32 *things;                /* up to four things standing on a piece, a byte each */
    s16 *angles;
    Place *places;
} CoursePart;
typedef struct {
    s16 part;
    s16 piece;
    s16 face;
    s16 edge;                   /* the edge the rider goes over */
    s16 tries;
    s32 clip;
    CoursePart *coursePart;
    MATRIX turn;
    SVECTOR place;              /* the place within the piece */
    CoursePiece *coursePiece;
    VECTOR from;
    VECTOR to;
    u8 corner[4];               /* corners of the face, then the kind of ground */
} GroundWork;
#define FAST_RAM 0x1F800000
extern u8 ground_search_kinds[64];
extern s32 (*ground_searches[9])(GroundWork *work);
extern s16 saucer_piece_in_part;
extern CoursePart *saucer_course_part;
extern s16 saucer_course_part_number;
extern SVECTOR saucer_rider_in_piece;
void FollowRiderPlace(VECTOR *place, VECTOR *before);
void TurnPlaceIntoPiece(GroundWork *work, s16 piece);
void HitSlopeEdge(GroundWork *work, VECTOR *place, VECTOR *before);
#define GTE_STEP(text) __asm__ volatile(text : : : "$12", "$13", "$14", "$15")
#define GTE_COMMAND(text) { \
    GTE_STEP("nop"); \
    GTE_STEP("nop"); \
    GTE_STEP(text); \
}
#undef gte_rtps
#undef gte_rtpt
#undef gte_rt
#undef gte_rtv0
#undef gte_rtir
#undef gte_nclip
#undef gte_avsz3
#undef gte_dpct
#define gte_rtps() GTE_COMMAND("cop2 0x0180001")
#define gte_rtpt() GTE_COMMAND("cop2 0x0280030")
#define gte_rt() GTE_COMMAND("cop2 0x0480012")
#define gte_rtv0() GTE_COMMAND("cop2 0x0486012")
#define gte_rtir() GTE_COMMAND("cop2 0x049E012")
#define gte_nclip() GTE_COMMAND("cop2 0x1400006")
#define gte_avsz3() GTE_COMMAND("cop2 0x158002D")
#define gte_dpct() GTE_COMMAND("cop2 0x0F8002A")
inline void TurnPlaceIntoPiece(GroundWork *work, s16 piece);
typedef struct { s16 sin, cos; } TrigRow;
#define SET_TURN(matrix, angle) { \
    s16 *entry = &(matrix)->m[0][0]; \
    s16 *row = &sin_cos_rows[(angle) & 0xFFF].sin; \
    s16 sine = *row; \
    s16 cosine = row[1]; \
    *entry = cosine; \
    entry[1] = 0; \
    entry[2] = sine; \
    entry[3] = 0; \
    entry[4] = 0x1000; \
    entry[5] = 0; \
    entry[6] = -sine; \
    entry[7] = 0; \
    entry[8] = cosine; \
}
extern TrigRow sin_cos_rows[];
extern CoursePiece saucer_course_pieces[];
extern SVECTOR *ApplyMatrixSV(MATRIX *matrix, SVECTOR *from, SVECTOR *to);
s32 FindSlopeFace();
#define GTE_STORE(text) __asm__ volatile(text : : : "$12", "$13", "$14", "$15", "memory")
#define GTE_POINTER(r) __asm__ volatile("move $12,%0" : : "r"(r) : "$12", "$13", "$14", "$15")
#define GTE_THREE(a, b, c) \
    __asm__ volatile("move $12,%0" : : "r"(a) : "$12", "$13", "$14", "$15"); \
    __asm__ volatile("move $13,%0" : : "r"(b) : "$13"); \
    __asm__ volatile("move $14,%0" : : "r"(c) : "$14")
#define gte_LoadXY3(a, b, c) { \
    GTE_THREE(a, b, c); \
    GTE_STEP("mtc2 $12,$12"); \
    GTE_STEP("mtc2 $14,$14"); \
    GTE_STEP("mtc2 $13,$13"); \
}
#define gte_StoreClip(r) { \
    GTE_POINTER(r); \
    GTE_STORE("swc2 $24,0($12)"); \
}
extern s16 saucer_face_number;
extern u8 saucer_ground_kind;
s32 StayOnPiece(GroundWork *work);
s32 FindSlopeFace(SVECTOR *place, CoursePiece *piece, GroundWork *work);
extern CoursePart saucer_course_parts[];
s32 EnterPieceBefore(GroundWork *work);
s32 EnterNextPiece(GroundWork *work);
s32 StayOrEnterNext(GroundWork *work);
s32 EnterCoursePart(GroundWork *work);
s32 HeightOnFace(SVECTOR *place, SVECTOR *first, SVECTOR *second, SVECTOR *third);
extern s16 angle_in_piece;
extern s32 ratan2(s32 y, s32 x);
s16 GetPathAngle(SVECTOR *spot, CoursePiece *piece);
void GetSlopeAngles(SVECTOR *push, SVECTOR *slope);
typedef struct {
    DVECTOR point;
    s32 depth;
    s32 unk08[2];
    SVECTOR corner[2];
    VECTOR vector[2];
    MATRIX turn;
    MATRIX other;
} MathWork;
extern MATRIX piece_matrix;
void GetFaceUpright(s32 pieceInPart, s32 faceNumber, SVECTOR *push, MathWork *work);

/*
 * @routine snobo2 800A4870 FollowRiderPlace
 * WHAT IT DOES: Finds the triangle of the slope a place lies on. When the place is off the course, the mover is put
 *               back to where he was and bounced off the edge.
 * HOW: Compares the place, seen from the present piece, with the edges in the piece's first and last row. That
 *      gives one of three columns and one of three or four rows; a table by the piece's kind says which routine
 *      looks for the triangle there. The routine tells the edge that was met, 0 for none. Up to three edges are
 *      dealt with one after the other.
 * Entry: the new place, the place before. Exit: the course's place in the globals; the new place may be changed.
 */
void FollowRiderPlace(VECTOR *place, VECTOR *before)
{
    GroundWork *work;
    SVECTOR *corner;
    s32 value;
    s32 column;
    s32 row;

    work = (GroundWork *)FAST_RAM;
    work->tries = 0;
    work->part = saucer_course_part_number;
    work->piece = saucer_piece_in_part;
    work->coursePart = saucer_course_part;
    work->from.vx = place->vx >> 12;
    work->from.vz = place->vz >> 12;
    work->to.vx = before->vx >> 12;
    work->to.vz = before->vz >> 12;
    TurnPlaceIntoPiece(work, work->piece);
    value = work->place.vx;
    corner = work->coursePiece->corner;
    for (column = 0; column < 3; column++) {
        if (value < corner[column].pad) {
            break;
        }
    }
    value = work->place.vz;
    for (row = 0; row < 3; row++) {
        if (value > corner[row + 3].pad) {
            break;
        }
    }
    value = ground_search_kinds[row * 4 + column + (work->coursePiece->kind << 4)];
    work->edge = ground_searches[value](work);
    if (work->edge != 0 && ++work->tries < 4) {
        *place = *before;
        HitSlopeEdge(work, place, before);
    } else {
        saucer_rider_in_piece.vx = work->place.vx;
        saucer_rider_in_piece.vz = work->place.vz;
    }
}

/*
 * @routine snobo2 800A4A78 TurnPlaceIntoPiece
 * WHAT IT DOES: Turns the place looked for into a place within a piece of the course.
 * HOW: Takes the piece's own place away and turns the rest back by the piece's angle.
 * Entry: the search's values, the piece. Exit: place and coursePiece.
 */
inline void TurnPlaceIntoPiece(GroundWork *work, s16 piece)
{
    Place *origin;

    work->coursePiece = &saucer_course_pieces[work->coursePart->pieces[piece]];
    SET_TURN(&work->turn, -work->coursePart->angles[piece]);
    origin = &work->coursePart->places[piece];
    work->place.vx = work->from.vx - origin->x;
    work->place.vz = work->from.vz - origin->z;
    ApplyMatrixSV(&work->turn, &work->place, &work->place);
}

/*
 * @routine snobo2 800A4B78 FindSlopeFace
 * WHAT IT DOES: Finds the triangle of a piece that a place lies on.
 * HOW: Goes through the 72 triangles from the last to the first. One with a corner further away than the piece's
 *      reach is passed over. For the others the geometry processor tells for each side whether the place lies
 *      inside of it.
 * Entry: the place, the piece, the search's values. Exit: the triangle's number or -1; corner holds its corners.
 */
s32 FindSlopeFace(SVECTOR *place, CoursePiece *piece, GroundWork *work)
{
    SVECTOR *corner;
    s32 spot;
    s32 first;
    s32 second;
    s32 third;
    s32 reach;
    s32 face;

    spot = (u16)place->vx << 16 | (u16)place->vz;
    reach = piece->corner[6].pad;
    face = 72;
    while (--face != -1) {
        if (abs(piece->corner[piece->face[face][0]].vx - place->vx) > reach) {
            continue;
        }
        if (abs(piece->corner[piece->face[face][0]].vz - place->vz) > reach) {
            continue;
        }
        if (abs(piece->corner[piece->face[face][1]].vx - place->vx) > reach) {
            continue;
        }
        if (abs(piece->corner[piece->face[face][1]].vz - place->vz) > reach) {
            continue;
        }
        if (abs(piece->corner[piece->face[face][2]].vx - place->vx) > reach) {
            continue;
        }
        if (abs(piece->corner[piece->face[face][2]].vz - place->vz) > reach) {
            continue;
        }
        *(s32 *)work->corner = *(s32 *)piece->face[face];
        corner = &piece->corner[work->corner[0]];
        first = corner->vx << 16 | (u16)corner->vz;
        corner = &piece->corner[work->corner[2]];
        third = corner->vx << 16 | (u16)corner->vz;
        gte_LoadXY3(spot, third, first);
        gte_nclip();
        gte_StoreClip(&work->clip);
        if (work->clip < 0) {
            continue;
        }
        corner = &piece->corner[work->corner[1]];
        second = corner->vx << 16 | (u16)corner->vz;
        gte_LoadXY3(spot, first, second);
        gte_nclip();
        gte_StoreClip(&work->clip);
        if (work->clip < 0) {
            continue;
        }
        gte_LoadXY3(spot, second, third);
        gte_nclip();
        gte_StoreClip(&work->clip);
        if (work->clip < 0) {
            continue;
        }
        break;
    }
    return face;
}

/*
 * @routine snobo2 800A4DF8 StayOnPiece
 * WHAT IT DOES: Looks for the triangle in the present piece only.
 * HOW: The place within the piece is known already, so all that is done is the search through the piece's 72
 *      triangles. Piece and part stay as they are.
 * Entry: the search's values. Exit: 0 with the triangle and its kind of ground in the globals, 1 when there is none.
 */
s32 StayOnPiece(GroundWork *work)
{
    work->face = FindSlopeFace(&work->place, work->coursePiece, work);
    if (work->face < 0) {
        return 1;
    }
    saucer_face_number = work->face;
    saucer_ground_kind = work->corner[3];
    return 0;
}

/*
 * @routine snobo2 800A4FF8 EnterPieceBefore
 * WHAT IT DOES: Looks for the triangle in the piece before this one, which may be the last piece of the part before.
 * HOW: Goes one piece back in the part's list. Before its first piece it takes the last one of the part before,
 *      unless that part's number is 255, which means none. The place is worked out anew for the piece, and the
 *      globals change only when a triangle was found.
 * Entry: the search's values. Exit: 0 with the new place on the course in the globals, 1 when there is none.
 */
s32 EnterPieceBefore(GroundWork *work)
{
    work->piece--;
    if (work->piece < 0) {
        if (work->coursePart->before == 255) {
            return 1;
        }
        work->part = work->coursePart->before;
        work->coursePart = &saucer_course_parts[work->part];
        work->piece = work->coursePart->pieceCount - 1;
        TurnPlaceIntoPiece(work, work->piece);
        work->face = FindSlopeFace(&work->place, work->coursePiece, work);
        if (work->face < 0) {
            return 1;
        }
        saucer_course_part_number = work->part;
        saucer_course_part = work->coursePart;
    } else {
        TurnPlaceIntoPiece(work, work->piece);
        work->face = FindSlopeFace(&work->place, work->coursePiece, work);
        if (work->face < 0) {
            return 1;
        }
    }
    saucer_piece_in_part = work->piece;
    saucer_face_number = work->face;
    saucer_ground_kind = work->corner[3];
    return 0;
}

/*
 * @routine snobo2 800A52E4 StayOrEnterNext
 * WHAT IT DOES: Looks for the triangle in the present piece, and then in the next one.
 * HOW: The next piece is asked only when no triangle of this one has the place in it, and its answer is handed on.
 *      Otherwise piece and part stay as they are.
 * Entry: the search's values. Exit: 0 when it was found, 1 when not.
 */
s32 StayOrEnterNext(GroundWork *work)
{
    work->face = FindSlopeFace(&work->place, work->coursePiece, work);
    if (work->face < 0) {
        return EnterNextPiece(work);
    }
    saucer_face_number = work->face;
    saucer_ground_kind = work->corner[3];
    return 0;
}

/*
 * @routine snobo2 800A53A0 EnterCoursePart
 * WHAT IT DOES: Looks for the triangle in the first piece of a new part.
 * HOW: Puts the part's record and piece 0 into the search's values and works out the place within that piece. The
 *      globals take the new part over only when a triangle was found.
 * Entry: the search's values with the part. Exit: 0 with the new place on the course in the globals, 1 when there is
 *        no triangle.
 */
s32 EnterCoursePart(GroundWork *work)
{
    work->coursePart = &saucer_course_parts[work->part];
    work->piece = 0;
    TurnPlaceIntoPiece(work, work->piece);
    work->face = FindSlopeFace(&work->place, work->coursePiece, work);
    if (work->face < 0) {
        return 1;
    }
    saucer_course_part_number = work->part;
    saucer_piece_in_part = work->piece;
    saucer_face_number = work->face;
    saucer_course_part = work->coursePart;
    saucer_ground_kind = work->corner[3];
    return 0;
}

/*
 * @routine snobo2 800A58F0 HeightOnFace
 * WHAT IT DOES: Tells how high a triangle is at a place.
 * HOW: The formula of the plane through the three corners. For an upright triangle it is the first corner's height.
 * Entry: the place, the three corners. Exit: the height.
 */
s32 HeightOnFace(SVECTOR *place, SVECTOR *first, SVECTOR *second, SVECTOR *third)
{
    s32 byX;
    s32 byZ;
    s32 height;

    byX = ((first->vy - second->vy) * (first->vz - third->vz) - (first->vy - third->vy) * (first->vz - second->vz))
        * (first->vx - place->vx);
    height = (first->vz - second->vz) * (first->vx - third->vx) - (first->vz - third->vz) * (first->vx - second->vx);
    byZ = ((first->vx - second->vx) * (first->vy - third->vy) - (first->vx - third->vx) * (first->vy - second->vy))
        * (first->vz - place->vz);
    if (height != 0) {
        height = (byX + byZ) / height;
    }
    return height + first->vy;
}

/*
 * @routine snobo2 800A59E0 GetPathAngle
 * WHAT IT DOES: Tells the way the course goes at the rider's place.
 * HOW: In a bend the angle goes with the place as seen from the bend's centre. A straight piece has one angle.
 * Entry: the place within the piece, the piece. Exit: the angle; its part inside the piece is in angle_in_piece.
 */
s16 GetPathAngle(SVECTOR *spot, CoursePiece *piece)
{
    if (piece->bendCentre > 0) {
        angle_in_piece = -ratan2(spot->vz, piece->bendCentre + spot->vx);
    } else if (piece->bendCentre < 0) {
        angle_in_piece = ratan2(spot->vz, piece->corner[6].vx - spot->vx - piece->bendCentre);
    } else {
        angle_in_piece = 0;
    }
    return saucer_course_part->angles[saucer_piece_in_part] + angle_in_piece;
}

/*
 * @routine snobo2 800A5A9C GetSlopeAngles
 * WHAT IT DOES: Works out the turns that lay the rider on the slope.
 * HOW: The turn forwards is the angle between the direction's height and its z, the turn sideways the one between its
 *      height and its x. The turn about the upright axis is 0.
 * Entry: the direction the ground looks in. Exit: the turns.
 */
void GetSlopeAngles(SVECTOR *push, SVECTOR *slope)
{
    slope->vx = ratan2(-push->vz, push->vy);
    slope->vy = 0;
    slope->vz = ratan2(push->vx, push->vy);
}

/*
 * @routine snobo2 800A5AF8 GetFaceUpright
 * WHAT IT DOES: Tells the direction a triangle of the course looks in, which is also how the slope drives the rider.
 * HOW: The product of two of its sides, turned by the matrix of the rider's piece.
 * Entry: the piece within the part, the triangle, where to put the direction, the fast RAM. Exit: nothing is put there
 *        for a triangle below 0.
 */
void GetFaceUpright(s32 pieceInPart, s32 faceNumber, SVECTOR *push, MathWork *work)
{
    u8 *face;
    SVECTOR *corner;
    SVECTOR *first;
    SVECTOR *second;
    SVECTOR *third;
    s32 x;
    s32 y;
    s32 z;
    s32 nextX;
    s32 nextY;
    s32 nextZ;

    if (faceNumber < 0) {
        return;
    }
    face = saucer_course_pieces[saucer_course_part->pieces[pieceInPart]].face[faceNumber];
    corner = saucer_course_pieces[saucer_course_part->pieces[pieceInPart]].corner;
    first = &corner[face[0]];
    second = &corner[face[1]];
    third = &corner[face[2]];
    x = second->vx - first->vx;
    y = second->vy - first->vy;
    z = second->vz - first->vz;
    nextX = third->vx - second->vx;
    nextY = third->vy - second->vy;
    nextZ = third->vz - second->vz;
    work->corner[0].vx = z * nextY - y * nextZ >> 3;
    work->corner[0].vy = z * nextX - x * nextZ >> 3;
    work->corner[0].vz = y * nextX - x * nextY >> 3;
    ApplyMatrixSV(&piece_matrix, &work->corner[0], push);
}
