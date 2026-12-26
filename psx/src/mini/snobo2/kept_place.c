/* Puts the rider of the Gold Saucer's snowboard game back to where he was before he moved. */
#include "ff7.h"
#include "saucer_board.h"

/*
 * @routine snobo2 800A24F8 RestoreRiderPlace
 * WHAT IT DOES: Puts the rider back to the place he was kept at, when he has run into something.
 * HOW: Copies the place and the three numbers that belong to it back. His movement stays; what he ran into changes
 *      that.
 * Entry: saucer_kept_rider_place. Exit: his place, his piece and his triangle.
 */
void RestoreRiderPlace(void)
{
    saucer_rider.place = saucer_kept_rider_place.place;
    saucer_piece_in_part = saucer_kept_rider_place.pieceInPart;
    saucer_piece_in_course = saucer_kept_rider_place.pieceInCourse;
    saucer_face_number = saucer_kept_rider_place.faceNumber;
}
