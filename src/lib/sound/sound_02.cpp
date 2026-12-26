#include "game.h"

/* WHAT IT DOES: Gives the file name of a piece of music.
 * HOW: Looks it up in the table of names. A number below 0 is not caught.
 * Entry: number of the piece.
 * Exit: returns the name without its ending, or 0 above 98. */
/* @implements 0x00740290 ff7 GetMusicFileName */
int GetMusicFileName(int pieceNumber)
{
    if (pieceNumber <= 98) {
        return musicFileNames[pieceNumber];
    }
    return 0;
}
