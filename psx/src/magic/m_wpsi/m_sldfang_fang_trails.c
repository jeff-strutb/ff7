/* The same code as magic/m_sldfang/fang_trails.c, with the addresses of m_wpsi (tools/clone.py). */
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
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[8];
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[0x17];
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031 */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 attachPart10;            /* 035 */
    u8 attachPart11;            /* 036 */
    u8 attachPart12;            /* 037 */
    u8 unk038[0x12A];
    s16 turnY;                  /* 162 */
    u8 unk164[4];
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} ActorFigure;
extern ActorFigure battleModels[];
extern s32 RotTransPers(SVECTOR *place, u32 *screen, s32 *cue, s32 *flag);
typedef struct {
    u8 unk00[4];                /* 00 */
    s32 cue;                    /* 04 */
    s32 depth;                  /* 08 */
    s32 flag;                   /* 0C */
    SVECTOR fang;               /* 10: where the fangs are now */
    SVECTOR last;               /* 18: the trail's last point */
    SVECTOR middle;             /* 20: between the two */
    u8 unk28[8];                /* 28 */
    SVECTOR edge;               /* 30 */
    SVECTOR otherEdge;          /* 38 */
    u32 screen[2];              /* 40: both edges on the screen */
    u8 unk48[0x48];             /* 48 */
    u32 lastScreen[2];          /* 90: the same of the step before */
    u8 unk98[0x48];             /* 98 */
    s32 lastDepth;              /* E0 */
    u32 colour;                 /* E4 */
    u32 blended;                /* E8: between that and the far colour */
    u32 lastBlended;            /* EC */
    u8 unkF0[0x10];             /* F0 */
    SVECTOR turn;               /* 100 */
    MATRIX matrix;              /* 108 */
    VECTOR back;                /* 128: the way behind him, 0x1000 long */
} FangTrailWork;
#define TRAIL_POINTS 24
typedef struct {
    s32 next;                   /* 00: where the next one goes */
    s32 first;                  /* 04: the oldest */
    s32 count;                  /* 08 */
    SVECTOR *points[TRAIL_POINTS]; /* 0C */
} FangTrail;
void AddSpiritLanceTrailPoint(FangTrail *trail, SVECTOR *point);

/*
 * @routine m_wpsi 801B08B4 ProjectSpiritLanceTrailEdge
 * WHAT IT DOES: Puts the two edges of a trail's step on the screen.
 * HOW: The view must have been set. The depth is that of the first edge.
 * Entry: the work record, the points of both edges. Exit: the work record's screen points and depth.
 */
void ProjectSpiritLanceTrailEdge(FangTrailWork *work, SVECTOR *edge, SVECTOR *otherEdge)
{
    work->depth = RotTransPers(edge, &work->screen[0], &work->cue, &work->flag);
    RotTransPers(otherEdge, &work->screen[1], &work->cue, &work->flag);
}

/*
 * @routine m_wpsi 801B0A8C AddSpiritLanceTrailPoint
 * WHAT IT DOES: Adds a point to a trail.
 * HOW: The points go round in a list. When it is full the oldest one drops out.
 * Entry: the trail, the point. Exit: nothing.
 */
void AddSpiritLanceTrailPoint(FangTrail *trail, SVECTOR *point)
{
    s32 next;
    s32 first;
    s32 count;

    next = trail->next;
    first = trail->first;
    count = trail->count;
    trail->points[next] = point;
    next++;
    count++;
    if (count >= TRAIL_POINTS) {
        count = TRAIL_POINTS;
    }
    if (next >= TRAIL_POINTS) {
        next = 0;
    }
    if (next == first) {
        first++;
        count--;
        if (count < 0) {
            count = 0;
        }
        if (first >= TRAIL_POINTS) {
            first = 0;
        }
    }
    trail->next = next;
    trail->first = first;
    trail->count = count;
}
