/* What stands on the first third of the course in the story's snowboard game: balloons, snowmen and signs before a jump. */
#include "ff7.h"
#include "snobo.h"
#include "story_pieces.h"
#include "actor_starts.h"

/* where they stand */
extern Place piece_8_balloon_place;
extern Place piece_16_balloon_place;
extern Place piece_20_balloon_place;
extern Place piece_26_balloon_place;
extern Place piece_31_snowman_places[2];
extern Place piece_32_balloon_place;
extern Place piece_40_balloon_place;
extern Place piece_40_snowman_places[2];
extern Place piece_48_snowman_places[2];
extern Place piece_48_balloon_place;
extern Place piece_56_balloon_place;
extern Place piece_58_balloon_place;
extern Place piece_66_balloon_place;
extern Place piece_73_snowman_place;
extern Place piece_74_snowman_place;
extern Place piece_75_snowman_place;
extern Place piece_76_snowman_place;
extern Place piece_79_balloon_place;
extern Place piece_85_balloon_place;
extern Place piece_132_balloon_places[2];
extern Place piece_133_balloon_place;
extern Place piece_138_balloon_place;
extern Place piece_148_balloon_place;
extern Place piece_161_jump_sign_places[2];
extern Place piece_163_balloon_place;

/* places worked out from the piece's own */
extern Place piece_173_jump_sign_place;
extern Place piece_177_jump_sign_place;
extern Place piece_174_balloon_place;
extern Place piece_178_balloon_place;
extern Place piece_206_balloon_place;
extern Place piece_210_balloon_place;
extern Place piece_175_big_snowman_place;
extern Place piece_199_big_snowman_place;

