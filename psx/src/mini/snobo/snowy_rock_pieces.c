/* The snowy rocks on the slope in the story's snowboard game, and the snowballs that bounce down to them. */
#include "ff7.h"
#include "snobo.h"
#include "story_pieces.h"

extern Place story_piece_465_snowy_rocks[2];
extern Place story_piece_467_snowy_rocks[2];
extern Place story_piece_468_bouncing_snowballs[2];
extern Place story_piece_469_snowy_rocks[2];
extern Place story_piece_470_bouncing_snowballs[2];
extern Place story_piece_473_snowy_rocks[2];
extern Place story_piece_474_snowy_rocks[2];
extern Place story_piece_475_snowy_rocks[2];
extern Place story_piece_477_bouncing_snowball;
extern Place story_piece_478_bouncing_snowball;
extern Place story_piece_479_snowy_rocks[2];
extern Place story_piece_480_snowy_rocks[2];
extern Place story_piece_483_bouncing_snowballs[2];
extern Place story_piece_484_bouncing_snowball;
extern Place story_piece_485_bouncing_snowball;
extern Place story_piece_485_snowy_rocks[2];
extern Place story_piece_486_bouncing_snowball;
extern Place story_piece_487_bouncing_snowball;
extern Place story_piece_488_bouncing_snowball;
extern Place story_piece_489_snowy_rocks[2];
extern Place story_piece_490_snowy_rocks[2];

/*
 * @routine snobo 800B9928 PlaceStoryPiece465SnowyRocks
 * WHAT IT DOES: Puts two rocks with snow on them on piece 465 of the course.
 * HOW: Only when the piece is drawn for the first time: two rocks with models 258 and 257, turned by 3584 like all
 *      rocks with snow, at the two places of a table.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece465SnowyRocks(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStorySnowyRock(piece, 1, story_piece_465_snowy_rocks);
        AddStorySnowyRock(piece, 0, &story_piece_465_snowy_rocks[1]);
    }
}

/*
 * @routine snobo 800B9B94 PlaceStoryPiece467SnowyRocks
 * WHAT IT DOES: Puts two rocks with snow on them on piece 467 of the course.
 * HOW: Only when the piece is drawn for the first time: two rocks with models 257 and 258, turned by 3584 like all
 *      rocks with snow, at the two places of a table.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece467SnowyRocks(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStorySnowyRock(piece, 0, story_piece_467_snowy_rocks);
        AddStorySnowyRock(piece, 1, &story_piece_467_snowy_rocks[1]);
    }
}

/*
 * @routine snobo 800B9E00 PlaceStoryPiece469SnowyRocks
 * WHAT IT DOES: Puts two rocks with snow on them on piece 469 of the course.
 * HOW: Only when the piece is drawn for the first time: two rocks with models 257 and 258, turned by 3584 like all
 *      rocks with snow, at the two places of a table.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece469SnowyRocks(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStorySnowyRock(piece, 0, story_piece_469_snowy_rocks);
        AddStorySnowyRock(piece, 1, &story_piece_469_snowy_rocks[1]);
    }
}

/*
 * @routine snobo 800BA06C PlaceStoryPiece473SnowyRocks
 * WHAT IT DOES: Puts two rocks with snow on them on piece 473 of the course.
 * HOW: Only when the piece is drawn for the first time: two rocks with model 257, turned by 3584 like all rocks with
 *      snow, at the two places of a table.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece473SnowyRocks(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStorySnowyRock(piece, 0, story_piece_473_snowy_rocks);
        AddStorySnowyRock(piece, 0, &story_piece_473_snowy_rocks[1]);
    }
}

/*
 * @routine snobo 800BA2D8 PlaceStoryPiece474SnowyRocks
 * WHAT IT DOES: Puts two rocks with snow on them on piece 474 of the course.
 * HOW: Only when the piece is drawn for the first time: two rocks with models 257 and 258, turned by 3584 like all
 *      rocks with snow, at the two places of a table.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece474SnowyRocks(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStorySnowyRock(piece, 0, story_piece_474_snowy_rocks);
        AddStorySnowyRock(piece, 1, &story_piece_474_snowy_rocks[1]);
    }
}

/*
 * @routine snobo 800BA544 PlaceStoryPiece475SnowyRocks
 * WHAT IT DOES: Puts two rocks with snow on them on piece 475 of the course.
 * HOW: Only when the piece is drawn for the first time: two rocks with model 258, turned by 3584 like all rocks with
 *      snow, at the two places of a table.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece475SnowyRocks(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStorySnowyRock(piece, 1, story_piece_475_snowy_rocks);
        AddStorySnowyRock(piece, 1, &story_piece_475_snowy_rocks[1]);
    }
}

/*
 * @routine snobo 800BA7B0 PlaceStoryPiece479SnowyRocks
 * WHAT IT DOES: Puts two rocks with snow on them on piece 479 of the course.
 * HOW: Only when the piece is drawn for the first time: two rocks with models 257 and 258, turned by 3584 like all
 *      rocks with snow, at the two places of a table.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece479SnowyRocks(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStorySnowyRock(piece, 0, story_piece_479_snowy_rocks);
        AddStorySnowyRock(piece, 1, &story_piece_479_snowy_rocks[1]);
    }
}

/*
 * @routine snobo 800BAA1C PlaceStoryPiece480SnowyRocks
 * WHAT IT DOES: Puts two rocks with snow on them on piece 480 of the course.
 * HOW: Only when the piece is drawn for the first time: two rocks with models 257 and 258, turned by 3584 like all
 *      rocks with snow, at the two places of a table.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece480SnowyRocks(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStorySnowyRock(piece, 0, story_piece_480_snowy_rocks);
        AddStorySnowyRock(piece, 1, &story_piece_480_snowy_rocks[1]);
    }
}

/*
 * @routine snobo 800BAC88 PlaceStoryPiece485BouncingSnowball
 * WHAT IT DOES: Puts a snowball that bounces down the slope and two rocks with snow on them on piece 485 of the
 *      course.
 * HOW: Only when the piece is drawn for the first time, in this order: a snowball of kind 2, turned by 1536 (4096 is
 *      a full turn), 1024 pixels above its place; two rocks with models 258 and 257, turned by 3584 like all rocks
 *      with snow, at the two places of a table. The snowball comes from the side of larger x and z, 20 pixels a frame
 *      in both, for 104 frames at a time.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece485BouncingSnowball(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryBouncingBall(piece, 0x600, 2, &story_piece_485_bouncing_snowball);
        AddStorySnowyRock(piece, 1, story_piece_485_snowy_rocks);
        AddStorySnowyRock(piece, 0, &story_piece_485_snowy_rocks[1]);
    }
}

/*
 * @routine snobo 800BAF30 PlaceStoryPiece489SnowyRocks
 * WHAT IT DOES: Puts two rocks with snow on them on piece 489 of the course.
 * HOW: Only when the piece is drawn for the first time: two rocks with models 258 and 257, turned by 3584 like all
 *      rocks with snow, at the two places of a table.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece489SnowyRocks(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStorySnowyRock(piece, 1, story_piece_489_snowy_rocks);
        AddStorySnowyRock(piece, 0, &story_piece_489_snowy_rocks[1]);
    }
}

/*
 * @routine snobo 800BB19C PlaceStoryPiece490SnowyRocks
 * WHAT IT DOES: Puts two rocks with snow on them on piece 490 of the course.
 * HOW: Only when the piece is drawn for the first time: two rocks with models 257 and 258, turned by 3584 like all
 *      rocks with snow, at the two places of a table.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece490SnowyRocks(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStorySnowyRock(piece, 0, story_piece_490_snowy_rocks);
        AddStorySnowyRock(piece, 1, &story_piece_490_snowy_rocks[1]);
    }
}

/*
 * @routine snobo 800BCE0C StartStorySnowball
 * WHAT IT DOES: The routine of a snowball that waits at the top: it starts it when its time is over.
 * HOW: Nothing happens while the rider is more than three pieces away. The ball starts at the place its values give,
 *      up to 240 pixels lower by chance, and takes its frames from the last value.
 * Entry: the actor. Exit: it is hidden, or its next routine lets it bounce down.
 */
