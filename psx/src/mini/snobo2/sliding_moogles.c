/* The moogles on snowboards and sleds in the snowboard game of the Gold Saucer: some cross the way before the rider,
 * others race him, and all of them can be knocked off. */
#include "ff7.h"
#include "slope_actors.h"

/*
 * @routine snobo2 800AE18C PlaceCrossingMoogle
 * WHAT IT DOES: Puts a moogle on a snowboard at the side of the course, ready to cross it. With the clock there is none.
 * HOW: It is not drawn until it starts, and stays when the rider has passed. The way it looks says to which side it goes.
 * Entry: the piece, the place. Exit: one more actor.
 */
void PlaceCrossingMoogle(s16 piece, SlopePlace *place)
{
    StoryActor *actor;

    if (saucer_is_race_against_clock == 0) {
        SetStartPlace(piece, &saucer_crossing_moogle_template, place);
        actor = AddActor(piece, &saucer_crossing_moogle_template, 2);
        actor->fadeFrames = -1;
        actor->timer = !(place->turn & 0x800);
    }
}

/*
 * @routine snobo2 800AE324 StartSlopeCrosser
 * WHAT IT DOES: Waits until the rider comes near, and sends the moogle across the course.
 * HOW: It starts when he is 1792 pixels away, with half of his speed forwards and to the side, but at least 8 pixels a
 *      frame.
 * Entry: the actor. Exit: its movement and its next routine, once it starts.
 */
void StartSlopeCrosser(StoryActor *actor)
{
    s32 speed;

    if (actor->look.place.z - saucer_rider.place.vz <= 0x700000) {
        speed = saucer_rider.velocity.z >> 1;
        if (speed < 0x8000) {
            speed = 0x8000;
        }
        actor->velocity.z = speed;
        actor->velocity.x = actor->timer != 0 ? -speed : speed;
        actor->fadeFrames = 0;
        actor->look.radius = 64;
        actor->look.move = MoveSlopeCrosser;
    }
}

/*
 * @routine snobo2 800AE3A4 MoveSlopeCrosser
 * WHAT IT DOES: Lets a moogle on a snowboard cross the course.
 * HOW: It follows the ground. Near the other side it turns, and behind the edge it falls. It goes when the rider is more
 *      than 512 pixels past it.
 * Entry: the actor. Exit: its place, and its next routine at the edge or after a hit.
 */
void MoveSlopeCrosser(StoryActor *actor)
{
    s32 distance;               /* to the rider, then the place across the way */

    if (actor->hitFlags != 0) {
        KnockOffSlopeBoarder(actor);
    } else {
        distance = saucer_rider.place.vz - actor->look.place.z >> 12;
        if (distance > 512) {
            actor->isUsed = 0;
        } else {
            actor->look.place.x += actor->velocity.x;
            actor->look.place.z += actor->velocity.z;
            actor->look.place.y = GetSlopeGround(actor->look.place.z);
            distance = actor->look.place.x >> 12 & 0xFFFFF;
            if (actor->timer != 0) {
                if (distance < 0xF0364) {
                    actor->look.turn.vy += 128;
                    actor->look.turn.pad = 0;
                    actor->velocity.y = -0x10000;
                    if (distance < 0xEFDE6) {
                        actor->look.move = DropSlopeMoogle;
#ifndef JAPAN
                        actor->look.model = 211;
                        actor->look.secondModel = 212;
#endif
                    }
                }
            } else if (distance > 0xF0364) {
                actor->look.turn.vy -= 128;
                actor->look.turn.pad = 0;
                actor->velocity.y = -0x10000;
                if (distance > 0xF08E5) {
                    actor->look.move = DropSlopeMoogle;
#ifndef JAPAN
                    actor->look.model = 211;
                    actor->look.secondModel = 212;
#endif
                }
            }
        }
    }
}

/*
 * @routine snobo2 800AE534 KnockOffSlopeBoarder
 * WHAT IT DOES: Knocks a moogle off its snowboard: it is thrown up with three quarters of the rider's movement.
 * HOW: The three quarters are for the movement sideways and forwards; upwards it is always 32 pixels a frame. It
 *      cannot be hit again, and a sound is played.
 * Entry: the actor. Exit: its movement and its next routine.
 */
