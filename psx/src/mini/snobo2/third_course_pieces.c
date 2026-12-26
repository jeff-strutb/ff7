/* The pieces of the third course in the snowboard game of the Gold Saucer. Each routine is called when its piece is
 * drawn, and puts there what belongs on it. */
#include "ff7.h"
#include "slope_actors.h"

/* what stands on the pieces */
extern BannerPlace saucer_piece_421_banner;
extern BannerPlace saucer_piece_425_banner;
extern KindPlace saucer_piece_425_balloon;
extern KindPlace saucer_piece_431_balloons[2];
extern KindPlace saucer_piece_432_balloons[2];
extern KindPlace saucer_piece_433_balloons[2];
extern KindPlace saucer_piece_434_balloons[2];
extern KindPlace saucer_piece_437_balloon;
extern KindPlace saucer_piece_454_balloon;
extern KindPlace saucer_piece_459_balloon;
extern KindPlace saucer_piece_463_balloon;
extern KindPlace saucer_piece_467_balloon;
extern KindPlace saucer_piece_473_snowman;
extern KindPlace saucer_piece_488_balloon;
extern HangingIcePlace saucer_piece_493_hanging_ice;
extern HangingIcePlace saucer_piece_494_hanging_ice;
extern HangingIcePlace saucer_piece_495_hanging_ice;
extern HangingIcePlace saucer_piece_496_hanging_ice;
extern HangingIcePlace saucer_piece_497_hanging_ice;
extern HangingIcePlace saucer_piece_498_hanging_ice;
extern HangingIcePlace saucer_piece_499_hanging_ice;
extern HangingIcePlace saucer_piece_500_hanging_ice;
extern HangingIcePlace saucer_piece_501_hanging_ice;
extern HangingIcePlace saucer_piece_502_hanging_ice;
extern HangingIcePlace saucer_piece_503_hanging_ice;
extern HangingIcePlace saucer_piece_504_hanging_ice;
extern HangingIcePlace saucer_piece_505_hanging_ice;
extern HangingIcePlace saucer_piece_506_hanging_ice;
extern HangingIcePlace saucer_piece_507_hanging_ice;
extern HangingIcePlace saucer_piece_508_hanging_ice;
extern HangingIcePlace saucer_piece_509_hanging_ice;
extern HangingIcePlace saucer_piece_510_hanging_ice;
extern HangingIcePlace saucer_piece_513_hanging_ice;
extern KindPlace saucer_piece_513_balloon;
extern HangingIcePlace saucer_piece_514_hanging_ice;
extern HangingIcePlace saucer_piece_515_hanging_ice;
extern HangingIcePlace saucer_piece_516_hanging_ice;
extern HangingIcePlace saucer_piece_519_hanging_ice;
extern KindPlace saucer_piece_519_balloon;
extern KindPlace saucer_piece_532_balloon;
extern KindPlace saucer_piece_537_ice_rock;
extern KindPlace saucer_piece_540_ice_rock;
extern KindPlace saucer_piece_540_balloon;
extern KindPlace saucer_piece_543_ice_rock;
extern KindPlace saucer_piece_544_ice_rock;
extern KindPlace saucer_piece_545_ice_rock;
extern KindPlace saucer_piece_546_balloon;
extern KindPlace saucer_piece_549_ice_rock;
extern KindPlace saucer_piece_552_ice_rock;
extern KindPlace saucer_piece_553_ice_rock;
extern KindPlace saucer_piece_553_balloon;
extern KindPlace saucer_piece_560_ice_rock;
extern KindPlace saucer_piece_561_ice_rock;
extern KindPlace saucer_piece_561_balloon;
extern KindPlace saucer_piece_563_ice_rocks[2];
extern KindPlace saucer_piece_574_snowman;
extern KindPlace saucer_piece_575_balloon;
extern KindPlace saucer_piece_576_snowman;
extern KindPlace saucer_piece_577_snowman;
extern KindPlace saucer_piece_578_balloon;
extern KindPlace saucer_piece_579_snowman;
extern KindPlace saucer_piece_580_snowman;
extern KindPlace saucer_piece_581_balloon;
extern KindPlace saucer_piece_582_snowman;
extern KindPlace saucer_piece_589_balloon;
extern SnowballPlace saucer_piece_603_snowball;
extern KindPlace saucer_piece_603_balloon;
extern SnowballPlace saucer_piece_607_snowball;
extern SnowballPlace saucer_piece_611_snowballs[2];
extern KindPlace saucer_piece_611_balloon;
extern SnowballPlace saucer_piece_616_snowball;
extern SnowballPlace saucer_piece_620_snowballs[2];
extern KindPlace saucer_piece_620_balloon;
extern SnowballPlace saucer_piece_627_snowball;
extern KindPlace saucer_piece_627_balloon;
extern SnowballPlace saucer_piece_631_snowball;
extern KindPlace saucer_piece_634_balloon;
extern BannerPlace saucer_piece_635_banner;

