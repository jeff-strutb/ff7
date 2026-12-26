/* The stalactites in the cave of the story's snowboard game. */
#include "ff7.h"
#include "snobo.h"
#include "story_pieces.h"

extern StalactitePlace story_piece_519_stalactites[3];
extern StalactitePlace story_piece_520_stalactites[2];
extern StalactitePlace story_piece_525_stalactites[3];
extern StalactitePlace story_piece_526_stalactites[2];
extern StalactitePlace story_piece_527_stalactites[2];
extern StalactitePlace story_piece_528_stalactites[4];
extern StalactitePlace story_piece_529_stalactites[3];
extern StalactitePlace story_piece_530_stalactites[2];
extern StalactitePlace story_piece_531_stalactites[2];
extern StalactitePlace story_piece_532_stalactites[2];
extern StalactitePlace story_piece_533_stalactites[2];
extern StalactitePlace story_piece_534_stalactites[2];
extern StalactitePlace story_piece_535_stalactites[4];
extern StalactitePlace story_piece_536_stalactites[2];

/* How far two places are from each other, seen from above, in pixels. */
extern __inline__ s32 GetStoryDistance(Place *first, Place *second)
{
    s32 x;
    s32 z;

    x = first->x - second->x >> 12;
    z = first->z - second->z >> 12;
    return SquareRoot0(x * x + z * z);
}

/*
 * @routine snobo 800BCD30 WaitStoryStalactite
 * WHAT IT DOES: The routine of a stalactite that still hangs: it lets go when the rider comes near.
 * HOW: It is hidden while the rider is more than two pieces away. Near is a distance that grows with his speed. From
 *      then on it can be hit, a big one from further away.
 * Entry: the actor. Exit: its next routine makes it fall.
 */
void WaitStoryStalactite(StoryActor *actor)
{
    actor->fadeFrames = actor->piece - piece_in_course > 2 ? -1 : 0;
    if (GetStoryDistance((Place *)&story_rider.place, &actor->look.place) < story_rider.speed + 0x400) {
        actor->look.move = DropStoryStalactite;
        if (actor->look.values[0] & 1) {
            actor->look.radius = 96;
            actor->look.height = 256;
            actor->look.lowHeight = 256;
        } else {
            actor->look.radius = 64;
            actor->look.height = 256;
            actor->look.lowHeight = 256;
        }
    }
}

