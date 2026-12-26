/* The same code as mini/snobo/piece_routines.c, with the addresses of snobo2 (tools/clone.py). */
#include "ff7.h"
extern s32 PlaceSlopePieceThings(s32 pieceInCourse);
extern u8 saucer_pieces_reached[604];
extern void (*saucer_piece_routines[])(s32 piece, s32 isFirst);

/*
 * @routine snobo2 800B3B44 PlaceSlopePieceThings
 * WHAT IT DOES: Calls the routine of a piece of the course that is drawn, if it has one.
 * HOW: The routine is told whether the piece is drawn for the first time. Most put their things there only then.
 * Entry: the piece's number within the course. Exit: the piece counts as drawn.
 */
s32 PlaceSlopePieceThings(s32 pieceInCourse)
{
    s16 piece = pieceInCourse;
    s32 isFirst;

    isFirst = 0;
    if (saucer_pieces_reached[piece] == 0) {
        isFirst = 1;
        saucer_pieces_reached[piece] = 1;
    }
    if (saucer_piece_routines[piece] != NULL) {
        saucer_piece_routines[piece](piece, isFirst);
    }
}
