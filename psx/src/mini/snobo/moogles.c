/* The moogles on the slope: those that run to and fro, those that cross the way, and what a hit does to them. */
#include "ff7.h"
#include "snobo.h"
#include "story_pieces.h"
#include "actor_routines.h"
#include "actor_starts.h"

/* The model of a moogle's legs for a step of its walk. */
extern __inline__ s16 GetStoryMoogleLegs(s32 step)
{
    return story_moogle_steps[step % 6];
}

/* Throws a moogle after a hard hit, lets it go after a soft one. */
extern __inline__ void CheckStoryMoogleHit(StoryActor *actor)
{
    if (actor->hitFlags != 0) {
        if (actor->hitFlags & 2) {
            actor->look.radius = 0;
            actor->look.move = ThrowStoryMoogle;
        } else {
            actor->look.move = FadeStoryMoogle;
        }
    }
}

/*
 * @routine snobo 800ACB04 PatrolStoryMoogle
 * WHAT IT DOES: Lets a moogle run to one of its two ends. There it turns round.
 * HOW: Looks for a hit first. The legs are the second model, one of six steps of a walk that change in every second
 *      frame. Within 8 pixels of the end's x the movement is turned round, and 16 frames of turning begin.
 * Entry: the actor. Exit: its place, and its next routine.
 */
void PatrolStoryMoogle(StoryActor *actor)
{
    CheckStoryMoogleHit(actor);
    actor->look.place.x += actor->velocity.x;
    actor->look.place.z += actor->velocity.z;
    actor->look.secondModel = GetStoryMoogleLegs(actor->look.values[3]++ >> 1);
    if (abs(actor->look.values[actor->goal] - actor->look.place.x) < 0x8000) {
        actor->goal ^= 1;
        actor->velocity.x = -actor->velocity.x;
        actor->velocity.z = -actor->velocity.z;
        actor->look.values[2] = 16;
        actor->look.move = TurnStoryPatrol;
    }
}

/*
 * @routine snobo 800ACC24 TurnStoryPatrol
 * WHAT IT DOES: Turns a moogle round in 16 frames, then it runs to the other end.
 * HOW: Each frame turns it by 128, which makes half a turn in all; the end it goes to next says to which side. The
 *      legs walk on, and a hit counts here too.
 * Entry: the actor. Exit: its turn, and its next routine.
 */
void TurnStoryPatrol(StoryActor *actor)
{
    CheckStoryMoogleHit(actor);
    actor->look.turn.vy += actor->goal ? -128 : 128;
    actor->look.turn.pad = 0;
    actor->look.secondModel = GetStoryMoogleLegs(actor->look.values[3]++ >> 1);
    actor->look.values[2]--;
    if (actor->look.values[2] == 0) {
        actor->look.move = PatrolStoryMoogle;
    }
}

/*
 * @routine snobo 800ACCFC ThrowStoryMoogle
 * WHAT IT DOES: Lets a moogle fly that was hit, until it is below the ground.
 * HOW: The first frame gives it the rider's movement and other models, and keeps its piece, so that a balloon near it
 *      goes up. It spins, and counts as standing on the rider's piece.
 * Entry: the actor. Exit: the actor is free at the end.
 */
void ThrowStoryMoogle(StoryActor *actor)
{
    if (actor->hitFlags & 2) {
        actor->hitFlags = 0;
        actor->velocity.x = actor->hitVelocityX;
        actor->velocity.y = -0x20000;
        actor->velocity.z = actor->hitVelocityZ;
        PlaySnowboardSound(3, 309, 0);
        actor->look.model = 261;
        actor->look.secondModel = 267;
        story_hit_piece = actor->piece;
    }
    actor->look.place.y += actor->velocity.y;
    if (actor->look.place.y > actor->look.floor) {
        actor->isUsed = 0;
    } else {
        actor->velocity.y += 0x1000;
        actor->look.place.x += actor->velocity.x;
        actor->look.place.z += actor->velocity.z;
        actor->look.turn.vy += 256;
        actor->look.turn.pad = 0;
        actor->piece = piece_in_course;
    }
}

/*
 * @routine snobo 800ACE30 WaitStoryMoogle
 * WHAT IT DOES: Keeps a moogle waiting until the rider is near. It crosses the way when he is fast, else it stays.
 * HOW: The rider is near when his z is below the value that came with the moogle, and fast at a speed above 512.
 *      Nothing moves until then.
 * Entry: the actor. Exit: its next routine.
 */
void WaitStoryMoogle(StoryActor *actor)
{
    if (story_rider.place.vz < actor->look.values[1]) {
        if (story_rider.speed > 512) {
            actor->look.move = CrossStoryMoogle;
        } else {
            actor->look.move = HoldStoryMoogle;
        }
    }
}

/*
 * @routine snobo 800ACE88 CrossStoryMoogle
 * WHAT IT DOES: Lets a moogle run across the way to the place where it stops.
 * HOW: Looks for a hit first. The legs change in every second frame. Within 16 pixels of the x where it stops it
 *      stands, and gets 8 frames to turn.
 * Entry: the actor. Exit: its place, and its next routine.
 */
