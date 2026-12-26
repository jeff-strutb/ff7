/* Turning a place on the course of the Gold Saucer's snowboard game into one within a piece, where it is done in line. */
#ifndef PLACE_IN_PIECE_H
#define PLACE_IN_PIECE_H

/* The same as TurnPlaceIntoPiece: takes the piece's own place away and turns the rest back by the piece's angle. */
extern __inline__ void SetPlaceInPiece(GroundWork *work, s16 piece)
{
    Place *origin;

    work->coursePiece = &saucer_course_pieces[work->coursePart->pieces[piece]];
    SET_TURN(&work->turn, -work->coursePart->angles[piece]);
    origin = &work->coursePart->places[piece];
    work->place.vx = work->from.vx - origin->x;
    work->place.vz = work->from.vz - origin->z;
    ApplyMatrixSV(&work->turn, &work->place, &work->place);
}

#endif
