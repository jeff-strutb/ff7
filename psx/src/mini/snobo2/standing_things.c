/* What stands still on the slope in the snowboard game of the Gold Saucer: trees, banners, rocks and cacti. */
#include "ff7.h"
#include "slope_actors.h"

/*
 * @routine snobo2 800B23B0 PlaceCourse1Tree
 * WHAT IT DOES: Puts a tree on a piece of the first course. With the clock there is none.
 * HOW: The kind is added to the first of the two models, 174.
 * Entry: the piece, the place with the kind, which picks one of two models. Exit: one more actor.
 */
void PlaceCourse1Tree(s16 piece, KindPlace *place)
{
    if (saucer_is_race_against_clock == 0) {
        saucer_course_1_tree_template.model = place->kind + 174;
        SetStartPlace(piece, &saucer_course_1_tree_template, &place->at);
        AddActor(piece, &saucer_course_1_tree_template, 1);
    }
}

/*
 * @routine snobo2 800B25A0 FellCourse1Tree
 * WHAT IT DOES: Lets a tree of the first course fall, faster and faster, and then go.
 * HOW: It leans over by a quarter of the sine of an angle that grows by a half each frame, until it has gone past
 *      0x480, a little more than a quarter of a round. Then the routine that lets things stand, flicker and go takes
 *      over.
 * Entry: the actor. Exit: its lean, its next routine when it lies.
 */
void FellCourse1Tree(StoryActor *actor)
{
    actor->look.turn.vx -= rsin(actor->counter++ >> 1) >> 2;
    actor->look.turn.pad = 0;
    if (actor->look.turn.vx < -0x480) {
        actor->look.move = FadeStorySnowman;
    }
}

/*
 * @routine snobo2 800B2610 PlaceCourse2Tree
 * WHAT IT DOES: Puts a tree on a piece of the second course. With the clock there is none.
 * HOW: The kind is added to the first of the two models, 174.
 * Entry: the piece, the place with the kind, which picks one of two models. Exit: one more actor.
 */
void PlaceCourse2Tree(s16 piece, KindPlace *place)
{
    if (saucer_is_race_against_clock == 0) {
        saucer_course_2_tree_template.model = place->kind + 174;
        SetStartPlace(piece, &saucer_course_2_tree_template, &place->at);
        AddActor(piece, &saucer_course_2_tree_template, 1);
    }
}

/*
 * @routine snobo2 800B2800 FellCourse2Tree
 * WHAT IT DOES: Lets a tree of the second course fall, faster and faster, and then go. It falls to the other side.
 * HOW: It leans over by a quarter of the sine of an angle that grows by a half each frame, until it has gone past
 *      0x480, a little more than a quarter of a round. Then the routine that lets things stand, flicker and go takes
 *      over.
 * Entry: the actor. Exit: its lean, its next routine when it lies.
 */
void FellCourse2Tree(StoryActor *actor)
{
    actor->look.turn.vx += rsin(actor->counter++ >> 1) >> 2;
    actor->look.turn.pad = 0;
    if (actor->look.turn.vx > 0x480) {
        actor->look.move = FadeStorySnowman;
    }
}

/*
 * @routine snobo2 800B2870 PlaceSlopeBanner
 * WHAT IT DOES: Puts a banner across a piece of the course.
 * HOW: Its two models, the cloth and what holds it, come from the place. It stands there in a race against the clock
 *      too.
 * Entry: the piece, the place with the two models. Exit: one more actor.
 */
void PlaceSlopeBanner(s16 piece, BannerPlace *place)
{
    saucer_banner_template.model = place->model;
    saucer_banner_template.secondModel = place->secondModel;
    SetStartPlace(piece, &saucer_banner_template, &place->at);
    AddActor(piece, &saucer_banner_template, 1);
}

/*
 * @routine snobo2 800B29EC PlaceRockSpire
 * WHAT IT DOES: Puts a pointed rock on a piece of the course. With the clock there is none.
 * HOW: All of them look the same; only the place and the way it stands are filled in.
 * Entry: the piece, the place. Exit: one more actor.
 */
