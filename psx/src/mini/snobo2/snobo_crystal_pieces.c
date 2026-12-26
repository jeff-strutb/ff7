/* The same code as mini/snobo/crystal_pieces.c, with the addresses of snobo2 (tools/clone.py). */
#include "ff7.h"
typedef struct { s32 x, y, z; } Place;
typedef struct {
    s32 flags;                  /* 1: he does not move */
    s16 spin;                   /* how fast he spins after a crash, */
    s16 spinNow;                /* and how fast he does it now, */
    s16 spinTime;               /* and for how long he goes on like that */
    s16 turnTime;               /* grows while he turns sharply */
    s16 step;                   /* what he is doing; 0x8000 is set when it is no longer new */
    s16 stepAge;                /* frames since the step began */
    s16 turn;                   /* how far he leans into a turn */
    s16 airFrames;              /* frames since he left the ground */
    s16 speed;
    s32 groundHeight;           /* height of the ground under him */
    s32 landingSwitch[2];
    VECTOR place;               /* a pixel is 0x1000 */
    Place velocity;             /* movement per frame */
    s32 fallStep;               /* how much faster he falls with each frame */
    VECTOR direction;
    s32 unk54[2];
    SVECTOR slope;              /* turns that lay him on the slope */
    SVECTOR tilt;               /* the same as shown, which follow slowly; y is his lean */
    SVECTOR push;               /* how the slope drives him; the fourth value is a shift that weakens it */
    SVECTOR angle;              /* y is the way he looks */
    s32 unk7C[4];
    SVECTOR animationUnread;
    s32 unk94;
    MATRIX screen;              /* his model's matrix */
} Rider;
extern Rider saucer_rider;
void PlaySnowboardSound(s32 channel, s32 sound, s32 volume);
void CheckSlopeCeiling(void);

/*
 * @routine snobo2 800B3AB4 CheckSlopeCeiling
 * WHAT IT DOES: Lets the rider hit the ceiling of the cave on the second course.
 * HOW: He gets step 11, and his movement goes downwards, with at least 64 pixels per frame.
 * Entry: nothing. Exit: the rider's step and movement.
 */
__inline__ void CheckSlopeCeiling(void)
{
    s32 speed;

    saucer_rider.step = 11;
    speed = saucer_rider.velocity.y;
    if (speed < 0) {
        speed = -speed;
    }
    if (speed < 0x40000) {
        speed = 0x40000;
    }
    saucer_rider.velocity.y = speed;
    PlaySnowboardSound(2, 268, 0);
}
