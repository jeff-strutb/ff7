/* The snowballs with moogles on them that roll to and fro in the snowboard game of the Gold Saucer. */
#include "ff7.h"
#include "slope_actors.h"

s16 GetRunningMoogleModel(s32 step);

/* the values of a snowball: the actor on it, and the two shifts of its place */
enum { BALL_MOOGLE, BALL_ANGLE_SHIFT, BALL_SPEED_SHIFT };

/*
 * @routine snobo2 800B1248 PlaceRollingSnowball
 * WHAT IT DOES: Puts a snowball with a moogle on it on a piece of the course. With the clock there is none.
 * HOW: The place says how big it is, how fast and far it rolls, and the frame it begins at. Nothing asks whether actors
 *      were free.
 * Entry: the piece, the place. Exit: two more actors.
 */
void PlaceRollingSnowball(s16 piece, SnowballPlace *place)
{
    StoryActor *ball;
    StoryActor *moogle;

    if (saucer_is_race_against_clock == 0) {
        if (place->isBig != 0) {
            saucer_snowball_template.model = 232;
            saucer_snowball_template.radius = 160;
            saucer_snowball_template.height = 256;
            saucer_snowball_template.lowHeight = 224;
        } else {
            saucer_snowball_template.model = 233;
            saucer_snowball_template.radius = 96;
            saucer_snowball_template.height = 192;
            saucer_snowball_template.lowHeight = 160;
        }
        SetStartPlace(piece, &saucer_snowball_template, &place->at);
        ball = AddActor(piece, &saucer_snowball_template, 1);
        ball->look.place.y -= (place->isBig != 0 ? 128 : 64) << 12;
        saucer_snowball_moogle_template.place.y = ball->look.place.y - ((place->isBig != 0 ? 128 : 64) << 12);
        saucer_snowball_moogle_template.turn.vy = place->at.turn;
        moogle = AddActor(piece, &saucer_snowball_moogle_template, 1);
        ball->look.values[BALL_MOOGLE] = (s32)moogle;
        ball->look.values[BALL_ANGLE_SHIFT] = place->angleShift;
        ball->look.values[BALL_SPEED_SHIFT] = place->speedShift;
        ball->counter = place->startTime;
    }
}

/*
 * @routine snobo2 800B1588 GetRunningMoogleModel
 * WHAT IT DOES: Gives the model of a moogle's body while it runs, one of six.
 * HOW: A table has the six models; the step is taken modulo 6.
 * Entry: the step. Exit: the model.
 */
inline s16 GetRunningMoogleModel(s32 step)
{
    return saucer_running_moogle_models[step % 6];
}

/*
 * @routine snobo2 800B15C8 RollSlopeSnowball
 * WHAT IT DOES: Lets a snowball roll to and fro, with a moogle running on it.
 * HOW: Its movement is a cosine along the way it looks. A hard hit throws both up, to the two sides of the rider's way,
 *      and lets the balloons near them go. After a soft hit both stay for 61 frames, flicker and go.
 * Entry: the actor, the fast RAM. Exit: the places of both, and their next routines after a hard hit.
 */
void RollSlopeSnowball(StoryActor *actor, ActorWork *work)
{
    StoryActor *moogle;
    s32 shift;

    moogle = (StoryActor *)actor->look.values[BALL_MOOGLE];
    if (actor->timer != 0) {
        if (actor->counter++ > 60) {
            actor->fadeFrames++;
            moogle->fadeFrames++;
            if (actor->fadeFrames > 30) {
                actor->isUsed = 0;
                moogle->isUsed = 0;
                return;
            }
        }
    } else if (actor->hitFlags != 0) {
        saucer_hit_piece = actor->piece;
        if (actor->hitFlags & 2) {
            actor->look.radius = 0;
            work->way.vx = actor->hitVelocityX >> 12;
            work->way.vz = actor->hitVelocityZ >> 12;
            SET_TURN(&work->screen, 0x100);
            ApplyMatrix(&work->screen, &work->way, (VECTOR *)work->screen.t);
            actor->velocity.x = work->screen.t[0] << 12;
            actor->velocity.y = -0x28000;
            actor->velocity.z = work->screen.t[2] << 12;
            actor->look.move = ThrowSlopeSnowball;
            SET_TURN(&work->screen, 0xF00);
            ApplyMatrix(&work->screen, &work->way, (VECTOR *)work->screen.t);
            moogle->velocity.x = work->screen.t[0] << 12;
            moogle->velocity.y = -0x28000;
            moogle->velocity.z = work->screen.t[2] << 12;
            moogle->look.move = ThrowSlopeSnowball;
            moogle->look.model = 202;
            moogle->look.secondModel = 208;
            PlaySnowboardSound(3, 309, 0);
        } else {
            actor->timer = 1;
        }
    }
    work->way.vx = 0;
    work->way.vy = 0;
    shift = actor->look.values[BALL_ANGLE_SHIFT];
    work->way.vz = rcos(actor->counter++ << shift);
    actor->look.turn.vz = rsin(actor->counter << shift);
    actor->look.turn.pad = 0;
    SET_TURN(&work->screen, (s16)(actor->look.turn.vy + 0x400));
    ApplyMatrixSV(&work->screen, &work->way, &work->way);
    shift = actor->look.values[BALL_SPEED_SHIFT];
    actor->look.place.x += work->way.vx << shift;
    moogle->look.place.x = actor->look.place.x;
    actor->look.place.z += work->way.vz << shift;
    moogle->look.place.z = actor->look.place.z;
    moogle->look.secondModel = GetRunningMoogleModel((s16)(moogle->counter++ >> 2));
}

/*
 * @routine snobo2 800B192C ThrowSlopeSnowball
 * WHAT IT DOES: Lets the snowball or its moogle fly off, turning over. After 61 frames it flickers for 31 and goes.
 * HOW: It keeps the movement it got and falls faster by a pixel a frame, with one turn over in 32 frames. Its piece
 *      is set to the rider's in each frame, so it is not taken out when he has passed it.
 * Entry: the actor. Exit: the actor is free at the end.
 */
void ThrowSlopeSnowball(StoryActor *actor)
{
    if (actor->timer++ > 60 && actor->fadeFrames++ > 30) {
        actor->isUsed = 0;
    } else {
        actor->piece = saucer_piece_in_course;
        actor->look.place.x += actor->velocity.x;
        actor->velocity.y += 0x1000;
        actor->look.place.y = actor->velocity.y + actor->look.place.y;
        actor->look.place.z += actor->velocity.z;
        actor->look.turn.vx += 128;
        actor->look.turn.pad = 0;
    }
}
