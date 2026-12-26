/* The snowmen, big and small, that stand on the slope in the story's snowboard game. */
#include "ff7.h"
#include "snobo.h"
#include "story_pieces.h"

extern Place story_piece_50_big_snowman;
extern Place story_piece_115_big_snowman;
extern Place story_piece_265_snowmen[2];
extern Place story_piece_265_balloon;
extern Place story_piece_269_snowman;
extern Place story_piece_270_snowmen[2];
extern Place story_piece_270_balloon;
extern Place story_piece_277_big_snowman;
extern Place story_piece_557_snowmen[3];
extern Place story_piece_558_snowmen[2];
extern Place story_piece_559_snowmen[3];
extern Place story_piece_560_snowmen[2];
extern Place story_piece_561_big_snowmen[2];

/*
 * @routine snobo 800B23B4 PlaceStoryPiece265Snowmen
 * WHAT IT DOES: Puts two chocobos made of snow and a balloon worth one point on piece 265 of the course.
 * HOW: Only when the piece is drawn for the first time, in this order: two figures of snow with model 236, turned by
 *      2560 (4096 is a full turn), at the two places of a table; a balloon of kind 0, turned by 2560, 160 pixels
 *      above its place. The figures have the routine that hops.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece265Snowmen(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStorySnowman(piece, 0xA00, 2, story_piece_265_snowmen);
        AddStorySnowman(piece, 0xA00, 2, &story_piece_265_snowmen[1]);
        AddStoryBalloon(piece, 0xA00, 0, &story_piece_265_balloon);
    }
}

/*
 * @routine snobo 800B27A0 PlaceStoryPiece269Snowman
 * WHAT IT DOES: Puts a chocobo made of snow on piece 269 of the course.
 * HOW: Only when the piece is drawn for the first time: a figure of snow with model 236, turned by 3525 (4096 is a
 *      full turn), at its one place. It has the routine that hops.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece269Snowman(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStorySnowman(piece, 0xDC5, 2, &story_piece_269_snowman);
    }
}

/*
 * @routine snobo 800B28F4 PlaceStoryPiece270Snowmen
 * WHAT IT DOES: Puts two chocobos made of snow and a balloon worth three points on piece 270 of the course.
 * HOW: Only when the piece is drawn for the first time, in this order: two figures of snow with model 236, turned by
 *      3653 (4096 is a full turn), at the two places of a table; a balloon of kind 1, turned by 3624, 160 pixels
 *      above its place. The figures have the routine that hops.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece270Snowmen(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStorySnowman(piece, 0xE45, 2, story_piece_270_snowmen);
        AddStorySnowman(piece, 0xE45, 2, &story_piece_270_snowmen[1]);
        AddStoryBalloon(piece, 0xE28, 1, &story_piece_270_balloon);
    }
}

/*
 * @routine snobo 800BB580 PlaceStoryPiece557Snowmen
 * WHAT IT DOES: Puts three chocobos made of snow on piece 557 of the course.
 * HOW: Only when the piece is drawn for the first time: three figures of snow with model 236, turned by 4779 (4096 is
 *      a full turn), at the three places of a table. They have the routine that hops.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece557Snowmen(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStorySnowman(piece, 0x12AB, 2, story_piece_557_snowmen);
        AddStorySnowman(piece, 0x12AB, 2, &story_piece_557_snowmen[1]);
        AddStorySnowman(piece, 0x12AB, 2, &story_piece_557_snowmen[2]);
    }
}

/*
 * @routine snobo 800BB964 PlaceStoryPiece558Snowmen
 * WHAT IT DOES: Puts two chocobos made of snow on piece 558 of the course.
 * HOW: Only when the piece is drawn for the first time: two figures of snow with model 236, turned by 4779 (4096 is a
 *      full turn), at the two places of a table. They have the routine that hops.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece558Snowmen(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStorySnowman(piece, 0x12AB, 2, story_piece_558_snowmen);
        AddStorySnowman(piece, 0x12AB, 2, &story_piece_558_snowmen[1]);
    }
}

/*
 * @routine snobo 800BBC00 PlaceStoryPiece559Snowmen
 * WHAT IT DOES: Puts three chocobos made of snow on piece 559 of the course.
 * HOW: Only when the piece is drawn for the first time: three figures of snow with model 236, turned by 4779 (4096 is
 *      a full turn), at the three places of a table. They have the routine that hops.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece559Snowmen(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStorySnowman(piece, 0x12AB, 2, story_piece_559_snowmen);
        AddStorySnowman(piece, 0x12AB, 2, &story_piece_559_snowmen[1]);
        AddStorySnowman(piece, 0x12AB, 2, &story_piece_559_snowmen[2]);
    }
}

/*
 * @routine snobo 800BBFE4 PlaceStoryPiece560Snowmen
 * WHAT IT DOES: Puts two chocobos made of snow on piece 560 of the course.
 * HOW: Only when the piece is drawn for the first time: two figures of snow with model 236, turned by 4779 (4096 is a
 *      full turn), at the two places of a table. They have the routine that hops.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece560Snowmen(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStorySnowman(piece, 0x12AB, 2, story_piece_560_snowmen);
        AddStorySnowman(piece, 0x12AB, 2, &story_piece_560_snowmen[1]);
    }
}

/*
 * @routine snobo 800BC280 PlaceStoryPiece561BigSnowmen
 * WHAT IT DOES: Puts two big chocobos made of snow on piece 561 of the course.
 * HOW: Only when the piece is drawn for the first time: two big figures of snow with model 236, turned by 683 (4096
 *      is a full turn), at the two places of a table. They are the small one at twice its size.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece561BigSnowmen(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryBigSnowman(piece, 683, 2, story_piece_561_big_snowmen);
        AddStoryBigSnowman(piece, 683, 2, &story_piece_561_big_snowmen[1]);
    }
}

/*
 * @routine snobo 800BD008 PlaceStoryPiece50BigSnowman
 * WHAT IT DOES: Puts a big snowman on piece 50 of the course.
 * HOW: Only when the piece is drawn for the first time: a big figure of snow with model 234, turned by 1830 (4096 is
 *      a full turn), at its one place. It is the small one at twice its size.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece50BigSnowman(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryBigSnowman(piece, 0x726, 0, &story_piece_50_big_snowman);
    }
}

/*
 * @routine snobo 800BD3CC PlaceStoryPiece115BigSnowman
 * WHAT IT DOES: Puts a big snowman on piece 115 of the course.
 * HOW: Only when the piece is drawn for the first time: a big figure of snow with model 234, turned by 3584 (4096 is
 *      a full turn), at its one place. It is the small one at twice its size.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece115BigSnowman(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryBigSnowman(piece, 0xE00, 0, &story_piece_115_big_snowman);
    }
}

/*
 * @routine snobo 800BD53C PlaceStoryPiece277BigSnowman
 * WHAT IT DOES: Puts a big chocobo made of snow on piece 277 of the course.
 * HOW: Only when the piece is drawn for the first time: a big figure of snow with model 236, turned by 3925 (4096 is
 *      a full turn), at its one place. It is the small one at twice its size.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece277BigSnowman(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryBigSnowman(piece, 0xF55, 2, &story_piece_277_big_snowman);
    }
}