/*
 * @routine snobo2 800B72DC PlaceCourse3ClosedSign
 * WHAT IT DOES: Puts the sign that keeps out on piece 421, where the third course begins, while that course is closed.
 * HOW: Only when the piece is drawn for the first time, and only while that part of the course is marked as closed,
 *      which the start of a race does with fewer than 70 points on the course before: hands the place and the models
 *      238 and 248 to the routine that makes a banner.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3ClosedSign(s32 piece, s32 isFirst)
{
    if (isFirst != 0 && saucer_course_parts[4].isClosed != 0) {
        PlaceSlopeBanner(piece, &saucer_piece_421_banner);
    }
}

/*
 * @routine snobo2 800B731C PlaceCourse3Start
 * WHAT IT DOES: Puts the banner at the start of the third course on piece 425, and starts the race when the rider is
 *       there.
 * HOW: With the clock and a best time under 1:35 a balloon that lets the rider gain speed faster is there too.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Start(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBanner(piece, &saucer_piece_425_banner);
        if (saucer_is_race_against_clock != 0 && saucer_ranked_times[2][0].all != 0 && saucer_ranked_times[2][0].all < 0x1350000) {
            PlaceSlopeBalloon(piece, &saucer_piece_425_balloon);
        }
    }
    if (saucer_is_race_timed == 0 && saucer_piece_in_course == piece) {
        saucer_course_number = 3;
        saucer_is_race_timed = 1;
    }
}

/*
 * @routine snobo2 800B73E8 PlaceCourse3Piece431Balloons
 * WHAT IT DOES: Puts two balloons worth one point on piece 431 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
 *      balloon, with kind 0, which is worth one point. That routine leaves both out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece431Balloons(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_431_balloons[0]);
        PlaceSlopeBalloon(piece, &saucer_piece_431_balloons[1]);
    }
}

/*
 * @routine snobo2 800B743C PlaceCourse3Piece432Balloons
 * WHAT IT DOES: Puts two balloons worth one point on piece 432 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
 *      balloon, with kind 0, which is worth one point. That routine leaves both out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece432Balloons(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_432_balloons[0]);
        PlaceSlopeBalloon(piece, &saucer_piece_432_balloons[1]);
    }
}

/*
 * @routine snobo2 800B7490 PlaceCourse3Piece433Balloons
 * WHAT IT DOES: Puts two balloons worth one point on piece 433 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
 *      balloon, with kind 0, which is worth one point. That routine leaves both out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece433Balloons(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_433_balloons[0]);
        PlaceSlopeBalloon(piece, &saucer_piece_433_balloons[1]);
    }
}

/*
 * @routine snobo2 800B74E4 PlaceCourse3Piece434Balloons
 * WHAT IT DOES: Puts two balloons worth one point on piece 434 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
 *      balloon, with kind 0, which is worth one point. That routine leaves both out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece434Balloons(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_434_balloons[0]);
        PlaceSlopeBalloon(piece, &saucer_piece_434_balloons[1]);
    }
}

/*
 * @routine snobo2 800B7538 PlaceCourse3Piece437Balloon
 * WHAT IT DOES: Puts a balloon worth three points on piece 437 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      1, which is worth three points. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece437Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_437_balloon);
    }
}

/*
 * @routine snobo2 800B7568 PlaceCourse3Piece454Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 454 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece454Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_454_balloon);
    }
}

/*
 * @routine snobo2 800B7598 PlaceCourse3Piece459Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 459 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece459Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_459_balloon);
    }
}

/*
 * @routine snobo2 800B75C8 PlaceCourse3Piece463Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 463 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece463Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_463_balloon);
    }
}

/*
 * @routine snobo2 800B75F8 PlaceCourse3Piece467Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 467 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece467Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_467_balloon);
    }
}

/*
 * @routine snobo2 800B7628 PlaceCourse3Piece473Snowman
 * WHAT IT DOES: Puts a snowman on piece 473 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a figure of snow,
 *      with kind 0 for a snowman. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece473Snowman(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeSnowman(piece, &saucer_piece_473_snowman);
    }
}

/*
 * @routine snobo2 800B7658 PlaceCourse3Piece488Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 488 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece488Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_488_balloon);
    }
}

/*
 * @routine snobo2 800B7688 PlaceCourse3Piece493Icicle
 * WHAT IT DOES: Puts an icicle that hangs there on piece 493 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
 *      544 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece493Icicle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceHangingIce(piece, &saucer_piece_493_hanging_ice);
    }
}

/*
 * @routine snobo2 800B76B8 PlaceCourse3Piece494Icicle
 * WHAT IT DOES: Puts an icicle that hangs there on piece 494 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
 *      576 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece494Icicle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceHangingIce(piece, &saucer_piece_494_hanging_ice);
    }
}

/*
 * @routine snobo2 800B76E8 PlaceCourse3Piece495Icicle
 * WHAT IT DOES: Puts an icicle that hangs there on piece 495 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
 *      560 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece495Icicle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceHangingIce(piece, &saucer_piece_495_hanging_ice);
    }
}

/*
 * @routine snobo2 800B7718 PlaceCourse3Piece496Icicle
 * WHAT IT DOES: Puts an icicle that hangs there on piece 496 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
 *      576 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece496Icicle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceHangingIce(piece, &saucer_piece_496_hanging_ice);
    }
}

/*
 * @routine snobo2 800B7748 PlaceCourse3Piece497Icicle
 * WHAT IT DOES: Puts an icicle that hangs there on piece 497 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
 *      560 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece497Icicle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceHangingIce(piece, &saucer_piece_497_hanging_ice);
    }
}

/*
 * @routine snobo2 800B7778 PlaceCourse3Piece498Icicle
 * WHAT IT DOES: Puts an icicle that hangs there on piece 498 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
 *      544 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece498Icicle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceHangingIce(piece, &saucer_piece_498_hanging_ice);
    }
}

/*
 * @routine snobo2 800B77A8 PlaceCourse3Piece499Icicle
 * WHAT IT DOES: Puts an icicle that hangs there on piece 499 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
 *      576 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece499Icicle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceHangingIce(piece, &saucer_piece_499_hanging_ice);
    }
}

/*
 * @routine snobo2 800B77D8 PlaceCourse3Piece500Icicle
 * WHAT IT DOES: Puts an icicle that falls when the rider comes near on piece 500 of the course. With the clock there
 *       is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
 *      576 pixels above the place, free to fall. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece500Icicle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceHangingIce(piece, &saucer_piece_500_hanging_ice);
    }
}

/*
 * @routine snobo2 800B7808 PlaceCourse3Piece501Icicle
 * WHAT IT DOES: Puts an icicle that hangs there on piece 501 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
 *      560 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece501Icicle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceHangingIce(piece, &saucer_piece_501_hanging_ice);
    }
}

/*
 * @routine snobo2 800B7838 PlaceCourse3Piece502Icicle
 * WHAT IT DOES: Puts an icicle that falls when the rider comes near on piece 502 of the course. With the clock there
 *       is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
 *      576 pixels above the place, free to fall. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece502Icicle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceHangingIce(piece, &saucer_piece_502_hanging_ice);
    }
}

/*
 * @routine snobo2 800B7868 PlaceCourse3Piece503Icicle
 * WHAT IT DOES: Puts an icicle that falls when the rider comes near on piece 503 of the course. With the clock there
 *       is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
 *      592 pixels above the place, free to fall. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece503Icicle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceHangingIce(piece, &saucer_piece_503_hanging_ice);
    }
}

/*
 * @routine snobo2 800B7898 PlaceCourse3Piece504Icicle
 * WHAT IT DOES: Puts an icicle that hangs there on piece 504 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
 *      544 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece504Icicle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceHangingIce(piece, &saucer_piece_504_hanging_ice);
    }
}

/*
 * @routine snobo2 800B78C8 PlaceCourse3Piece505Icicle
 * WHAT IT DOES: Puts an icicle that falls when the rider comes near on piece 505 of the course. With the clock there
 *       is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
 *      576 pixels above the place, free to fall. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece505Icicle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceHangingIce(piece, &saucer_piece_505_hanging_ice);
    }
}

/*
 * @routine snobo2 800B78F8 PlaceCourse3Piece506Icicle
 * WHAT IT DOES: Puts an icicle that hangs there on piece 506 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
 *      544 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece506Icicle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceHangingIce(piece, &saucer_piece_506_hanging_ice);
    }
}

/*
 * @routine snobo2 800B7928 PlaceCourse3Piece507Icicle
 * WHAT IT DOES: Puts an icicle that hangs there on piece 507 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
 *      512 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece507Icicle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceHangingIce(piece, &saucer_piece_507_hanging_ice);
    }
}

/*
 * @routine snobo2 800B7958 PlaceCourse3Piece508Icicle
 * WHAT IT DOES: Puts an icicle that hangs there on piece 508 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
 *      512 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece508Icicle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceHangingIce(piece, &saucer_piece_508_hanging_ice);
    }
}

/*
 * @routine snobo2 800B7988 PlaceCourse3Piece509Icicle
 * WHAT IT DOES: Puts an icicle that falls when the rider comes near on piece 509 of the course. With the clock there
 *       is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
 *      576 pixels above the place, free to fall. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece509Icicle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceHangingIce(piece, &saucer_piece_509_hanging_ice);
    }
}

/*
 * @routine snobo2 800B79B8 PlaceCourse3Piece510Icicle
 * WHAT IT DOES: Puts an icicle that hangs there on piece 510 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
 *      544 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece510Icicle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceHangingIce(piece, &saucer_piece_510_hanging_ice);
    }
}

/*
 * @routine snobo2 800B79E8 PlaceCourse3Piece513IceBoulder
 * WHAT IT DOES: Puts a boulder of ice that falls when the rider comes near and a balloon worth one point on piece 513
 *       of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the ice's place to the routine that hangs up ice: a
 *      boulder, 896 pixels above the place, free to fall; then the balloon's place to the routine that makes a balloon,
 *      with kind 0, which is worth one point. Those routines leave everything out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece513IceBoulder(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceHangingIce(piece, &saucer_piece_513_hanging_ice);
        PlaceSlopeBalloon(piece, &saucer_piece_513_balloon);
    }
}

/*
 * @routine snobo2 800B7A34 PlaceCourse3Piece514Icicle
 * WHAT IT DOES: Puts an icicle that hangs there on piece 514 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
 *      576 pixels above the place, marked as one that never falls. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece514Icicle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceHangingIce(piece, &saucer_piece_514_hanging_ice);
    }
}

/*
 * @routine snobo2 800B7A64 PlaceCourse3Piece515Icicle
 * WHAT IT DOES: Puts an icicle that falls when the rider comes near on piece 515 of the course. With the clock there
 *       is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
 *      544 pixels above the place, free to fall. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece515Icicle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceHangingIce(piece, &saucer_piece_515_hanging_ice);
    }
}

/*
 * @routine snobo2 800B7A94 PlaceCourse3Piece516Icicle
 * WHAT IT DOES: Puts an icicle that falls when the rider comes near on piece 516 of the course. With the clock there
 *       is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that hangs up ice: an icicle,
 *      560 pixels above the place, free to fall. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece516Icicle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceHangingIce(piece, &saucer_piece_516_hanging_ice);
    }
}

/*
 * @routine snobo2 800B7AC4 PlaceCourse3Piece519IceBoulder
 * WHAT IT DOES: Puts a boulder of ice that falls when the rider comes near and a balloon worth one point on piece 519
 *       of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the ice's place to the routine that hangs up ice: a
 *      boulder, 896 pixels above the place, free to fall; then the balloon's place to the routine that makes a balloon,
 *      with kind 0, which is worth one point. Those routines leave everything out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece519IceBoulder(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceHangingIce(piece, &saucer_piece_519_hanging_ice);
        PlaceSlopeBalloon(piece, &saucer_piece_519_balloon);
    }
}

/*
 * @routine snobo2 800B7B10 PlaceCourse3Piece532Balloon
 * WHAT IT DOES: Puts a balloon worth three points on piece 532 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      1, which is worth three points. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece532Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_532_balloon);
    }
}

/*
 * @routine snobo2 800B7B40 PlaceCourse3Piece537IceRock
 * WHAT IT DOES: Puts a small rock of ice on piece 537 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a rock of ice, with
 *      kind 0 for a small one. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece537IceRock(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceIceRock(piece, &saucer_piece_537_ice_rock);
    }
}

/*
 * @routine snobo2 800B7B70 PlaceCourse3Piece539Nothing
 * WHAT IT DOES: Nothing: piece 539 of the course has nothing on it.
 * HOW: Returns at once. The piece has an entry in the table of the pieces' routines all the same, where most bare
 *      pieces have none.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceCourse3Piece539Nothing(s32 piece, s32 isFirst)
{
}

/*
 * @routine snobo2 800B7B78 PlaceCourse3Piece540IceRock
 * WHAT IT DOES: Puts a big rock of ice and a balloon worth one point on piece 540 of the course. With the clock there
 *       is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the rock's place to the routine that makes a rock of ice,
 *      with kind 1 for a big one; then the balloon's place to the routine that makes a balloon, with kind 0, which is
 *      worth one point. Those routines leave everything out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece540IceRock(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceIceRock(piece, &saucer_piece_540_ice_rock);
        PlaceSlopeBalloon(piece, &saucer_piece_540_balloon);
    }
}

/*
 * @routine snobo2 800B7BC4 PlaceCourse3Piece543IceRock
 * WHAT IT DOES: Puts a small rock of ice on piece 543 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a rock of ice, with
 *      kind 0 for a small one. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece543IceRock(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceIceRock(piece, &saucer_piece_543_ice_rock);
    }
}

/*
 * @routine snobo2 800B7BF4 PlaceCourse3Piece544IceRock
 * WHAT IT DOES: Puts a big rock of ice on piece 544 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a rock of ice, with
 *      kind 1 for a big one. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece544IceRock(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceIceRock(piece, &saucer_piece_544_ice_rock);
    }
}

/*
 * @routine snobo2 800B7C24 PlaceCourse3Piece545IceRock
 * WHAT IT DOES: Puts a small rock of ice on piece 545 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a rock of ice, with
 *      kind 0 for a small one. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece545IceRock(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceIceRock(piece, &saucer_piece_545_ice_rock);
    }
}

/*
 * @routine snobo2 800B7C54 PlaceCourse3Piece546Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 546 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece546Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_546_balloon);
    }
}

/*
 * @routine snobo2 800B7C84 PlaceCourse3Piece547Nothing
 * WHAT IT DOES: Nothing: piece 547 of the course has nothing on it.
 * HOW: Returns at once. The piece has an entry in the table of the pieces' routines all the same, where most bare
 *      pieces have none.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceCourse3Piece547Nothing(s32 piece, s32 isFirst)
{
}

/*
 * @routine snobo2 800B7C8C PlaceCourse3Piece548Nothing
 * WHAT IT DOES: Nothing: piece 548 of the course has nothing on it.
 * HOW: Returns at once. The piece has an entry in the table of the pieces' routines all the same, where most bare
 *      pieces have none.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceCourse3Piece548Nothing(s32 piece, s32 isFirst)
{
}

/*
 * @routine snobo2 800B7C94 PlaceCourse3Piece549IceRock
 * WHAT IT DOES: Puts a big rock of ice on piece 549 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a rock of ice, with
 *      kind 1 for a big one. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece549IceRock(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceIceRock(piece, &saucer_piece_549_ice_rock);
    }
}

/*
 * @routine snobo2 800B7CC4 PlaceCourse3Piece550Nothing
 * WHAT IT DOES: Nothing: piece 550 of the course has nothing on it.
 * HOW: Returns at once. The piece has an entry in the table of the pieces' routines all the same, where most bare
 *      pieces have none.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceCourse3Piece550Nothing(s32 piece, s32 isFirst)
{
}

/*
 * @routine snobo2 800B7CCC PlaceCourse3Piece551Nothing
 * WHAT IT DOES: Nothing: piece 551 of the course has nothing on it.
 * HOW: Returns at once. The piece has an entry in the table of the pieces' routines all the same, where most bare
 *      pieces have none.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceCourse3Piece551Nothing(s32 piece, s32 isFirst)
{
}

/*
 * @routine snobo2 800B7CD4 PlaceCourse3Piece552IceRock
 * WHAT IT DOES: Puts a small rock of ice on piece 552 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a rock of ice, with
 *      kind 0 for a small one. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece552IceRock(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceIceRock(piece, &saucer_piece_552_ice_rock);
    }
}

/*
 * @routine snobo2 800B7D04 PlaceCourse3Piece553IceRock
 * WHAT IT DOES: Puts a big rock of ice and a balloon worth one point on piece 553 of the course. With the clock there
 *       is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the rock's place to the routine that makes a rock of ice,
 *      with kind 1 for a big one; then the balloon's place to the routine that makes a balloon, with kind 0, which is
 *      worth one point. Those routines leave everything out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece553IceRock(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceIceRock(piece, &saucer_piece_553_ice_rock);
        PlaceSlopeBalloon(piece, &saucer_piece_553_balloon);
    }
}

/*
 * @routine snobo2 800B7D50 PlaceCourse3Piece554Nothing
 * WHAT IT DOES: Nothing: piece 554 of the course has nothing on it.
 * HOW: Returns at once. The piece has an entry in the table of the pieces' routines all the same, where most bare
 *      pieces have none.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceCourse3Piece554Nothing(s32 piece, s32 isFirst)
{
}

/*
 * @routine snobo2 800B7D58 PlaceCourse3Piece557Nothing
 * WHAT IT DOES: Nothing: piece 557 of the course has nothing on it.
 * HOW: Returns at once. The piece has an entry in the table of the pieces' routines all the same, where most bare
 *      pieces have none.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceCourse3Piece557Nothing(s32 piece, s32 isFirst)
{
}

/*
 * @routine snobo2 800B7D60 PlaceCourse3Piece560IceRock
 * WHAT IT DOES: Puts a small rock of ice on piece 560 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a rock of ice, with
 *      kind 0 for a small one. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece560IceRock(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceIceRock(piece, &saucer_piece_560_ice_rock);
    }
}

/*
 * @routine snobo2 800B7D90 PlaceCourse3Piece561IceRock
 * WHAT IT DOES: Puts a small rock of ice and a balloon worth one point on piece 561 of the course. With the clock
 *       there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the rock's place to the routine that makes a rock of ice,
 *      with kind 0 for a small one; then the balloon's place to the routine that makes a balloon, with kind 0, which is
 *      worth one point. Those routines leave everything out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece561IceRock(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceIceRock(piece, &saucer_piece_561_ice_rock);
        PlaceSlopeBalloon(piece, &saucer_piece_561_balloon);
    }
}

/*
 * @routine snobo2 800B7DDC PlaceCourse3Piece563IceRocks
 * WHAT IT DOES: Puts two small rocks of ice on piece 563 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
 *      rock of ice, with kind 0 for a small one. That routine leaves both out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece563IceRocks(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceIceRock(piece, &saucer_piece_563_ice_rocks[0]);
        PlaceIceRock(piece, &saucer_piece_563_ice_rocks[1]);
    }
}

/*
 * @routine snobo2 800B7E30 PlaceCourse3Piece574Snowman
 * WHAT IT DOES: Puts a snowman on piece 574 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a figure of snow,
 *      with kind 0 for a snowman. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece574Snowman(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeSnowman(piece, &saucer_piece_574_snowman);
    }
}

/*
 * @routine snobo2 800B7E60 PlaceCourse3Piece575Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 575 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece575Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_575_balloon);
    }
}

/*
 * @routine snobo2 800B7E90 PlaceCourse3Piece576Snowman
 * WHAT IT DOES: Puts a snowman on piece 576 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a figure of snow,
 *      with kind 0 for a snowman. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece576Snowman(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeSnowman(piece, &saucer_piece_576_snowman);
    }
}

/*
 * @routine snobo2 800B7EC0 PlaceCourse3Piece577Snowman
 * WHAT IT DOES: Puts a snowman on piece 577 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a figure of snow,
 *      with kind 0 for a snowman. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece577Snowman(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeSnowman(piece, &saucer_piece_577_snowman);
    }
}

/*
 * @routine snobo2 800B7EF0 PlaceCourse3Piece578Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 578 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece578Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_578_balloon);
    }
}

/*
 * @routine snobo2 800B7F20 PlaceCourse3Piece579Snowman
 * WHAT IT DOES: Puts a snowman on piece 579 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a figure of snow,
 *      with kind 0 for a snowman. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece579Snowman(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeSnowman(piece, &saucer_piece_579_snowman);
    }
}

/*
 * @routine snobo2 800B7F50 PlaceCourse3Piece580Snowman
 * WHAT IT DOES: Puts a snowman on piece 580 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a figure of snow,
 *      with kind 0 for a snowman. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece580Snowman(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeSnowman(piece, &saucer_piece_580_snowman);
    }
}

/*
 * @routine snobo2 800B7F80 PlaceCourse3Piece581Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 581 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece581Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_581_balloon);
    }
}

/*
 * @routine snobo2 800B7FB0 PlaceCourse3Piece582Snowman
 * WHAT IT DOES: Puts a snowman on piece 582 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a figure of snow,
 *      with kind 0 for a snowman. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece582Snowman(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeSnowman(piece, &saucer_piece_582_snowman);
    }
}

/*
 * @routine snobo2 800B7FE0 PlaceCourse3Piece589Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 589 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece589Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_589_balloon);
    }
}

/*
 * @routine snobo2 800B8010 PlaceCourse3Piece603Snowball
 * WHAT IT DOES: Puts a big snowball with a moogle on it and a balloon worth one point on piece 603 of the course. With
 *       the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the snowball's place to the routine that makes a snowball
 *      and its moogle, marked as big; then the balloon's place to the routine that makes a balloon, with kind 0, which
 *      is worth one point. The shifts of the ball are 4 for how fast it rolls to and fro and 4 for how far. Those
 *      routines leave everything out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece603Snowball(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceRollingSnowball(piece, &saucer_piece_603_snowball);
        PlaceSlopeBalloon(piece, &saucer_piece_603_balloon);
    }
}

/*
 * @routine snobo2 800B805C PlaceCourse3Piece607Snowball
 * WHAT IT DOES: Puts a small snowball with a moogle on it on piece 607 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a snowball and its
 *      moogle, marked as small. The shifts of the ball are 4 for how fast it rolls to and fro and 4 for how far. That
 *      routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece607Snowball(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceRollingSnowball(piece, &saucer_piece_607_snowball);
    }
}

/*
 * @routine snobo2 800B808C PlaceCourse3Piece611Snowballs
 * WHAT IT DOES: Puts two small snowballs with moogles on them and a balloon worth three points on piece 611 of the
 *       course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
 *      snowball and its moogle, marked as small; then the balloon's place to the routine that makes a balloon, with
 *      kind 1, which is worth three points. The balls begin at frames 0 and 128; their shifts are 5 and 5 for how fast
 *      they roll to and fro, and 4 and 4 for how far. Those routines leave everything out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece611Snowballs(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceRollingSnowball(piece, &saucer_piece_611_snowballs[0]);
        PlaceRollingSnowball(piece, &saucer_piece_611_snowballs[1]);
        PlaceSlopeBalloon(piece, &saucer_piece_611_balloon);
    }
}

/*
 * @routine snobo2 800B80F0 PlaceCourse3Piece616Snowball
 * WHAT IT DOES: Puts a big snowball with a moogle on it on piece 616 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a snowball and its
 *      moogle, marked as big. The shifts of the ball are 5 for how fast it rolls to and fro and 5 for how far. That
 *      routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece616Snowball(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceRollingSnowball(piece, &saucer_piece_616_snowball);
    }
}

/*
 * @routine snobo2 800B8120 PlaceCourse3Piece620Snowballs
 * WHAT IT DOES: Puts two small snowballs with moogles on them and a balloon worth five points on piece 620 of the
 *       course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
 *      snowball and its moogle, marked as small; then the balloon's place to the routine that makes a balloon, with
 *      kind 2, which is worth five points. The balls begin at frames 0 and 64; their shifts are 6 and 5 for how fast
 *      they roll to and fro, and 4 and 4 for how far. Those routines leave everything out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece620Snowballs(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceRollingSnowball(piece, &saucer_piece_620_snowballs[0]);
        PlaceRollingSnowball(piece, &saucer_piece_620_snowballs[1]);
        PlaceSlopeBalloon(piece, &saucer_piece_620_balloon);
    }
}

/*
 * @routine snobo2 800B8184 PlaceCourse3Piece627Snowball
 * WHAT IT DOES: Puts a small snowball with a moogle on it and a balloon worth one point on piece 627 of the course.
 *       With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the snowball's place to the routine that makes a snowball
 *      and its moogle, marked as small; then the balloon's place to the routine that makes a balloon, with kind 0,
 *      which is worth one point. The shifts of the ball are 5 for how fast it rolls to and fro and 4 for how far. Those
 *      routines leave everything out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece627Snowball(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceRollingSnowball(piece, &saucer_piece_627_snowball);
        PlaceSlopeBalloon(piece, &saucer_piece_627_balloon);
    }
}

/*
 * @routine snobo2 800B81D0 PlaceCourse3Piece631Snowball
 * WHAT IT DOES: Puts a big snowball with a moogle on it on piece 631 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a snowball and its
 *      moogle, marked as big. The shifts of the ball are 5 for how fast it rolls to and fro and 5 for how far. That
 *      routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece631Snowball(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceRollingSnowball(piece, &saucer_piece_631_snowball);
    }
}

/*
 * @routine snobo2 800B8200 PlaceCourse3Piece634Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 634 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Piece634Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_634_balloon);
    }
}

/*
 * @routine snobo2 800B8230 PlaceCourse3Goal
 * WHAT IT DOES: Puts the banner of the goal on piece 635, the end of the third course.
 * HOW: Only when the piece is drawn for the first time: hands the place and the models 239 and 247 to the routine that
 *      makes a banner. It asks nothing about the clock, so the goal is there in every race.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse3Goal(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBanner(piece, &saucer_piece_635_banner);
    }
}
