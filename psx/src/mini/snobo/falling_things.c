/* What falls or rolls in the way of the rider: stalactites, and the balls of snow that bounce or cross the way. */
#include "ff7.h"
#include "snobo.h"
#include "story_pieces.h"
#include "actor_routines.h"
#include "actor_starts.h"

extern s16 bounce_sound_frame;
extern s16 bounce_sound_volume;
extern s16 bouncing_ball_speeds[4];
extern Place crossing_ball_movements[4];
extern s16 crossing_ball_turns[4];
extern s16 crossing_ball_times[2];
extern s16 crossing_ball_rolls[4];

/* The sound of a ball that bounces. A softer one than the last waits until that is eleven frames old. */
extern __inline__ void PlayStoryBounceSound(s16 volume)
{
    if (volume >= bounce_sound_volume || (s16)snowboard_frame - bounce_sound_frame > 10) {
        bounce_sound_frame = snowboard_frame;
        bounce_sound_volume = volume;
        PlaySnowboardSound(4, 427, volume);
    }
}

/*
 * @routine snobo 800AD3F8 DropStoryStalactite
 * WHAT IT DOES: Lets a stalactite fall to the ground.
 * HOW: It glows in its first eight frames. The sound comes shortly before it is down. It stays there for 60 frames.
 * Entry: the actor. Exit: its place, and its next routine.
 */
