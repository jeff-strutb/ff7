/* The same code as mini/snobo/snowmen.c, with the addresses of snobo2 (tools/clone.py). */
#include "ff7.h"
typedef struct { s32 x, y, z; } Place;
void PlaySnowboardSound(s32 channel, s32 sound, s32 volume);
typedef struct StoryActor StoryActor;
typedef struct {
    s16 model;
    s16 secondModel;            /* drawn at the same place, 0 for none */
    s16 scaleShift;             /* how often its size is doubled */
    s16 unk06;
    s32 drawMode;               /* how the model is coloured, */
    s32 drawValue;              /* and the value that goes with it */
    s16 radius;                 /* distance at which it is hit, 0 when it cannot be */
    s16 height;                 /* height up to which it is hit */
    s16 lowHeight;              /* height above which a hit is one from above */
    u8 hitSteps[4];             /* the rider's step after a hit: slow, slow from above, fast, fast from above */
    SVECTOR turn;               /* the fourth value is set while the matrix fits the turns */
    s16 unk22;
    Place place;                /* a pixel is 0x1000 */
    s32 floor;                  /* height of the ground under it */
    void (*move)(StoryActor *actor);
    s32 values[4];              /* for its routine */
} ActorStart;
struct StoryActor {
    u8 isUsed;
    u8 hitFlags;                /* 1: the rider touches it, 2: he does so at a speed above 256 */
    s16 piece;                  /* the piece of the course it stands on */
    ActorStart look;
    MATRIX turnMatrix;
    Place velocity;             /* movement per frame */
    s32 goal;                   /* which of two places it goes to */
    s32 hitVelocityX;           /* the rider's movement when he hit it */
    s32 hitVelocityZ;
    s16 timer;
    s16 counter;
    s16 extraCount;
    s16 fadeFrames;             /* with an odd number it is not drawn */
};
extern s16 saucer_hit_piece;
void UpdateSlopeSnowman(StoryActor *actor);
void ThrowSlopeSnowman(StoryActor *actor);
void FadeStorySnowman(StoryActor *actor);
extern s16 saucer_piece_in_course;
extern s32 rsin(s32 angle);
void WobbleSlopeBigSnowman(StoryActor *actor);
void SwaySlopeBigSnowman(StoryActor *actor);

/*
 * @routine snobo2 800ADD64 UpdateSlopeSnowman
 * WHAT IT DOES: Waits until the rider hits the snowman. A fast rider throws it up the slope, a slow one lets it go.
 * HOW: The piece it stood on is kept, so that a balloon near it goes up.
 * Entry: the actor. Exit: its next routine, once it was hit.
 */
inline void UpdateSlopeSnowman(StoryActor *actor)
{
    if (actor->hitFlags != 0) {
        saucer_hit_piece = actor->piece;
        if (actor->hitFlags & 2) {
            actor->velocity.x = actor->hitVelocityX;
            actor->velocity.y = -0x28000;
            actor->velocity.z = actor->hitVelocityZ;
            PlaySnowboardSound(3, 240, 0);
            actor->look.radius = 0;
            actor->look.move = ThrowSlopeSnowman;
        } else {
            actor->look.move = FadeStorySnowman;
        }
    }
}

/*
 * @routine snobo2 800ADDFC ThrowSlopeSnowman
 * WHAT IT DOES: Lets a snowman fly that was hit, until it is below the ground.
 * HOW: It counts as standing on the rider's piece, so that it is not taken out. It turns over, and flickers on its
 *      way down.
 * Entry: the actor. Exit: the actor is free at the end.
 */
void ThrowSlopeSnowman(StoryActor *actor)
{
    if (actor->look.place.y > actor->look.floor) {
        actor->isUsed = 0;
    } else {
        actor->piece = saucer_piece_in_course;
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
 * @routine snobo2 800AE0B0 WobbleSlopeBigSnowman
 * WHAT IT DOES: Lets a big snowman wobble for 121 frames, flicker for 31 and go.
 * HOW: Its lean is a sine of a sine.
 * Entry: the actor. Exit: the actor is free at the end.
 */
void WobbleSlopeBigSnowman(StoryActor *actor)
{
    actor->look.turn.vx = -rsin(rsin(actor->timer * 32) >> 4) >> 3;
    actor->look.turn.pad = 0;
    if (actor->timer++ > 120 && actor->fadeFrames++ > 30) {
        actor->isUsed = 0;
    }
}

/*
 * @routine snobo2 800AE138 SwaySlopeBigSnowman
 * WHAT IT DOES: Lets a big snowman sway from side to side.
 * HOW: Its lean is a sine of a sine. It goes to about 17 degrees on either side and comes round every 128 frames.
 * Entry: the actor. Exit: its lean.
 */
void SwaySlopeBigSnowman(StoryActor *actor)
{
    actor->look.turn.vz = rsin(rsin(actor->counter++ * 32) >> 4) >> 3;
    actor->look.turn.pad = 0;
}

/*
 * @routine snobo2 800B43C8 FadeStorySnowman
 * WHAT IT DOES: Lets whatever has been hit stand for 61 more frames, flicker for 31 and go.
 * HOW: The time goes up to above 60, then the flicker count, which hides it in every other frame, up to above 30.
 * Entry: the actor. Exit: the actor is free at the end.
 */
void FadeStorySnowman(StoryActor *actor)
{
    if (actor->timer++ > 60 && actor->fadeFrames++ > 30) {
        actor->isUsed = 0;
    }
}
