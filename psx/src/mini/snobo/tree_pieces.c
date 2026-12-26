/* The wood on the slope in the story's snowboard game. */
#include "ff7.h"
#include "snobo.h"
#include "story_pieces.h"

/* Where a tree stands on its piece. */
typedef struct { s16 x, y, z; } TreePlace;

extern TreePlace story_tree_places[4][4];
extern s16 story_tree_shifts[5];
extern s16 story_tree_shift_index;
extern Place story_tree_place;

extern Place story_piece_236_balloon;
extern Place story_piece_239_balloon;
extern Place story_piece_243_balloon;
extern Place story_piece_248_balloon;
extern Place story_piece_252_balloon;
extern Place story_piece_256_balloon;

void PlaceStoryTrees(s32 piece);

/*
 * @routine snobo 800B18B0 PlaceStoryTrees
 * WHAT IT DOES: Puts four trees on a piece of the course.
 * HOW: There are four sets of places, which take turns from piece to piece. A shift from a small table is added to x
 *      and z of each tree. That table goes round on its own, so that the same set does not look the same again.
 * Entry: the piece's number. Exit: story_tree_shift_index is the shift that comes next.
 */
void PlaceStoryTrees(s32 piece)
{
    Place *origin;
    TreePlace *place;
    s32 count;
    s32 shift;

    origin = &course_places[piece];
    place = story_tree_places[piece & 3];
    for (count = 4; --count != -1; place++) {
        shift = story_tree_shifts[story_tree_shift_index];
        story_tree_place.x = origin->x + place->x + shift << 12;
        story_tree_place.y = origin->y + place->y << 12;
        story_tree_place.z = origin->z + place->z + shift << 12;
        AddStoryTree(piece, count & 1 ? 0xD80 : 0xE80, &story_tree_place, 1);
        if (++story_tree_shift_index >= 4) {
            story_tree_shift_index = 0;
        }
    }
}

/*
 * @routine snobo 800B1AE4 PlaceStoryPiece236Trees
 * WHAT IT DOES: Puts a balloon worth one point and four trees on piece 236 of the course.
 * HOW: Only when the piece is drawn for the first time, in this order: a balloon of kind 0, turned by 1536 (4096 is a
 *      full turn), 160 pixels above its place; four trees by the routine that all pieces of the wood share.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece236Trees(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryBalloon(piece, 0x600, 0, &story_piece_236_balloon);
        PlaceStoryTrees(piece);
    }
}

/*
 * @routine snobo 800B1C5C PlaceStoryPiece239Trees
 * WHAT IT DOES: Puts a balloon worth one point and four trees on piece 239 of the course.
 * HOW: Only when the piece is drawn for the first time, in this order: a balloon of kind 0, turned by 1536 (4096 is a
 *      full turn), 160 pixels above its place; four trees by the routine that all pieces of the wood share.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece239Trees(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryBalloon(piece, 0x600, 0, &story_piece_239_balloon);
        PlaceStoryTrees(piece);
    }
}

/*
 * @routine snobo 800B1DD4 PlaceStoryPiece243Trees
 * WHAT IT DOES: Puts a balloon worth one point and four trees on piece 243 of the course.
 * HOW: Only when the piece is drawn for the first time, in this order: a balloon of kind 0, turned by 1536 (4096 is a
 *      full turn), 160 pixels above its place; four trees by the routine that all pieces of the wood share.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece243Trees(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryBalloon(piece, 0x600, 0, &story_piece_243_balloon);
        PlaceStoryTrees(piece);
    }
}

/*
 * @routine snobo 800B1F4C PlaceStoryPiece248Trees
 * WHAT IT DOES: Puts a balloon worth one point and four trees on piece 248 of the course.
 * HOW: Only when the piece is drawn for the first time, in this order: a balloon of kind 0, turned by 1536 (4096 is a
 *      full turn), 160 pixels above its place; four trees by the routine that all pieces of the wood share.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece248Trees(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryBalloon(piece, 0x600, 0, &story_piece_248_balloon);
        PlaceStoryTrees(piece);
    }
}

/*
 * @routine snobo 800B20C4 PlaceStoryPiece252Trees
 * WHAT IT DOES: Puts a balloon worth one point and four trees on piece 252 of the course.
 * HOW: Only when the piece is drawn for the first time, in this order: a balloon of kind 0, turned by 1536 (4096 is a
 *      full turn), 160 pixels above its place; four trees by the routine that all pieces of the wood share.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece252Trees(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryBalloon(piece, 0x600, 0, &story_piece_252_balloon);
        PlaceStoryTrees(piece);
    }
}

/*
 * @routine snobo 800B223C PlaceStoryPiece256Trees
 * WHAT IT DOES: Puts a balloon worth one point and four trees on piece 256 of the course.
 * HOW: Only when the piece is drawn for the first time, in this order: a balloon of kind 0, turned by 1536 (4096 is a
 *      full turn), 160 pixels above its place; four trees by the routine that all pieces of the wood share.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece256Trees(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryBalloon(piece, 0x600, 0, &story_piece_256_balloon);
        PlaceStoryTrees(piece);
    }
}

/*
 * @routine snobo 800BD518 PlaceStoryPiece233Trees
 * WHAT IT DOES: Puts four trees on a piece of the wood that has nothing else.
 * HOW: Only when the piece is drawn for the first time: one call of the routine that puts four trees on a piece. The
 *      table of the pieces names it for 21 pieces from 233 to 259.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece233Trees(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryTrees(piece);
    }
}