inline void KnockOffSlopeBoarder(StoryActor *actor)
{
    actor->look.radius = 0;
    actor->velocity.x = actor->hitVelocityX * 3 / 4;
    actor->velocity.y = -0x20000;
    actor->velocity.z = actor->hitVelocityZ * 3 / 4;
    actor->look.move = ThrowSlopeBoarder;
    PlaySnowboardSound(3, 309, 0);
}

/*
 * @routine snobo2 800AE5B0 ThrowSlopeBoarder
 * WHAT IT DOES: Lets a moogle and its snowboard fly until they are on the ground.
 * HOW: There the actor becomes the empty snowboard, which slides on at half the speed, and a new actor is the moogle that
 *      sticks in the snow. The sound is louder the nearer the rider is.
 * Entry: the actor. Exit: its place, its next routine on the ground.
 */
void ThrowSlopeBoarder(StoryActor *actor)
{
    s32 nextY;
    s32 distance;
    s32 ground;

    distance = saucer_rider.place.vz - actor->look.place.z >> 12;
    if (distance > 512) {
        actor->isUsed = 0;
    } else {
        actor->look.model = 211;
        actor->look.secondModel = 212;
        actor->look.place.x += actor->velocity.x;
        actor->look.place.z += actor->velocity.z;
        ground = GetSlopeGround(actor->look.place.z);
        actor->velocity.y += 0x1000;
        nextY = actor->velocity.y + actor->look.place.y;
        if (actor->velocity.y > 0 && nextY > ground - 0x40000) {
            nextY = ground;
            actor->look.model = 226;
            actor->look.secondModel = 0;
            actor->look.turn.vy = 512;
            actor->look.move = ThrowSlopeSnowboard;
            actor->velocity.y = -0x20000;
            actor->velocity.x >>= 1;
            actor->velocity.z >>= 1;
            actor->timer = 0;
            saucer_stuck_moogle_template.place.x = actor->look.place.x;
            saucer_stuck_moogle_template.place.y = nextY;
            saucer_stuck_moogle_template.place.z = actor->look.place.z;
            AddActor(GetPieceAt(actor->look.place.z), &saucer_stuck_moogle_template, 1);
            distance = actor->look.place.z - saucer_rider.place.vz >> 12;
            if (distance > 0 && distance < 0x1000) {
                PlaySnowboardSound(4, 427, 127 - (distance >> 5));
            }
        }
        actor->look.place.y = nextY;
        if (actor->counter++ < 64) {
            actor->look.turn.vx -= 32;
            actor->look.turn.pad = 0;
        }
    }
}

/*
 * @routine snobo2 800AE8A8 ThrowSlopeSnowboard
 * WHAT IT DOES: Lets the snowboard a moogle has lost fly on, turning over. After 61 frames it flickers for 31 and goes.
 * HOW: It keeps the movement it got and falls faster by a pixel a frame. One turn over takes 8 frames.
 * Entry: the actor. Exit: the actor is free at the end.
 */
void ThrowSlopeSnowboard(StoryActor *actor)
{
    if (actor->timer++ > 60 && actor->fadeFrames++ > 30) {
        actor->isUsed = 0;
    } else {
        actor->look.place.x += actor->velocity.x;
        actor->velocity.y += 0x1000;
        actor->look.place.y = actor->velocity.y + actor->look.place.y;
        actor->look.place.z += actor->velocity.z;
        actor->look.turn.vx -= 0x200;
        actor->look.turn.pad = 0;
    }
}

/*
 * @routine snobo2 800AE944 KickStuckSlopeMoogle
 * WHAT IT DOES: Lets a moogle that sticks in the snow kick with its legs, until the rider hits it.
 * HOW: It takes the next of four models every fourth frame.
 * Entry: the actor. Exit: its model, and its next routine once it was hit.
 */
void KickStuckSlopeMoogle(StoryActor *actor)
{
    if (actor->hitFlags != 0) {
        if (actor->hitFlags & 2) {
            actor->look.radius = 0;
            PlaySnowboardSound(3, 309, 0);
        }
        actor->timer = 0;
        actor->look.move = FadeStorySnowman;
    }
    actor->look.model = saucer_stuck_moogle_models[actor->timer++ >> 2 & 3];
}

/*
 * @routine snobo2 800AE9D8 DropSlopeMoogle
 * WHAT IT DOES: Lets a moogle fall over the edge of the course, turning over.
 * HOW: It keeps its movement, falls faster by a pixel a frame and turns over once in 64 frames. It is taken out as
 *      soon as it is less than 64 pixels above the height the ground has there. In the Japanese release every moogle that
 *      falls gets the look of the one from a snowboard here, also the one that came on a sled.
 * Entry: the actor. Exit: the actor is free on the ground, or when the rider is more than 512 pixels past it.
 */
