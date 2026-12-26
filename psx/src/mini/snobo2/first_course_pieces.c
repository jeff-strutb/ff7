/* The pieces of the first course in the snowboard game of the Gold Saucer, and those before the courses part. Each
 * routine is called when its piece is drawn, and puts there what belongs on it. */
#include "ff7.h"
#include "slope_actors.h"

/* what stands on the pieces */
extern KindPlace saucer_time_attack_balloon;
extern BannerPlace saucer_piece_12_banner;
extern KindPlace saucer_piece_12_balloon;
extern KindPlace saucer_piece_18_balloon;
extern KindPlace saucer_piece_22_balloon;
extern KindPlace saucer_piece_29_balloon;
extern KindPlace saucer_piece_35_balloon;
extern KindPlace saucer_piece_40_balloon;
extern KindPlace saucer_piece_48_balloon;
extern KindPlace saucer_piece_53_balloon;
extern KindPlace saucer_piece_56_balloon;
extern KindPlace saucer_piece_59_balloon;
extern KindPlace saucer_piece_66_balloon;
extern KindPlace saucer_piece_70_balloon;
extern KindPlace saucer_piece_76_balloon;
extern KindPlace saucer_piece_82_balloon;
extern KindPlace saucer_piece_90_balloon;
extern KindPlace saucer_piece_99_balloon;
extern KindPlace saucer_piece_106_balloon;
extern KindPlace saucer_piece_108_sign_moogle;
extern KindPlace saucer_piece_112_snowman;
extern KindPlace saucer_piece_113_snowmen[2];
extern KindPlace saucer_piece_113_balloon;
extern KindPlace saucer_piece_119_balloon;
extern KindPlace saucer_piece_125_balloon;
extern KindPlace saucer_piece_137_balloon;
extern KindPlace saucer_piece_140_balloon;
extern SlopePlace saucer_piece_142_crossing_moogle;
extern KindPlace saucer_piece_142_tree;
extern SlopePlace saucer_piece_143_crossing_moogle;
extern KindPlace saucer_piece_143_tree;
extern KindPlace saucer_piece_148_balloon;
extern KindPlace saucer_piece_149_dome;
extern RacerPlace saucer_piece_149_racing_moogle;
extern KindPlace saucer_piece_150_dome;
extern RacerPlace saucer_piece_150_racing_moogle;
extern KindPlace saucer_piece_154_balloon;
extern KindPlace saucer_piece_159_balloon;
extern KindPlace saucer_piece_167_balloon;
extern KindPlace saucer_piece_168_trees[5];
extern KindPlace saucer_piece_169_trees[6];
extern SlopePlace saucer_piece_172_crossing_sled;
extern KindPlace saucer_piece_172_tree;
extern SlopePlace saucer_piece_173_crossing_sled;
extern KindPlace saucer_piece_173_tree;
extern KindPlace saucer_piece_174_balloon;
extern KindPlace saucer_piece_178_balloon;
extern KindPlace saucer_piece_179_dome;
extern RacerPlace saucer_piece_179_racing_sled;
extern KindPlace saucer_piece_180_dome;
extern RacerPlace saucer_piece_180_racing_sled;
extern KindPlace saucer_piece_181_dome;
extern RacerPlace saucer_piece_181_racing_sled;
extern KindPlace saucer_piece_184_balloon;
extern KindPlace saucer_piece_194_dome;
extern KindPlace saucer_piece_195_domes[2];
extern KindPlace saucer_piece_196_domes[2];
extern KindPlace saucer_piece_197_domes[2];
extern KindPlace saucer_piece_200_balloon;
extern KindPlace saucer_piece_204_balloon;
extern BannerPlace saucer_piece_205_banner;

/* Makes the rider fall when he flies through the middle of a piece at the height of something that hangs there: step 12
 * from 256 to 447 pixels above the ground, step 10 from 448 to 455. */
extern __inline__ void CheckOverhead(void)
{
    s32 height;

    if (saucer_face_number >= 24 && saucer_face_number < 48) {
        switch ((u8)saucer_rider.step) {
        case 10:
        case 12:
            break;
        default:
            height = saucer_rider.groundHeight - saucer_rider.place.vy >> 12;
            if (height < 256) {
                return;
            }
            if (height < 448) {
                saucer_rider.step = 12;
                PlaySnowboardSound(2, 240, 0);
            } else if (height < 456) {
                saucer_rider.step = 10;
                PlaySnowboardSound(2, 240, 0);
            }
        }
    }
}

