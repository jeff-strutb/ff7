/* What the parts of Nightmare share: the working memory in the fast RAM, the trails of the ghosts, and the program's globals. */
#ifndef NIGHTMARE_H
#define NIGHTMARE_H

#include "../m_raise/spell_calls.h"

#define GHOSTS 4
#define TRAIL_ROOM 20                   /* of these only 8 are used */

/* The working memory in the fast RAM while a mesh is drawn or measured. */
typedef struct {
    s32 *model;                 /* 00 */
    u32 *order;                 /* 04 */
    s32 shift;                  /* 08: taken from 14 to make a depth coarser */
    void *packet;               /* 0C */
    s32 texturePage;            /* 10 */
    s32 facing;                 /* 14 */
    s32 unk18;                  /* 18 */
    s32 depth;                  /* 1C */
    u8 unk20[0x44];             /* 20 */
    SVECTOR corners[4];         /* 64: of a face */
    u8 unk84[0x18];             /* 84 */
    VECTOR start;               /* 9C: the way angles are counted from */
    VECTOR way;                 /* AC: from the middle to a face */
    VECTOR axis;                /* BC: what the one is turned round to become the other */
    u8 unkCC[8];                /* CC */
    CVECTOR darkened;           /* D4: the colour, as dark as a corner asks for */
    u8 unkD8[4];                /* D8 */
    CVECTOR colour;             /* DC */
    CVECTOR nextColour;         /* E0 */
} NightWork;

#define NIGHT_WORK ((NightWork *)0x1F800000)
#define FAST_REQUEST ((ModelDrawRequest *)0x1F800000)

/* The places a ghost has been at, as a ring. */
typedef struct {
    s32 head;                   /* 00: where the next place goes */
    s32 first;                  /* 04: the oldest one */
    s32 count;                  /* 08 */
    s32 capacity;               /* 0C */
    s32 last;                   /* 10 */
    s32 beforeLast;             /* 14 */
    SVECTOR *points[TRAIL_ROOM]; /* 18 */
} GhostTrail;

extern s32 nightmare_whirl_model[];
extern void *nightmare_packet_pointer;
extern s32 nightmare_target;
extern GhostTrail nightmare_ghost_trails[GHOSTS];

extern s32 AngleBetweenVectors(VECTOR *from, VECTOR *to, VECTOR *axis);
extern void BuildAxisAngleMatrix(s32 angle, MATRIX *m, VECTOR *axis);
extern s32 PrepareNightmareWind(NightWork *work);
extern void *DrawNightmareStreak(NightWork *work, s32 part);
extern void AddNightmareTrailPlace(GhostTrail *trail, SVECTOR *point);
extern void UpdateNightmareGhost(void);
extern void UpdateNightmareStreak(void);
extern void UpdateNightmareSpark(void);
extern void UpdateNightmareWhirl(void);

#endif
