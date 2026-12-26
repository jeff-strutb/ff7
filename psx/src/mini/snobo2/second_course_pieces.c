/* The pieces of the second course in the snowboard game of the Gold Saucer. Each routine is called when its piece is
 * drawn, and puts there what belongs on it. */
#include "ff7.h"
#include "slope_actors.h"

/* what stands on the pieces */
extern BannerPlace saucer_piece_206_banner;
extern BannerPlace saucer_piece_219_banner;
extern KindPlace saucer_piece_219_first_balloon;
extern SlopePlace saucer_piece_219_rock_spire;
extern KindPlace saucer_piece_219_second_balloon;
extern SlopePlace saucer_piece_221_rock_spire;
extern KindPlace saucer_piece_221_balloon;
extern SlopePlace saucer_piece_222_rock_spire;
extern SlopePlace saucer_piece_224_rock_spire;
extern SlopePlace saucer_piece_225_rock_spire;
extern SlopePlace saucer_piece_226_rock_spire;
extern KindPlace saucer_piece_226_balloon;
extern SlopePlace saucer_piece_227_rock_spire;
extern SlopePlace saucer_piece_228_rock_spire;
extern SlopePlace saucer_piece_229_rock_spires[2];
extern KindPlace saucer_piece_233_balloon;
extern SlopePlace saucer_piece_237_cactus;
extern SlopePlace saucer_piece_238_cactus;
extern SlopePlace saucer_piece_239_cactus;
extern SlopePlace saucer_piece_240_cactus;
extern SlopePlace saucer_piece_241_cactus;
extern KindPlace saucer_piece_242_balloon;
extern SlopePlace saucer_piece_242_cactus;
extern SlopePlace saucer_piece_243_cactus;
extern SlopePlace saucer_piece_244_cactus;
extern SlopePlace saucer_piece_245_cactus;
extern KindPlace saucer_piece_248_balloon;
extern SlopePlace saucer_piece_252_cactus;
extern SlopePlace saucer_piece_253_cacti[2];
extern KindPlace saucer_piece_254_balloon;
extern SlopePlace saucer_piece_255_cacti[2];
extern SlopePlace saucer_piece_256_cactus;
extern SlopePlace saucer_piece_257_cacti[2];
extern SlopePlace saucer_piece_258_cacti[2];
extern SlopePlace saucer_piece_259_cactus;
extern SlopePlace saucer_piece_260_cacti[2];
extern KindPlace saucer_piece_260_balloon;
extern SlopePlace saucer_piece_261_cactus;
extern SlopePlace saucer_piece_262_cactus;
extern KindPlace saucer_piece_265_balloon;
extern SlopePlace saucer_piece_269_cacti[3];
extern KindPlace saucer_piece_271_balloon;
extern SlopePlace saucer_piece_272_cacti[3];
extern KindPlace saucer_piece_274_balloon;
extern SlopePlace saucer_piece_275_cacti[3];
extern KindPlace saucer_piece_281_balloon;
extern KindPlace saucer_piece_286_balloon;
extern KindPlace saucer_piece_295_balloon;
extern KindPlace saucer_piece_301_balloon;
extern KindPlace saucer_piece_301_circling_cubes[2];
extern FloatingCubePlace saucer_piece_302_floating_cubes[2];
extern FloatingCubePlace saucer_piece_303_floating_cubes[2];
extern FloatingCubePlace saucer_piece_304_floating_cubes[2];
extern FloatingCubePlace saucer_piece_305_floating_cubes[2];
extern FloatingCubePlace saucer_piece_306_floating_cube;
extern FloatingCubePlace saucer_piece_307_floating_cubes[2];
extern KindPlace saucer_piece_309_sign_moogle;
extern KindPlace saucer_piece_309_balloon;
extern KindPlace saucer_piece_309_snowmen[2];
extern KindPlace saucer_piece_314_big_snowman;
extern KindPlace saucer_piece_317_snowman;
extern KindPlace saucer_piece_318_balloon;
extern KindPlace saucer_piece_319_snowman;
extern KindPlace saucer_piece_323_balloon;
extern KindPlace saucer_piece_323_snowman;
extern KindPlace saucer_piece_326_snowman;
extern KindPlace saucer_piece_328_balloon;
extern KindPlace saucer_piece_328_snowmen[2];
extern KindPlace saucer_piece_332_tree;
extern KindPlace saucer_piece_333_tree;
extern KindPlace saucer_piece_334_tree;
extern KindPlace saucer_piece_335_tree;
extern KindPlace saucer_piece_336_tree;
extern KindPlace saucer_piece_337_tree;
extern KindPlace saucer_piece_338_tree;
extern KindPlace saucer_piece_339_trees[2];
extern KindPlace saucer_piece_340_trees[2];
extern KindPlace saucer_piece_340_balloon;
extern KindPlace saucer_piece_341_tree;
extern KindPlace saucer_piece_342_tree;
extern KindPlace saucer_piece_343_tree;
extern KindPlace saucer_piece_344_tree;
extern KindPlace saucer_piece_345_tree;
extern KindPlace saucer_piece_346_trees[2];
extern KindPlace saucer_piece_347_tree;
extern KindPlace saucer_piece_348_tree;
extern KindPlace saucer_piece_349_tree;
extern KindPlace saucer_piece_350_balloon;
extern KindPlace saucer_piece_350_big_snowman;
extern KindPlace saucer_piece_355_balloon;
extern KindPlace saucer_piece_356_sign_moogle;
extern KindPlace saucer_piece_360_balloon;
extern KindPlace saucer_piece_361_sign_moogle;
extern KindPlace saucer_piece_364_big_snowman;
extern KindPlace saucer_piece_366_sign_moogle;
extern KindPlace saucer_piece_371_balloon;
extern KindPlace saucer_piece_373_sign_moogle;
extern KindPlace saucer_piece_378_big_snowman;
extern KindPlace saucer_piece_380_sign_moogle;
extern KindPlace saucer_piece_384_balloon;
extern KindPlace saucer_piece_385_sign_moogle;
extern KindPlace saucer_piece_390_balloon;
extern KindPlace saucer_piece_393_balloon;
extern KindPlace saucer_piece_396_balloon;
extern KindPlace saucer_piece_402_balloon;
extern KindPlace saucer_piece_407_sign_moogle;
extern KindPlace saucer_piece_410_snowman;
extern KindPlace saucer_piece_416_big_snowmen[2];
extern KindPlace saucer_piece_418_balloon;
extern BannerPlace saucer_piece_420_banner;