void DropSlopeMoogle(StoryActor *actor)
{
    s32 nextY;
    s32 distance;
    s32 ground;

    distance = saucer_rider.place.vz - actor->look.place.z >> 12;
    if (distance > 512) {
        actor->isUsed = 0;
    } else {
#ifdef JAPAN
        actor->look.model = 211;
        actor->look.secondModel = 212;
#endif
        actor->look.place.x += actor->velocity.x;
        actor->look.place.z += actor->velocity.z;
        ground = GetSlopeGround(actor->look.place.z);
        actor->velocity.y += 0x1000;
        nextY = actor->velocity.y + actor->look.place.y;
        if (actor->velocity.y > 0 && nextY > ground - 0x40000) {
            actor->isUsed = 0;
        } else {
            actor->look.place.y = nextY;
            actor->look.turn.vx -= 64;
            actor->look.turn.pad = 0;
        }
    }
}

/*
 * @routine snobo2 800AEAD0 PlaceRacingMoogle
 * WHAT IT DOES: Puts a moogle on a snowboard on the course, ready to race the rider. With the clock there is none.
 * HOW: It is not drawn until it starts, and stays when the rider has passed.
 * Entry: the piece, the place with the angle its swaying begins at and how far it races. Exit: one more actor.
 */
void PlaceRacingMoogle(s16 piece, RacerPlace *place)
{
    StoryActor *actor;

    if (saucer_is_race_against_clock == 0) {
        SetStartPlace(piece, &saucer_racing_moogle_template, &place->at);
        actor = AddActor(piece, &saucer_racing_moogle_template, 2);
        actor->timer = place->startAngle;
        actor->look.values[0] = actor->look.place.z + (place->distance << 12);
        actor->fadeFrames = -1;
    }
}

/*
 * @routine snobo2 800AEC70 StartSlopeRacer
 * WHAT IT DOES: Waits until the rider is 512 pixels away, then lets the moogle race with his speed.
 * HOW: The distance is taken along the course only. From then on the moogle is seen and can be hit, within 64 pixels;
 *      it starts with the rider's speed along the course.
 * Entry: the actor. Exit: its movement and its next routine, once it starts.
 */
void StartSlopeRacer(StoryActor *actor)
{
    if (actor->look.place.z - saucer_rider.place.vz <= 0x200000) {
        actor->fadeFrames = 0;
        actor->velocity.z = saucer_rider.velocity.z;
        actor->look.radius = 64;
        actor->look.move = MoveSlopeRacer;
    }
}

/*
 * @routine snobo2 800AECBC MoveSlopeRacer
 * WHAT IT DOES: Lets a moogle on a snowboard race the rider.
 * HOW: It gets slower while it is before him and faster while it is behind. While he is faster than 512 it stays at most
 *      128 pixels behind and 4096 before him. It sways from side to side. At its goal it leaves the race.
 * Entry: the actor. Exit: its place, and its next routine at the goal or after a hit.
 */
void MoveSlopeRacer(StoryActor *actor)
{
    s32 riderZ;
    s32 next;                   /* its speed, then its place */
    s32 lag;

    if (actor->hitFlags != 0) {
        KnockOffSlopeBoarder(actor);
    } else {
        riderZ = saucer_rider.place.vz;
        next = actor->velocity.z + (actor->look.place.z > riderZ ? -0x400 : 0x800);
        if (next < 0x4000) {
            next = 0x4000;
        }
        actor->velocity.z = next;
        next = actor->look.place.z + actor->velocity.z;
        lag = riderZ - next;
        if (saucer_rider.speed > 512) {
            if (lag > 0x80000) {
                next = riderZ - 0x80000;
                if (actor->velocity.z < saucer_rider.velocity.z) {
                    actor->velocity.z = saucer_rider.velocity.z;
                }
            } else if (lag < -0x1000000) {
                next = riderZ + 0x1000000;
            }
        }
        actor->look.place.z = next;
        actor->look.place.y = GetSlopeGround(actor->look.place.z);
        actor->timer += 16;
        actor->look.place.x += rcos(actor->timer) * 16;
        if (next > actor->look.values[0]) {
            actor->counter = 0;
            actor->look.move = LeaveSlopeRace;
        }
    }
}

