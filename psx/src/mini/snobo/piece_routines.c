/* What happens when a piece of the course is drawn in the story's snowboard game, and the pieces with little of it. */
#include "ff7.h"
#include "snobo.h"
#include "story_pieces.h"

extern u8 story_pieces_reached[604];
extern void (*story_piece_routines[])(s32 piece, s32 isFirst);

/*
 * @routine snobo 800BC4EC ClearStoryPieces
 * WHAT IT DOES: Forgets which pieces of the course were drawn, for a new race.
 * HOW: Clears a byte for each piece, a word at a time.
 * Entry: nothing. Exit: story_pieces_reached and story_hit_piece are cleared.
 */
s32 ClearStoryPieces(void)
{
    s32 count;
    s32 *reached;

    count = 151;
    reached = (s32 *)story_pieces_reached;
    while (--count != -1) {
        *reached++ = 0;
    }
    story_hit_piece = 0;
}

/*
 * @routine snobo 800BC51C PlaceStoryPieceThings
 * WHAT IT DOES: Calls the routine of a piece of the course that is drawn, if it has one.
 * HOW: The routine is told whether the piece is drawn for the first time. Most put their things there only then.
 * Entry: the piece's number within the course. Exit: the piece counts as drawn.
 */
s32 PlaceStoryPieceThings(s32 pieceInCourse)
{
    s16 piece = pieceInCourse;
    s32 isFirst;

    isFirst = 0;
    if (story_pieces_reached[piece] == 0) {
        isFirst = 1;
        story_pieces_reached[piece] = 1;
    }
    if (story_piece_routines[piece] != NULL) {
        story_piece_routines[piece](piece, isFirst);
    }
}

/*
 * @routine snobo 800BD280 PlaceStoryPiece62Nothing
 * WHAT IT DOES: Nothing: piece 62 of the course has nothing on it.
 * HOW: The routine is empty; the table of the pieces names it all the same.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece62Nothing(s32 piece, s32 isFirst)
{
}

/*
 * @routine snobo 800BD3C4 PlaceStoryPiece91Nothing
 * WHAT IT DOES: Nothing: piece 91 of the course has nothing on it.
 * HOW: The routine is empty; the table of the pieces names it all the same.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece91Nothing(s32 piece, s32 isFirst)
{
}

/*
 * @routine snobo 800BD508 PlaceStoryPiece230Nothing
 * WHAT IT DOES: Nothing: piece 230 of the course has nothing on it.
 * HOW: The routine is empty; the table of the pieces names it all the same.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece230Nothing(s32 piece, s32 isFirst)
{
}

/*
 * @routine snobo 800BD510 PlaceStoryPiece231Nothing
 * WHAT IT DOES: Nothing: piece 231 of the course has nothing on it.
 * HOW: The routine is empty; the table of the pieces names it all the same.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece231Nothing(s32 piece, s32 isFirst)
{
}

/*
 * @routine snobo 800BF744 PlayStoryPiece518Sound
 * WHAT IT DOES: Plays a sound when piece 518 of the course is drawn for the first time, just before the stalactites.
 * HOW: It is sound 205 on channel 4, whose volume is left as it is.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlayStoryPiece518Sound(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaySnowboardSound(4, 205, 0);
    }
}