void CrossStoryMoogle(StoryActor *actor)
{
    CheckStoryMoogleHit(actor);
    actor->look.place.x += actor->velocity.x;
    actor->look.place.z += actor->velocity.z;
    actor->look.secondModel = GetStoryMoogleLegs(actor->look.values[3]++ >> 1);
    if (abs(actor->look.values[0] - actor->look.place.x) < 0x10000) {
        actor->look.secondModel = 262;
        actor->look.move = TurnStoryMoogle;
        actor->look.values[2] = 8;
    }
}

/*
 * @routine snobo 800ACF80 TurnStoryMoogle
 * WHAT IT DOES: Turns a moogle towards the slope in a few frames, then it hops on the spot.
 * HOW: The height it stands at is kept for the hops.
 * Entry: the actor. Exit: its turn, and its next routine.
 */
void TurnStoryMoogle(StoryActor *actor)
{
    CheckStoryMoogleHit(actor);
    actor->look.turn.vy += actor->velocity.x > 0 ? -128 : 128;
    actor->look.turn.pad = 0;
    actor->look.secondModel = GetStoryMoogleLegs(actor->look.values[3]++ >> 1);
    actor->look.values[2]--;
    if (actor->look.values[2] == 0) {
        actor->look.move = HopStoryMoogle;
        actor->look.values[2] = actor->look.place.y;
        actor->look.values[3] = 8;
    }
}

/*
 * @routine snobo 800AD068 HopStoryMoogle
 * WHAT IT DOES: Lets a moogle hop on the spot, until something on its piece was hit. Then it looks round.
 * HOW: Above 0 the counter is the wait on the ground, at 0 it jumps, below 0 it is in the air.
 * Entry: the actor. Exit: its place, or its next routine.
 */
void HopStoryMoogle(StoryActor *actor)
{
    if (actor->hitFlags & 2) {
        actor->look.radius = 0;
        actor->look.move = ThrowStoryMoogle;
    } else {
        if (actor->look.values[3] > 0) {
            actor->look.secondModel = 262;
            if (actor->hitFlags & 1) {
                actor->look.move = FadeStoryMoogle;
                return;
            }
        } else if (actor->look.values[3] < 0) {
            actor->look.secondModel = 267;
            actor->look.place.y += actor->velocity.y;
            actor->velocity.y += 0x1000;
            if (actor->velocity.y > 0 && actor->look.place.y >= actor->look.values[2]) {
                actor->look.place.y = actor->look.values[2];
                actor->look.values[3] = 16;
            }
        } else if (story_hit_piece == actor->piece) {
            actor->look.move = LookRoundStoryMoogle;
            actor->look.values[2] = 14;
            actor->look.values[3] = 0;
            story_hit_piece = 0;
        } else {
            actor->velocity.y = -0x8000;
        }
        actor->look.values[3]--;
    }
}

/*
 * @routine snobo 800AD174 HoldStoryMoogle
 * WHAT IT DOES: Leaves a moogle where it is until the rider hits it.
 * HOW: Does nothing but look for a hit: one at a speed above 256 makes it fly off, a softer one lets it stand for its
 *      time and go.
 * Entry: the actor. Exit: its next routine, once it was hit.
 */
void HoldStoryMoogle(StoryActor *actor)
{
    CheckStoryMoogleHit(actor);
}

/*
 * @routine snobo 800AD1BC LookRoundStoryMoogle
 * WHAT IT DOES: Lets a moogle look round: it turns for 14 frames, stands for 180, then turns back and hops again.
 * HOW: One count does it all. From 14 down to 1 it turns by 128 a frame with walking legs, then it stands until the
 *      count is at -180. For the way back it gets 12 frames, two fewer than it turned away.
 * Entry: the actor. Exit: its turn, and its next routine.
 */
void LookRoundStoryMoogle(StoryActor *actor)
{
    s32 time;

    CheckStoryMoogleHit(actor);
    time = actor->look.values[2];
    actor->look.values[2]--;
    if (time > 0) {
        actor->look.turn.vy += actor->velocity.x > 0 ? 128 : -128;
        actor->look.turn.pad = 0;
        actor->look.secondModel = GetStoryMoogleLegs(actor->look.values[3]++ >> 1);
    } else if (time > -180) {
        actor->look.secondModel = 262;
    } else {
        actor->look.model = 261;
        actor->look.values[2] = 12;
        actor->look.move = TurnStoryMoogle;
    }
}

/*
 * @routine snobo 800AD2C0 AddStoryDomeMoogle
 * WHAT IT DOES: Lets a moogle fly out of a dome of snow that broke.
 * HOW: It moves as the dome's first piece, a little faster upwards. A free actor is taken for granted.
 * Entry: the piece of the course, the way it looks, the place, the movement. Exit: a new actor.
 */
void AddStoryDomeMoogle(s16 piece, s16 turn, Place *place, Place *velocity)
{
    StoryActor *actor;

    dome_moogle_template.turn.vy = turn;
    dome_moogle_template.place.x = place->x;
    dome_moogle_template.place.y = place->y;
    dome_moogle_template.place.z = place->z;
    actor = AddStoryActor(piece, &dome_moogle_template);
    actor->velocity.x = velocity->x;
    actor->velocity.y = velocity->y - 0x1000;
    actor->velocity.z = velocity->z;
}