/*
 * @routine snobo2 800B4414 PlaceSlopeTimeAttackBalloon
 * WHAT IT DOES: Puts the balloon that starts the race against the clock on piece 3, before the courses part, once 70
 *       points were won on the third course.
 * HOW: Only when the piece is drawn for the first time, and with at least 70 points kept for the third course: hands
 *      its place to the routine that makes a balloon, with kind 3 for the one that starts the race against the clock.
 *      That routine makes none when such a race is on already.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceSlopeTimeAttackBalloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0 && saucer_best_points[2] >= 70) {
        PlaceSlopeBalloon(piece, &saucer_time_attack_balloon);
    }
}

/*
 * @routine snobo2 800B4458 PlaceCourse1Start
 * WHAT IT DOES: Puts the banner at the start of the first course on piece 12, and starts the race when the rider is
 *       there.
 * HOW: With the clock and a best time under 1:05 a balloon that lets the rider gain speed faster is there too.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Start(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBanner(piece, &saucer_piece_12_banner);
        if (saucer_is_race_against_clock != 0 && saucer_ranked_times[0][0].all != 0 && saucer_ranked_times[0][0].all < 0x1050000) {
            PlaceSlopeBalloon(piece, &saucer_piece_12_balloon);
        }
    }
    if (saucer_is_race_timed == 0 && saucer_piece_in_course == piece) {
        saucer_course_number = 1;
        saucer_is_race_timed = 1;
    }
}

/*
 * @routine snobo2 800B4524 PlaceCourse1Piece18Balloon
 * WHAT IT DOES: Puts a balloon worth three points on piece 18 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      1, which is worth three points. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece18Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_18_balloon);
    }
}

/*
 * @routine snobo2 800B4554 PlaceCourse1Piece22Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 22 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece22Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_22_balloon);
    }
}

/*
 * @routine snobo2 800B4584 PlaceCourse1Piece29Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 29 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece29Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_29_balloon);
    }
}

/*
 * @routine snobo2 800B45B4 PlaceCourse1Piece35Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 35 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece35Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_35_balloon);
    }
}

/*
 * @routine snobo2 800B45E4 PlaceCourse1Piece40Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 40 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece40Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_40_balloon);
    }
}

/*
 * @routine snobo2 800B4614 PlaceCourse1Piece48Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 48 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece48Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_48_balloon);
    }
}

/*
 * @routine snobo2 800B4644 PlaceCourse1Piece53Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 53 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece53Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_53_balloon);
    }
}

/*
 * @routine snobo2 800B4674 PlaceCourse1Piece56Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 56 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece56Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_56_balloon);
    }
}

/*
 * @routine snobo2 800B46A4 PlaceCourse1Piece59Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 59 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece59Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_59_balloon);
    }
}

/*
 * @routine snobo2 800B46D4 PlaceCourse1Piece66Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 66 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece66Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_66_balloon);
    }
}

/*
 * @routine snobo2 800B4704 PlaceCourse1Piece70Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 70 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece70Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_70_balloon);
    }
}

/*
 * @routine snobo2 800B4734 PlaceCourse1Piece76Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 76 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece76Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_76_balloon);
    }
}

/*
 * @routine snobo2 800B4764 PlaceCourse1Piece82Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 82 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece82Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_82_balloon);
    }
}

/*
 * @routine snobo2 800B4794 PlaceCourse1Piece90Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 90 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece90Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_90_balloon);
    }
}

/*
 * @routine snobo2 800B47C4 PlaceCourse1Piece99Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 99 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece99Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_99_balloon);
    }
}

/*
 * @routine snobo2 800B47F4 PlaceCourse1Piece106Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 106 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece106Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_106_balloon);
    }
}

/*
 * @routine snobo2 800B4824 PlaceCourse1Piece108SignMoogle
 * WHAT IT DOES: Puts a hopping moogle with an arrow to the left on piece 108 of the course. With the clock there is
 *       nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a moogle with an
 *      arrow, with kind 0 for an arrow to the left. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece108SignMoogle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSignMoogle(piece, &saucer_piece_108_sign_moogle);
    }
}

/*
 * @routine snobo2 800B4854 PlaceCourse1Piece112Snowman
 * WHAT IT DOES: Puts a moogle of snow on piece 112 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a figure of snow,
 *      with kind 1 for a moogle. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece112Snowman(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeSnowman(piece, &saucer_piece_112_snowman);
    }
}

/*
 * @routine snobo2 800B4884 PlaceCourse1Piece113Snowmen
 * WHAT IT DOES: Puts a balloon worth three points and two moogles of snow on piece 113 of the course. With the clock
 *       there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the balloon's place to the routine that makes a balloon,
 *      with kind 1, which is worth three points; then the two places of a table to the routine that makes a figure of
 *      snow, with kind 1 for a moogle. Those routines leave everything out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece113Snowmen(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_113_balloon);
        PlaceSlopeSnowman(piece, &saucer_piece_113_snowmen[0]);
        PlaceSlopeSnowman(piece, &saucer_piece_113_snowmen[1]);
    }
}

/*
 * @routine snobo2 800B48E8 PlaceCourse1Piece119Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 119 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece119Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_119_balloon);
    }
}

/*
 * @routine snobo2 800B4918 PlaceCourse1Piece125Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 125 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece125Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_125_balloon);
    }
}

/*
 * @routine snobo2 800B4948 PlaceCourse1Piece137Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 137 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece137Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_137_balloon);
    }
}

/*
 * @routine snobo2 800B4978 PlaceCourse1Piece140Balloon
 * WHAT IT DOES: Puts a balloon worth three points on piece 140 of the course. With the clock there is nothing. The
 *       rider can hit what hangs over the piece.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      1, which is worth three points. That routine leaves it out against the clock. What hangs there is looked at in
 *      every call: with the rider on this piece, on triangles 24 to 47, the middle of it, and 256 to 455 pixels above
 *      the ground, he falls, unless he is in step 10 or 12 already.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece140Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_140_balloon);
    }
    if (piece == saucer_piece_in_course) {
        CheckOverhead();
    }
}

/*
 * @routine snobo2 800B4A54 PlaceCourse1Piece142CrossingMoogle
 * WHAT IT DOES: Puts a moogle that crosses on a snowboard and a tree on pieces 142, 144, 146, 155 and 161 of the
 *       course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: makes the moogle on its snowboard and then the tree, at the
 *      same edge of the piece, 2943 pixels from its origin across the way. The turn in his place sends him to the other
 *      edge. One pair of places serves all these pieces, as they are measured from the piece.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece142CrossingMoogle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceCrossingMoogle(piece, &saucer_piece_142_crossing_moogle);
        PlaceCourse1Tree(piece, &saucer_piece_142_tree);
    }
}

/*
 * @routine snobo2 800B4AA0 PlaceCourse1Piece143CrossingMoogle
 * WHAT IT DOES: Puts a moogle that crosses on a snowboard and a tree on pieces 143, 145, 147, 158 and 163 of the
 *       course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: makes the moogle on its snowboard and then the tree, at the
 *      same edge of the piece, 128 pixels from its origin across the way. The turn in his place sends him to the other
 *      edge. One pair of places serves all these pieces, as they are measured from the piece.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece143CrossingMoogle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceCrossingMoogle(piece, &saucer_piece_143_crossing_moogle);
        PlaceCourse1Tree(piece, &saucer_piece_143_tree);
    }
}

/*
 * @routine snobo2 800B4AEC PlaceCourse1Piece148Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 148 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece148Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_148_balloon);
    }
}

/*
 * @routine snobo2 800B4B1C PlaceCourse1Piece149SnowDome
 * WHAT IT DOES: Puts an empty snow dome and a moogle that races on a snowboard on piece 149 of the course. With the
 *       clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: makes the dome, with kind 0 for an empty one, and at the very
 *      same spot the moogle on its snowboard. He has 14336 pixels to race, and his swaying begins at angle 2048. Their
 *      routines leave both out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece149SnowDome(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeDome(piece, &saucer_piece_149_dome);
        PlaceRacingMoogle(piece, &saucer_piece_149_racing_moogle);
    }
}

/*
 * @routine snobo2 800B4B68 PlaceCourse1Piece150SnowDome
 * WHAT IT DOES: Puts an empty snow dome and a moogle that races on a snowboard on piece 150 of the course. With the
 *       clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: makes the dome, with kind 0 for an empty one, and at the very
 *      same spot the moogle on its snowboard. He has 14336 pixels to race, and his swaying begins at angle 0. Their
 *      routines leave both out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece150SnowDome(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeDome(piece, &saucer_piece_150_dome);
        PlaceRacingMoogle(piece, &saucer_piece_150_racing_moogle);
    }
}

/*
 * @routine snobo2 800B4BB4 PlaceCourse1Piece154Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 154 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece154Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_154_balloon);
    }
}

/*
 * @routine snobo2 800B4BE4 PlaceCourse1Piece159Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 159 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece159Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_159_balloon);
    }
}

/*
 * @routine snobo2 800B4C14 PlaceCourse1Piece167Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 167 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece167Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_167_balloon);
    }
}

/*
 * @routine snobo2 800B4C44 PlaceCourse1Piece168Trees
 * WHAT IT DOES: Puts five trees on piece 168 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the five places of a table to the routine that makes a
 *      tree of the first course, with kind 0, the first of its two models. That routine leaves them out against the
 *      clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece168Trees(s32 piece, s32 isFirst)
{
    s32 i;

    if (isFirst != 0) {
        for (i = 0; i < 5; i++) {
            PlaceCourse1Tree(piece, &saucer_piece_168_trees[i]);
        }
    }
}

/*
 * @routine snobo2 800B4CA4 PlaceCourse1Piece169Trees
 * WHAT IT DOES: Puts six trees on piece 169 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the six places of a table to the routine that makes a
 *      tree of the first course, with kind 0, the first of its two models. That routine leaves them out against the
 *      clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece169Trees(s32 piece, s32 isFirst)
{
    s32 i;

    if (isFirst != 0) {
        for (i = 0; i < 6; i++) {
            PlaceCourse1Tree(piece, &saucer_piece_169_trees[i]);
        }
    }
}

/*
 * @routine snobo2 800B4D04 PlaceCourse1Piece172CrossingSled
 * WHAT IT DOES: Puts a moogle that crosses on a sled and a tree on pieces 172 and 175 of the course. With the clock
 *       there is nothing.
 * HOW: Only when the piece is drawn for the first time: makes the moogle on its sled and then the tree, at the same
 *      edge of the piece, 2943 pixels from its origin across the way. The turn in his place sends him to the other
 *      edge. One pair of places serves all these pieces, as they are measured from the piece.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece172CrossingSled(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceCrossingSled(piece, &saucer_piece_172_crossing_sled);
        PlaceCourse1Tree(piece, &saucer_piece_172_tree);
    }
}

/*
 * @routine snobo2 800B4D50 PlaceCourse1Piece173CrossingSled
 * WHAT IT DOES: Puts a moogle that crosses on a sled and a tree on pieces 173 and 176 of the course. With the clock
 *       there is nothing.
 * HOW: Only when the piece is drawn for the first time: makes the moogle on its sled and then the tree, at the same
 *      edge of the piece, 128 pixels from its origin across the way. The turn in his place sends him to the other edge.
 *      One pair of places serves all these pieces, as they are measured from the piece.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece173CrossingSled(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceCrossingSled(piece, &saucer_piece_173_crossing_sled);
        PlaceCourse1Tree(piece, &saucer_piece_173_tree);
    }
}

/*
 * @routine snobo2 800B4D9C PlaceCourse1Piece174Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 174 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece174Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_174_balloon);
    }
}

/*
 * @routine snobo2 800B4DCC PlaceCourse1Piece178Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 178 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece178Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_178_balloon);
    }
}

/*
 * @routine snobo2 800B4DFC PlaceCourse1Piece179SnowDome
 * WHAT IT DOES: Puts an empty snow dome and a moogle that races on a sled on piece 179 of the course. With the clock
 *       there is nothing.
 * HOW: Only when the piece is drawn for the first time: makes the dome, with kind 0 for an empty one, and at the very
 *      same spot the moogle on its sled. He has 10240 pixels to race, and his swaying begins at angle 2048. Their
 *      routines leave both out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece179SnowDome(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeDome(piece, &saucer_piece_179_dome);
        PlaceRacingSled(piece, &saucer_piece_179_racing_sled);
    }
}

/*
 * @routine snobo2 800B4E48 PlaceCourse1Piece180SnowDome
 * WHAT IT DOES: Puts an empty snow dome and a moogle that races on a sled on piece 180 of the course. With the clock
 *       there is nothing.
 * HOW: Only when the piece is drawn for the first time: makes the dome, with kind 0 for an empty one, and at the very
 *      same spot the moogle on its sled. He has 6144 pixels to race, and his swaying begins at angle 0. Their routines
 *      leave both out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece180SnowDome(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeDome(piece, &saucer_piece_180_dome);
        PlaceRacingSled(piece, &saucer_piece_180_racing_sled);
    }
}

/*
 * @routine snobo2 800B4E94 PlaceCourse1Piece181SnowDome
 * WHAT IT DOES: Puts an empty snow dome and a moogle that races on a sled on piece 181 of the course. With the clock
 *       there is nothing.
 * HOW: Only when the piece is drawn for the first time: makes the dome, with kind 0 for an empty one, and at the very
 *      same spot the moogle on its sled. He has 10240 pixels to race, and his swaying begins at angle 2048. Their
 *      routines leave both out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece181SnowDome(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeDome(piece, &saucer_piece_181_dome);
        PlaceRacingSled(piece, &saucer_piece_181_racing_sled);
    }
}

/*
 * @routine snobo2 800B4EE0 PlaceCourse1Piece184Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 184 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece184Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_184_balloon);
    }
}

/*
 * @routine snobo2 800B4F10 PlaceCourse1Piece194SnowDome
 * WHAT IT DOES: Puts a snow dome with a moogle that runs away to the other side on piece 194 of the course. With the
 *       clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a dome of snow. Kind
 *      4 puts in a moogle that runs to the other side. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece194SnowDome(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeDome(piece, &saucer_piece_194_dome);
    }
}

/*
 * @routine snobo2 800B4F40 PlaceCourse1Piece195SnowDomes
 * WHAT IT DOES: Puts a snow dome out of which a moogle is thrown and a snow dome with a moogle that runs away to one
 *       side on piece 195 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
 *      dome of snow. Kind 2 puts a moogle that is thrown out in the first, kind 3 a moogle that runs to one side in the
 *      second. That routine leaves them out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece195SnowDomes(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeDome(piece, &saucer_piece_195_domes[0]);
        PlaceSlopeDome(piece, &saucer_piece_195_domes[1]);
    }
}

/*
 * @routine snobo2 800B4F94 PlaceCourse1Piece196SnowDomes
 * WHAT IT DOES: Puts a snow dome with a moogle that runs away to the other side and a snow dome out of which a moogle
 *       is thrown on piece 196 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
 *      dome of snow. Kind 4 puts a moogle that runs to the other side in the first, kind 2 a moogle that is thrown out
 *      in the second. That routine leaves them out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece196SnowDomes(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeDome(piece, &saucer_piece_196_domes[0]);
        PlaceSlopeDome(piece, &saucer_piece_196_domes[1]);
    }
}

/*
 * @routine snobo2 800B4FE8 PlaceCourse1Piece197SnowDomes
 * WHAT IT DOES: Puts a snow dome with a moogle at a table and a snow dome with a moogle that runs away to one side on
 *       piece 197 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
 *      dome of snow. Kind 1 puts a moogle at a table in the first, kind 3 a moogle that runs to one side in the second.
 *      That routine leaves them out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece197SnowDomes(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeDome(piece, &saucer_piece_197_domes[0]);
        PlaceSlopeDome(piece, &saucer_piece_197_domes[1]);
    }
}

/*
 * @routine snobo2 800B503C PlaceCourse1Piece200Balloon
 * WHAT IT DOES: Puts a balloon worth five points on piece 200 of the course. With the clock there is nothing. The
 *       rider can hit what hangs over the piece.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      2, which is worth five points. That routine leaves it out against the clock. What hangs there is looked at in
 *      every call: with the rider on this piece, on triangles 24 to 47, the middle of it, and 256 to 455 pixels above
 *      the ground, he falls, unless he is in step 10 or 12 already.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece200Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_200_balloon);
    }
    if (piece == saucer_piece_in_course) {
        CheckOverhead();
    }
}

/*
 * @routine snobo2 800B5118 PlaceCourse1Piece204Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 204 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Piece204Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_204_balloon);
    }
}

/*
 * @routine snobo2 800B5148 PlaceCourse1Goal
 * WHAT IT DOES: Puts the banner of the goal on piece 205, the end of the first course.
 * HOW: Only when the piece is drawn for the first time: hands the place and the models 239 and 247 to the routine that
 *      makes a banner. It asks nothing about the clock, so the goal is there in every race.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse1Goal(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBanner(piece, &saucer_piece_205_banner);
    }
}
