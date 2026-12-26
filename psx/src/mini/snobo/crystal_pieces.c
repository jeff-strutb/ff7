/* The crystal cave of the story's snowboard game: the crystals, and the ceiling that the rider can hit. */
#include "ff7.h"
#include "snobo.h"
#include "story_pieces.h"

extern Place story_piece_415_crystal_group;
extern Place story_piece_416_crystal_groups[2];
extern Place story_piece_417_crystal_group;
extern Place story_piece_417_crystals[2];
extern Place story_piece_424_crystal_groups[2];
extern Place story_piece_425_crystal_group;
extern Place story_piece_426_crystal_groups[2];
extern Place story_piece_427_crystal_group;
extern Place story_piece_427_crystals[2];
extern Place story_piece_428_crystal_groups[2];
extern Place story_piece_429_crystal_group;
extern Place story_piece_429_crystals[2];
extern Place story_piece_430_crystal_groups[2];
extern Place story_piece_431_crystal_group;
extern Place story_piece_431_crystals[2];
extern Place story_piece_432_crystal_groups[2];
extern Place story_piece_432_crystals[2];
extern Place story_piece_439_crystal_group;
extern Place story_piece_440_crystal_groups[2];
extern Place story_piece_441_crystal_group;
extern Place story_piece_441_crystals[4];
extern Place story_piece_442_crystal_groups[2];
extern s16 story_ceiling_heights[12];

void HitStoryCeiling(void);

/* Lets the rider hit the ceiling when he is more than 576 pixels above the ground of a piece. */
extern __inline__ void CheckStoryCeiling(s32 piece)
{
    if (piece_in_course == piece && (u8)story_rider.step != 11 &&
        story_rider.groundHeight - story_rider.place.vy >> 12 > 576) {
        HitStoryCeiling();
    }
}

/*
 * @routine snobo 800B61C8 HitStoryCeiling
 * WHAT IT DOES: Lets the rider hit the ceiling of the crystal cave.
 * HOW: He gets step 11, and his movement goes downwards, with at least 64 pixels per frame.
 * Entry: nothing. Exit: the rider's step and movement.
 */
__inline__ void HitStoryCeiling(void)
{
    s32 speed;

    story_rider.step = 11;
    speed = story_rider.velocity.y;
    if (speed < 0) {
        speed = -speed;
    }
    if (speed < 0x40000) {
        speed = 0x40000;
    }
    story_rider.velocity.y = speed;
    PlaySnowboardSound(2, 268, 0);
}

