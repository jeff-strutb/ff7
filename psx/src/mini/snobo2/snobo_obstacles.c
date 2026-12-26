/* The same code as mini/snobo/obstacles.c, with the addresses of snobo2 (tools/clone.py). */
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
void ThrowDomePiece(StoryActor *actor);
void PlaySnowboardSound(s32 channel, s32 sound, s32 volume);
void FellCourse1Tree(StoryActor *actor);
void FadeStorySnowman(StoryActor *actor);
void FellCourse2Tree(StoryActor *actor);

/*
 * @routine snobo2 800B01EC ThrowDomePiece
 * WHAT IT DOES: Lets a piece of a dome fly for 41 frames, then flicker and go.
 * HOW: It falls faster by the same amount every frame. It goes on flying while it flickers.
 * Entry: the actor. Exit: the actor is free at the end.
 */
void ThrowDomePiece(StoryActor *actor)
{
    if (actor->timer++ > 40 && actor->fadeFrames++ > 30) {
        actor->isUsed = 0;
    } else {
        actor->look.place.x += actor->velocity.x;
        actor->look.place.y += actor->velocity.y;
        actor->look.place.z += actor->velocity.z;
        actor->velocity.y += 0x1000;
    }
}

/*
 * @routine snobo2 800B2534 UpdateStoryTree
 * WHAT IT DOES: Waits until the rider hits the tree. A hard hit fells it, a soft one lets it go.
 * HOW: A hard hit is one at a speed above 256: it cannot be hit again, a sound comes at full volume and the next
 *      routine tips it over. A soft one goes straight to the routine that takes it away.
 * Entry: the actor. Exit: its next routine, once it was hit.
 */
void UpdateStoryTree(StoryActor *actor)
{
    if (actor->hitFlags != 0) {
        if (actor->hitFlags & 2) {
            actor->look.radius = 0;
            actor->look.move = FellCourse1Tree;
            PlaySnowboardSound(1, 268, 127);
        } else {
            actor->look.move = FadeStorySnowman;
        }
    }
}

/*
 * @routine snobo2 800B2794 WaitForHitOnCourse2Tree
 * WHAT IT DOES: Waits until the rider hits the tree. A hard hit fells it, a soft one lets it go.
 * HOW: A hard hit is one at a speed above 256: it cannot be hit again, a sound comes at full volume and the next
 *      routine tips it over. A soft one goes straight to the routine that takes it away.
 * Entry: the actor. Exit: its next routine, once it was hit.
 */
void WaitForHitOnCourse2Tree(StoryActor *actor)
{
    if (actor->hitFlags != 0) {
        if (actor->hitFlags & 2) {
            actor->look.radius = 0;
            actor->look.move = FellCourse2Tree;
            PlaySnowboardSound(1, 268, 127);
        } else {
            actor->look.move = FadeStorySnowman;
        }
    }
}

/*
 * @routine snobo2 800B2D0C UpdateStoryRock
 * WHAT IT DOES: Waits until the rider hits the rock, then lets it go. After a hard hit it cannot be hit again.
 * HOW: A hard hit is one at a speed above 256, and only that one sounds. The next routine is the same after both.
 * Entry: the actor. Exit: its next routine, once it was hit.
 */
void UpdateStoryRock(StoryActor *actor)
{
    if (actor->hitFlags != 0) {
        if (actor->hitFlags & 2) {
            actor->look.radius = 0;
            PlaySnowboardSound(2, 268, 0);
        }
        actor->look.move = FadeStorySnowman;
    }
}