/*
 * @routine snobo 800BF770 PlaceStoryPiece519Stalactites
 * WHAT IT DOES: Puts a small stalactite that falls, a small stalactite that never falls and a big stalactite that
 *      never falls on piece 519 of the course.
 * HOW: Only when the piece is drawn for the first time: three stalactites of kinds 0, 2 and 3, turned by 0, 2560 and
 *      1024 (4096 is a full turn). Bit 0 of the kind makes one big, bit 1 keeps it from falling. The table has a
 *      place on the ground and a height for each.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece519Stalactites(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryStalactite(piece, 0, 0, story_piece_519_stalactites);
        PlaceStoryStalactite(piece, 0xA00, 2, &story_piece_519_stalactites[1]);
        PlaceStoryStalactite(piece, 0x400, 3, &story_piece_519_stalactites[2]);
    }
}

/*
 * @routine snobo 800BF7E8 PlaceStoryPiece520Stalactites
 * WHAT IT DOES: Puts a small stalactite that falls and a small stalactite that never falls on piece 520 of the
 *      course.
 * HOW: Only when the piece is drawn for the first time: two stalactites of kinds 0 and 2, turned by 2048 and 768
 *      (4096 is a full turn). Bit 0 of the kind makes one big, bit 1 keeps it from falling. The table has a place on
 *      the ground and a height for each.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece520Stalactites(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryStalactite(piece, 0x800, 0, story_piece_520_stalactites);
        PlaceStoryStalactite(piece, 0x300, 2, &story_piece_520_stalactites[1]);
    }
}

/*
 * @routine snobo 800BF84C PlaceStoryPiece525Stalactites
 * WHAT IT DOES: Puts a small stalactite that never falls, a big stalactite that falls and a small stalactite that
 *      never falls on piece 525 of the course.
 * HOW: Only when the piece is drawn for the first time: three stalactites of kinds 2, 1 and 2, turned by 3072, 0 and
 *      1792 (4096 is a full turn). Bit 0 of the kind makes one big, bit 1 keeps it from falling. The table has a
 *      place on the ground and a height for each.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece525Stalactites(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryStalactite(piece, 0xC00, 2, story_piece_525_stalactites);
        PlaceStoryStalactite(piece, 0, 1, &story_piece_525_stalactites[1]);
        PlaceStoryStalactite(piece, 0x700, 2, &story_piece_525_stalactites[2]);
    }
}

/*
 * @routine snobo 800BF8C4 PlaceStoryPiece526Stalactites
 * WHAT IT DOES: Puts two small stalactites that never fall on piece 526 of the course.
 * HOW: Only when the piece is drawn for the first time: two stalactites of kind 2, turned by 1536 and 3072 (4096 is a
 *      full turn). Bit 0 of the kind makes one big, bit 1 keeps it from falling. The table has a place on the ground
 *      and a height for each.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece526Stalactites(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryStalactite(piece, 0x600, 2, story_piece_526_stalactites);
        PlaceStoryStalactite(piece, 0xC00, 2, &story_piece_526_stalactites[1]);
    }
}

/*
 * @routine snobo 800BF928 PlaceStoryPiece527Stalactites
 * WHAT IT DOES: Puts two small stalactites that never fall on piece 527 of the course.
 * HOW: Only when the piece is drawn for the first time: two stalactites of kind 2, turned by 1536 and 3072 (4096 is a
 *      full turn). Bit 0 of the kind makes one big, bit 1 keeps it from falling. The table has a place on the ground
 *      and a height for each.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece527Stalactites(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryStalactite(piece, 0x600, 2, story_piece_527_stalactites);
        PlaceStoryStalactite(piece, 0xC00, 2, &story_piece_527_stalactites[1]);
    }
}

/*
 * @routine snobo 800BF98C PlaceStoryPiece528Stalactites
 * WHAT IT DOES: Puts four small stalactites that fall on piece 528 of the course.
 * HOW: The third one takes its place from the middle of the second entry, so x is a height there, and the last entry is
 *      never used.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece528Stalactites(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryStalactite(piece, 0xE00, 0, story_piece_528_stalactites);
        PlaceStoryStalactite(piece, 0x700, 0, &story_piece_528_stalactites[1]);
        PlaceStoryStalactite(piece, 0x100, 0, (StalactitePlace *)&story_piece_528_stalactites[1].place.z);
        PlaceStoryStalactite(piece, 0x300, 0, &story_piece_528_stalactites[2]);
    }
}

/*
 * @routine snobo 800BFA18 PlaceStoryPiece529Stalactites
 * WHAT IT DOES: Puts two small stalactites that never fall and a big stalactite that never falls on piece 529 of
 *      the course.
 * HOW: Only when the piece is drawn for the first time: three stalactites of kinds 2, 2 and 3, turned by 0, 2048 and
 *      1024 (4096 is a full turn). Bit 0 of the kind makes one big, bit 1 keeps it from falling. The table has a
 *      place on the ground and a height for each.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece529Stalactites(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryStalactite(piece, 0, 2, story_piece_529_stalactites);
        PlaceStoryStalactite(piece, 0x800, 2, &story_piece_529_stalactites[1]);
        PlaceStoryStalactite(piece, 0x400, 3, &story_piece_529_stalactites[2]);
    }
}

/*
 * @routine snobo 800BFA90 PlaceStoryPiece530Stalactites
 * WHAT IT DOES: Puts a small stalactite that falls and a small stalactite that never falls on piece 530 of the
 *      course.
 * HOW: Only when the piece is drawn for the first time: two stalactites of kinds 0 and 2, turned by 0 and 256 (4096
 *      is a full turn). Bit 0 of the kind makes one big, bit 1 keeps it from falling. The table has a place on the
 *      ground and a height for each.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece530Stalactites(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryStalactite(piece, 0, 0, story_piece_530_stalactites);
        PlaceStoryStalactite(piece, 0x100, 2, &story_piece_530_stalactites[1]);
    }
}

/*
 * @routine snobo 800BFAF4 PlaceStoryPiece531Stalactites
 * WHAT IT DOES: Puts a small stalactite that falls and a small stalactite that never falls on piece 531 of the
 *      course.
 * HOW: Only when the piece is drawn for the first time: two stalactites of kinds 0 and 2, turned by 0 and 1280 (4096
 *      is a full turn). Bit 0 of the kind makes one big, bit 1 keeps it from falling. The table has a place on the
 *      ground and a height for each.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece531Stalactites(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryStalactite(piece, 0, 0, story_piece_531_stalactites);
        PlaceStoryStalactite(piece, 0x500, 2, &story_piece_531_stalactites[1]);
    }
}

/*
 * @routine snobo 800BFB58 PlaceStoryPiece532Stalactites
 * WHAT IT DOES: Puts a small stalactite that falls and a big stalactite that never falls on piece 532 of the
 *      course.
 * HOW: Only when the piece is drawn for the first time: two stalactites of kinds 0 and 3, turned by 0 (4096 is a full
 *      turn). Bit 0 of the kind makes one big, bit 1 keeps it from falling. The table has a place on the ground and a
 *      height for each.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece532Stalactites(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryStalactite(piece, 0, 0, story_piece_532_stalactites);
        PlaceStoryStalactite(piece, 0, 3, &story_piece_532_stalactites[1]);
    }
}

/*
 * @routine snobo 800BFBBC PlaceStoryPiece533Stalactites
 * WHAT IT DOES: Puts a small stalactite that never falls and a small stalactite that falls on piece 533 of the
 *      course.
 * HOW: Only when the piece is drawn for the first time: two stalactites of kinds 2 and 0, turned by 0 and 3072 (4096
 *      is a full turn). Bit 0 of the kind makes one big, bit 1 keeps it from falling. The table has a place on the
 *      ground and a height for each.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece533Stalactites(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryStalactite(piece, 0, 2, story_piece_533_stalactites);
        PlaceStoryStalactite(piece, 0xC00, 0, &story_piece_533_stalactites[1]);
    }
}

/*
 * @routine snobo 800BFC20 PlaceStoryPiece534Stalactites
 * WHAT IT DOES: Puts a small stalactite that never falls and a big stalactite that never falls on piece 534 of the
 *      course.
 * HOW: Only when the piece is drawn for the first time: two stalactites of kinds 2 and 3, turned by 768 and 3840
 *      (4096 is a full turn). Bit 0 of the kind makes one big, bit 1 keeps it from falling. The table has a place on
 *      the ground and a height for each.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece534Stalactites(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryStalactite(piece, 0x300, 2, story_piece_534_stalactites);
        PlaceStoryStalactite(piece, 0xF00, 3, &story_piece_534_stalactites[1]);
    }
}

/*
 * @routine snobo 800BFC84 PlaceStoryPiece535Stalactites
 * WHAT IT DOES: Puts two small stalactites that fall and two small stalactites that never fall on piece 535 of the
 *      course.
 * HOW: Only when the piece is drawn for the first time: four stalactites of kinds 0, 0, 2 and 2, turned by 0, 1024,
 *      2048 and 3072 (4096 is a full turn). Bit 0 of the kind makes one big, bit 1 keeps it from falling. The table
 *      has a place on the ground and a height for each.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece535Stalactites(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryStalactite(piece, 0, 0, story_piece_535_stalactites);
        PlaceStoryStalactite(piece, 0x400, 0, &story_piece_535_stalactites[1]);
        PlaceStoryStalactite(piece, 0x800, 2, &story_piece_535_stalactites[2]);
        PlaceStoryStalactite(piece, 0xC00, 2, &story_piece_535_stalactites[3]);
    }
}

/*
 * @routine snobo 800BFD10 PlaceStoryPiece536Stalactites
 * WHAT IT DOES: Puts a big stalactite that falls and a small stalactite that never falls on piece 536 of the
 *      course.
 * HOW: Only when the piece is drawn for the first time: two stalactites of kinds 1 and 2, turned by 0 and 512 (4096
 *      is a full turn). Bit 0 of the kind makes one big, bit 1 keeps it from falling. The table has a place on the
 *      ground and a height for each.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece536Stalactites(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceStoryStalactite(piece, 0, 1, story_piece_536_stalactites);
        PlaceStoryStalactite(piece, 0x200, 2, &story_piece_536_stalactites[1]);
    }
}