/* Throws the rider down when he hits the ceiling of the cave, 576 pixels above the ground. */
extern __inline__ void CheckCeiling(s32 piece)
{
    if (saucer_piece_in_course == piece && (u8)saucer_rider.step != 11 && saucer_rider.groundHeight - saucer_rider.place.vy >> 12 > 576) {
        CheckSlopeCeiling();
    }
}

/*
 * @routine snobo2 800B5178 PlaceCourse2ClosedSign
 * WHAT IT DOES: Puts the sign that keeps out on piece 206, where the second course begins, while that course is
 *       closed.
 * HOW: Only when the piece is drawn for the first time, and only while that part of the course is marked as closed,
 *      which the start of a race does with fewer than 70 points on the course before: hands the place and the models
 *      238 and 248 to the routine that makes a banner.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2ClosedSign(s32 piece, s32 isFirst)
{
    if (isFirst != 0 && saucer_course_parts[2].isClosed != 0) {
        PlaceSlopeBanner(piece, &saucer_piece_206_banner);
    }
}

/*
 * @routine snobo2 800B51B8 PlaceCourse2Start
 * WHAT IT DOES: Puts the banner at the start of the second course, a balloon and a pointed rock on piece 219, and
 *       starts the race when the rider is there.
 * HOW: With the clock and a best time under 1:20 a balloon that lets the rider gain speed faster is there too.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Start(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBanner(piece, &saucer_piece_219_banner);
        PlaceSlopeBalloon(piece, &saucer_piece_219_first_balloon);
        PlaceRockSpire(piece, &saucer_piece_219_rock_spire);
        if (saucer_is_race_against_clock != 0 && saucer_ranked_times[1][0].all != 0 && saucer_ranked_times[1][0].all < 0x1200000) {
            PlaceSlopeBalloon(piece, &saucer_piece_219_second_balloon);
        }
    }
    if (saucer_is_race_timed == 0 && saucer_piece_in_course == piece) {
        saucer_course_number = 2;
        saucer_is_race_timed = 1;
    }
}

/*
 * @routine snobo2 800B52A4 PlaceCourse2Piece221RockSpire
 * WHAT IT DOES: Puts a pointed rock and a balloon worth one point on piece 221 of the course. With the clock there is
 *       nothing.
 * HOW: Only when the piece is drawn for the first time: hands the rock's place to the routine that makes a pointed rock
 *      and then the balloon's place to the routine that makes a balloon, with kind 0, which is worth one point. Those
 *      routines leave everything out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece221RockSpire(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceRockSpire(piece, &saucer_piece_221_rock_spire);
        PlaceSlopeBalloon(piece, &saucer_piece_221_balloon);
    }
}

/*
 * @routine snobo2 800B52F0 PlaceCourse2Piece222RockSpire
 * WHAT IT DOES: Puts a pointed rock on piece 222 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a pointed rock. That
 *      routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece222RockSpire(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceRockSpire(piece, &saucer_piece_222_rock_spire);
    }
}

/*
 * @routine snobo2 800B5320 PlaceCourse2Piece224RockSpire
 * WHAT IT DOES: Puts a pointed rock on piece 224 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a pointed rock. That
 *      routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece224RockSpire(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceRockSpire(piece, &saucer_piece_224_rock_spire);
    }
}

/*
 * @routine snobo2 800B5350 PlaceCourse2Piece225RockSpire
 * WHAT IT DOES: Puts a pointed rock on piece 225 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a pointed rock. That
 *      routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece225RockSpire(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceRockSpire(piece, &saucer_piece_225_rock_spire);
    }
}

/*
 * @routine snobo2 800B5380 PlaceCourse2Piece226RockSpire
 * WHAT IT DOES: Puts a pointed rock and a balloon worth one point on piece 226 of the course. With the clock there is
 *       nothing.
 * HOW: Only when the piece is drawn for the first time: hands the rock's place to the routine that makes a pointed rock
 *      and then the balloon's place to the routine that makes a balloon, with kind 0, which is worth one point. Those
 *      routines leave everything out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece226RockSpire(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceRockSpire(piece, &saucer_piece_226_rock_spire);
        PlaceSlopeBalloon(piece, &saucer_piece_226_balloon);
    }
}

/*
 * @routine snobo2 800B53CC PlaceCourse2Piece227RockSpire
 * WHAT IT DOES: Puts a pointed rock on piece 227 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a pointed rock. That
 *      routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece227RockSpire(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceRockSpire(piece, &saucer_piece_227_rock_spire);
    }
}

/*
 * @routine snobo2 800B53FC PlaceCourse2Piece228RockSpire
 * WHAT IT DOES: Puts a pointed rock on piece 228 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a pointed rock. That
 *      routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece228RockSpire(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceRockSpire(piece, &saucer_piece_228_rock_spire);
    }
}

/*
 * @routine snobo2 800B542C PlaceCourse2Piece229RockSpires
 * WHAT IT DOES: Puts two pointed rocks on piece 229 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
 *      pointed rock. That routine leaves both out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece229RockSpires(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceRockSpire(piece, &saucer_piece_229_rock_spires[0]);
        PlaceRockSpire(piece, &saucer_piece_229_rock_spires[1]);
    }
}

/*
 * @routine snobo2 800B5480 PlaceCourse2Piece233Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 233 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece233Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_233_balloon);
    }
}

/*
 * @routine snobo2 800B54B0 PlaceCourse2Piece237Cactus
 * WHAT IT DOES: Puts a cactus on piece 237 of the course. With the clock there is nothing. The rider can hit the
 *       ceiling there.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a cactus. That
 *      routine leaves it out against the clock. The ceiling is looked at in every call: with the rider on this piece
 *      more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece237Cactus(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeCactus(piece, &saucer_piece_237_cactus);
    }
    CheckCeiling(piece);
}

/*
 * @routine snobo2 800B5544 PlaceCourse2Piece238Cactus
 * WHAT IT DOES: Puts a cactus on piece 238 of the course. With the clock there is nothing. The rider can hit the
 *       ceiling there.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a cactus. That
 *      routine leaves it out against the clock. The ceiling is looked at in every call: with the rider on this piece
 *      more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece238Cactus(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeCactus(piece, &saucer_piece_238_cactus);
    }
    CheckCeiling(piece);
}

/*
 * @routine snobo2 800B55D8 PlaceCourse2Piece239Cactus
 * WHAT IT DOES: Puts a cactus on piece 239 of the course. With the clock there is nothing. The rider can hit the
 *       ceiling there.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a cactus. That
 *      routine leaves it out against the clock. The ceiling is looked at in every call: with the rider on this piece
 *      more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece239Cactus(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeCactus(piece, &saucer_piece_239_cactus);
    }
    CheckCeiling(piece);
}

/*
 * @routine snobo2 800B566C PlaceCourse2Piece240Cactus
 * WHAT IT DOES: Puts a cactus on piece 240 of the course. With the clock there is nothing. The rider can hit the
 *       ceiling there.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a cactus. That
 *      routine leaves it out against the clock. The ceiling is looked at in every call: with the rider on this piece
 *      more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece240Cactus(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeCactus(piece, &saucer_piece_240_cactus);
    }
    CheckCeiling(piece);
}

/*
 * @routine snobo2 800B5700 PlaceCourse2Piece241Cactus
 * WHAT IT DOES: Puts a cactus on piece 241 of the course. With the clock there is nothing. The rider can hit the
 *       ceiling there.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a cactus. That
 *      routine leaves it out against the clock. The ceiling is looked at in every call: with the rider on this piece
 *      more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece241Cactus(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeCactus(piece, &saucer_piece_241_cactus);
    }
    CheckCeiling(piece);
}

/*
 * @routine snobo2 800B5794 PlaceCourse2Piece242Cactus
 * WHAT IT DOES: Puts a cactus and a balloon worth one point on piece 242 of the course. With the clock there is
 *       nothing. The rider can hit the ceiling there.
 * HOW: Only when the piece is drawn for the first time: hands the cactus's place to the routine that makes a cactus and
 *      then the balloon's place to the routine that makes a balloon, with kind 0, which is worth one point. Those
 *      routines leave everything out against the clock. The ceiling is looked at in every call: with the rider on this
 *      piece more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece242Cactus(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeCactus(piece, &saucer_piece_242_cactus);
        PlaceSlopeBalloon(piece, &saucer_piece_242_balloon);
    }
    CheckCeiling(piece);
}

/*
 * @routine snobo2 800B5844 PlaceCourse2Piece243Cactus
 * WHAT IT DOES: Puts a cactus on piece 243 of the course. With the clock there is nothing. The rider can hit the
 *       ceiling there.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a cactus. That
 *      routine leaves it out against the clock. The ceiling is looked at in every call: with the rider on this piece
 *      more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece243Cactus(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeCactus(piece, &saucer_piece_243_cactus);
    }
    CheckCeiling(piece);
}

/*
 * @routine snobo2 800B58D8 PlaceCourse2Piece244Cactus
 * WHAT IT DOES: Puts a cactus on piece 244 of the course. With the clock there is nothing. The rider can hit the
 *       ceiling there.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a cactus. That
 *      routine leaves it out against the clock. The ceiling is looked at in every call: with the rider on this piece
 *      more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece244Cactus(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeCactus(piece, &saucer_piece_244_cactus);
    }
    CheckCeiling(piece);
}

/*
 * @routine snobo2 800B596C PlaceCourse2Piece245Cactus
 * WHAT IT DOES: Puts a cactus on piece 245 of the course. With the clock there is nothing. The rider can hit the
 *       ceiling there.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a cactus. That
 *      routine leaves it out against the clock. The ceiling is looked at in every call: with the rider on this piece
 *      more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece245Cactus(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeCactus(piece, &saucer_piece_245_cactus);
    }
    CheckCeiling(piece);
}

/*
 * @routine snobo2 800B5A00 PlaceCourse2Piece248Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 248 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece248Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_248_balloon);
    }
}

/*
 * @routine snobo2 800B5A30 PlaceCourse2Piece252Cactus
 * WHAT IT DOES: Puts a cactus on piece 252 of the course. With the clock there is nothing. The rider can hit the
 *       ceiling there.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a cactus. That
 *      routine leaves it out against the clock. The ceiling is looked at in every call: with the rider on this piece
 *      more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece252Cactus(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeCactus(piece, &saucer_piece_252_cactus);
    }
    CheckCeiling(piece);
}

/*
 * @routine snobo2 800B5AC4 PlaceCourse2Piece253Cacti
 * WHAT IT DOES: Puts two cacti on piece 253 of the course. With the clock there is nothing. The rider can hit the
 *       ceiling there.
 * HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
 *      cactus. That routine leaves both out against the clock. The ceiling is looked at in every call: with the rider
 *      on this piece more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece253Cacti(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeCactus(piece, &saucer_piece_253_cacti[0]);
        PlaceSlopeCactus(piece, &saucer_piece_253_cacti[1]);
    }
    CheckCeiling(piece);
}

/*
 * @routine snobo2 800B5B7C PlaceCourse2Piece254Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 254 of the course. With the clock there is nothing. The rider
 *       can hit the ceiling there.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock. The ceiling is looked at in every
 *      call: with the rider on this piece more than 576 pixels above the ground, and not in step 11 already, he is
 *      thrown down.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece254Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_254_balloon);
    }
    CheckCeiling(piece);
}

/*
 * @routine snobo2 800B5C10 PlaceCourse2Piece255Cacti
 * WHAT IT DOES: Puts two cacti on piece 255 of the course. With the clock there is nothing. The rider can hit the
 *       ceiling there.
 * HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
 *      cactus. That routine leaves both out against the clock. The ceiling is looked at in every call: with the rider
 *      on this piece more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece255Cacti(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeCactus(piece, &saucer_piece_255_cacti[0]);
        PlaceSlopeCactus(piece, &saucer_piece_255_cacti[1]);
    }
    CheckCeiling(piece);
}

/*
 * @routine snobo2 800B5CC8 PlaceCourse2Piece256Cactus
 * WHAT IT DOES: Puts a cactus on piece 256 of the course. With the clock there is nothing. The rider can hit the
 *       ceiling there.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a cactus. That
 *      routine leaves it out against the clock. The ceiling is looked at in every call: with the rider on this piece
 *      more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece256Cactus(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeCactus(piece, &saucer_piece_256_cactus);
    }
    CheckCeiling(piece);
}

/*
 * @routine snobo2 800B5D5C PlaceCourse2Piece257Cacti
 * WHAT IT DOES: Puts two cacti on piece 257 of the course. With the clock there is nothing. The rider can hit the
 *       ceiling there.
 * HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
 *      cactus. That routine leaves both out against the clock. The ceiling is looked at in every call: with the rider
 *      on this piece more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece257Cacti(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeCactus(piece, &saucer_piece_257_cacti[0]);
        PlaceSlopeCactus(piece, &saucer_piece_257_cacti[1]);
    }
    CheckCeiling(piece);
}

/*
 * @routine snobo2 800B5E14 PlaceCourse2Piece258Cacti
 * WHAT IT DOES: Puts two cacti on piece 258 of the course. With the clock there is nothing. The rider can hit the
 *       ceiling there.
 * HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
 *      cactus. That routine leaves both out against the clock. The ceiling is looked at in every call: with the rider
 *      on this piece more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece258Cacti(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeCactus(piece, &saucer_piece_258_cacti[0]);
        PlaceSlopeCactus(piece, &saucer_piece_258_cacti[1]);
    }
    CheckCeiling(piece);
}

/*
 * @routine snobo2 800B5ECC PlaceCourse2Piece259Cactus
 * WHAT IT DOES: Puts a cactus on piece 259 of the course. With the clock there is nothing. The rider can hit the
 *       ceiling there.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a cactus. That
 *      routine leaves it out against the clock. The ceiling is looked at in every call: with the rider on this piece
 *      more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece259Cactus(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeCactus(piece, &saucer_piece_259_cactus);
    }
    CheckCeiling(piece);
}

/*
 * @routine snobo2 800B5F60 PlaceCourse2Piece260Cacti
 * WHAT IT DOES: Puts two cacti and a balloon worth one point on piece 260 of the course. With the clock there is
 *       nothing. The rider can hit the ceiling there.
 * HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
 *      cactus and then the balloon's place to the routine that makes a balloon, with kind 0, which is worth one point.
 *      Those routines leave everything out against the clock. The ceiling is looked at in every call: with the rider on
 *      this piece more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece260Cacti(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeCactus(piece, &saucer_piece_260_cacti[0]);
        PlaceSlopeCactus(piece, &saucer_piece_260_cacti[1]);
        PlaceSlopeBalloon(piece, &saucer_piece_260_balloon);
    }
    CheckCeiling(piece);
}

/*
 * @routine snobo2 800B6028 PlaceCourse2Piece261Cactus
 * WHAT IT DOES: Puts a cactus on piece 261 of the course. With the clock there is nothing. The rider can hit the
 *       ceiling there.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a cactus. That
 *      routine leaves it out against the clock. The ceiling is looked at in every call: with the rider on this piece
 *      more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece261Cactus(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeCactus(piece, &saucer_piece_261_cactus);
    }
    CheckCeiling(piece);
}

/*
 * @routine snobo2 800B60BC PlaceCourse2Piece262Cactus
 * WHAT IT DOES: Puts a cactus on piece 262 of the course. With the clock there is nothing. The rider can hit the
 *       ceiling there.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a cactus. That
 *      routine leaves it out against the clock. The ceiling is looked at in every call: with the rider on this piece
 *      more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece262Cactus(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeCactus(piece, &saucer_piece_262_cactus);
    }
    CheckCeiling(piece);
}

/*
 * @routine snobo2 800B6150 PlaceCourse2Piece265Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 265 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece265Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_265_balloon);
    }
}

/*
 * @routine snobo2 800B6180 PlaceCourse2Piece269Cacti
 * WHAT IT DOES: Puts three cacti on piece 269 of the course. With the clock there is nothing. The rider can hit the
 *       ceiling there.
 * HOW: Only when the piece is drawn for the first time: hands the three places of a table to the routine that makes a
 *      cactus. That routine leaves them out against the clock. The ceiling is looked at in every call: with the rider
 *      on this piece more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece269Cacti(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeCactus(piece, &saucer_piece_269_cacti[0]);
        PlaceSlopeCactus(piece, &saucer_piece_269_cacti[1]);
        PlaceSlopeCactus(piece, &saucer_piece_269_cacti[2]);
    }
    CheckCeiling(piece);
}

/*
 * @routine snobo2 800B6244 CheckCourse2Piece270Ceiling
 * WHAT IT DOES: Lets the rider hit the ceiling on piece 270 of the course. Nothing stands there.
 * HOW: It has nothing to do for the first time. In every call, when the rider is on this piece, it compares his height
 *      above the ground with 576 pixels; in step 11, the one after such a hit, he is not looked at.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: his step after a hit.
 */