/*
 * @routine snobo2 800AEEAC LeaveSlopeRace
 * WHAT IT DOES: Lets the moogle on its snowboard spin faster and faster at the end of the race, and throws it up.
 * HOW: The turn it makes in a frame grows by 8 with each frame. It goes on along the course with its speed and swings
 *      up to 8 pixels a frame to the sides, on the ground. The throw is 32 pixels a frame upwards. After a hit it is
 *      knocked off at once.
 * Entry: the actor. Exit: its place and turn, and its next routine after 31 frames or a hit.
 */
void LeaveSlopeRace(StoryActor *actor)
{
    if (actor->hitFlags != 0) {
        KnockOffSlopeBoarder(actor);
    } else {
        actor->timer += 16;
        actor->look.place.x += rcos(actor->timer) * 8;
        actor->look.place.z += actor->velocity.z;
        actor->look.place.y = GetSlopeGround(actor->look.place.z);
        actor->extraCount += 8;
        actor->look.turn.vy = actor->extraCount + actor->look.turn.vy;
        actor->look.turn.pad = 0;
        if (actor->counter++ > 30) {
            actor->look.radius = 0;
            actor->velocity.y = -0x20000;
            actor->look.move = ThrowSlopeBoarder;
        }
    }
}

/*
 * @routine snobo2 800AF040 PlaceCrossingSled
 * WHAT IT DOES: Puts a moogle on a sled at the side of the course, ready to cross it. With the clock there is none.
 * HOW: It is not drawn until it starts, and stays when the rider has passed. The way it looks says to which side it goes.
 * Entry: the piece, the place. Exit: one more actor.
 */
void PlaceCrossingSled(s16 piece, SlopePlace *place)
{
    StoryActor *actor;

    if (saucer_is_race_against_clock == 0) {
        SetStartPlace(piece, &saucer_crossing_sled_template, place);
        actor = AddActor(piece, &saucer_crossing_sled_template, 2);
        actor->fadeFrames = -1;
        actor->timer = !(place->turn & 0x800);
    }
}

/*
 * @routine snobo2 800AF1D8 StartSledCrosser
 * WHAT IT DOES: Waits until the rider comes near, and sends the moogle on its sled across the course.
 * HOW: It starts when he is 1792 pixels away, with half of his speed forwards and to the side, but at least 8 pixels a
 *      frame.
 * Entry: the actor. Exit: its movement and its next routine, once it starts.
 */
void StartSledCrosser(StoryActor *actor)
{
    s32 speed;

    if (actor->look.place.z - saucer_rider.place.vz <= 0x700000) {
        speed = saucer_rider.velocity.z >> 1;
        if (speed < 0x8000) {
            speed = 0x8000;
        }
        actor->velocity.z = speed;
        actor->velocity.x = actor->timer != 0 ? -speed : speed;
        actor->fadeFrames = 0;
        actor->look.radius = 64;
        actor->look.move = MoveSledCrosser;
    }
}

/*
 * @routine snobo2 800AF258 MoveSledCrosser
 * WHAT IT DOES: Lets a moogle on a sled cross the course.
 * HOW: It follows the ground. Near the other side it turns, and behind the edge it falls. It goes when the rider is more
 *      than 512 pixels past it.
 * Entry: the actor. Exit: its place, and its next routine at the edge or after a hit.
 */
void MoveSledCrosser(StoryActor *actor)
{
    s32 distance;               /* to the rider, then the place across the way */

    if (actor->hitFlags != 0) {
        KnockOffSledMoogle(actor);
    } else {
        distance = saucer_rider.place.vz - actor->look.place.z >> 12;
        if (distance > 512) {
            actor->isUsed = 0;
        } else {
            actor->look.place.x += actor->velocity.x;
            actor->look.place.z += actor->velocity.z;
            actor->look.place.y = GetSlopeGround(actor->look.place.z);
            distance = actor->look.place.x >> 12 & 0xFFFFF;
            if (actor->timer != 0) {
                if (distance < 0xF0364) {
                    actor->look.turn.vy += 128;
                    actor->look.turn.pad = 0;
                    actor->velocity.y = -0x10000;
                    if (distance < 0xEFDE6) {
                        actor->look.move = DropSlopeMoogle;
                    }
                }
            } else if (distance > 0xF0364) {
                actor->look.turn.vy -= 128;
                actor->look.turn.pad = 0;
                actor->velocity.y = -0x10000;
                if (distance > 0xF08E5) {
                    actor->look.move = DropSlopeMoogle;
                }
            }
        }
    }
}

