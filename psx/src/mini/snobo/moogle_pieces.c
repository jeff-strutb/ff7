/* The moogles that run about on the slope in the story's snowboard game. */
#include "ff7.h"
#include "snobo.h"
#include "story_pieces.h"

extern s32 story_piece_358_patrol_moogle[8];
extern s32 story_piece_359_patrol_moogle[8];
extern s32 story_piece_360_patrol_moogle[8];
extern s32 story_piece_361_patrol_moogle[8];
extern s32 story_piece_362_patrol_moogle[8];
extern s32 story_piece_363_patrol_moogles[2][8];
extern s32 story_piece_374_crossing_moogle[7];
extern s32 story_piece_376_crossing_moogle[7];
extern s32 story_piece_380_crossing_moogles[2][7];
extern s32 story_piece_384_crossing_moogles[2][7];
extern s32 story_piece_394_crossing_moogles[2][7];

/*
 * @routine snobo 800B450C PlaceStoryPiece358PatrolMoogle
 * WHAT IT DOES: Puts a moogle that runs to and fro on piece 358 of the course.
 * HOW: Only when the piece is drawn for the first time: a moogle, turned by 2616 (4096 is a full turn). Eight numbers
 *      give it its start, the x of the two ends of its run, its movement and the end it goes to first.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece358PatrolMoogle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryPatrol(piece, 0xA38, story_piece_358_patrol_moogle);
    }
}

/*
 * @routine snobo 800B469C PlaceStoryPiece359PatrolMoogle
 * WHAT IT DOES: Puts a moogle that runs to and fro on piece 359 of the course.
 * HOW: Only when the piece is drawn for the first time: a moogle, turned by 4664 (4096 is a full turn). Eight numbers
 *      give it its start, the x of the two ends of its run, its movement and the end it goes to first.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece359PatrolMoogle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryPatrol(piece, 0x1238, story_piece_359_patrol_moogle);
    }
}

/*
 * @routine snobo 800B482C PlaceStoryPiece360PatrolMoogle
 * WHAT IT DOES: Puts a moogle that runs to and fro on piece 360 of the course.
 * HOW: Only when the piece is drawn for the first time: a moogle, turned by 2616 (4096 is a full turn). Eight numbers
 *      give it its start, the x of the two ends of its run, its movement and the end it goes to first.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece360PatrolMoogle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryPatrol(piece, 0xA38, story_piece_360_patrol_moogle);
    }
}

/*
 * @routine snobo 800B49BC PlaceStoryPiece361PatrolMoogle
 * WHAT IT DOES: Puts a moogle that runs to and fro on piece 361 of the course.
 * HOW: Only when the piece is drawn for the first time: a moogle, turned by 4664 (4096 is a full turn). Eight numbers
 *      give it its start, the x of the two ends of its run, its movement and the end it goes to first.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece361PatrolMoogle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryPatrol(piece, 0x1238, story_piece_361_patrol_moogle);
    }
}

/*
 * @routine snobo 800B4B4C PlaceStoryPiece362PatrolMoogle
 * WHAT IT DOES: Puts a moogle that runs to and fro on piece 362 of the course.
 * HOW: Only when the piece is drawn for the first time: a moogle, turned by 2616 (4096 is a full turn). Eight numbers
 *      give it its start, the x of the two ends of its run, its movement and the end it goes to first.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece362PatrolMoogle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryPatrol(piece, 0xA38, story_piece_362_patrol_moogle);
    }
}

/*
 * @routine snobo 800B4CDC PlaceStoryPiece363PatrolMoogles
 * WHAT IT DOES: Puts two moogles that run to and fro on piece 363 of the course.
 * HOW: Only when the piece is drawn for the first time: two moogles, turned by 2616 and 4664 (4096 is a full turn). A
 *      row of eight numbers gives each its start, the x of the two ends of its run, its movement and the end it goes
 *      to first.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece363PatrolMoogles(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryPatrol(piece, 0xA38, story_piece_363_patrol_moogles[0]);
        AddStoryPatrol(piece, 0x1238, story_piece_363_patrol_moogles[1]);
    }
}

/*
 * @routine snobo 800B4FE4 PlaceStoryPiece374CrossingMoogle
 * WHAT IT DOES: Puts a moogle that runs across the way on piece 374 of the course.
 * HOW: Only when the piece is drawn for the first time: a moogle, turned by 3470 (4096 is a full turn). Seven numbers
 *      give it its start, the x where it stops, the z at which the rider sets it off, and its movement.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece374CrossingMoogle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryRunner(piece, 0xD8E, story_piece_374_crossing_moogle);
    }
}

/*
 * @routine snobo 800B5164 PlaceStoryPiece376CrossingMoogle
 * WHAT IT DOES: Puts a moogle that runs across the way on piece 376 of the course.
 * HOW: Only when the piece is drawn for the first time: a moogle, turned by 1422 (4096 is a full turn). Seven numbers
 *      give it its start, the x where it stops, the z at which the rider sets it off, and its movement.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece376CrossingMoogle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryRunner(piece, 0x58E, story_piece_376_crossing_moogle);
    }
}

/*
 * @routine snobo 800B52E4 PlaceStoryPiece380CrossingMoogles
 * WHAT IT DOES: Puts two moogles that run across the way on piece 380 of the course.
 * HOW: Only when the piece is drawn for the first time: two moogles, turned by 3470 (4096 is a full turn). A row of
 *      seven numbers gives each its start, the x where it stops, the z at which the rider sets it off, and its
 *      movement.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece380CrossingMoogles(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryRunner(piece, 0xD8E, story_piece_380_crossing_moogles[0]);
        AddStoryRunner(piece, 0xD8E, story_piece_380_crossing_moogles[1]);
    }
}

/*
 * @routine snobo 800B5824 PlaceStoryPiece384CrossingMoogles
 * WHAT IT DOES: Puts two moogles that run across the way on piece 384 of the course.
 * HOW: Only when the piece is drawn for the first time: two moogles, turned by 1422 and 3470 (4096 is a full turn). A
 *      row of seven numbers gives each its start, the x where it stops, the z at which the rider sets it off, and its
 *      movement.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece384CrossingMoogles(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryRunner(piece, 0x58E, story_piece_384_crossing_moogles[0]);
        AddStoryRunner(piece, 0xD8E, story_piece_384_crossing_moogles[1]);
    }
}

/*
 * @routine snobo 800B5D64 PlaceStoryPiece394CrossingMoogles
 * WHAT IT DOES: Puts two moogles that run across the way on piece 394 of the course.
 * HOW: Only when the piece is drawn for the first time: two moogles, turned by 3470 and 1422 (4096 is a full turn). A
 *      row of seven numbers gives each its start, the x where it stops, the z at which the rider sets it off, and its
 *      movement.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece394CrossingMoogles(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryRunner(piece, 0xD8E, story_piece_394_crossing_moogles[0]);
        AddStoryRunner(piece, 0x58E, story_piece_394_crossing_moogles[1]);
    }
}