void DropStoryStalactite(StoryActor *actor)
{
    if (actor->timer++ < 8) {
        actor->look.drawMode = 1;
        actor->look.drawValue = (8 - actor->timer) * 128;
    } else {
        actor->look.drawMode = 0;
    }
    actor->velocity.y += 0x1000;
    actor->look.place.y += actor->velocity.y;
    if (actor->look.place.y > actor->look.floor) {
        actor->look.move = FadeStoryStalactite;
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

/*
 * @routine snobo 800AD4FC FadeStoryStalactite
 * WHAT IT DOES: Leaves a stalactite on the ground for its time, lets it flicker for 31 frames and go.
 * HOW: Its time counts down first; a hit at a speed above 256 in that time sounds, and it cannot be hit again. With
 *      the time over nothing hits it any more, and a second count hides it in every other frame until it is above 30.
 * Entry: the actor. Exit: the actor is free at the end.
 */
void FadeStoryStalactite(StoryActor *actor)
{
    if (actor->timer != 0) {
        actor->timer--;
        if (actor->hitFlags & 2) {
            PlaySnowboardSound(2, 240, 0);
            actor->hitFlags = 0;
            actor->look.radius = 0;
        }
    } else {
        actor->look.radius = 0;
        if (actor->fadeFrames++ > 30) {
            actor->isUsed = 0;
        }
    }
}

/*
 * @routine snobo 800AD584 PlaceStoryStalactite
 * WHAT IT DOES: Puts a stalactite on a piece of the course.
 * HOW: Bit 0 of the kind chooses the model. With bit 1 it never falls and cannot be hit.
 * Entry: the piece, the way it is turned, the kind, the place on the ground and the height. Exit: a new actor.
 */
void PlaceStoryStalactite(s16 piece, s16 turn, s16 kind, StalactitePlace *place)
{
    if (kind & 2) {
        stalactite_template.move = NULL;
        stalactite_template.radius = 0;
    } else {
        stalactite_template.move = WaitStoryStalactite;
    }
    stalactite_template.model = (kind & 1) + 268;
    stalactite_template.turn.vy = turn;
    stalactite_template.place.x = place->place.x;
    stalactite_template.place.y = place->place.y - place->height;
    stalactite_template.floor = place->place.y + 0x20000;
    stalactite_template.place.z = place->place.z;
    stalactite_template.values[0] = kind;
    AddStoryActor(piece, &stalactite_template);
}

/*
 * @routine snobo 800AD70C BounceStorySnowball
 * WHAT IT DOES: Lets a ball of snow bounce along until its time is over. Then it waits to start again.
 * HOW: It flickers in the last 15 frames. A ball that hit the rider does not come back. Its first three bounces are
 *      heard, the louder the nearer they are.
 * Entry: the actor. Exit: its place, and its next routine.
 */
void BounceStorySnowball(StoryActor *actor)
{
    s32 time;
    s16 volume;

    time = actor->timer--;
    if (time == 0) {
        if (actor->counter != 0) {
            actor->isUsed = 0;
        } else {
            actor->look.radius = 0;
            actor->timer = (rand() & 31) + 8;
            actor->look.move = StartStorySnowball;
            actor->fadeFrames = -1;
        }
    } else {
        if (time < 16) {
            actor->fadeFrames++;
        }
        if (actor->hitFlags != 0) {
            actor->hitFlags = 0;
            actor->look.radius = 0;
            actor->counter = 1;
            PlaySnowboardSound(2, 240, 0);
        }
        actor->look.place.x += actor->velocity.x;
        actor->look.place.z += actor->velocity.z;
        actor->look.place.y += actor->velocity.y;
        actor->velocity.y += 0x1000;
        actor->look.turn.vz += -actor->velocity.x >> 11;
        actor->look.turn.pad = 0;
        if (actor->look.place.y > actor->look.floor) {
            actor->look.place.y = actor->look.floor;
            actor->velocity.y = -actor->velocity.y >> 1;
            if (actor->extraCount++ < 3) {
                volume = 7 - (actor->piece - piece_in_course) << 4;
                PlayStoryBounceSound(volume);
            }
        }
    }
}

/*
 * @routine snobo 800AD8F0 PlaceStoryBouncingBall
 * WHAT IT DOES: Puts a bouncing ball of snow on a piece of the course.
 * HOW: Bit 0 of the kind says the side it comes from, bit 1 which of two speeds and times it has. A free actor is taken
 *      for granted. It is not drawn until it starts.
 * Entry: the piece, the way it is turned, the kind, the place. Exit: a new actor.
 */
void PlaceStoryBouncingBall(s16 piece, s16 turn, s16 kind, Place *place)
{
    StoryActor *actor;
    s32 aside;

    aside = 0xC0000;
    if (kind & 1) {
        aside = -0xC0000;
    }
    bouncing_ball_template.turn.vy = turn;
    bouncing_ball_template.values[0] = place->x + aside;
    bouncing_ball_template.values[1] = place->y - 0x400000;
    bouncing_ball_template.values[2] = place->z + aside;
    bouncing_ball_template.floor = place->y - 0x80000;
    bouncing_ball_template.values[3] = kind & 2 ? 104 : 144;
    actor = AddStoryActor(piece, &bouncing_ball_template);
    aside = bouncing_ball_speeds[kind] << 12;
    actor->velocity.x = aside;
    actor->velocity.z = aside;
    actor->fadeFrames = -1;
}

/*
 * @routine snobo 800ADA8C PlaceStoryCrossingBall
 * WHAT IT DOES: Puts a ball of snow on a piece of the course that rolls across the way.
 * HOW: The kind gives its turn, movement, time and spin. A free actor is taken for granted. It is not drawn until it
 *      starts.
 * Entry: the piece, the kind, the place. Exit: a new actor.
 */
void PlaceStoryCrossingBall(s16 piece, s16 kind, Place *place)
{
    StoryActor *actor;

    crossing_ball_template.turn.vy = crossing_ball_turns[kind];
    crossing_ball_template.values[0] = place->x;
    crossing_ball_template.values[1] = place->y - 0x80000;
    crossing_ball_template.values[2] = place->z;
    crossing_ball_template.values[3] = kind;
    actor = AddStoryActor(piece, &crossing_ball_template);
    actor->velocity.x = crossing_ball_movements[kind].x;
    actor->velocity.y = crossing_ball_movements[kind].y;
    actor->velocity.z = crossing_ball_movements[kind].z;
    actor->fadeFrames = -1;
}

/*
 * @routine snobo 800ADC20 StartStoryCrossingBall
 * WHAT IT DOES: Starts a ball that rolls across the way, when the rider is three pieces away or nearer and its wait is
 *               over.
 * HOW: The wait counts down only while the rider is that near, and the ball stays hidden. Then it is put at the place
 *      in its values, can be hit from 160 pixels away, and gets its time to roll from a table: 128 frames for kinds 0
 *      and 1, 152 for 2 and 3.
 * Entry: the actor. Exit: its place, time and next routine.
 */
void StartStoryCrossingBall(StoryActor *actor)
{
    if (actor->piece - piece_in_course <= 3) {
        if (--actor->timer != -1) {
            actor->fadeFrames = -1;
        } else {
            actor->look.radius = 160;
            actor->look.place.x = actor->look.values[0];
            actor->look.place.y = actor->look.values[1];
            actor->look.place.z = actor->look.values[2];
            actor->timer = crossing_ball_times[actor->look.values[3] >> 1];
            actor->fadeFrames = 0;
            actor->look.move = RollStoryCrossingBall;
        }
    }
}

/*
 * @routine snobo 800ADCC0 RollStoryCrossingBall
 * WHAT IT DOES: Lets a ball of snow roll across the way until its time is over. Then it waits to start again.
 * HOW: It flickers in the last 15 frames. A ball that hit the rider does not come back.
 * Entry: the actor. Exit: its place, and its next routine.
 */
void RollStoryCrossingBall(StoryActor *actor)
{
    s32 time;

    if (actor->hitFlags != 0) {
        actor->hitFlags = 0;
        actor->look.radius = 0;
        actor->counter = 1;
        PlaySnowboardSound(2, 240, 0);
    }
    time = actor->timer--;
    if (time == 0) {
        if (actor->counter != 0) {
            actor->isUsed = 0;
        } else {
            actor->hitFlags = 0;
            actor->look.move = StartStoryCrossingBall;
            actor->timer = (rand() & 31) + 8;
        }
    } else if (time < 16) {
        actor->fadeFrames++;
    }
    actor->look.place.x += actor->velocity.x;
    actor->look.place.y += actor->velocity.y;
    actor->look.place.z += actor->velocity.z;
    actor->look.turn.vx += crossing_ball_rolls[actor->look.values[3]];
    actor->look.turn.pad = 0;
}
