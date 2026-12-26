/* What the throw of Cid's weapons works with, and the two bands of light that wind around the way of the Spirit Lance. */
#ifndef SPIRIT_LANCE_H
#define SPIRIT_LANCE_H

#include "../m_wpba/weapon_throw.h"

#define TRAILS 2
#define TRAIL_POINTS 24

/* The last points of a trail. They go round in a list. */
typedef struct {
    s32 nextSlot;               /* 00: slot that is written next */
    s32 oldestSlot;             /* 04 */
    s32 pointCount;             /* 08 */
    SVECTOR *points[TRAIL_POINTS];           /* 0C */
} SpiritLanceTrailRing;

/* Colours, turn and width of a trail. A roll is a turn about the way of the flight. */
typedef struct {
    u8 brightRed, brightGreen, brightBlue;   /* 00: at the lance */
    u8 unk03;                   /* 03 */
    CVECTOR darkColour;         /* 04: at the end of the trail */
    s32 startRoll;              /* 08: the two trails are half a circle apart */
    s32 rollStep;               /* 0C: added in each frame */
    s32 sectionRoll;            /* 10: added from piece to piece */
    s32 unk14;                  /* 14 */
    s32 startOffset;            /* 18: distance from the way of the lance at the front */
    s32 sectionOffset;          /* 1C: added from piece to piece */
    s32 unk20;                  /* 20 */
    s32 startWidth;             /* 24: half the angle the band covers at the front */
    s32 sectionWidth;           /* 28: added from piece to piece */
    s32 unk2C;                  /* 2C */
    s32 backShift;              /* 30: how far the trail is moved along the flight */
} SpiritLanceTrailLook;

/* Working memory for a band that is drawn piece by piece, in the fast RAM. */
typedef struct {
    s32 unk00;                  /* 00 */
    s32 cue;                    /* 04: what the projection gives beside the depth */
    s32 depth;                  /* 08 */
    s32 flag;                   /* 0C */
    SVECTOR corner0;            /* 10: where the lance is */
    SVECTOR corner1;            /* 18: where it was */
    SVECTOR corner2;            /* 20: the middle of both */
    SVECTOR unk28;              /* 28 */
    SVECTOR start;              /* 30: one edge of the band */
    SVECTOR end;                /* 38: the other edge */
    u32 edgeScreenA;            /* 40 */
    u32 edgeScreenB;            /* 44 */
    u32 lastEdgeScreenA;        /* 48 */
    u32 lastEdgeScreenB;        /* 4C */
    s32 lastEdgeDepth;          /* 50 */
    u32 darkColour;             /* 54 */
    u32 edgeColour;             /* 58 */
    u32 lastEdgeColour;         /* 5C */
    s32 offset;                 /* 60: from the way of the flight */
    s32 unk64;                  /* 64 */
    s32 width;                  /* 68 */
    s32 unk6C;                  /* 6C */
    SVECTOR turn;               /* 70: vz is the roll */
    MATRIX aim;                 /* 78: turns the model's axis to the flight */
    MATRIX roll;                /* 98 */
    VECTOR along;               /* B8: the direction of the flight */
    VECTOR axis;                /* C8 */
} RibbonWork;

#define RIBBON ((RibbonWork *)0x1F800000)

extern s32 spirit_lance_model[];
extern VECTOR cid_throw_model_axis;
extern void *cid_packet_pointer;
extern s32 cid_throw_target;
extern s32 cid_throw_thrower;
extern SVECTOR cid_throw_target_place;
extern SVECTOR cid_throw_start_place;
extern VECTOR cid_throw_facing;
extern VECTOR cid_throw_direction;
extern s32 *cid_throw_model;
extern s32 cid_throw_motion;
extern SVECTOR spirit_lance_place;
extern SVECTOR cid_throw_last_place;
extern SpiritLanceTrailRing spirit_lance_trail_rings[TRAILS];
extern SVECTOR spirit_lance_trail_points[TRAILS][TRAIL_POINTS];
extern SpiritLanceTrailLook spirit_lance_trail_looks[TRAILS];

extern void DpqColor(u32 *colour, s32 part, u32 *result);

extern s32 AngleBetweenVectors(VECTOR *from, VECTOR *to, VECTOR *axis);
extern void BuildAxisAngleMatrix(s32 angle, MATRIX *m, VECTOR *axis);
extern void ProjectSpiritLanceTrailEdge(RibbonWork *ribbon, SVECTOR *edgeA, SVECTOR *edgeB);
extern void AddSpiritLanceTrailPoint(SpiritLanceTrailRing *ring, SVECTOR *point);
extern void ClearSpiritLanceTrails(void);
extern void DrawSpiritLanceTrail(void);
extern void StartCidWeaponThrow(s32 targets, s32 thrower);

#endif