/*
 * @routine snobo 800ADDD8 PlaceStoryPiece8Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 8 of the course.
 * HOW: Only when the piece is drawn for the first time: a balloon of kind 0, turned by 2048 (4096 is a full turn),
 *      160 pixels above its place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece8Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryBalloon(piece, 2048, 0, &piece_8_balloon_place);
    }
}

/*
 * @routine snobo 800ADF34 PlaceStoryPiece16Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 16 of the course.
 * HOW: Only when the piece is drawn for the first time: a balloon of kind 0, turned by 2882 (4096 is a full turn),
 *      160 pixels above its place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece16Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryBalloon(piece, 2882, 0, &piece_16_balloon_place);
    }
}

/*
 * @routine snobo 800AE090 PlaceStoryPiece20Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 20 of the course.
 * HOW: Only when the piece is drawn for the first time: a balloon of kind 0, turned by 2931 (4096 is a full turn),
 *      160 pixels above its place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece20Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryBalloon(piece, 2931, 0, &piece_20_balloon_place);
    }
}

/*
 * @routine snobo 800AE1EC PlaceStoryPiece26Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 26 of the course.
 * HOW: Only when the piece is drawn for the first time: a balloon of kind 0, turned by 1906 (4096 is a full turn),
 *      160 pixels above its place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece26Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryBalloon(piece, 1906, 0, &piece_26_balloon_place);
    }
}

/*
 * @routine snobo 800AE348 PlaceStoryPiece31Snowmen
 * WHAT IT DOES: Puts two snowmen on piece 31 of the course.
 * HOW: Only when the piece is drawn for the first time: two figures of snow with model 234, turned by 1082 (4096 is a
 *      full turn), at the two places of a table. They stand still.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece31Snowmen(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStorySnowman(piece, 1082, 0, piece_31_snowman_places);
        AddStorySnowman(piece, 1082, 0, &piece_31_snowman_places[1]);
    }
}

/*
 * @routine snobo 800AE5E4 PlaceStoryPiece32Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 32 of the course.
 * HOW: Only when the piece is drawn for the first time: a balloon of kind 0, turned by 1052 (4096 is a full turn),
 *      160 pixels above its place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece32Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryBalloon(piece, 1052, 0, &piece_32_balloon_place);
    }
}

/*
 * @routine snobo 800AE740 PlaceStoryPiece40Snowmen
 * WHAT IT DOES: Puts a balloon worth one point and two snowmen on piece 40 of the course.
 * HOW: Only when the piece is drawn for the first time, in this order: a balloon of kind 0, turned by 1053 (4096 is a
 *      full turn), 160 pixels above its place; two figures of snow with model 234, turned by 1053, at the two places
 *      of a table. The figures stand still.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece40Snowmen(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryBalloon(piece, 1053, 0, &piece_40_balloon_place);
        AddStorySnowman(piece, 1053, 0, piece_40_snowman_places);
        AddStorySnowman(piece, 1053, 0, &piece_40_snowman_places[1]);
    }
}

/*
 * @routine snobo 800AEB2C PlaceStoryPiece48Snowmen
 * WHAT IT DOES: Puts two snowmen and a balloon worth one point on piece 48 of the course.
 * HOW: Only when the piece is drawn for the first time, in this order: two figures of snow with model 234, turned by
 *      1165 (4096 is a full turn), at the two places of a table; a balloon of kind 0, turned by 1165, 160 pixels
 *      above its place. The figures stand still.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece48Snowmen(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStorySnowman(piece, 1165, 0, piece_48_snowman_places);
        AddStorySnowman(piece, 1165, 0, &piece_48_snowman_places[1]);
        AddStoryBalloon(piece, 1165, 0, &piece_48_balloon_place);
    }
}

/*
 * @routine snobo 800AEF18 PlaceStoryPiece56Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 56 of the course.
 * HOW: Only when the piece is drawn for the first time: a balloon of kind 0, turned by 2244 (4096 is a full turn),
 *      160 pixels above its place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece56Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryBalloon(piece, 2244, 0, &piece_56_balloon_place);
    }
}

/*
 * @routine snobo 800AF074 PlaceStoryPiece58Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 58 of the course.
 * HOW: Only when the piece is drawn for the first time: a balloon of kind 0, turned by 3072 (4096 is a full turn),
 *      160 pixels above its place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece58Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryBalloon(piece, 3072, 0, &piece_58_balloon_place);
    }
}

/*
 * @routine snobo 800AF1D0 PlaceStoryPiece66Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 66 of the course.
 * HOW: Only when the piece is drawn for the first time: a balloon of kind 0, turned by 2136 (4096 is a full turn),
 *      160 pixels above its place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece66Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryBalloon(piece, 2136, 0, &piece_66_balloon_place);
    }
}

/*
 * @routine snobo 800AF32C PlaceStoryPiece73Snowman
 * WHAT IT DOES: Puts a moogle made of snow on piece 73 of the course.
 * HOW: Only when the piece is drawn for the first time: a figure of snow with model 235, turned by 3642 (4096 is a
 *      full turn), at its one place. It stands still.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece73Snowman(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStorySnowman(piece, 3642, 1, &piece_73_snowman_place);
    }
}

/*
 * @routine snobo 800AF480 PlaceStoryPiece74Snowman
 * WHAT IT DOES: Puts a moogle made of snow on piece 74 of the course.
 * HOW: Only when the piece is drawn for the first time: a figure of snow with model 235, turned by 3356 (4096 is a
 *      full turn), at its one place. It stands still.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece74Snowman(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStorySnowman(piece, 3356, 1, &piece_74_snowman_place);
    }
}

/*
 * @routine snobo 800AF5D4 PlaceStoryPiece75Snowman
 * WHAT IT DOES: Puts a moogle made of snow on piece 75 of the course.
 * HOW: Only when the piece is drawn for the first time: a figure of snow with model 235, turned by 3072 (4096 is a
 *      full turn), at its one place. It stands still.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece75Snowman(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStorySnowman(piece, 3072, 1, &piece_75_snowman_place);
    }
}

/*
 * @routine snobo 800AF728 PlaceStoryPiece76Snowman
 * WHAT IT DOES: Puts a moogle made of snow on piece 76 of the course.
 * HOW: Only when the piece is drawn for the first time: a figure of snow with model 235, turned by 2789 (4096 is a
 *      full turn), at its one place. It stands still.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece76Snowman(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStorySnowman(piece, 2789, 1, &piece_76_snowman_place);
    }
}

/*
 * @routine snobo 800AF87C PlaceStoryPiece79Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 79 of the course.
 * HOW: Only when the piece is drawn for the first time: a balloon of kind 0, turned by 2106 (4096 is a full turn),
 *      160 pixels above its place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece79Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryBalloon(piece, 2106, 0, &piece_79_balloon_place);
    }
}

/*
 * @routine snobo 800AF9D8 PlaceStoryPiece85Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 85 of the course.
 * HOW: Only when the piece is drawn for the first time: a balloon of kind 0, turned by 3813 (4096 is a full turn),
 *      160 pixels above its place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece85Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryBalloon(piece, 3813, 0, &piece_85_balloon_place);
    }
}

/*
 * @routine snobo 800AFB34 PlaceStoryPiece132Balloons
 * WHAT IT DOES: Puts two balloons, worth one and three points, on piece 132 of the course.
 * HOW: Only when the piece is drawn for the first time: two balloons of kinds 0 and 1, turned by 2560 (4096 is a full
 *      turn), 160 pixels above the two places of a table.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece132Balloons(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryBalloon(piece, 2560, 0, piece_132_balloon_places);
        AddStoryBalloon(piece, 2560, 1, &piece_132_balloon_places[1]);
    }
}

/*
 * @routine snobo 800AFDE4 PlaceStoryPiece133Balloon
 * WHAT IT DOES: Puts a balloon worth five points on piece 133 of the course.
 * HOW: Only when the piece is drawn for the first time: a balloon of kind 2, turned by 2560 (4096 is a full turn),
 *      160 pixels above its place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece133Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryBalloon(piece, 2560, 2, &piece_133_balloon_place);
    }
}

/*
 * @routine snobo 800AFF44 PlaceStoryPiece138Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 138 of the course.
 * HOW: Only when the piece is drawn for the first time: a balloon of kind 0, turned by 2560 (4096 is a full turn),
 *      160 pixels above its place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece138Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryBalloon(piece, 2560, 0, &piece_138_balloon_place);
    }
}

/*
 * @routine snobo 800B01FC PlaceStoryPiece148Balloon
 * WHAT IT DOES: Puts a balloon worth three points on piece 148 of the course.
 * HOW: Only when the piece is drawn for the first time: a balloon of kind 1, turned by 2560 (4096 is a full turn),
 *      160 pixels above its place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece148Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryBalloon(piece, 2560, 1, &piece_148_balloon_place);
    }
}

/*
 * @routine snobo 800B04B8 PlaceStoryPiece161JumpSigns
 * WHAT IT DOES: Puts two signs for a jump on piece 161 of the course.
 * HOW: Only when the piece is drawn for the first time: two signs with model 271, turned by 2560 (4096 is a full
 *      turn), at the two places of a table.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece161JumpSigns(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryJumpSign(piece, 2560, 0, piece_161_jump_sign_places);
        AddStoryJumpSign(piece, 2560, 0, &piece_161_jump_sign_places[1]);
    }
}

/*
 * @routine snobo 800B072C PlaceStoryPiece163Balloon
 * WHAT IT DOES: Puts a balloon worth five points on piece 163 of the course, and catches the rider who flies over the
 *               piece too low.
 * HOW: Only on faces 24 to 47, and only from 80 pixels above the ground on. Below 448 he gets step 12, from there to
 *      455 step 10. In one of the two steps already he is left alone.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: the rider may have a new step.
 */