void StartStorySnowball(StoryActor *actor)
{
    if (actor->piece - piece_in_course > 3) {
        return;
    }
    if (--actor->timer != -1) {
        actor->fadeFrames = -1;
    } else {
        actor->fadeFrames = 0;
        actor->look.radius = 160;
        actor->velocity.y = 0x8000;
        actor->timer = actor->look.values[3];
        actor->extraCount = 0;
        actor->look.place.x = actor->look.values[0];
        actor->look.place.y = actor->look.values[1] + ((rand() & 15) << 16);
        actor->look.place.z = actor->look.values[2];
        actor->look.move = BounceStorySnowball;
    }
}

/*
 * @routine snobo 800BF320 PlaceStoryPiece468BouncingSnowballs
 * WHAT IT DOES: Puts two snowballs that bounce down the slope on piece 468 of the course.
 * HOW: Only when the piece is drawn for the first time: two snowballs of kinds 0 and 1, turned by 1536 (4096 is a
 *      full turn), 1024 pixels above their places. The first comes from the side of larger x and z, 16 pixels a frame
 *      in both, for 144 frames at a time, the second from the side of smaller x and z, 16 pixels a frame in both, for
 *      144 frames.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece468BouncingSnowballs(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryBouncingBall(piece, 0x600, 0, story_piece_468_bouncing_snowballs);
        PlaceStoryBouncingBall(piece, 0x600, 1, &story_piece_468_bouncing_snowballs[1]);
    }
}

/*
 * @routine snobo 800BF384 PlaceStoryPiece470BouncingSnowballs
 * WHAT IT DOES: Puts two snowballs that bounce down the slope on piece 470 of the course.
 * HOW: Only when the piece is drawn for the first time: two snowballs of kinds 0 and 1, turned by 1536 (4096 is a
 *      full turn), 1024 pixels above their places. The first comes from the side of larger x and z, 16 pixels a frame
 *      in both, for 144 frames at a time, the second from the side of smaller x and z, 16 pixels a frame in both, for
 *      144 frames.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece470BouncingSnowballs(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryBouncingBall(piece, 0x600, 0, story_piece_470_bouncing_snowballs);
        PlaceStoryBouncingBall(piece, 0x600, 1, &story_piece_470_bouncing_snowballs[1]);
    }
}

/*
 * @routine snobo 800BF3E8 PlaceStoryPiece477BouncingSnowball
 * WHAT IT DOES: Puts a snowball that bounces down the slope on piece 477 of the course.
 * HOW: Only when the piece is drawn for the first time: a snowball of kind 3, turned by 1536 (4096 is a full turn),
 *      1024 pixels above its place. It comes from the side of smaller x and z, 20 pixels a frame in both, for 104
 *      frames at a time.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece477BouncingSnowball(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryBouncingBall(piece, 0x600, 3, &story_piece_477_bouncing_snowball);
    }
}

/*
 * @routine snobo 800BF420 PlaceStoryPiece478BouncingSnowball
 * WHAT IT DOES: Puts a snowball that bounces down the slope on piece 478 of the course.
 * HOW: Only when the piece is drawn for the first time: a snowball of kind 2, turned by 1536 (4096 is a full turn),
 *      1024 pixels above its place. It comes from the side of larger x and z, 20 pixels a frame in both, for 104
 *      frames at a time.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece478BouncingSnowball(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryBouncingBall(piece, 0x600, 2, &story_piece_478_bouncing_snowball);
    }
}

/*
 * @routine snobo 800BF458 PlaceStoryPiece483BouncingSnowballs
 * WHAT IT DOES: Puts two snowballs that bounce down the slope on piece 483 of the course.
 * HOW: Only when the piece is drawn for the first time: two snowballs of kinds 1 and 0, turned by 1536 (4096 is a
 *      full turn), 1024 pixels above their places. The first comes from the side of smaller x and z, 16 pixels a
 *      frame in both, for 144 frames at a time, the second from the side of larger x and z, 16 pixels a frame in
 *      both, for 144 frames.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece483BouncingSnowballs(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryBouncingBall(piece, 0x600, 1, story_piece_483_bouncing_snowballs);
        PlaceStoryBouncingBall(piece, 0x600, 0, &story_piece_483_bouncing_snowballs[1]);
    }
}

/*
 * @routine snobo 800BF4BC PlaceStoryPiece484BouncingSnowball
 * WHAT IT DOES: Puts a snowball that bounces down the slope on piece 484 of the course.
 * HOW: Only when the piece is drawn for the first time: a snowball of kind 3, turned by 1536 (4096 is a full turn),
 *      1024 pixels above its place. It comes from the side of smaller x and z, 20 pixels a frame in both, for 104
 *      frames at a time.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece484BouncingSnowball(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryBouncingBall(piece, 0x600, 3, &story_piece_484_bouncing_snowball);
    }
}

/*
 * @routine snobo 800BF4F4 PlaceStoryPiece486BouncingSnowball
 * WHAT IT DOES: Puts a snowball that bounces down the slope on piece 486 of the course.
 * HOW: Only when the piece is drawn for the first time: a snowball of kind 3, turned by 1536 (4096 is a full turn),
 *      1024 pixels above its place. It comes from the side of smaller x and z, 20 pixels a frame in both, for 104
 *      frames at a time.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece486BouncingSnowball(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryBouncingBall(piece, 0x600, 3, &story_piece_486_bouncing_snowball);
    }
}

/*
 * @routine snobo 800BF52C PlaceStoryPiece487BouncingSnowball
 * WHAT IT DOES: Puts a snowball that bounces down the slope on piece 487 of the course.
 * HOW: Only when the piece is drawn for the first time: a snowball of kind 2, turned by 1536 (4096 is a full turn),
 *      1024 pixels above its place. It comes from the side of larger x and z, 20 pixels a frame in both, for 104
 *      frames at a time.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece487BouncingSnowball(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryBouncingBall(piece, 0x600, 2, &story_piece_487_bouncing_snowball);
    }
}

/*
 * @routine snobo 800BF564 PlaceStoryPiece488BouncingSnowball
 * WHAT IT DOES: Puts a snowball that bounces down the slope on piece 488 of the course.
 * HOW: Only when the piece is drawn for the first time: a snowball of kind 1, turned by 1536 (4096 is a full turn),
 *      1024 pixels above its place. It comes from the side of smaller x and z, 16 pixels a frame in both, for 144
 *      frames at a time.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece488BouncingSnowball(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryBouncingBall(piece, 0x600, 1, &story_piece_488_bouncing_snowball);
    }
}
