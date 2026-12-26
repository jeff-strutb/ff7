/* The balloons that hang on the slope only for a rider with many points, in the story's snowboard game. */
#include "ff7.h"
#include "snobo.h"
#include "story_pieces.h"

extern Place story_piece_301_balloon;
extern Place story_piece_401_balloon;
extern Place story_piece_501_balloon;

/*
 * @routine snobo 800B2CE4 PlaceStoryPiece301Balloon
 * WHAT IT DOES: Puts a balloon worth no points on piece 301 of the course, when the rider has more than 60 points.
 * HOW: Only when the piece is drawn for the first time, and with more than 60 points from the count at piece 278: a
 *      balloon of kind 3, turned by 3043 (4096 is a full turn), 160 pixels above its place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece301Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0 && total_points > 60) {
        AddStoryBalloon(piece, 0xBE3, 3, &story_piece_301_balloon);
    }
}

/*
 * @routine snobo 800B6050 PlaceStoryPiece401Balloon
 * WHAT IT DOES: Puts a balloon worth no points on piece 401 of the course, when the rider has more than 80 points.
 * HOW: Only when the piece is drawn for the first time, and with more than 80 points from the count at piece 278: a
 *      balloon of kind 3, turned by 2389 (4096 is a full turn), 160 pixels above its place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece401Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0 && total_points > 80) {
        AddStoryBalloon(piece, 0x955, 3, &story_piece_401_balloon);
    }
}

/*
 * @routine snobo 800BB408 PlaceStoryPiece501Balloon
 * WHAT IT DOES: Puts a balloon worth no points on piece 501 of the course, when the rider has more than 80 points.
 * HOW: Only when the piece is drawn for the first time, and with more than 80 points from the count at piece 278: a
 *      balloon of kind 3, turned by 1925 (4096 is a full turn), 160 pixels above its place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece501Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0 && total_points > 80) {
        AddStoryBalloon(piece, 0x785, 3, &story_piece_501_balloon);
    }
}