void PlaceStoryPiece163Balloon(s32 piece, s32 isFirst)
{
    s32 height;

    if (isFirst != 0) {
        AddStoryBalloon(piece, 2560, 2, &piece_163_balloon_place);
    }
    if (piece == piece_in_course && face_number >= 24 && face_number <= 47) {
        switch ((u8)story_rider.step) {
        case 10:
        case 12:
            break;
        default:
            height = story_rider.groundHeight - story_rider.place.vy >> 12;
            if (height < 80) {
                return;
            }
            if (height < 448) {
                story_rider.step = 12;
                PlaySnowboardSound(2, 240, 0);
            } else if (height < 456) {
                story_rider.step = 10;
                PlaySnowboardSound(2, 240, 0);
            }
        }
    }
}

/*
 * @routine snobo 800B0948 PlaceStoryPiece173JumpSign
 * WHAT IT DOES: Puts a sign for a jump on piece 173 of the course, and on every eighth after it up to 213.
 * HOW: The place is measured from the place of the piece.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece173JumpSign(s32 piece, s32 isFirst)
{
    Place *place;

    if (isFirst != 0) {
        place = &course_places[piece];
        piece_173_jump_sign_place.x = place->x - 602 << 12;
        piece_173_jump_sign_place.y = place->y + 2 << 12;
        piece_173_jump_sign_place.z = place->z - 442 << 12;
        AddStoryJumpSign(piece, 2560, 0, &piece_173_jump_sign_place);
    }
}

/*
 * @routine snobo 800B0ACC PlaceStoryPiece177JumpSign
 * WHAT IT DOES: Puts a sign for a jump on piece 177 of the course, and on every eighth after it up to 217.
 * HOW: The place is measured from the place of the piece.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece177JumpSign(s32 piece, s32 isFirst)
{
    Place *place;

    if (isFirst != 0) {
        place = &course_places[piece];
        piece_177_jump_sign_place.x = place->x + 1729 << 12;
        piece_177_jump_sign_place.y = place->y + 2 << 12;
        piece_177_jump_sign_place.z = place->z - 2779 << 12;
        AddStoryJumpSign(piece, 2560, 0, &piece_177_jump_sign_place);
    }
}

/*
 * @routine snobo 800B0C50 PlaceStoryPiece174Balloon
 * WHAT IT DOES: Puts a balloon worth one point on pieces 174, 182, 190 and 198 of the course.
 * HOW: The place is measured from the place of the piece.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece174Balloon(s32 piece, s32 isFirst)
{
    Place *place;

    if (isFirst != 0) {
        place = &course_places[piece];
        piece_174_balloon_place.x = place->x + 15 << 12;
        piece_174_balloon_place.y = place->y - 317 << 12;
        piece_174_balloon_place.z = place->z - 712 << 12;
        AddStoryBalloon(piece, 2560, 0, &piece_174_balloon_place);
    }
}

/*
 * @routine snobo 800B0DF0 PlaceStoryPiece178Balloon
 * WHAT IT DOES: Puts a balloon worth one point on pieces 178, 186, 194 and 202 of the course.
 * HOW: The place is measured from the place of the piece.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece178Balloon(s32 piece, s32 isFirst)
{
    Place *place;

    if (isFirst != 0) {
        place = &course_places[piece];
        piece_178_balloon_place.x = place->x + 1463 << 12;
        piece_178_balloon_place.y = place->y - 317 << 12;
        piece_178_balloon_place.z = place->z - 2160 << 12;
        AddStoryBalloon(piece, 2560, 0, &piece_178_balloon_place);
    }
}

/*
 * @routine snobo 800B0F90 PlaceStoryPiece206Balloon
 * WHAT IT DOES: Puts a balloon worth three points on pieces 206 and 214 of the course.
 * HOW: The place is measured from the place of the piece.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece206Balloon(s32 piece, s32 isFirst)
{
    Place *place;

    if (isFirst != 0) {
        place = &course_places[piece];
        piece_206_balloon_place.x = place->x - 161 << 12;
        piece_206_balloon_place.y = place->y - 378 << 12;
        piece_206_balloon_place.z = place->z - 887 << 12;
        AddStoryBalloon(piece, 2560, 1, &piece_206_balloon_place);
    }
}

/*
 * @routine snobo 800B1134 PlaceStoryPiece210Balloon
 * WHAT IT DOES: Puts a balloon worth three points on pieces 210 and 218 of the course.
 * HOW: The place is measured from the place of the piece.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece210Balloon(s32 piece, s32 isFirst)
{
    Place *place;

    if (isFirst != 0) {
        place = &course_places[piece];
        piece_210_balloon_place.x = place->x + 1287 << 12;
        piece_210_balloon_place.y = place->y - 378 << 12;
        piece_210_balloon_place.z = place->z - 2335 << 12;
        AddStoryBalloon(piece, 2560, 1, &piece_210_balloon_place);
    }
}

/*
 * @routine snobo 800B12D8 PlaceStoryPiece175BigSnowman
 * WHAT IT DOES: Puts a big snowman with a balloon worth three points above him on pieces 175, 179, 183, 187, 191 and 195
 *               of the course.
 * HOW: The place is measured from the place of the piece.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece175BigSnowman(s32 piece, s32 isFirst)
{
    Place *place;

    if (isFirst != 0) {
        place = &course_places[piece];
        piece_175_big_snowman_place.x = place->x + 208 << 12;
        piece_175_big_snowman_place.y = place->y - 307 << 12;
        piece_175_big_snowman_place.z = place->z - 1964 << 12;
        AddStoryBalloon(piece, 2560, 1, &piece_175_big_snowman_place);
        piece_175_big_snowman_place.y = place->y + 333 << 12;
        AddStoryBigSnowman(piece, 2560, 1, &piece_175_big_snowman_place);
    }
}

/*
 * @routine snobo 800B15C4 PlaceStoryPiece199BigSnowman
 * WHAT IT DOES: Puts a big snowman with a balloon worth five points above him on pieces 199, 203, 207, 211, 215 and 219
 *               of the course.
 * HOW: The place is measured from the place of the piece.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece199BigSnowman(s32 piece, s32 isFirst)
{
    Place *place;

    if (isFirst != 0) {
        place = &course_places[piece];
        piece_199_big_snowman_place.x = place->x + 208 << 12;
        piece_199_big_snowman_place.y = place->y - 371 << 12;
        piece_199_big_snowman_place.z = place->z - 1964 << 12;
        AddStoryBalloon(piece, 2560, 2, &piece_199_big_snowman_place);
        piece_199_big_snowman_place.y = place->y + 333 << 12;
        AddStoryBigSnowman(piece, 2560, 1, &piece_199_big_snowman_place);
    }
}
