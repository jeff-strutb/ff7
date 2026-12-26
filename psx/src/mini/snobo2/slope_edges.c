/* Going over the edges of a piece in the snowboard game of the Gold Saucer: into the next piece, into one of the ways
 * behind a parting, or against the side of the course. */
#include "ff7.h"
#include "saucer_board.h"
#include "place_in_piece.h"

/*
 * @routine snobo2 800A4E60 EnterNextPiece
 * WHAT IT DOES: Looks for the triangle in the next piece of the part.
 * HOW: A place that still lies before the new piece counts as on its edge.
 * Entry: the search's values. Exit: 0 when all is well, 1 when there is no triangle, 2 behind the last piece.
 */
s32 EnterNextPiece(GroundWork *work)
{
    work->piece++;
    if (work->piece >= work->coursePart->pieceCount) {
        return 2;
    }
    SetPlaceInPiece(work, work->piece);
    if (work->place.vz > 0) {
        work->place.vz = 0;
    }
    work->face = FindSlopeFace(&work->place, work->coursePiece, work);
    if (work->face < 0) {
        return 1;
    }
    saucer_piece_in_part = work->piece;
    saucer_face_number = work->face;
    saucer_ground_kind = work->corner[3];
    return 0;
}

/*
 * @routine snobo2 800A5350 EnterFirstWay
 * WHAT IT DOES: Goes over into the first way behind a parting.
 * HOW: Looks whether that part is closed; if not, it becomes the present part and its first piece is searched.
 * Entry: the search's values. Exit: 0 when the triangle was found there, 1 when not, 3 when the way is closed.
 */
__inline__ s32 EnterFirstWay(GroundWork *work)
{
    CoursePart *part;

    part = work->coursePart;
    if (saucer_course_parts[part->next].isClosed != 0) {
        return 3;
    }
    work->part = part->next;
    return EnterCoursePart(work);
}

/*
 * @routine snobo2 800A5520 EnterSecondWay
 * WHAT IT DOES: Goes over into the other way behind a parting.
 * HOW: Looks whether that part is closed; if not, it becomes the present part and its first piece is searched.
 * Entry: the search's values. Exit: 0 when the triangle was found there, 1 when not, 4 when the way is closed.
 */
__inline__ s32 EnterSecondWay(GroundWork *work)
{
    CoursePart *part;

    part = work->coursePart;
    if (saucer_course_parts[part->otherNext].isClosed != 0) {
        return 4;
    }
    work->part = part->otherNext;
    return EnterCoursePart(work);
}

/*
 * @routine snobo2 800A5570 StayOrEnterFirstWay
 * WHAT IT DOES: Looks for the triangle in the present piece, and then in the first way behind a parting.
 * HOW: Goes through the piece's triangles first. One that is found is kept as the rider's triangle, with its kind of
 *      ground. Only when there is none does it go over into the next part.
 * Entry: the search's values. Exit: 0 when it was found, 1 when not, 3 when the way is closed.
 */
s32 StayOrEnterFirstWay(GroundWork *work)
{
    work->face = FindSlopeFace(&work->place, work->coursePiece, work);
    if (work->face < 0) {
        return EnterFirstWay(work);
    }
    saucer_face_number = work->face;
    saucer_ground_kind = work->corner[3];
    return 0;
}

/*
 * @routine snobo2 800A5610 StayOrEnterSecondWay
 * WHAT IT DOES: Looks for the triangle in the present piece, and then in the other way behind a parting.
 * HOW: Goes through the piece's triangles first. One that is found is kept as the rider's triangle, with its kind of
 *      ground. Only when there is none does it go over into the other next part.
 * Entry: the search's values. Exit: 0 when it was found, 1 when not, 4 when the way is closed.
 */
s32 StayOrEnterSecondWay(GroundWork *work)
{
    work->face = FindSlopeFace(&work->place, work->coursePiece, work);
    if (work->face < 0) {
        return EnterSecondWay(work);
    }
    saucer_face_number = work->face;
    saucer_ground_kind = work->corner[3];
    return 0;
}

/*
 * @routine snobo2 800A56B0 HitSideOfPiece
 * WHAT IT DOES: Answers for a place beside the course: there is no triangle, the edge at the side was met.
 * HOW: Always gives the answer for not found; the values are not looked at.
 * Entry: nothing. Exit: 1.
 */
s32 HitSideOfPiece(GroundWork *work)
{
    return 1;
}

/*
 * @routine snobo2 800A56B8 HitSlopeEdge
 * WHAT IT DOES: Bounces the rider off an edge of the course.
 * HOW: A slow rider, or one in step 2, stands still. A fast one bounces, at the angle between his way and the edge.
 * Entry: the search's values with the edge; the two places are not used. Exit: the rider's movement is changed.
 */
void HitSlopeEdge(GroundWork *work, VECTOR *place, VECTOR *before)
{
    s32 angle;

    if ((u8)saucer_rider.step == 2 || saucer_rider.speed < 128) {
        saucer_rider.velocity.x = 0;
        saucer_rider.velocity.z = 0;
    } else {
        angle = TurnFromSlopeEdge(work);
        if (angle > 0x800) {
            angle = 0x1000 - angle;
        }
        BounceRider(&saucer_rider, angle);
    }
}

/*
 * @routine snobo2 800A5744 TurnFromSlopeEdge
 * WHAT IT DOES: Turns the rider's movement as the edge he met throws it back.
 * HOW: The angle of the side, edge 1, lies with the corners of the piece. The edges 2 to 4, the end of the course and
 *      the closed ways, stand across the way the course goes. Movement and edge give the angle he is turned by, which
 *      is twice what is missing to a straight line.
 * Entry: the search's values. Exit: that angle.
 */
s32 TurnFromSlopeEdge(GroundWork *work)
{
    s32 heading;
    s32 angle;

    work->coursePart = saucer_course_part;
    work->piece = saucer_piece_in_part;
    work->coursePiece = &saucer_course_pieces[work->coursePart->pieces[work->piece]];
    heading = ratan2(saucer_rider.velocity.x, saucer_rider.velocity.z) & 0xFFF;
    switch (work->edge) {
    case 1:
        angle = work->coursePiece->corner[saucer_face_number / 6 + 8].pad + work->coursePart->angles[work->piece] + 0x800;
        break;
    case 2:
    case 3:
    case 4:
        angle = saucer_path_angle + 0x400;
        break;
    }
    angle = (0x800 - (heading - (angle & 0x7FF))) * 2 & 0xFFF;
    SET_TURN(&work->turn, angle);
    ApplyMatrixLV(&work->turn, (VECTOR *)&saucer_rider.velocity, (VECTOR *)&saucer_rider.velocity);
    return angle;
}
