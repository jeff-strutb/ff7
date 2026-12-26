/* The ice that hangs over the third course in the snowboard game of the Gold Saucer, and falls when the rider comes. */
#include "ff7.h"
#include "slope_actors.h"

/*
 * @routine snobo2 800B2FF4 PlaceHangingIce
 * WHAT IT DOES: Hangs ice over a piece of the course, an icicle or a boulder. With the clock there is none.
 * HOW: A piece of ice that never falls has no routine.
 * Entry: the piece, the place with the height. Exit: one more actor.
 */
void PlaceHangingIce(s16 piece, HangingIcePlace *place)
{
    if (saucer_is_race_against_clock == 0) {
        saucer_hanging_ice_template.move = place->neverFalls ? NULL : WaitHangingIce;
        SetStartPlace(piece, &saucer_hanging_ice_template, &place->at);
        saucer_hanging_ice_template.values[0] = place->isBig;
        saucer_hanging_ice_template.model = place->isBig ? 241 : 246;
        saucer_hanging_ice_template.floor = saucer_hanging_ice_template.place.y;
        saucer_hanging_ice_template.place.y -= place->height << 12;
        AddActor(piece, &saucer_hanging_ice_template, 1);
    }
}

/*
 * @routine snobo2 800B31D8 WaitHangingIce
 * WHAT IT DOES: Lets the ice hang until the rider is near, and then fall.
 * HOW: It is not drawn while he is more than two pieces away. It falls when he is nearer than his speed and 1024 pixels.
 *      From then on he can hit it.
 * Entry: the actor. Exit: its next routine, once it falls.
 */
void WaitHangingIce(StoryActor *actor)
{
    s32 x;
    s32 z;

    actor->fadeFrames = -(actor->piece - saucer_piece_in_course > 2);
    x = saucer_rider.place.vx - actor->look.place.x >> 12;
    z = saucer_rider.place.vz - actor->look.place.z >> 12;
    if (SquareRoot0(x * x + z * z) < saucer_rider.speed + 0x400) {
        actor->look.move = DropHangingIce;
        if (actor->look.values[0] != 0) {
            actor->look.radius = 384;
        } else {
            actor->look.radius = 64;
        }
        actor->look.height = 256;
        actor->look.lowHeight = 256;
    }
}

/*
 * @routine snobo2 800B32B0 DropHangingIce
 * WHAT IT DOES: Lets the ice fall to the ground. Its sound comes 32 pixels above it.
 * HOW: When it hits the rider hard, it cannot be hit again.
 * Entry: the actor. Exit: its place, its next routine on the ground.
 */
void DropHangingIce(StoryActor *actor)
{
    actor->velocity.y += 0x1000;
    actor->look.place.y += actor->velocity.y;
    if (actor->look.place.y > actor->look.floor) {
        actor->look.move = FadeFallenIce;
        actor->timer = 60;
    }
    if (actor->counter == 0 && actor->look.place.y > actor->look.floor - 0x20000) {
        PlaySnowboardSound(3, 427, 0);
        actor->counter = 1;
    }
    if (actor->hitFlags & 2) {
        PlaySnowboardSound(2, 240, 0);
        actor->hitFlags = 0;
        actor->look.radius = 0;
    }
}
