/* The same code as mini/snobo/falling_things.c, with the addresses of snobo2 (tools/clone.py). */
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
void FadeFallenIce(StoryActor *actor);

/*
 * @routine snobo2 800B3370 FadeFallenIce
 * WHAT IT DOES: Leaves fallen ice on the ground for its time, lets it flicker for 31 frames and go.
 * HOW: Its time counts down first; a hit at a speed above 256 in that time sounds, and it cannot be hit again. With
 *      the time over nothing hits it any more, and a second count hides it in every other frame until it is above 30.
 * Entry: the actor. Exit: the actor is free at the end.
 */
void FadeFallenIce(StoryActor *actor)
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