void CheckCourse2Piece270Ceiling(s32 piece, s32 isFirst)
{
    CheckCeiling(piece);
}

/*
 * @routine snobo2 800B62AC PlaceCourse2Piece271Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 271 of the course. With the clock there is nothing. The rider
 *       can hit the ceiling there.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock. The ceiling is looked at in every
 *      call: with the rider on this piece more than 576 pixels above the ground, and not in step 11 already, he is
 *      thrown down.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece271Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_271_balloon);
    }
    CheckCeiling(piece);
}

/*
 * @routine snobo2 800B6340 PlaceCourse2Piece272Cacti
 * WHAT IT DOES: Puts three cacti on piece 272 of the course. With the clock there is nothing. The rider can hit the
 *       ceiling there.
 * HOW: Only when the piece is drawn for the first time: hands the three places of a table to the routine that makes a
 *      cactus. That routine leaves them out against the clock. The ceiling is looked at in every call: with the rider
 *      on this piece more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece272Cacti(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeCactus(piece, &saucer_piece_272_cacti[0]);
        PlaceSlopeCactus(piece, &saucer_piece_272_cacti[1]);
        PlaceSlopeCactus(piece, &saucer_piece_272_cacti[2]);
    }
    CheckCeiling(piece);
}

/*
 * @routine snobo2 800B6404 CheckCourse2Piece273Ceiling
 * WHAT IT DOES: Lets the rider hit the ceiling on piece 273 of the course. Nothing stands there.
 * HOW: It has nothing to do for the first time. In every call, when the rider is on this piece, it compares his height
 *      above the ground with 576 pixels; in step 11, the one after such a hit, he is not looked at.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: his step after a hit.
 */