/*
 * @routine snobo2 800AF3D8 KnockOffSledMoogle
 * WHAT IT DOES: Knocks a moogle off its sled.
 * HOW: The empty sled is a new actor with four fifths of the moogle's movement. The moogle is thrown up with three
 *      quarters of the rider's. Nothing asks whether an actor was free for the sled.
 * Entry: the actor. Exit: its movement and its next routine, one more actor.
 */
void KnockOffSledMoogle(StoryActor *actor)
{
    StoryActor *sled;

    saucer_empty_sled_template.place.x = actor->look.place.x;
    saucer_empty_sled_template.place.y = actor->look.place.y;
    saucer_empty_sled_template.place.z = actor->look.place.z;
    saucer_empty_sled_template.turn.vx = actor->look.turn.vx;
    saucer_empty_sled_template.turn.vy = actor->look.turn.vy;
    sled = AddActor(saucer_piece_in_course, &saucer_empty_sled_template, 1);
    sled->velocity.x = actor->velocity.x * 4 / 5;
    sled->velocity.y = -0x22000;
    sled->velocity.z = actor->velocity.z * 4 / 5;
    actor->hitFlags = 0;
    actor->velocity.x = actor->hitVelocityX * 3 / 4;
    actor->velocity.y = -0x20000;
    actor->velocity.z = actor->hitVelocityZ * 3 / 4;
    actor->look.model = 201;
    actor->look.secondModel = 208;
    actor->look.radius = 0;
    actor->look.move = ThrowSlopeMoogle;
    PlaySnowboardSound(3, 309, 0);
}

/*
 * @routine snobo2 800AF5EC ThrowSlopeMoogle
 * WHAT IT DOES: Lets a moogle fly, turning over, until it sticks in the snow.
 * HOW: There it can be hit again. The sound is louder the nearer the rider is.
 * Entry: the actor. Exit: its place, its next routine on the ground. It is free when the rider is more than 512 pixels
 *      past it.
 */
void ThrowSlopeMoogle(StoryActor *actor)
{
    s32 nextY;
    s32 distance;
    s32 ground;

    distance = saucer_rider.place.vz - actor->look.place.z >> 12;
    if (distance > 512) {
        actor->isUsed = 0;
    } else {
        actor->look.place.x += actor->velocity.x;
        actor->look.place.z += actor->velocity.z;
        ground = GetSlopeGround(actor->look.place.z);
        actor->velocity.y += 0x1000;
        nextY = actor->velocity.y + actor->look.place.y;
        if (actor->velocity.y > 0 && nextY > ground - 0x40000) {
            actor->isUsed = 1;
            actor->piece = GetPieceAt(actor->look.place.z);
            actor->look.model = 213;
            actor->look.secondModel = 0;
            actor->look.radius = 64;
            actor->look.place.y = ground;
            actor->look.turn.vx = -170;
            actor->look.turn.vy = 0;
            actor->look.turn.pad = 0;
            actor->look.move = KickStuckSlopeMoogle;
            actor->look.height = actor->look.lowHeight = 64;
            actor->look.hitSteps[2] = actor->look.hitSteps[3] = 10;
            distance = actor->look.place.z - saucer_rider.place.vz >> 12;
            if (distance > 0 && distance < 0x1000) {
                PlaySnowboardSound(4, 427, 127 - (distance >> 5));
            }
        } else {
            actor->look.place.y = nextY;
            if (actor->counter++ < 64) {
                actor->look.turn.vx -= 32;
                actor->look.turn.pad = 0;
            }
        }
    }
}

/*
 * @routine snobo2 800AF7D4 ThrowSlopeSled
 * WHAT IT DOES: Lets the sled a moogle has lost fly on, turning over. After 61 frames it flickers for 31 and goes.
 * HOW: It keeps the movement it got and falls faster by a pixel a frame. One turn over takes 8 frames.
 * Entry: the actor. Exit: the actor is free at the end.
 */
void ThrowSlopeSled(StoryActor *actor)
{
    FadeActor(actor);
    actor->look.place.x += actor->velocity.x;
    actor->velocity.y += 0x1000;
    actor->look.place.y = actor->velocity.y + actor->look.place.y;
    actor->look.place.z += actor->velocity.z;
    actor->look.turn.vx -= 0x200;
    actor->look.turn.pad = 0;
}

