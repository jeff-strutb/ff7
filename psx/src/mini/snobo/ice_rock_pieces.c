/* The rocks of ice on the slope in the story's snowboard game, and the snowballs that roll across between them. */
#include "ff7.h"
#include "snobo.h"
#include "story_pieces.h"

extern Place story_piece_316_ice_rocks[2];
extern Place story_piece_317_ice_rock;
extern Place story_piece_318_ice_rock;
extern Place story_piece_318_crossing_snowball;
extern Place story_piece_319_ice_rock;
extern Place story_piece_319_crossing_snowball;
extern Place story_piece_320_ice_rock;
extern Place story_piece_320_crossing_snowball;
extern Place story_piece_321_ice_rock;
extern Place story_piece_321_crossing_snowball;
extern Place story_piece_322_ice_rock;
extern Place story_piece_322_crossing_snowball;
extern Place story_piece_323_ice_rock;
extern Place story_piece_323_crossing_snowball;
extern Place story_piece_324_crossing_snowball;
extern Place story_piece_325_ice_rock;
extern Place story_piece_326_ice_rocks[2];
extern Place story_piece_327_ice_rocks[2];
extern Place story_piece_329_ice_rocks[2];
extern Place story_piece_330_crossing_snowball;
extern Place story_piece_331_ice_rocks[2];
extern Place story_piece_331_crossing_snowball;
extern Place story_piece_332_crossing_snowballs[2];
extern Place story_piece_333_ice_rock;
extern Place story_piece_334_ice_rock;
extern Place story_piece_334_crossing_snowball;
extern Place story_piece_335_crossing_snowball;
extern Place story_piece_335_ice_rock;
extern Place story_piece_336_crossing_snowballs[2];
extern Place story_piece_337_ice_rock;
extern Place story_piece_338_ice_rocks[2];
extern Place story_piece_340_ice_rocks[2];
extern Place story_piece_342_ice_rock;
extern Place story_piece_342_crossing_snowballs[2];
extern Place story_piece_344_ice_rocks[2];
extern Place story_piece_346_ice_rocks[2];

