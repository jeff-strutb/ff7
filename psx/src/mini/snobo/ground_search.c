/* The snowboard game's ground: which piece and which triangle the rider is on, what happens at an edge, and how
 * high and how steep the ground is. */
#include "ff7.h"
#include "gte.h"
#include "snobo.h"
#include "snobo_gte_single.h"

/*
 * @routine snobo 800A36C4 FollowRiderPlace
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
    work->part = course_part_number;
    work->piece = piece_in_part;
    work->coursePart = course_part;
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
        HitCourseEdge(work, place, before);
    } else {
        rider_in_piece.vx = work->place.vx;
        rider_in_piece.vz = work->place.vz;
    }
}

/*
 * @routine snobo 800A38CC TurnPlaceIntoPiece
 * WHAT IT DOES: Turns the place looked for into a place within a piece of the course.
 * HOW: Takes the piece's own place away and turns the rest back by the piece's angle.
 * Entry: the search's values, the piece. Exit: place and coursePiece.
 */
inline void TurnPlaceIntoPiece(GroundWork *work, s16 piece)
{
    Place *origin;

    work->coursePiece = &course_pieces[work->coursePart->pieces[piece]];
    SET_TURN(&work->turn, -work->coursePart->angles[piece]);
    origin = &work->coursePart->places[piece];
    work->place.vx = work->from.vx - origin->x;
    work->place.vz = work->from.vz - origin->z;
    ApplyMatrixSV(&work->turn, &work->place, &work->place);
}

/*
 * @routine snobo 800A39CC FindSlopeFace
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
 * @routine snobo 800A3C4C StayOnPiece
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
    face_number = work->face;
    ground_kind = work->corner[3];
    return 0;
}

/*
 * @routine snobo 800A3CB4 EnterNextPiece
 * WHAT IT DOES: Looks for the triangle in the next piece of the part.
 * HOW: Behind the last piece the race is over. A place that still lies before the new piece counts as on its edge.
 * Entry: the search's values. Exit: 0 when all is well, 1 when there is no triangle.
 */
s32 EnterNextPiece(GroundWork *work)
{
    work->piece++;
    if (work->piece >= work->coursePart->pieceCount) {
        is_past_course = 1;
        return 0;
    }
    TurnPlaceIntoPiece(work, work->piece);
    if (work->place.vz > 0) {
        work->place.vz = 0;
    }
    work->face = FindSlopeFace(&work->place, work->coursePiece, work);
    if (work->face < 0) {
        return 1;
    }
    piece_in_part = work->piece;
    face_number = work->face;
    ground_kind = work->corner[3];
    return 0;
}

/*
 * @routine snobo 800A3E58 EnterPieceBefore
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
        work->coursePart = &course_parts[work->part];
        work->piece = work->coursePart->pieceCount - 1;
        TurnPlaceIntoPiece(work, work->piece);
        work->face = FindSlopeFace(&work->place, work->coursePiece, work);
        if (work->face < 0) {
            return 1;
        }
        course_part_number = work->part;
        course_part = work->coursePart;
    } else {
        TurnPlaceIntoPiece(work, work->piece);
        work->face = FindSlopeFace(&work->place, work->coursePiece, work);
        if (work->face < 0) {
            return 1;
        }
    }
    piece_in_part = work->piece;
    face_number = work->face;
    ground_kind = work->corner[3];
    return 0;
}

/*
 * @routine snobo 800A4144 StayOrEnterNext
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
    face_number = work->face;
    ground_kind = work->corner[3];
    return 0;
}

/*
 * @routine snobo 800A41B0 FindInFirstWay
 * WHAT IT DOES: Goes over into the first way behind a parting.
 * HOW: Takes the first of the two numbers that the present part has for the parts that follow it. The search in the
 *      new part's first piece does the rest.
 * Entry: the search's values. Exit: 0 when the triangle was found there, 1 when not.
 */
s32 FindInFirstWay(GroundWork *work)
{
    work->part = work->coursePart->next;
    return EnterCoursePart(work);
}

/*
 * @routine snobo 800A41DC EnterCoursePart
 * WHAT IT DOES: Looks for the triangle in the first piece of a new part.
 * HOW: Puts the part's record and piece 0 into the search's values and works out the place within that piece. The
 *      globals take the new part over only when a triangle was found.
 * Entry: the search's values with the part. Exit: 0 with the new place on the course in the globals, 1 when there is
 *        no triangle.
 */
s32 EnterCoursePart(GroundWork *work)
{
    work->coursePart = &course_parts[work->part];
    work->piece = 0;
    TurnPlaceIntoPiece(work, work->piece);
    work->face = FindSlopeFace(&work->place, work->coursePiece, work);
    if (work->face < 0) {
        return 1;
    }
    course_part_number = work->part;
    piece_in_part = work->piece;
    face_number = work->face;
    course_part = work->coursePart;
    ground_kind = work->corner[3];
    return 0;
}

/*
 * @routine snobo 800A435C FindInOtherWay
 * WHAT IT DOES: Goes over into the other way behind a parting.
 * HOW: Takes the second of the two numbers that the present part has for the parts that follow it. The search in the
 *      new part's first piece does the rest.
 * Entry: the search's values. Exit: 0 when the triangle was found there, 1 when not.
 */
