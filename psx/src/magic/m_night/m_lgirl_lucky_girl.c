/* The same code as magic/m_lgirl/lucky_girl.c, with the addresses of m_night (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
#define PlayEffectSound effectSoundWithThreeSounds
#include "ff7.h"
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[0xC];
    s16 transparency;           /* 014: 0 solid, 0x1000 invisible */
    u8 unk016[0x12];
    u8 red, green, blue;        /* 028 */
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031: body parts an effect may hang on */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 unk035[0x133];
    s16 x, y, z;                /* 168 */
    u8 unk16E[0xA2E];
} ActorState;
extern ActorState battleModels[];
extern void PlayEffectSound(s32 kind, s32 pan, ...);
#undef battleModels
#undef PlayEffectSound
typedef struct {
    u8 unk000[0x12];
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    s16 transparency;           /* 014: 0 solid, 0x1000 invisible */
    u8 unk016[0xE];
    u8 pulseTimer;              /* 024 */
    u8 displayFlags;            /* 025 */
    u8 unk026[2];
    u8 red, green, blue;        /* 028 */
    u8 centerPart;              /* 02B */
    u8 unk02C[4];
    u8 attachPart5;             /* 030: a part, where Falling Rock starts */
    u8 unk031[2];
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 attachPart10;            /* 035 */
    u8 unk036[0x12A];
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} ActorLook;
extern ActorLook battleModels[];
#define TRAIL_PLACES 8
typedef struct {
    s32 head;                   /* 00: where the next place goes */
    s32 first;                  /* 04: the oldest one */
    s32 count;                  /* 08 */
    s32 capacity;               /* 0C */
    s32 last;                   /* 10 */
    s32 beforeLast;             /* 14 */
    SVECTOR *points[TRAIL_PLACES]; /* 18 */
} TrailRing;

/*
 * @routine m_night 801B0ECC AddNightmareTrailPlace
 * WHAT IT DOES: Puts a place at the head of a ghost's trail.
 * HOW: The head goes round the ring. When the ring is full, the oldest place is given up.
 * Entry: the ring, the place. Exit: the ring with the place in it.
 */
void AddNightmareTrailPlace(TrailRing *ring, SVECTOR *point)
{
    s32 at;
    s32 first;
    s32 count;
    s32 capacity;

    ring->beforeLast = ring->last;
    ring->last = ring->head;
    at = ring->last;
    first = ring->first;
    count = ring->count;
    capacity = ring->capacity;
    ring->points[at] = point;
    at++;
    count++;
    if (at >= capacity) {
        at = 0;
    }
    if (count >= capacity) {
        count = capacity;
    }
    if (at == first) {
        first++;
        count--;
        if (first >= capacity) {
            first = 0;
        }
    }
    ring->head = at;
    ring->first = first;
    ring->count = count;
    ring->capacity = capacity;
}