/*
 * @routine snobo 800B2E5C PlaceStoryPiece316IceRocks
 * WHAT IT DOES: Puts two rocks of ice on piece 316 of the course.
 * HOW: Only when the piece is drawn for the first time: two rocks with model 259, turned by 568 like all rocks of
 *      ice, at the two places of a table.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece316IceRocks(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryIceRock(piece, story_piece_316_ice_rocks);
        AddStoryIceRock(piece, &story_piece_316_ice_rocks[1]);
    }
}

/*
 * @routine snobo 800B30B0 PlaceStoryPiece326IceRocks
 * WHAT IT DOES: Puts two rocks of ice on piece 326 of the course.
 * HOW: Only when the piece is drawn for the first time: two rocks with model 259, turned by 568 like all rocks of
 *      ice, at the two places of a table.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece326IceRocks(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryIceRock(piece, story_piece_326_ice_rocks);
        AddStoryIceRock(piece, &story_piece_326_ice_rocks[1]);
    }
}

/*
 * @routine snobo 800B3304 PlaceStoryPiece327IceRocks
 * WHAT IT DOES: Puts two rocks of ice on piece 327 of the course.
 * HOW: Only when the piece is drawn for the first time: two rocks with model 259, turned by 568 like all rocks of
 *      ice, at the two places of a table.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece327IceRocks(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryIceRock(piece, story_piece_327_ice_rocks);
        AddStoryIceRock(piece, &story_piece_327_ice_rocks[1]);
    }
}

/*
 * @routine snobo 800B3558 PlaceStoryPiece329IceRocks
 * WHAT IT DOES: Puts two rocks of ice on piece 329 of the course.
 * HOW: Only when the piece is drawn for the first time: two rocks with model 259, turned by 568 like all rocks of
 *      ice, at the two places of a table.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece329IceRocks(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryIceRock(piece, story_piece_329_ice_rocks);
        AddStoryIceRock(piece, &story_piece_329_ice_rocks[1]);
    }
}

/*
 * @routine snobo 800B37AC PlaceStoryPiece331CrossingSnowball
 * WHAT IT DOES: Puts a snowball that rolls across the way and two rocks of ice on piece 331 of the course.
 * HOW: Only when the piece is drawn for the first time, in this order: a snowball of kind 3, 128 pixels above its
 *      place, which rolls towards smaller z for 152 frames at a time; two rocks with model 259, turned by 568 like
 *      all rocks of ice, at the two places of a table.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece331CrossingSnowball(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryCrossingBall(piece, 3, &story_piece_331_crossing_snowball);
        AddStoryIceRock(piece, story_piece_331_ice_rocks);
        AddStoryIceRock(piece, &story_piece_331_ice_rocks[1]);
    }
}

/*
 * @routine snobo 800B3A38 PlaceStoryPiece338IceRocks
 * WHAT IT DOES: Puts two rocks of ice on piece 338 of the course.
 * HOW: Only when the piece is drawn for the first time: two rocks with model 259, turned by 568 like all rocks of
 *      ice, at the two places of a table.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece338IceRocks(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryIceRock(piece, story_piece_338_ice_rocks);
        AddStoryIceRock(piece, &story_piece_338_ice_rocks[1]);
    }
}

/*
 * @routine snobo 800B3C8C PlaceStoryPiece340IceRocks
 * WHAT IT DOES: Puts two rocks of ice on piece 340 of the course.
 * HOW: Only when the piece is drawn for the first time: two rocks with model 259, turned by 568 like all rocks of
 *      ice, at the two places of a table.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece340IceRocks(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryIceRock(piece, story_piece_340_ice_rocks);
        AddStoryIceRock(piece, &story_piece_340_ice_rocks[1]);
    }
}

/*
 * @routine snobo 800B3EE0 PlaceStoryPiece342IceRock
 * WHAT IT DOES: Puts a rock of ice and two snowballs that roll across the way on piece 342 of the course.
 * HOW: Only when the piece is drawn for the first time, in this order: a rock with model 259, turned by 568 like all
 *      rocks of ice, at its one place; two snowballs of kinds 3 and 2, 128 pixels above their places. The first rolls
 *      towards smaller z for 152 frames at a time, the second towards smaller x for 152 frames.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece342IceRock(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryIceRock(piece, &story_piece_342_ice_rock);
        PlaceStoryCrossingBall(piece, 3, story_piece_342_crossing_snowballs);
        PlaceStoryCrossingBall(piece, 2, &story_piece_342_crossing_snowballs[1]);
    }
}

/*
 * @routine snobo 800B4064 PlaceStoryPiece344IceRocks
 * WHAT IT DOES: Puts two rocks of ice on piece 344 of the course.
 * HOW: Only when the piece is drawn for the first time: two rocks with model 259, turned by 568 like all rocks of
 *      ice, at the two places of a table.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece344IceRocks(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryIceRock(piece, story_piece_344_ice_rocks);
        AddStoryIceRock(piece, &story_piece_344_ice_rocks[1]);
    }
}

/*
 * @routine snobo 800B42B8 PlaceStoryPiece346IceRocks
 * WHAT IT DOES: Puts two rocks of ice on piece 346 of the course.
 * HOW: Only when the piece is drawn for the first time: two rocks with model 259, turned by 568 like all rocks of
 *      ice, at the two places of a table.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece346IceRocks(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryIceRock(piece, story_piece_346_ice_rocks);
        AddStoryIceRock(piece, &story_piece_346_ice_rocks[1]);
    }
}

/*
 * @routine snobo 800BD678 PlaceStoryPiece317IceRock
 * WHAT IT DOES: Puts a rock of ice on piece 317 of the course.
 * HOW: Only when the piece is drawn for the first time: a rock with model 259, turned by 568 like all rocks of ice,
 *      at its one place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece317IceRock(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryIceRock(piece, &story_piece_317_ice_rock);
    }
}

/*
 * @routine snobo 800BD7A8 PlaceStoryPiece318CrossingSnowball
 * WHAT IT DOES: Puts a snowball that rolls across the way and a rock of ice on piece 318 of the course.
 * HOW: Only when the piece is drawn for the first time, in this order: a snowball of kind 0, 128 pixels above its
 *      place, which rolls towards smaller x for 128 frames at a time; a rock with model 259, turned by 568 like all
 *      rocks of ice, at its one place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece318CrossingSnowball(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryCrossingBall(piece, 0, &story_piece_318_crossing_snowball);
        AddStoryIceRock(piece, &story_piece_318_ice_rock);
    }
}

/*
 * @routine snobo 800BD908 PlaceStoryPiece319IceRock
 * WHAT IT DOES: Puts a rock of ice and a snowball that rolls across the way on piece 319 of the course.
 * HOW: Only when the piece is drawn for the first time, in this order: a rock with model 259, turned by 568 like all
 *      rocks of ice, at its one place; a snowball of kind 1, 128 pixels above its place, which rolls towards smaller
 *      z for 128 frames at a time.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece319IceRock(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryIceRock(piece, &story_piece_319_ice_rock);
        PlaceStoryCrossingBall(piece, 1, &story_piece_319_crossing_snowball);
    }
}

/*
 * @routine snobo 800BDA64 PlaceStoryPiece320IceRock
 * WHAT IT DOES: Puts a rock of ice and a snowball that rolls across the way on piece 320 of the course.
 * HOW: Only when the piece is drawn for the first time, in this order: a rock with model 259, turned by 568 like all
 *      rocks of ice, at its one place; a snowball of kind 0, 128 pixels above its place, which rolls towards smaller
 *      x for 128 frames at a time.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece320IceRock(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryIceRock(piece, &story_piece_320_ice_rock);
        PlaceStoryCrossingBall(piece, 0, &story_piece_320_crossing_snowball);
    }
}

/*
 * @routine snobo 800BDBC0 PlaceStoryPiece321IceRock
 * WHAT IT DOES: Puts a rock of ice and a snowball that rolls across the way on piece 321 of the course.
 * HOW: Only when the piece is drawn for the first time, in this order: a rock with model 259, turned by 568 like all
 *      rocks of ice, at its one place; a snowball of kind 1, 128 pixels above its place, which rolls towards smaller
 *      z for 128 frames at a time.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece321IceRock(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryIceRock(piece, &story_piece_321_ice_rock);
        PlaceStoryCrossingBall(piece, 1, &story_piece_321_crossing_snowball);
    }
}

/*
 * @routine snobo 800BDD1C PlaceStoryPiece322IceRock
 * WHAT IT DOES: Puts a rock of ice and a snowball that rolls across the way on piece 322 of the course.
 * HOW: Only when the piece is drawn for the first time, in this order: a rock with model 259, turned by 568 like all
 *      rocks of ice, at its one place; a snowball of kind 0, 128 pixels above its place, which rolls towards smaller
 *      x for 128 frames at a time.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece322IceRock(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryIceRock(piece, &story_piece_322_ice_rock);
        PlaceStoryCrossingBall(piece, 0, &story_piece_322_crossing_snowball);
    }
}

/*
 * @routine snobo 800BDE78 PlaceStoryPiece323IceRock
 * WHAT IT DOES: Puts a rock of ice and a snowball that rolls across the way on piece 323 of the course.
 * HOW: Only when the piece is drawn for the first time, in this order: a rock with model 259, turned by 568 like all
 *      rocks of ice, at its one place; a snowball of kind 1, 128 pixels above its place, which rolls towards smaller
 *      z for 128 frames at a time.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece323IceRock(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryIceRock(piece, &story_piece_323_ice_rock);
        PlaceStoryCrossingBall(piece, 1, &story_piece_323_crossing_snowball);
    }
}

/*
 * @routine snobo 800BDFD4 PlaceStoryPiece324CrossingSnowball
 * WHAT IT DOES: Puts a snowball that rolls across the way on piece 324 of the course.
 * HOW: Only when the piece is drawn for the first time: a snowball of kind 0, 128 pixels above its place, which rolls
 *      towards smaller x for 128 frames at a time.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece324CrossingSnowball(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryCrossingBall(piece, 0, &story_piece_324_crossing_snowball);
    }
}

/*
 * @routine snobo 800BE008 PlaceStoryPiece325IceRock
 * WHAT IT DOES: Puts a rock of ice on piece 325 of the course.
 * HOW: Only when the piece is drawn for the first time: a rock with model 259, turned by 568 like all rocks of ice,
 *      at its one place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece325IceRock(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryIceRock(piece, &story_piece_325_ice_rock);
    }
}

/*
 * @routine snobo 800BE138 PlaceStoryPiece330CrossingSnowball
 * WHAT IT DOES: Puts a snowball that rolls across the way on piece 330 of the course.
 * HOW: Only when the piece is drawn for the first time: a snowball of kind 2, 128 pixels above its place, which rolls
 *      towards smaller x for 152 frames at a time.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece330CrossingSnowball(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryCrossingBall(piece, 2, &story_piece_330_crossing_snowball);
    }
}

/*
 * @routine snobo 800BE16C PlaceStoryPiece332CrossingSnowballs
 * WHAT IT DOES: Puts two snowballs that roll across the way on piece 332 of the course.
 * HOW: Only when the piece is drawn for the first time: two snowballs of kinds 3 and 0, 128 pixels above their
 *      places. The first rolls towards smaller z for 152 frames at a time, the second towards smaller x for 128
 *      frames.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece332CrossingSnowballs(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryCrossingBall(piece, 3, story_piece_332_crossing_snowballs);
        PlaceStoryCrossingBall(piece, 0, &story_piece_332_crossing_snowballs[1]);
    }
}

/*
 * @routine snobo 800BE1C8 PlaceStoryPiece333IceRock
 * WHAT IT DOES: Puts a rock of ice on piece 333 of the course.
 * HOW: Only when the piece is drawn for the first time: a rock with model 259, turned by 568 like all rocks of ice,
 *      at its one place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece333IceRock(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryIceRock(piece, &story_piece_333_ice_rock);
    }
}

/*
 * @routine snobo 800BE2F8 PlaceStoryPiece334CrossingSnowball
 * WHAT IT DOES: Puts a snowball that rolls across the way and a rock of ice on piece 334 of the course.
 * HOW: Only when the piece is drawn for the first time, in this order: a snowball of kind 1, 128 pixels above its
 *      place, which rolls towards smaller z for 128 frames at a time; a rock with model 259, turned by 568 like all
 *      rocks of ice, at its one place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece334CrossingSnowball(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryCrossingBall(piece, 1, &story_piece_334_crossing_snowball);
        AddStoryIceRock(piece, &story_piece_334_ice_rock);
    }
}

/*
 * @routine snobo 800BE458 PlaceStoryPiece335IceRock
 * WHAT IT DOES: Puts a rock of ice and a snowball that rolls across the way on piece 335 of the course.
 * HOW: Only when the piece is drawn for the first time, in this order: a rock with model 259, turned by 568 like all
 *      rocks of ice, at its one place; a snowball of kind 0, 128 pixels above its place, which rolls towards smaller
 *      x for 128 frames at a time.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece335IceRock(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryIceRock(piece, &story_piece_335_ice_rock);
        PlaceStoryCrossingBall(piece, 0, &story_piece_335_crossing_snowball);
    }
}

/*
 * @routine snobo 800BE5B4 PlaceStoryPiece336CrossingSnowballs
 * WHAT IT DOES: Puts two snowballs that roll across the way on piece 336 of the course.
 * HOW: Only when the piece is drawn for the first time: two snowballs of kinds 2 and 1, 128 pixels above their
 *      places. The first rolls towards smaller x for 152 frames at a time, the second towards smaller z for 128
 *      frames.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece336CrossingSnowballs(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryCrossingBall(piece, 2, story_piece_336_crossing_snowballs);
        PlaceStoryCrossingBall(piece, 1, &story_piece_336_crossing_snowballs[1]);
    }
}

/*
 * @routine snobo 800BE610 PlaceStoryPiece337IceRock
 * WHAT IT DOES: Puts a rock of ice on piece 337 of the course.
 * HOW: Only when the piece is drawn for the first time: a rock with model 259, turned by 568 like all rocks of ice,
 *      at its one place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece337IceRock(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryIceRock(piece, &story_piece_337_ice_rock);
    }
}
