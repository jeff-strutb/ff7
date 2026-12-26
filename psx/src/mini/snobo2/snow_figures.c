/* The figures of snow in the snowboard game of the Gold Saucer: putting them on the course, and the big ones. */
#include "ff7.h"
#include "slope_actors.h"

/*
 * @routine snobo2 800ADBD8 PlaceSlopeSnowman
 * WHAT IT DOES: Puts a snowman on a piece of the course. With the clock there is none.
 * HOW: The kind picks the model: a snowman, a moogle or a chocobo.
 * Entry: the piece, the place with the kind. Exit: one more actor.
 */
void PlaceSlopeSnowman(s16 piece, KindPlace *place)
{
    if (saucer_is_race_against_clock == 0) {
        SetStartPlace(piece, &saucer_snowman_template, &place->at);
        saucer_snowman_template.floor = saucer_snowman_template.place.y;
        saucer_snowman_template.model = place->kind + 178;
        AddActor(piece, &saucer_snowman_template, 1);
    }
}

/*
 * @routine snobo2 800ADE94 PlaceSlopeBigSnowman
 * WHAT IT DOES: Puts a big snowman on a piece of the course. With the clock there is none.
 * HOW: The kind picks the model as with the small ones. The routine keeps it, because the chocobo sways.
 * Entry: the piece, the place with the kind. Exit: one more actor.
 */
void PlaceSlopeBigSnowman(s16 piece, KindPlace *place)
{
    if (saucer_is_race_against_clock == 0) {
        saucer_big_snowman_template.values[0] = place->kind;
        saucer_big_snowman_template.model = place->kind + 178;
        SetStartPlace(piece, &saucer_big_snowman_template, &place->at);
        AddActor(piece, &saucer_big_snowman_template, 1);
    }
}

/*
 * @routine snobo2 800AE024 UpdateSlopeBigSnowman
 * WHAT IT DOES: Waits until the rider hits the big snowman. A hard hit makes it wobble, a soft one lets it go.
 * HOW: The chocobo sways all the time.
 * Entry: the actor. Exit: its next routine, once it was hit.
 */
void UpdateSlopeBigSnowman(StoryActor *actor)
{
    if (actor->hitFlags != 0) {
        if (actor->hitFlags & 2) {
            actor->look.radius = 0;
            PlaySnowboardSound(3, 240, 0);
            actor->look.move = WobbleSlopeBigSnowman;
        } else {
            actor->look.move = FadeStorySnowman;
        }
    }
    if (actor->look.values[0] == 2) {
        SwaySlopeBigSnowman(actor);
    }
}