/*
 * @routine snobo 800B6228 PlaceStoryPiece415CrystalGroup
 * WHAT IT DOES: Puts a group of white crystals on piece 415 of the course, and keeps the rider under the ceiling
 *      there.
 * HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece415CrystalGroup(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryCrystalGroup(piece, 0xD1C, 0, &story_piece_415_crystal_group);
    }
    CheckStoryCeiling(piece);
}

/*
 * @routine snobo 800B63E0 PlaceStoryPiece416CrystalGroups
 * WHAT IT DOES: Puts a group of yellow crystals and a group of purple crystals on piece 416 of the course, and
 *      keeps the rider under the ceiling there.
 * HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece416CrystalGroups(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryCrystalGroup(piece, 0xD1C, 1, story_piece_416_crystal_groups);
        AddStoryCrystalGroup(piece, 0xD1C, 2, &story_piece_416_crystal_groups[1]);
    }
    CheckStoryCeiling(piece);
}

/*
 * @routine snobo 800B66D8 PlaceStoryPiece417CrystalGroup
 * WHAT IT DOES: Puts a group of white crystals, a single white crystal and a single yellow crystal on piece 417 of
 *      the course, and keeps the rider under the ceiling there.
 * HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece417CrystalGroup(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryCrystalGroup(piece, 0xD1C, 0, &story_piece_417_crystal_group);
        AddStoryCrystal(piece, 0xD1C, 249, story_piece_417_crystals);
        AddStoryCrystal(piece, 0x151C, 252, &story_piece_417_crystals[1]);
    }
    CheckStoryCeiling(piece);
}

/*
 * @routine snobo 800B6B10 PlaceStoryPiece424CrystalGroups
 * WHAT IT DOES: Puts a group of yellow crystals and a group of purple crystals on piece 424 of the course, and
 *      keeps the rider under the ceiling there.
 * HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece424CrystalGroups(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryCrystalGroup(piece, 0x51C, 1, story_piece_424_crystal_groups);
        AddStoryCrystalGroup(piece, 0x51C, 2, &story_piece_424_crystal_groups[1]);
    }
    CheckStoryCeiling(piece);
}

/*
 * @routine snobo 800B6E08 PlaceStoryPiece425CrystalGroup
 * WHAT IT DOES: Puts a group of white crystals on piece 425 of the course, and keeps the rider under the ceiling
 *      there.
 * HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece425CrystalGroup(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryCrystalGroup(piece, 0x51C, 0, &story_piece_425_crystal_group);
    }
    CheckStoryCeiling(piece);
}

/*
 * @routine snobo 800B6FC0 PlaceStoryPiece426CrystalGroups
 * WHAT IT DOES: Puts a group of yellow crystals and a group of purple crystals on piece 426 of the course, and
 *      keeps the rider under the ceiling there.
 * HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece426CrystalGroups(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryCrystalGroup(piece, 0x51C, 1, story_piece_426_crystal_groups);
        AddStoryCrystalGroup(piece, 0x51C, 2, &story_piece_426_crystal_groups[1]);
    }
    CheckStoryCeiling(piece);
}

/*
 * @routine snobo 800B72B8 PlaceStoryPiece427CrystalGroup
 * WHAT IT DOES: Puts a group of white crystals, a single purple crystal and a single white crystal on piece 427 of
 *      the course, and keeps the rider under the ceiling there.
 * HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece427CrystalGroup(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryCrystalGroup(piece, 0x51C, 0, &story_piece_427_crystal_group);
        AddStoryCrystal(piece, 0x51C, 255, story_piece_427_crystals);
        AddStoryCrystal(piece, 0xD1C, 249, &story_piece_427_crystals[1]);
    }
    CheckStoryCeiling(piece);
}

/*
 * @routine snobo 800B76F0 PlaceStoryPiece428CrystalGroups
 * WHAT IT DOES: Puts a group of yellow crystals and a group of purple crystals on piece 428 of the course, and
 *      keeps the rider under the ceiling there.
 * HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece428CrystalGroups(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryCrystalGroup(piece, 0x51C, 1, story_piece_428_crystal_groups);
        AddStoryCrystalGroup(piece, 0x51C, 2, &story_piece_428_crystal_groups[1]);
    }
    CheckStoryCeiling(piece);
}

/*
 * @routine snobo 800B79E8 PlaceStoryPiece429CrystalGroup
 * WHAT IT DOES: Puts a group of white crystals, a single yellow crystal and a single purple crystal on piece 429 of
 *      the course, and keeps the rider under the ceiling there.
 * HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece429CrystalGroup(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryCrystalGroup(piece, 0x51C, 0, &story_piece_429_crystal_group);
        AddStoryCrystal(piece, 0x51C, 252, story_piece_429_crystals);
        AddStoryCrystal(piece, 0xD1C, 255, &story_piece_429_crystals[1]);
    }
    CheckStoryCeiling(piece);
}

/*
 * @routine snobo 800B7E20 PlaceStoryPiece430CrystalGroups
 * WHAT IT DOES: Puts a group of yellow crystals and a group of purple crystals on piece 430 of the course, and
 *      keeps the rider under the ceiling there.
 * HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece430CrystalGroups(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryCrystalGroup(piece, 0x51C, 1, story_piece_430_crystal_groups);
        AddStoryCrystalGroup(piece, 0x51C, 2, &story_piece_430_crystal_groups[1]);
    }
    CheckStoryCeiling(piece);
}

/*
 * @routine snobo 800B8118 PlaceStoryPiece431CrystalGroup
 * WHAT IT DOES: Puts a group of white crystals, a single yellow crystal and a single purple crystal on piece 431 of
 *      the course, and keeps the rider under the ceiling there.
 * HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece431CrystalGroup(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryCrystalGroup(piece, 0x51C, 0, &story_piece_431_crystal_group);
        AddStoryCrystal(piece, 0x51C, 252, story_piece_431_crystals);
        AddStoryCrystal(piece, 0xD1C, 255, &story_piece_431_crystals[1]);
    }
    CheckStoryCeiling(piece);
}

/*
 * @routine snobo 800B8550 PlaceStoryPiece432CrystalGroups
 * WHAT IT DOES: Puts a group of yellow crystals, a group of purple crystals, a single white crystal and a single
 *      yellow crystal on piece 432 of the course, and keeps the rider under the ceiling there.
 * HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece432CrystalGroups(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryCrystalGroup(piece, 0x51C, 1, story_piece_432_crystal_groups);
        AddStoryCrystalGroup(piece, 0x51C, 2, &story_piece_432_crystal_groups[1]);
        AddStoryCrystal(piece, 0x51C, 249, story_piece_432_crystals);
        AddStoryCrystal(piece, 0xD1C, 252, &story_piece_432_crystals[1]);
    }
    CheckStoryCeiling(piece);
}

/*
 * @routine snobo 800B8AC8 PlaceStoryPiece439CrystalGroup
 * WHAT IT DOES: Puts a group of white crystals on piece 439 of the course, and keeps the rider under the ceiling
 *      there.
 * HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece439CrystalGroup(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryCrystalGroup(piece, 0xD1C, 0, &story_piece_439_crystal_group);
    }
    CheckStoryCeiling(piece);
}

/*
 * @routine snobo 800B8C80 PlaceStoryPiece440CrystalGroups
 * WHAT IT DOES: Puts a group of yellow crystals and a group of purple crystals on piece 440 of the course, and
 *      keeps the rider under the ceiling there.
 * HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece440CrystalGroups(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryCrystalGroup(piece, 0xD1C, 1, story_piece_440_crystal_groups);
        AddStoryCrystalGroup(piece, 0xD1C, 2, &story_piece_440_crystal_groups[1]);
    }
    CheckStoryCeiling(piece);
}

/*
 * @routine snobo 800B8F78 PlaceStoryPiece441CrystalGroup
 * WHAT IT DOES: Puts a group of white crystals, a single purple crystal, two single yellow crystals and a single
 *      purple crystal on piece 441 of the course, and keeps the rider under the ceiling there.
 * HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece441CrystalGroup(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryCrystalGroup(piece, 0xD1C, 0, &story_piece_441_crystal_group);
        AddStoryCrystal(piece, 0x151C, 255, story_piece_441_crystals);
        AddStoryCrystal(piece, 0x151C, 252, &story_piece_441_crystals[1]);
        AddStoryCrystal(piece, 0xD1C, 252, &story_piece_441_crystals[2]);
        AddStoryCrystal(piece, 0xD1C, 255, &story_piece_441_crystals[3]);
    }
    CheckStoryCeiling(piece);
}

/*
 * @routine snobo 800B9630 PlaceStoryPiece442CrystalGroups
 * WHAT IT DOES: Puts a group of yellow crystals and a group of purple crystals on piece 442 of the course, and
 *      keeps the rider under the ceiling there.
 * HOW: The things are put there once. The ceiling is looked at in every frame in which the piece is drawn.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece442CrystalGroups(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryCrystalGroup(piece, 0xD1C, 1, story_piece_442_crystal_groups);
        AddStoryCrystalGroup(piece, 0xD1C, 2, &story_piece_442_crystal_groups[1]);
    }
    CheckStoryCeiling(piece);
}

/*
 * @routine snobo 800BF59C CheckStoryPiece491Ceiling
 * WHAT IT DOES: Keeps the rider under the vaulted ceiling of the piece on which the cave begins.
 * HOW: A table gives the height of the ceiling for each pair of triangles. Triangles before number 60 belong
 *      to the part in front of it and are left out.
 * Entry: the piece's number. Exit: nothing.
 */
void CheckStoryPiece491Ceiling(s32 piece)
{
    s32 face;

    if (piece == piece_in_course) {
        face = face_number - 60 >> 1;
        if (face >= 0 && (u8)story_rider.step != 11 &&
            story_rider.groundHeight - story_rider.place.vy >> 12 > story_ceiling_heights[face]) {
            HitStoryCeiling();
        }
    }
}

/*
 * @routine snobo 800BF670 CheckStoryPiece492Ceiling
 * WHAT IT DOES: Keeps the rider under the vaulted ceiling of a piece of the cave.
 * HOW: A table gives the height of the ceiling for each pair of triangles. Triangles before number 48 belong
 *      to the open part and are left out.
 * Entry: the piece's number. Exit: nothing.
 */
void CheckStoryPiece492Ceiling(s32 piece)
{
    s32 face;

    if (piece == piece_in_course) {
        face = face_number - 48 >> 1;
        if (face >= 0 && (u8)story_rider.step != 11 &&
            story_rider.groundHeight - story_rider.place.vy >> 12 > story_ceiling_heights[face]) {
            HitStoryCeiling();
        }
    }
}
