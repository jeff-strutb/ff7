/* The dark cubes over the second course in the snowboard game of the Gold Saucer. */
#include "ff7.h"
#include "slope_actors.h"

/* the values of a cube: the middle of its way, and how fast it turns */
enum { CUBE_X, CUBE_Z, CUBE_Y, CUBE_SPIN };

s32 CheckSlopeCubeHit(StoryActor *actor);

/*
 * @routine snobo2 800B33F8 PlaceCirclingCube
 * WHAT IT DOES: Puts a cube that flies in a circle on a piece of the course. With the clock there is none.
 * HOW: The middle of the circle is 96 pixels above the place. The kind is the angle the cube begins at.
 * Entry: the piece, the place. Exit: one more actor.
 */
void PlaceCirclingCube(s16 piece, KindPlace *place)
{
    StoryActor *actor;

    if (saucer_is_race_against_clock == 0) {
        SetStartPlace(piece, &saucer_circling_cube_template, &place->at);
        actor = AddActor(piece, &saucer_circling_cube_template, 1);
        actor->extraCount = place->kind;
        actor->look.values[CUBE_X] = actor->look.place.x;
        actor->look.values[CUBE_Z] = actor->look.place.z;
        actor->look.values[CUBE_Y] = actor->look.place.y - 0x60000;
    }
}

/*
 * @routine snobo2 800B3598 MoveCirclingCube
 * WHAT IT DOES: Lets a cube fly in a circle of 448 pixels. It goes up and down by 64 pixels twice in each round.
 * HOW: Its place is the sine and cosine of an angle that grows by 32 a frame, so a round takes 128 frames; the height
 *      is the sine of one that grows by 64. Both begin at the angle the cube was given. It also turns by 32 a frame.
 *      A hit is looked for first.
 * Entry: the actor. Exit: its place and turn.
 */
void MoveCirclingCube(StoryActor *actor)
{
    s32 angle;

    if (CheckSlopeCubeHit(actor) == 0) {
        angle = actor->counter * 32 + actor->extraCount;
        actor->look.place.x = actor->look.values[CUBE_X] + rsin(angle) * 448;
        actor->look.place.z = actor->look.values[CUBE_Z] + rcos(angle) * 448;
        actor->look.place.y = 0;
        actor->look.turn.vy += 32;
        actor->look.turn.pad = 0;
        angle = actor->counter * 64 + actor->extraCount;
        actor->look.place.y = actor->look.values[CUBE_Y] + rsin(angle) * 64;
        actor->counter++;
    }
}

/*
 * @routine snobo2 800B3664 CheckSlopeCubeHit
 * WHAT IT DOES: Looks whether the rider has hit a cube. A hard hit lets it fly up, after a soft one it goes on moving
 *      for 61 frames, flickers and goes.
 * HOW: A hard hit is one at a speed above 256: the cube takes the rider's movement, cannot be hit again and gets a
 *      sound and the routine that lets it fly up. After a soft one a count begins, and while it runs no other hit is
 *      looked at.
 * Entry: the actor. Exit: 1 when the cube shall not be moved any more.
 */
inline s32 CheckSlopeCubeHit(StoryActor *actor)
{
    if (actor->timer != 0) {
        if (actor->timer++ > 60 && actor->fadeFrames++ > 30) {
            actor->isUsed = 0;
            return 1;
        }
    } else if (actor->hitFlags != 0) {
        if (actor->hitFlags & 2) {
            actor->timer = 0;
            actor->look.radius = 0;
            actor->velocity.x = actor->hitVelocityX;
            actor->velocity.z = actor->hitVelocityZ;
            actor->look.move = RaiseSlopeCube;
            PlaySnowboardSound(2, 268, 0);
            return 1;
        }
        actor->timer = 1;
    }
    return 0;
}

/*
 * @routine snobo2 800B3738 RaiseSlopeCube
 * WHAT IT DOES: Lets a cube that was hit fly up, with the rider's movement and turning faster and faster, and go.
 * HOW: It rises faster by three quarters of a pixel a frame, and its turn for each frame grows by 4 in the direction
 *      it has. After 61 frames it flickers for 31.
 * Entry: the actor. Exit: the actor is free at the end.
 */
void RaiseSlopeCube(StoryActor *actor)
{
    FadeActor(actor);
    actor->look.place.x += actor->velocity.x;
    actor->look.place.z += actor->velocity.z;
    actor->velocity.y -= 0xC00;
    actor->look.place.y = actor->velocity.y + actor->look.place.y;
    actor->look.turn.vy += actor->look.values[CUBE_SPIN];
    actor->look.turn.pad = 0;
    actor->look.values[CUBE_SPIN] += actor->look.values[CUBE_SPIN] < 0 ? -4 : 4;
}

/*
 * @routine snobo2 800B37E8 PlaceFloatingCube
 * WHAT IT DOES: Puts a cube that floats up and down on a piece of the course. With the clock there is none.
 * HOW: The middle of its way is the given height above the place. It is not looked at whether an actor was free.
 * Entry: the piece, the place with its height, its turning and the angle it begins at. Exit: one more actor.
 */
void PlaceFloatingCube(s16 piece, FloatingCubePlace *place)
{
    StoryActor *actor;

    if (saucer_is_race_against_clock == 0) {
        SetStartPlace(piece, &saucer_floating_cube_template, &place->at);
        actor = AddActor(piece, &saucer_floating_cube_template, 1);
        actor->extraCount = place->startAngle;
        actor->look.values[CUBE_SPIN] = place->spin;
        actor->look.values[CUBE_Y] = actor->look.place.y - (place->height << 12);
    }
}

/*
 * @routine snobo2 800B398C MoveFloatingCube
 * WHAT IT DOES: Lets a cube float up and down by 32 pixels, turning.
 * HOW: The height is the sine of an angle that grows by 32 a frame, so up and down takes 128 frames. The turn for
 *      each frame is the one the cube was given. A hit is looked for first.
 * Entry: the actor. Exit: its place and turn.
 */
void MoveFloatingCube(StoryActor *actor)
{
    s32 angle;

    if (CheckSlopeCubeHit(actor) == 0) {
        angle = actor->counter++ * 32 + actor->extraCount;
        actor->look.place.y = actor->look.values[CUBE_Y] + rsin(angle) * 32;
        actor->look.turn.vy += actor->look.values[CUBE_SPIN];
        actor->look.turn.pad = 0;
    }
}
