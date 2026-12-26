/* The moogles that show the way with an arrow in the snowboard game of the Gold Saucer. */
#include "ff7.h"
#include "slope_actors.h"

/*
 * @routine snobo2 800B19D4 PlaceSignMoogle
 * WHAT IT DOES: Puts a moogle with an arrow on a piece of the course. With the clock there is none.
 * HOW: The kind is added to the first model with an arrow, 230. The height it begins at is kept as the ground it hops
 *      from.
 * Entry: the piece, the place; the kind says to which side the arrow points. Exit: one more actor.
 */
void PlaceSignMoogle(s16 piece, KindPlace *place)
{
    if (saucer_is_race_against_clock == 0) {
        saucer_sign_moogle_template.model = place->kind + 230;
        SetStartPlace(piece, &saucer_sign_moogle_template, &place->at);
        saucer_sign_moogle_template.floor = saucer_sign_moogle_template.place.y;
        AddActor(piece, &saucer_sign_moogle_template, 1);
    }
}

/*
 * @routine snobo2 800B1B60 UpdateSignMoogle
 * WHAT IT DOES: Lets the moogle with the arrow stand for 17 frames, and then hop. A hard hit throws it up, a soft one lets
 *      it go.
 * HOW: The hop begins with 16 pixels a frame upwards. The time it has stood counts on after a soft hit. When a soft
 *      hit comes in the frame the hop begins, the hop goes first.
 * Entry: the actor. Exit: its next routine, when it hops or was hit.
 */
void UpdateSignMoogle(StoryActor *actor)
{
    if (actor->hitFlags != 0) {
        if (actor->hitFlags & 2) {
            KnockSignMoogle(actor);
            return;
        }
        actor->look.move = FadeStorySnowman;
    }
    if (actor->timer++ > 15) {
        actor->velocity.y = -0x10000;
        actor->look.move = HopSignMoogle;
    }
}

/*
 * @routine snobo2 800B1BEC HopSignMoogle
 * WHAT IT DOES: Moves the moogle with the arrow through its hop, until it is on the ground again.
 * HOW: It falls faster by a pixel a frame. In the air it has another second model. On the ground its height is set
 *      right and its time of standing begins anew. A hard hit throws it up here too.
 * Entry: the actor. Exit: its place, its next routine on the ground.
 */
void HopSignMoogle(StoryActor *actor)
{
    if (actor->hitFlags & 2) {
        KnockSignMoogle(actor);
    } else {
        actor->velocity.y += 0x1000;
        actor->look.place.y = actor->velocity.y + actor->look.place.y;
        if (actor->look.place.y > actor->look.floor) {
            actor->timer = 0;
            actor->look.place.y = actor->look.floor;
            actor->look.secondModel = 229;
            actor->look.move = UpdateSignMoogle;
        } else {
            actor->look.secondModel = 208;
        }
    }
}

/*
 * @routine snobo2 800B1C7C KnockSignMoogle
 * WHAT IT DOES: Throws the moogle with the arrow up with the rider's movement. It stays when he has passed.
 * HOW: Sideways and forwards it takes the movement the rider had at the hit, upwards 32 pixels a frame. It cannot be
 *      hit again, and a sound is played.
 * Entry: the actor. Exit: its movement and its next routine.
 */
void KnockSignMoogle(StoryActor *actor)
{
    actor->isUsed = 2;
    actor->timer = 0;
    actor->look.radius = 0;
    actor->velocity.x = actor->hitVelocityX;
    actor->velocity.y = -0x20000;
    actor->velocity.z = actor->hitVelocityZ;
    actor->look.move = ThrowSignMoogle;
    PlaySnowboardSound(3, 309, 0);
}

/*
 * @routine snobo2 800B1CD8 ThrowSignMoogle
 * WHAT IT DOES: Lets the moogle with the arrow fly off, turning over. After 61 frames it flickers for 31 and goes.
 * HOW: It keeps the movement it got and falls faster by a pixel a frame. One turn over takes 32 frames.
 * Entry: the actor. Exit: the actor is free at the end.
 */
void ThrowSignMoogle(StoryActor *actor)
{
    if (actor->timer++ > 60 && actor->fadeFrames++ > 30) {
        actor->isUsed = 0;
    } else {
        actor->look.place.x += actor->velocity.x;
        actor->velocity.y += 0x1000;
        actor->look.place.y = actor->velocity.y + actor->look.place.y;
        actor->look.place.z += actor->velocity.z;
        actor->look.turn.vx += 128;
        actor->look.turn.pad = 0;
    }
}
