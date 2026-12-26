/* The logs that lie on the slope in the story's snowboard game. */
#include "ff7.h"
#include "snobo.h"
#include "story_pieces.h"

extern Place story_piece_15_log;
extern Place story_piece_61_log;
extern Place story_piece_63_log;

/*
 * @routine snobo 800BCECC PlaceStoryPiece15Log
 * WHAT IT DOES: Puts a log on piece 15 of the course.
 * HOW: Only when the piece is drawn for the first time: a log with model 237, turned by 2780 (4096 is a full turn),
 *      at its one place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece15Log(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryLog(piece, 0xADC, 0, &story_piece_15_log);
    }
}

/*
 * @routine snobo 800BD144 PlaceStoryPiece61Log
 * WHAT IT DOES: Puts a log on piece 61 of the course.
 * HOW: Only when the piece is drawn for the first time: a log with model 237, turned by 3870 (4096 is a full turn),
 *      at its one place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece61Log(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryLog(piece, 0xF1E, 0, &story_piece_61_log);
    }
}

/*
 * @routine snobo 800BD288 PlaceStoryPiece63Log
 * WHAT IT DOES: Puts a log on piece 63 of the course.
 * HOW: Only when the piece is drawn for the first time: a log with model 239, turned by 2960 (4096 is a full turn),
 *      at its one place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece63Log(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryLog(piece, 0xB90, 2, &story_piece_63_log);
    }
}