void CheckCourse2Piece273Ceiling(s32 piece, s32 isFirst)
{
    CheckCeiling(piece);
}

/*
 * @routine snobo2 800B646C PlaceCourse2Piece274Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 274 of the course. With the clock there is nothing. The rider
 *       can hit the ceiling there.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock. The ceiling is looked at in every
 *      call: with the rider on this piece more than 576 pixels above the ground, and not in step 11 already, he is
 *      thrown down.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece274Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_274_balloon);
    }
    CheckCeiling(piece);
}

/*
 * @routine snobo2 800B6500 PlaceCourse2Piece275Cacti
 * WHAT IT DOES: Puts three cacti on piece 275 of the course. With the clock there is nothing. The rider can hit the
 *       ceiling there.
 * HOW: Only when the piece is drawn for the first time: hands the three places of a table to the routine that makes a
 *      cactus. That routine leaves them out against the clock. The ceiling is looked at in every call: with the rider
 *      on this piece more than 576 pixels above the ground, and not in step 11 already, he is thrown down.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece275Cacti(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeCactus(piece, &saucer_piece_275_cacti[0]);
        PlaceSlopeCactus(piece, &saucer_piece_275_cacti[1]);
        PlaceSlopeCactus(piece, &saucer_piece_275_cacti[2]);
    }
    CheckCeiling(piece);
}

/*
 * @routine snobo2 800B65C4 PlaceCourse2Piece281Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 281 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece281Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_281_balloon);
    }
}

/*
 * @routine snobo2 800B65F4 PlaceCourse2Piece286Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 286 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece286Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_286_balloon);
    }
}

/*
 * @routine snobo2 800B6624 PlaceCourse2Piece295Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 295 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece295Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_295_balloon);
    }
}

/*
 * @routine snobo2 800B6654 PlaceCourse2Piece301CirclingCubes
 * WHAT IT DOES: Puts a balloon worth three points and two cubes that circle on piece 301 of the course. With the clock
 *       there is nothing.
 * HOW: Only when the piece is drawn for the first time: makes the balloon, with kind 1, which is worth three points,
 *      and then two cubes round the same spot. They begin at angles 0 and 2048, on opposite sides of the circle. Their
 *      routines leave all three out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece301CirclingCubes(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_301_balloon);
        PlaceCirclingCube(piece, &saucer_piece_301_circling_cubes[0]);
        PlaceCirclingCube(piece, &saucer_piece_301_circling_cubes[1]);
    }
}

/*
 * @routine snobo2 800B66B8 PlaceCourse2Piece302FloatingCubes
 * WHAT IT DOES: Puts two cubes that float up and down on piece 302 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
 *      cube that floats up and down. Both float 64 pixels up, turn in opposite ways, and one goes up while the other
 *      goes down. That routine leaves both out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece302FloatingCubes(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceFloatingCube(piece, &saucer_piece_302_floating_cubes[0]);
        PlaceFloatingCube(piece, &saucer_piece_302_floating_cubes[1]);
    }
}

/*
 * @routine snobo2 800B670C PlaceCourse2Piece303FloatingCubes
 * WHAT IT DOES: Puts two cubes that float up and down on piece 303 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
 *      cube that floats up and down. Both float 64 pixels up, turn in opposite ways, and one goes up while the other
 *      goes down. That routine leaves both out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece303FloatingCubes(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceFloatingCube(piece, &saucer_piece_303_floating_cubes[0]);
        PlaceFloatingCube(piece, &saucer_piece_303_floating_cubes[1]);
    }
}

/*
 * @routine snobo2 800B6760 PlaceCourse2Piece304FloatingCubes
 * WHAT IT DOES: Puts two cubes that float up and down on piece 304 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
 *      cube that floats up and down. Both float 64 pixels up, turn in opposite ways, and one goes up while the other
 *      goes down. That routine leaves both out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece304FloatingCubes(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceFloatingCube(piece, &saucer_piece_304_floating_cubes[0]);
        PlaceFloatingCube(piece, &saucer_piece_304_floating_cubes[1]);
    }
}

/*
 * @routine snobo2 800B67B4 PlaceCourse2Piece305FloatingCubes
 * WHAT IT DOES: Puts two cubes that float up and down on piece 305 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
 *      cube that floats up and down. Both float 64 pixels up, turn in opposite ways, and one goes up while the other
 *      goes down. That routine leaves both out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece305FloatingCubes(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceFloatingCube(piece, &saucer_piece_305_floating_cubes[0]);
        PlaceFloatingCube(piece, &saucer_piece_305_floating_cubes[1]);
    }
}

/*
 * @routine snobo2 800B6808 PlaceCourse2Piece306FloatingCube
 * WHAT IT DOES: Puts a cube that floats up and down on piece 306 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a cube that floats up
 *      and down. It floats 64 pixels up. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece306FloatingCube(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceFloatingCube(piece, &saucer_piece_306_floating_cube);
    }
}

/*
 * @routine snobo2 800B6838 PlaceCourse2Piece307FloatingCubes
 * WHAT IT DOES: Puts two cubes that float up and down on piece 307 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
 *      cube that floats up and down. Both float 64 pixels up, turn in opposite ways, and one goes up while the other
 *      goes down. That routine leaves both out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece307FloatingCubes(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceFloatingCube(piece, &saucer_piece_307_floating_cubes[0]);
        PlaceFloatingCube(piece, &saucer_piece_307_floating_cubes[1]);
    }
}

/*
 * @routine snobo2 800B688C PlaceCourse2Piece309SignMoogle
 * WHAT IT DOES: Puts a hopping moogle with an arrow to the right, a balloon worth one point and two chocobos of snow
 *       on piece 309 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the moogle's place to the routine that makes a moogle
 *      with an arrow, with kind 1 for an arrow to the right; then the balloon's place to the routine that makes a
 *      balloon, with kind 0, which is worth one point; and last the two places of a table to the routine that makes a
 *      figure of snow, with kind 2 for a chocobo. Those routines leave everything out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece309SignMoogle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSignMoogle(piece, &saucer_piece_309_sign_moogle);
        PlaceSlopeBalloon(piece, &saucer_piece_309_balloon);
        PlaceSlopeSnowman(piece, &saucer_piece_309_snowmen[0]);
        PlaceSlopeSnowman(piece, &saucer_piece_309_snowmen[1]);
    }
}

/*
 * @routine snobo2 800B6900 PlaceCourse2Piece314BigSnowman
 * WHAT IT DOES: Puts a big chocobo of snow on piece 314 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a big figure of snow,
 *      with kind 2 for a chocobo. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece314BigSnowman(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBigSnowman(piece, &saucer_piece_314_big_snowman);
    }
}

/*
 * @routine snobo2 800B6930 PlaceCourse2Piece317Snowman
 * WHAT IT DOES: Puts a chocobo of snow on piece 317 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a figure of snow,
 *      with kind 2 for a chocobo. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece317Snowman(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeSnowman(piece, &saucer_piece_317_snowman);
    }
}

/*
 * @routine snobo2 800B6960 PlaceCourse2Piece318Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 318 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece318Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_318_balloon);
    }
}

/*
 * @routine snobo2 800B6990 PlaceCourse2Piece319Snowman
 * WHAT IT DOES: Puts a chocobo of snow on piece 319 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a figure of snow,
 *      with kind 2 for a chocobo. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece319Snowman(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeSnowman(piece, &saucer_piece_319_snowman);
    }
}

/*
 * @routine snobo2 800B69C0 PlaceCourse2Piece323Snowman
 * WHAT IT DOES: Puts a balloon worth one point and a chocobo of snow on piece 323 of the course. With the clock there
 *       is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the balloon's place to the routine that makes a balloon,
 *      with kind 0, which is worth one point; then the figure's place to the routine that makes a figure of snow, with
 *      kind 2 for a chocobo. Those routines leave everything out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece323Snowman(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_323_balloon);
        PlaceSlopeSnowman(piece, &saucer_piece_323_snowman);
    }
}

/*
 * @routine snobo2 800B6A0C PlaceCourse2Piece326Snowman
 * WHAT IT DOES: Puts a chocobo of snow on piece 326 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a figure of snow,
 *      with kind 2 for a chocobo. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece326Snowman(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeSnowman(piece, &saucer_piece_326_snowman);
    }
}

/*
 * @routine snobo2 800B6A3C PlaceCourse2Piece328Snowmen
 * WHAT IT DOES: Puts a balloon worth one point and two chocobos of snow on piece 328 of the course. With the clock
 *       there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the balloon's place to the routine that makes a balloon,
 *      with kind 0, which is worth one point; then the two places of a table to the routine that makes a figure of
 *      snow, with kind 2 for a chocobo. Those routines leave everything out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece328Snowmen(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_328_balloon);
        PlaceSlopeSnowman(piece, &saucer_piece_328_snowmen[0]);
        PlaceSlopeSnowman(piece, &saucer_piece_328_snowmen[1]);
    }
}

/*
 * @routine snobo2 800B6AA0 PlaceCourse2Piece332Tree
 * WHAT IT DOES: Puts a tree on piece 332 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a tree of the second
 *      course, with kind 1, the second of its two models. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece332Tree(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceCourse2Tree(piece, &saucer_piece_332_tree);
    }
}

/*
 * @routine snobo2 800B6AD0 PlaceCourse2Piece333Tree
 * WHAT IT DOES: Puts a tree on piece 333 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a tree of the second
 *      course, with kind 1, the second of its two models. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece333Tree(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceCourse2Tree(piece, &saucer_piece_333_tree);
    }
}

/*
 * @routine snobo2 800B6B00 PlaceCourse2Piece334Tree
 * WHAT IT DOES: Puts a tree on piece 334 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a tree of the second
 *      course, with kind 1, the second of its two models. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece334Tree(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceCourse2Tree(piece, &saucer_piece_334_tree);
    }
}

/*
 * @routine snobo2 800B6B30 PlaceCourse2Piece335Tree
 * WHAT IT DOES: Puts a tree on piece 335 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a tree of the second
 *      course, with kind 1, the second of its two models. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece335Tree(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceCourse2Tree(piece, &saucer_piece_335_tree);
    }
}

/*
 * @routine snobo2 800B6B60 PlaceCourse2Piece336Tree
 * WHAT IT DOES: Puts a tree on piece 336 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a tree of the second
 *      course, with kind 1, the second of its two models. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece336Tree(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceCourse2Tree(piece, &saucer_piece_336_tree);
    }
}

/*
 * @routine snobo2 800B6B90 PlaceCourse2Piece337Tree
 * WHAT IT DOES: Puts a tree on piece 337 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a tree of the second
 *      course, with kind 1, the second of its two models. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece337Tree(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceCourse2Tree(piece, &saucer_piece_337_tree);
    }
}

/*
 * @routine snobo2 800B6BC0 PlaceCourse2Piece338Tree
 * WHAT IT DOES: Puts a tree on piece 338 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a tree of the second
 *      course, with kind 1, the second of its two models. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece338Tree(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceCourse2Tree(piece, &saucer_piece_338_tree);
    }
}

/*
 * @routine snobo2 800B6BF0 PlaceCourse2Piece339Trees
 * WHAT IT DOES: Puts two trees on piece 339 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
 *      tree of the second course, with kind 1, the second of its two models. That routine leaves both out against the
 *      clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece339Trees(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceCourse2Tree(piece, &saucer_piece_339_trees[0]);
        PlaceCourse2Tree(piece, &saucer_piece_339_trees[1]);
    }
}

/*
 * @routine snobo2 800B6C44 PlaceCourse2Piece340Trees
 * WHAT IT DOES: Puts two trees and a balloon worth three points on piece 340 of the course. With the clock there is
 *       nothing.
 * HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
 *      tree of the second course, with kind 1, the second of its two models; then the balloon's place to the routine
 *      that makes a balloon, with kind 1, which is worth three points. Those routines leave everything out against the
 *      clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece340Trees(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceCourse2Tree(piece, &saucer_piece_340_trees[0]);
        PlaceCourse2Tree(piece, &saucer_piece_340_trees[1]);
        PlaceSlopeBalloon(piece, &saucer_piece_340_balloon);
    }
}

/*
 * @routine snobo2 800B6CA8 PlaceCourse2Piece341Tree
 * WHAT IT DOES: Puts a tree on piece 341 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a tree of the second
 *      course, with kind 1, the second of its two models. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece341Tree(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceCourse2Tree(piece, &saucer_piece_341_tree);
    }
}

/*
 * @routine snobo2 800B6CD8 PlaceCourse2Piece342Tree
 * WHAT IT DOES: Puts a tree on piece 342 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a tree of the second
 *      course, with kind 1, the second of its two models. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece342Tree(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceCourse2Tree(piece, &saucer_piece_342_tree);
    }
}

/*
 * @routine snobo2 800B6D08 PlaceCourse2Piece343Tree
 * WHAT IT DOES: Puts a tree on piece 343 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a tree of the second
 *      course, with kind 1, the second of its two models. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece343Tree(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceCourse2Tree(piece, &saucer_piece_343_tree);
    }
}

/*
 * @routine snobo2 800B6D38 PlaceCourse2Piece344Tree
 * WHAT IT DOES: Puts a tree on piece 344 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a tree of the second
 *      course, with kind 1, the second of its two models. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece344Tree(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceCourse2Tree(piece, &saucer_piece_344_tree);
    }
}

/*
 * @routine snobo2 800B6D68 PlaceCourse2Piece345Tree
 * WHAT IT DOES: Puts a tree on piece 345 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a tree of the second
 *      course, with kind 1, the second of its two models. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece345Tree(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceCourse2Tree(piece, &saucer_piece_345_tree);
    }
}

/*
 * @routine snobo2 800B6D98 PlaceCourse2Piece346Trees
 * WHAT IT DOES: Puts two trees on piece 346 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a
 *      tree of the second course, with kind 1, the second of its two models. That routine leaves both out against the
 *      clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece346Trees(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceCourse2Tree(piece, &saucer_piece_346_trees[0]);
        PlaceCourse2Tree(piece, &saucer_piece_346_trees[1]);
    }
}

/*
 * @routine snobo2 800B6DEC PlaceCourse2Piece347Tree
 * WHAT IT DOES: Puts a tree on piece 347 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a tree of the second
 *      course, with kind 1, the second of its two models. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece347Tree(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceCourse2Tree(piece, &saucer_piece_347_tree);
    }
}

/*
 * @routine snobo2 800B6E1C PlaceCourse2Piece348Tree
 * WHAT IT DOES: Puts a tree on piece 348 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a tree of the second
 *      course, with kind 1, the second of its two models. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece348Tree(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceCourse2Tree(piece, &saucer_piece_348_tree);
    }
}

/*
 * @routine snobo2 800B6E4C PlaceCourse2Piece349Tree
 * WHAT IT DOES: Puts a tree on piece 349 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a tree of the second
 *      course, with kind 1, the second of its two models. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece349Tree(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceCourse2Tree(piece, &saucer_piece_349_tree);
    }
}

/*
 * @routine snobo2 800B6E7C PlaceCourse2Piece350BigSnowman
 * WHAT IT DOES: Puts a balloon worth five points and a big chocobo of snow on piece 350 of the course. With the clock
 *       there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the balloon's place to the routine that makes a balloon,
 *      with kind 2, which is worth five points; then the figure's place to the routine that makes a big figure of snow,
 *      with kind 2 for a chocobo. Those routines leave everything out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece350BigSnowman(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_350_balloon);
        PlaceSlopeBigSnowman(piece, &saucer_piece_350_big_snowman);
    }
}

/*
 * @routine snobo2 800B6EC8 PlaceCourse2Piece355Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 355 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece355Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_355_balloon);
    }
}

/*
 * @routine snobo2 800B6EF8 PlaceCourse2Piece356SignMoogle
 * WHAT IT DOES: Puts a hopping moogle with an arrow to the left on piece 356 of the course. With the clock there is
 *       nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a moogle with an
 *      arrow, with kind 0 for an arrow to the left. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece356SignMoogle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSignMoogle(piece, &saucer_piece_356_sign_moogle);
    }
}

/*
 * @routine snobo2 800B6F28 PlaceCourse2Piece360Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 360 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece360Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_360_balloon);
    }
}

/*
 * @routine snobo2 800B6F58 PlaceCourse2Piece361SignMoogle
 * WHAT IT DOES: Puts a hopping moogle with an arrow to the right on piece 361 of the course. With the clock there is
 *       nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a moogle with an
 *      arrow, with kind 1 for an arrow to the right. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece361SignMoogle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSignMoogle(piece, &saucer_piece_361_sign_moogle);
    }
}

/*
 * @routine snobo2 800B6F88 PlaceCourse2Piece364BigSnowman
 * WHAT IT DOES: Puts a big chocobo of snow on piece 364 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a big figure of snow,
 *      with kind 2 for a chocobo. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece364BigSnowman(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBigSnowman(piece, &saucer_piece_364_big_snowman);
    }
}

/*
 * @routine snobo2 800B6FB8 PlaceCourse2Piece366SignMoogle
 * WHAT IT DOES: Puts a hopping moogle with an arrow to the left on piece 366 of the course. With the clock there is
 *       nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a moogle with an
 *      arrow, with kind 0 for an arrow to the left. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece366SignMoogle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSignMoogle(piece, &saucer_piece_366_sign_moogle);
    }
}

/*
 * @routine snobo2 800B6FE8 PlaceCourse2Piece371Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 371 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece371Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_371_balloon);
    }
}

/*
 * @routine snobo2 800B7018 PlaceCourse2Piece373SignMoogle
 * WHAT IT DOES: Puts a hopping moogle with an arrow to the left on piece 373 of the course. With the clock there is
 *       nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a moogle with an
 *      arrow, with kind 0 for an arrow to the left. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece373SignMoogle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSignMoogle(piece, &saucer_piece_373_sign_moogle);
    }
}

/*
 * @routine snobo2 800B7048 PlaceCourse2Piece378BigSnowman
 * WHAT IT DOES: Puts a big chocobo of snow on piece 378 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a big figure of snow,
 *      with kind 2 for a chocobo. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece378BigSnowman(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBigSnowman(piece, &saucer_piece_378_big_snowman);
    }
}

/*
 * @routine snobo2 800B7078 PlaceCourse2Piece380SignMoogle
 * WHAT IT DOES: Puts a hopping moogle with an arrow to the right on piece 380 of the course. With the clock there is
 *       nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a moogle with an
 *      arrow, with kind 1 for an arrow to the right. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece380SignMoogle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSignMoogle(piece, &saucer_piece_380_sign_moogle);
    }
}

/*
 * @routine snobo2 800B70A8 PlaceCourse2Piece384Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 384 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece384Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_384_balloon);
    }
}

/*
 * @routine snobo2 800B70D8 PlaceCourse2Piece385SignMoogle
 * WHAT IT DOES: Puts a hopping moogle with an arrow to the left on piece 385 of the course. With the clock there is
 *       nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a moogle with an
 *      arrow, with kind 0 for an arrow to the left. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece385SignMoogle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSignMoogle(piece, &saucer_piece_385_sign_moogle);
    }
}

/*
 * @routine snobo2 800B7108 PlaceCourse2Piece390Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 390 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece390Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_390_balloon);
    }
}

/*
 * @routine snobo2 800B7138 PlaceCourse2Piece393Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 393 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece393Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_393_balloon);
    }
}

/*
 * @routine snobo2 800B7168 PlaceCourse2Piece396Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 396 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece396Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_396_balloon);
    }
}

/*
 * @routine snobo2 800B7198 PlaceCourse2Piece402Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 402 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece402Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_402_balloon);
    }
}

/*
 * @routine snobo2 800B71C8 PlaceCourse2Piece407SignMoogle
 * WHAT IT DOES: Puts a hopping moogle with an arrow to the left on piece 407 of the course. With the clock there is
 *       nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a moogle with an
 *      arrow, with kind 0 for an arrow to the left. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece407SignMoogle(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSignMoogle(piece, &saucer_piece_407_sign_moogle);
    }
}

/*
 * @routine snobo2 800B71F8 PlaceCourse2Piece410Snowman
 * WHAT IT DOES: Puts a chocobo of snow on piece 410 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a figure of snow,
 *      with kind 2 for a chocobo. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece410Snowman(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeSnowman(piece, &saucer_piece_410_snowman);
    }
}

/*
 * @routine snobo2 800B7228 PlaceCourse2Piece416BigSnowmen
 * WHAT IT DOES: Puts two big chocobos of snow on piece 416 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands the two places of a table to the routine that makes a big
 *      figure of snow, with kind 2 for a chocobo. That routine leaves both out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece416BigSnowmen(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBigSnowman(piece, &saucer_piece_416_big_snowmen[0]);
        PlaceSlopeBigSnowman(piece, &saucer_piece_416_big_snowmen[1]);
    }
}

/*
 * @routine snobo2 800B727C PlaceCourse2Piece418Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 418 of the course. With the clock there is nothing.
 * HOW: Only when the piece is drawn for the first time: hands its place to the routine that makes a balloon, with kind
 *      0, which is worth one point. That routine leaves it out against the clock.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Piece418Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBalloon(piece, &saucer_piece_418_balloon);
    }
}

/*
 * @routine snobo2 800B72AC PlaceCourse2Goal
 * WHAT IT DOES: Puts the banner of the goal on piece 420, the end of the second course.
 * HOW: Only when the piece is drawn for the first time: hands the place and the models 239 and 247 to the routine that
 *      makes a banner. It asks nothing about the clock, so the goal is there in every race.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: its things are there.
 */
void PlaceCourse2Goal(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        PlaceSlopeBanner(piece, &saucer_piece_420_banner);
    }
}
