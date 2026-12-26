/* The same code as mini/snobo/snow_spray.c, with the addresses of snobo2 (tools/clone.py). */
#include "ff7.h"
#include "gte.h"
#define DrawSnowSpray func_800AAB88_in_snobo_h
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
extern s32 ClearSnowPuffs(void);
extern s32 DrawSnowSpray(Rider *rider, MATRIX *view, void *work, s32 moves);
#undef DrawSnowSpray
#define GTE_STEP(text) __asm__ volatile(text : : : "$12", "$13", "$14", "$15")
#define GTE_COMMAND(text) { \
    GTE_STEP("nop"); \
    GTE_STEP("nop"); \
    GTE_STEP(text); \
}
#undef gte_rtps
#undef gte_rtpt
#undef gte_rt
#undef gte_rtv0
#undef gte_rtir
#undef gte_nclip
#undef gte_avsz3
#undef gte_dpct
#define gte_rtps() GTE_COMMAND("cop2 0x0180001")
#define gte_rtpt() GTE_COMMAND("cop2 0x0280030")
#define gte_rt() GTE_COMMAND("cop2 0x0480012")
#define gte_rtv0() GTE_COMMAND("cop2 0x0486012")
#define gte_rtir() GTE_COMMAND("cop2 0x049E012")
#define gte_nclip() GTE_COMMAND("cop2 0x1400006")
#define gte_avsz3() GTE_COMMAND("cop2 0x158002D")
#define gte_dpct() GTE_COMMAND("cop2 0x0F8002A")
typedef struct {
    s32 isUsed;
    SVECTOR place;              /* the fourth value says how far its lower edge lies below */
    SVECTOR movement;           /* per frame */
    s16 shade;
    s16 fading;                 /* what the shade loses in a frame */
    s16 halfWidth;
    s16 widthGrowth;
    s16 height;
    s16 heightGrowth;
} SnowPuff;
extern SnowPuff snow_puffs[8];
extern s16 next_snow_puff;
extern s32 AddSnowPuff(Rider *rider);

/*
 * @routine snobo2 800ACB2C ClearSnowPuffs
 * WHAT IT DOES: Takes all puffs of snow away.
 * HOW: Clears the mark of use of all eight puffs. The search for a free one begins at the first again.
 * Entry: nothing. Exit: nothing.
 */
s32 ClearSnowPuffs(void)
{
    SnowPuff *puff;
    s32 count;

    next_snow_puff = 0;
    puff = snow_puffs;
    count = 8;
    while (--count != -1) {
        puff->isUsed = 0;
        puff++;
    }
}

/*
 * @routine snobo2 800ACB5C AddSnowPuff
 * WHAT IT DOES: Makes a new puff of snow behind the rider, when he is not too slow.
 * HOW: Takes the next free one, or the last looked at when none is free. A rider who falls hard makes a brighter and
 *      higher one, a fast one a wider one that flies up quickly.
 * Entry: the rider. Exit: snow_puffs, next_snow_puff.
 */
s32 AddSnowPuff(Rider *rider)
{
    SnowPuff *puff;
    s32 index;
    s32 tries;
    s32 shade;

    if (rider->speed >= 128) {
        index = next_snow_puff;
        tries = 8;
        while (snow_puffs[index].isUsed != 0) {
            if (--tries == 0) {
                break;
            }
            index = index + 1 & 7;
        }
        puff = &snow_puffs[index];
        puff->isUsed = 1;
        next_snow_puff = index + 1 & 7;
        shade = (rider->fallStep >> 12) + 128;
        if (shade > 240) {
            shade = 240;
        }
        puff->shade = shade;
        puff->fading = 16;
        puff->halfWidth = 16;
        puff->widthGrowth = (rider->speed >> 8) + (rider->fallStep >> 16);
        puff->height = 16;
        puff->heightGrowth = (rider->speed >> 7) + (rider->fallStep >> 16);
        puff->movement.vx = -(rider->velocity.x >> 14);
        puff->movement.vy = -(rider->speed >> 7) * 3 / 2;
        puff->movement.vz = -(rider->velocity.z >> 14);
        puff->place.vx = 0;
        puff->place.vy = 0;
        puff->place.vz = 0;
        puff->place.pad = 8;
    }
}
