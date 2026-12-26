/* The snowmen on the slope, small and big: what each does in a frame. */
#include "ff7.h"
#include "snobo.h"
#include "story_pieces.h"
#include "actor_routines.h"

/*
 * @routine snobo 800ABA64 UpdateStorySnowman
 * WHAT IT DOES: Waits until the rider hits the snowman. A fast rider throws it up the slope, a slow one lets it go.
 * HOW: The piece it stood on is kept, so that a balloon near it goes up.
 * Entry: the actor. Exit: its next routine, once it was hit.
 */
inline void UpdateStorySnowman(StoryActor *actor)
{
    if (actor->hitFlags != 0) {
        story_hit_piece = actor->piece;
        if (actor->hitFlags & 2) {
            actor->velocity.x = actor->hitVelocityX;
            actor->velocity.y = -0x28000;
            actor->velocity.z = actor->hitVelocityZ;
            PlaySnowboardSound(3, 240, 0);
            actor->look.radius = 0;
            actor->look.move = ThrowStorySnowman;
        } else {
            actor->look.move = FadeStorySnowman;
        }
    }
}

/*
 * @routine snobo 800ABAFC ThrowStorySnowman
 * WHAT IT DOES: Lets a snowman fly that was hit, until it is below the ground.
 * HOW: It counts as standing on the rider's piece, so that it is not taken out. It turns over, and flickers on its
 *      way down.
 * Entry: the actor. Exit: the actor is free at the end.
 */
void ThrowStorySnowman(StoryActor *actor)
{
    if (actor->look.place.y > actor->look.floor) {
        actor->isUsed = 0;
    } else {
        actor->piece = piece_in_course;
        actor->look.place.x += actor->velocity.x;
        actor->look.place.y += actor->velocity.y;
        actor->look.place.z += actor->velocity.z;
        actor->velocity.y += 0x1000;
        actor->look.turn.vx -= 32;
        actor->look.turn.pad = 0;
        if (actor->velocity.y > 0) {
            actor->fadeFrames++;
        }
    }
}

/*
 * @routine snobo 800ABB94 FadeStorySnowman
 * WHAT IT DOES: Lets a snowman stand for 61 more frames, flicker for 31 and go.
 * HOW: The time goes up to above 60, then the flicker count, which hides it in every other frame, up to above 30.
 * Entry: the actor. Exit: the actor is free at the end.
 */
void FadeStorySnowman(StoryActor *actor)
{
    if (actor->timer++ > 60 && actor->fadeFrames++ > 30) {
        actor->isUsed = 0;
    }
}

/*
 * @routine snobo 800ABBE0 HopStorySnowman
 * WHAT IT DOES: Lets a snowman hop now and then until the rider hits it.
 * HOW: The wait between two hops is 32 to 63 frames.
 * Entry: the actor. Exit: its place, or its next routine.
 */
void HopStorySnowman(StoryActor *actor)
{
    if (actor->hitFlags != 0) {
        UpdateStorySnowman(actor);
    } else {
        if (actor->timer-- < 0) {
            actor->velocity.y = -0x8000;
            actor->timer = (rand() & 31) + 32;
        }
        actor->look.place.y += actor->velocity.y;
        actor->velocity.y += 0x1000;
        if (actor->look.place.y > actor->look.floor) {
            actor->look.place.y = actor->look.floor;
            actor->velocity.y = 0;
        }
    }
}

/*
 * @routine snobo 800ABCE4 UpdateStoryBigSnowman
 * WHAT IT DOES: Waits until the rider hits the big snowman. After a hard hit it wobbles, after a soft one it goes.
 * HOW: The third kind sways all the time.
 * Entry: the actor. Exit: its next routine, once it was hit.
 */
void UpdateStoryBigSnowman(StoryActor *actor)
{
    if (actor->hitFlags != 0) {
        if (actor->hitFlags & 2) {
            actor->look.radius = 0;
            PlaySnowboardSound(3, 240, 0);
            actor->look.move = WobbleStoryBigSnowman;
        } else {
            actor->look.move = FadeStoryBigSnowman;
        }
    }
    if (actor->look.model - 234 == 2) {
        SwayStoryBigSnowman(actor);
    }
}

/*
 * @routine snobo 800ABD74 WobbleStoryBigSnowman
 * WHAT IT DOES: Lets a big snowman wobble for 121 frames, flicker for 31 and go.
 * HOW: Its lean is a sine of a sine.
 * Entry: the actor. Exit: the actor is free at the end.
 */
void WobbleStoryBigSnowman(StoryActor *actor)
{
    actor->look.turn.vx = -rsin(rsin(actor->timer * 32) >> 4) >> 3;
    actor->look.turn.pad = 0;
    if (actor->timer++ > 120 && actor->fadeFrames++ > 30) {
        actor->isUsed = 0;
    }
}

/*
 * @routine snobo 800ABDFC FadeStoryBigSnowman
 * WHAT IT DOES: Lets a big snowman stand for 61 more frames, flicker for 31 and go.
 * HOW: The time goes up to above 60, then the flicker count, which hides it in every other frame, up to above 30. The
 *      third kind, model 236, sways on all the while.
 * Entry: the actor. Exit: the actor is free at the end.
 */
void FadeStoryBigSnowman(StoryActor *actor)
{
    if (actor->timer++ > 60 && actor->fadeFrames++ > 30) {
        actor->isUsed = 0;
    }
    if (actor->look.model - 234 == 2) {
        SwayStoryBigSnowman(actor);
    }
}

/*
 * @routine snobo 800ABE74 SwayStoryBigSnowman
 * WHAT IT DOES: Lets a big snowman sway from side to side.
 * HOW: Its lean is a sine of a sine. It goes to about 17 degrees on either side and comes round every 128 frames.
 * Entry: the actor. Exit: its lean.
 */
void SwayStoryBigSnowman(StoryActor *actor)
{
    actor->look.turn.vz = rsin(rsin(actor->counter++ * 32) >> 4) >> 3;
    actor->look.turn.pad = 0;
}