s32 FindInOtherWay(GroundWork *work)
{
    work->part = work->coursePart->otherNext;
    return EnterCoursePart(work);
}

/*
 * @routine snobo 800A4388 FindInPieceOrFirstWay
 * WHAT IT DOES: Looks for the triangle in the present piece, and then in the first way behind a parting.
 * HOW: The new part, the first of the two that follow, is tried only when no triangle of this piece has the place in
 *      it, and only its first piece. The answer from there is handed on.
 * Entry: the search's values. Exit: 0 when it was found, 1 when not.
 */
s32 FindInPieceOrFirstWay(GroundWork *work)
{
    work->face = FindSlopeFace(&work->place, work->coursePiece, work);
    if (work->face < 0) {
        work->part = work->coursePart->next;
        return EnterCoursePart(work);
    }
    face_number = work->face;
    ground_kind = work->corner[3];
    return 0;
}

/*
 * @routine snobo 800A4404 FindInPieceOrOtherWay
 * WHAT IT DOES: Looks for the triangle in the present piece, and then in the other way behind a parting.
 * HOW: The new part, the second of the two that follow, is tried only when no triangle of this piece has the place in
 *      it, and only its first piece. The answer from there is handed on.
 * Entry: the search's values. Exit: 0 when it was found, 1 when not.
 */
s32 FindInPieceOrOtherWay(GroundWork *work)
{
    work->face = FindSlopeFace(&work->place, work->coursePiece, work);
    if (work->face < 0) {
        work->part = work->coursePart->otherNext;
        return EnterCoursePart(work);
    }
    face_number = work->face;
    ground_kind = work->corner[3];
    return 0;
}

/*
 * @routine snobo 800A4480 HitSideOfPiece
 * WHAT IT DOES: Answers for a place beside the course: there is no triangle, the edge at the side was met.
 * HOW: Nothing is looked for. The table of searches names this routine for the squares of its grid that lie beside a
 *      piece.
 * Entry: nothing. Exit: 1.
 */
s32 HitSideOfPiece(GroundWork *work)
{
    return 1;
}

/*
 * @routine snobo 800A4488 HitCourseEdge
 * WHAT IT DOES: Bounces the rider off an edge of the course.
 * HOW: On a piece with flag 0x80 his movement is only turned back. Otherwise a slow rider, or one in step 2, stands
 *      still. A fast one bounces, at the angle between his way and the edge.
 * Entry: the search's values with the edge; the two places are not used. Exit: the rider's movement is changed.
 */
void HitCourseEdge(GroundWork *work, VECTOR *place, VECTOR *before)
{
    s32 angle;

    if (course_part->pieceFlags[piece_in_part] & 0x80) {
        ReflectRiderMovement(work);
        return;
    }
    if ((u8)story_rider.step != 2) {
        if (work->edge >= 2) {
            if (story_rider.speed > 128) {
                angle = path_angle + (work->edge == 2 ? 0x200 : -0x200) & 0x7FF;
                BounceRider(&story_rider, angle);
                return;
            }
        } else if (story_rider.speed > 128) {
            angle = ReflectRiderMovement(work);
            if (angle > 0x800) {
                angle = 0x1000 - angle;
            }
            BounceRider(&story_rider, angle);
            return;
        }
    }
    story_rider.velocity.x = 0;
    story_rider.velocity.z = 0;
}

/*
 * @routine snobo 800A45AC ReflectRiderMovement
 * WHAT IT DOES: Turns the rider's movement as the edge beside his triangle throws it back.
 * HOW: The edge's angle lies with the corners of the piece. Movement and edge give the angle he is turned by, which is
 *      twice what is missing to a straight line.
 * Entry: the search's values. Exit: that angle.
 */
s32 ReflectRiderMovement(GroundWork *work)
{
    s32 heading;
    s32 angle;
    s16 square;

    work->coursePart = course_part;
    work->piece = piece_in_part;
    work->coursePiece = &course_pieces[work->coursePart->pieces[work->piece]];
    heading = ratan2(story_rider.velocity.x, story_rider.velocity.z) & 0xFFF;
    square = face_number / 6;
    angle = work->coursePiece->corner[square + 8].pad + work->coursePart->angles[work->piece] + 0x800 & 0x7FF;
    angle = (0x800 - (heading - angle)) * 2 & 0xFFF;
    SET_TURN(&work->turn, angle);
    ApplyMatrixLV(&work->turn, (VECTOR *)&story_rider.velocity, (VECTOR *)&story_rider.velocity);
    return angle;
}

/*
 * @routine snobo 800A4728 HeightOnFace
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
 * @routine snobo 800A4818 GetPathAngle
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
    return course_part->angles[piece_in_part] + angle_in_piece;
}

/*
 * @routine snobo 800A48D4 GetSlopeAngles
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
 * @routine snobo 800A4930 GetFaceUpright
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
    face = course_pieces[course_part->pieces[pieceInPart]].face[faceNumber];
    corner = course_pieces[course_part->pieces[pieceInPart]].corner;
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