/*
 * @routine snobo2 800AF868 PlaceRacingSled
 * WHAT IT DOES: Puts a moogle on a sled on the course, ready to race the rider. With the clock there is none.
 * HOW: It is not drawn until it starts, and stays when the rider has passed.
 * Entry: the piece, the place with the angle its swaying begins at and how far it races. Exit: one more actor.
 */
void PlaceRacingSled(s16 piece, RacerPlace *place)
{
    StoryActor *actor;

    if (saucer_is_race_against_clock == 0) {
        SetStartPlace(piece, &saucer_racing_sled_template, &place->at);
        actor = AddActor(piece, &saucer_racing_sled_template, 2);
        actor->timer = place->startAngle;
        actor->look.values[0] = actor->look.place.z + (place->distance << 12);
        actor->fadeFrames = -1;
    }
}

/*
 * @routine snobo2 800AFA08 StartSledRacer
 * WHAT IT DOES: Waits until the rider is 512 pixels away, then lets the moogle on its sled race with his speed.
 * HOW: The distance is taken along the course only. From then on the moogle is seen and can be hit, within 64 pixels;
 *      it starts with the rider's speed along the course.
 * Entry: the actor. Exit: its movement and its next routine, once it starts.
 */
void StartSledRacer(StoryActor *actor)
{
    if (actor->look.place.z - saucer_rider.place.vz <= 0x200000) {
        actor->fadeFrames = 0;
        actor->velocity.z = saucer_rider.velocity.z;
        actor->look.radius = 64;
        actor->look.move = MoveSledRacer;
    }
}

/*
 * @routine snobo2 800AFA54 MoveSledRacer
 * WHAT IT DOES: Lets a moogle on a sled race the rider.
 * HOW: As a moogle on a snowboard does it in MoveSlopeRacer, but it sways faster and farther.
 * Entry: the actor. Exit: its place, and its next routine at the goal or after a hit.
 */
void MoveSledRacer(StoryActor *actor)
{
    s32 riderZ;
    s32 next;                   /* its speed, then its place */
    s32 lag;

    if (actor->hitFlags != 0) {
        KnockOffSledMoogle(actor);
    } else {
        riderZ = saucer_rider.place.vz;
        next = actor->velocity.z + (actor->look.place.z > riderZ ? -0x400 : 0x800);
        if (next < 0x4000) {
            next = 0x4000;
        }
        actor->velocity.z = next;
        next = actor->look.place.z + actor->velocity.z;
        lag = riderZ - next;
        if (saucer_rider.speed > 512) {
            if (lag > 0x80000) {
                next = riderZ - 0x80000;
                if (actor->velocity.z < saucer_rider.velocity.z) {
                    actor->velocity.z = saucer_rider.velocity.z;
                }
            } else if (lag < -0x1000000) {
                next = riderZ + 0x1000000;
            }
        }
        actor->look.place.z = next;
        actor->look.place.y = GetSlopeGround(actor->look.place.z);
        actor->timer += 32;
        actor->look.place.x += rcos(actor->timer) * 32;
        if (next > actor->look.values[0]) {
            actor->counter = 0;
            actor->look.move = LeaveSledRace;
        }
    }
}

/*
 * @routine snobo2 800AFBE8 LeaveSledRace
 * WHAT IT DOES: Lets the moogle on its sled spin faster and faster at the end of the race, and throws it into the snow.
 * HOW: A hit in this time is handled as for a moogle on a snowboard, so that a snowboard is left behind.
 * Entry: the actor. Exit: its place and turn, and its next routine after 31 frames or a hit.
 */
void LeaveSledRace(StoryActor *actor)
{
    if (actor->hitFlags != 0) {
        KnockOffSlopeBoarder(actor);
    } else {
        actor->timer += 16;
        actor->look.place.x += rcos(actor->timer) * 8;
        actor->look.place.z += actor->velocity.z;
        actor->look.place.y = GetSlopeGround(actor->look.place.z);
        actor->extraCount += 8;
        actor->look.turn.vy = actor->extraCount + actor->look.turn.vy;
        actor->look.turn.pad = 0;
        if (actor->counter++ > 30) {
            actor->look.radius = 0;
            actor->velocity.y = -0x20000;
            actor->look.move = ThrowSlopeMoogle;
        }
    }
}