void PlaceRockSpire(s16 piece, SlopePlace *place)
{
    if (saucer_is_race_against_clock == 0) {
        SetStartPlace(piece, &saucer_rock_spire_template, place);
        AddActor(piece, &saucer_rock_spire_template, 1);
    }
}

/*
 * @routine snobo2 800B2B60 PlaceIceRock
 * WHAT IT DOES: Puts a rock of ice on a piece of the course, a small one or a big one. With the clock there is none.
 * HOW: A big one has model 242 and is hit within 256 pixels, a small one model 243 and 192 pixels.
 * Entry: the piece, the place; a kind other than 0 is a big one. Exit: one more actor.
 */
void PlaceIceRock(s16 piece, KindPlace *place)
{
    if (saucer_is_race_against_clock == 0) {
        if (place->kind != 0) {
            saucer_ice_rock_template.model = 242;
            saucer_ice_rock_template.radius = 256;
        } else {
            saucer_ice_rock_template.model = 243;
            saucer_ice_rock_template.radius = 192;
        }
        SetStartPlace(piece, &saucer_ice_rock_template, &place->at);
        AddActor(piece, &saucer_ice_rock_template, 1);
    }
}

/*
 * @routine snobo2 800B2D70 PlaceSlopeCactus
 * WHAT IT DOES: Puts a cactus on a piece of the course. With the clock there is none.
 * HOW: All of them look the same; only the place and the way it stands are filled in.
 * Entry: the piece, the place. Exit: one more actor.
 */
void PlaceSlopeCactus(s16 piece, SlopePlace *place)
{
    if (saucer_is_race_against_clock == 0) {
        SetStartPlace(piece, &saucer_cactus_template, place);
        AddActor(piece, &saucer_cactus_template, 1);
    }
}

/*
 * @routine snobo2 800B2EE4 UpdateSlopeCactus
 * WHAT IT DOES: Waits until the rider hits the cactus. A hard hit fells it, a soft one lets it go.
 * HOW: The way the course goes there picks the side it falls to.
 * Entry: the actor. Exit: its next routine, once it was hit.
 */
void UpdateSlopeCactus(StoryActor *actor)
{
    if (actor->hitFlags != 0) {
        if (actor->hitFlags & 2) {
            actor->look.radius = 0;
            PlaySnowboardSound(2, 268, 0);
            actor->look.move = saucer_path_angle & 0x800 ? FellCactusBack : FellCactusOn;
        } else {
            actor->look.move = FadeStorySnowman;
        }
    }
}

/*
 * @routine snobo2 800B2F74 FellCactusBack
 * WHAT IT DOES: Lets a cactus fall to the one side, faster and faster, and then go.
 * HOW: What it leans over by grows by 8 with each frame, until it has gone past 0x500, more than a quarter of a
 *      round. The count is set back for what follows. Then the routine that lets things stand, flicker and go takes
 *      over.
 * Entry: the actor. Exit: its lean, its next routine when it lies.
 */
void FellCactusBack(StoryActor *actor)
{
    actor->timer += 8;
    actor->look.turn.vx -= actor->timer;
    actor->look.turn.pad = 0;
    if (actor->look.turn.vx < -0x500) {
        actor->timer = 0;
        actor->look.move = FadeStorySnowman;
    }
}

/*
 * @routine snobo2 800B2FB4 FellCactusOn
 * WHAT IT DOES: Lets a cactus fall to the other side, faster and faster, and then go.
 * HOW: What it leans over by grows by 8 with each frame, until it has gone past 0x500, more than a quarter of a
 *      round. The count is set back for what follows. Then the routine that lets things stand, flicker and go takes
 *      over.
 * Entry: the actor. Exit: its lean, its next routine when it lies.
 */
void FellCactusOn(StoryActor *actor)
{
    actor->timer += 8;
    actor->look.turn.vx = actor->timer + actor->look.turn.vx;
    actor->look.turn.pad = 0;
    if (actor->look.turn.vx > 0x500) {
        actor->timer = 0;
        actor->look.move = FadeStorySnowman;
    }
}
