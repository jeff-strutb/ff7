/* The same code as mini/snobo/snowmen.c, with the addresses of snobo (tools/clone.py). */
#include "ff7.h"
typedef struct { s32 x, y, z; } Place;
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
void FadeStoryDome(StoryActor *actor);
void FadeStoryRock(StoryActor *actor);
void FadeStoryMoogle(StoryActor *actor);

/*
 * @routine snobo 800AC2A8 FadeStoryDome
 * WHAT IT DOES: Lets a dome of snow stand for 61 more frames, flicker for 31 and go.
 * HOW: The time goes up to above 60, then the flicker count, which hides it in every other frame, up to above 30.
 * Entry: the actor. Exit: the actor is free at the end.
 */
void FadeStoryDome(StoryActor *actor)
{
    if (actor->timer++ > 60 && actor->fadeFrames++ > 30) {
        actor->isUsed = 0;
    }
}

/*
 * @routine snobo 800AC820 FadeStoryRock
 * WHAT IT DOES: Lets a rock stand for 61 more frames, flicker for 31 and go.
 * HOW: The time goes up to above 60, then the flicker count, which hides it in every other frame, up to above 30.
 * Entry: the actor. Exit: the actor is free at the end.
 */
void FadeStoryRock(StoryActor *actor)
{
    if (actor->timer++ > 60 && actor->fadeFrames++ > 30) {
        actor->isUsed = 0;
    }
}

/*
 * @routine snobo 800ACDE4 FadeStoryMoogle
 * WHAT IT DOES: Lets a moogle stand for 61 more frames, flicker for 31 and go.
 * HOW: The time goes up to above 60, then the flicker count, which hides it in every other frame, up to above 30.
 * Entry: the actor. Exit: the actor is free at the end.
 */
void FadeStoryMoogle(StoryActor *actor)
{
    if (actor->timer++ > 60 && actor->fadeFrames++ > 30) {
        actor->isUsed = 0;
    }
}
