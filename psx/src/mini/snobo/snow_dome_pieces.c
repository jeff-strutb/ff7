/* The domes of snow on the slope in the story's snowboard game. */
#include "ff7.h"
#include "snobo.h"
#include "story_pieces.h"

extern Place story_piece_371_snow_dome;
extern Place story_piece_373_snow_dome;
extern Place story_piece_375_snow_dome;
extern Place story_piece_377_snow_dome;
extern Place story_piece_379_snow_dome;
extern Place story_piece_381_snow_dome;
extern Place story_piece_383_snow_domes[2];
extern Place story_piece_385_snow_dome;
extern Place story_piece_387_snow_dome;
extern Place story_piece_389_snow_dome;
extern Place story_piece_391_snow_dome;
extern Place story_piece_393_snow_domes[2];

/*
 * @routine snobo 800B55D0 PlaceStoryPiece383SnowDomes
 * WHAT IT DOES: Puts two domes of snow on piece 383 of the course.
 * HOW: Only when the piece is drawn for the first time: two domes with model 244, turned by 2446 (4096 is a full
 *      turn), at the two places of a table.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece383SnowDomes(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryDome(piece, 0x98E, story_piece_383_snow_domes);
        AddStoryDome(piece, 0x98E, &story_piece_383_snow_domes[1]);
    }
}

/*
 * @routine snobo 800B5B10 PlaceStoryPiece393SnowDomes
 * WHAT IT DOES: Puts two domes of snow on piece 393 of the course.
 * HOW: Only when the piece is drawn for the first time: two domes with model 244, turned by 2446 (4096 is a full
 *      turn), at the two places of a table.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece393SnowDomes(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryDome(piece, 0x98E, story_piece_393_snow_domes);
        AddStoryDome(piece, 0x98E, &story_piece_393_snow_domes[1]);
    }
}

/*
 * @routine snobo 800BE740 PlaceStoryPiece371SnowDome
 * WHAT IT DOES: Puts a dome of snow on piece 371 of the course.
 * HOW: Only when the piece is drawn for the first time: a dome with model 244, turned by 2446 (4096 is a full turn),
 *      at its one place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece371SnowDome(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryDome(piece, 0x98E, &story_piece_371_snow_dome);
    }
}

/*
 * @routine snobo 800BE870 PlaceStoryPiece373SnowDome
 * WHAT IT DOES: Puts a dome of snow on piece 373 of the course.
 * HOW: Only when the piece is drawn for the first time: a dome with model 244, turned by 2446 (4096 is a full turn),
 *      at its one place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece373SnowDome(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryDome(piece, 0x98E, &story_piece_373_snow_dome);
    }
}

/*
 * @routine snobo 800BE9A0 PlaceStoryPiece375SnowDome
 * WHAT IT DOES: Puts a dome of snow on piece 375 of the course.
 * HOW: Only when the piece is drawn for the first time: a dome with model 244, turned by 2446 (4096 is a full turn),
 *      at its one place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece375SnowDome(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryDome(piece, 0x98E, &story_piece_375_snow_dome);
    }
}

/*
 * @routine snobo 800BEAD0 PlaceStoryPiece377SnowDome
 * WHAT IT DOES: Puts a dome of snow on piece 377 of the course.
 * HOW: Only when the piece is drawn for the first time: a dome with model 244, turned by 2446 (4096 is a full turn),
 *      at its one place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece377SnowDome(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryDome(piece, 0x98E, &story_piece_377_snow_dome);
    }
}

/*
 * @routine snobo 800BEC00 PlaceStoryPiece379SnowDome
 * WHAT IT DOES: Puts a dome of snow on piece 379 of the course.
 * HOW: Only when the piece is drawn for the first time: a dome with model 244, turned by 2446 (4096 is a full turn),
 *      at its one place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece379SnowDome(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryDome(piece, 0x98E, &story_piece_379_snow_dome);
    }
}

/*
 * @routine snobo 800BED30 PlaceStoryPiece381SnowDome
 * WHAT IT DOES: Puts a dome of snow on piece 381 of the course.
 * HOW: Only when the piece is drawn for the first time: a dome with model 244, turned by 2446 (4096 is a full turn),
 *      at its one place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece381SnowDome(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryDome(piece, 0x98E, &story_piece_381_snow_dome);
    }
}

/*
 * @routine snobo 800BEE60 PlaceStoryPiece385SnowDome
 * WHAT IT DOES: Puts a dome of snow on piece 385 of the course.
 * HOW: Only when the piece is drawn for the first time: a dome with model 244, turned by 2446 (4096 is a full turn),
 *      at its one place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece385SnowDome(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryDome(piece, 0x98E, &story_piece_385_snow_dome);
    }
}

/*
 * @routine snobo 800BEF90 PlaceStoryPiece387SnowDome
 * WHAT IT DOES: Puts a dome of snow on piece 387 of the course.
 * HOW: Only when the piece is drawn for the first time: a dome with model 244, turned by 2446 (4096 is a full turn),
 *      at its one place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece387SnowDome(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryDome(piece, 0x98E, &story_piece_387_snow_dome);
    }
}

/*
 * @routine snobo 800BF0C0 PlaceStoryPiece389SnowDome
 * WHAT IT DOES: Puts a dome of snow on piece 389 of the course.
 * HOW: Only when the piece is drawn for the first time: a dome with model 244, turned by 2446 (4096 is a full turn),
 *      at its one place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece389SnowDome(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryDome(piece, 0x98E, &story_piece_389_snow_dome);
    }
}

/*
 * @routine snobo 800BF1F0 PlaceStoryPiece391SnowDome
 * WHAT IT DOES: Puts a dome of snow on piece 391 of the course.
 * HOW: Only when the piece is drawn for the first time: a dome with model 244, turned by 2446 (4096 is a full turn),
 *      at its one place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece391SnowDome(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryDome(piece, 0x98E, &story_piece_391_snow_dome);
    }
}
