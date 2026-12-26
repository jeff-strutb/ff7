/* The magic Death: a reaper comes out of the smoke, swings its scythe through one target or all of them, and goes again. */
#ifndef DEATH_H
#define DEATH_H

#include "../m_hado/attack_effects.h"

#define REAPER 3                        /* the reaper's place among the actors */
#define SCYTHE_PART 6                   /* the part of the reaper that holds the scythe */
#define TRAIL_LENGTH 8                  /* so many places of the scythe are remembered */
#define EDGE_POINTS 9
#define EDGE_STEPS (EDGE_POINTS - 1)
#define PUFFS 144                       /* so many puffs of smoke can be there at once */

/* The matrix of the scythe's part as the reaper is drawn. */
#define SCYTHE_MATRIX ((MATRIX *)&battleModels[REAPER].unk170[4 + SCYTHE_PART * 0x34])
/* What an actor is doing. */
#define ACTION_KIND(actor) (battleModels[actor].unk014[0xF])
/* A colour that is kept as one word, for the library. */
#define COLOUR(word) ((CVECTOR *)&(word))

/* Where the scythe was in one frame. */
typedef struct {
    SVECTOR inner;              /* 00: one end of the blade */
    SVECTOR outer;              /* 08: the other; the pad is 1 while the entry counts */
    VECTOR way;                 /* 10: from the reaper to the blade, at length one */
} TrailPoint;

typedef struct {
    SVECTOR inner;              /* 00 */
    SVECTOR outer;              /* 08 */
} SweepEdge;

/* Working memory for the trail, in the fast RAM. */
typedef struct {
    s32 unk00;                  /* 00 */
    s32 cue;                    /* 04 */
    s32 depth;                  /* 08 */
    s32 flag;                   /* 0C */
    SVECTOR inner;              /* 10 */
    SVECTOR outer;              /* 18 */
    SVECTOR fromInner;          /* 20 */
    SVECTOR fromOuter;          /* 28 */
    u32 screen[10];             /* 30 */
    s32 depths[10];             /* 58 */
    u32 lastScreen[10];         /* 80 */
    s32 lastDepths[10];         /* A8 */
    s32 lastDepth;              /* D0 */
    s32 baseColour;             /* D4 */
    s32 colour;                 /* D8 */
    s32 lastColour;             /* DC */
    s32 innerDistance;          /* E0 */
    s32 outerDistance;          /* E4 */
    s32 innerStep;              /* E8 */
    s32 outerStep;              /* EC */
    MATRIX turn;                /* F0 */
    VECTOR way;                 /* 110 */
    VECTOR nextWay;             /* 120 */
    VECTOR axis;                /* 130 */
} TrailWork;

#define TRAIL_WORK ((TrailWork *)0x1F800000)

/* How the stage is faded behind an effect. effect_more.h knows only the parts of its colour. */
typedef struct {
    u8 red, green, blue;        /* 00: the colour it goes to */
    u8 unk03;                   /* 03 */
    s16 level;                  /* 04: how far, 0x1000 is all */
} StageFade;

#define STAGE_FADE ((StageFade *)&stage_colour_red)

extern u8 death_textures[];
extern SVECTOR death_blade_inner_point;
extern SVECTOR death_blade_outer_point;
extern VECTOR death_straight_way;
extern SpriteFrameRequest death_spreading_request;
extern TintedSpriteRequest death_sinking_request;
extern SpriteFrameRequest death_gathering_request;
extern void *death_packet_pointer;
extern MovingEffectTask *death_buffer_task;
extern s32 death_targets;
extern s32 death_actor;
extern SVECTOR death_reaper_place;
extern s32 death_trail_newest;
extern s32 death_trail_oldest;
extern s32 death_trail_count;
extern TrailPoint death_trail[16];
extern s32 death_next_puff;
extern SVECTOR death_puffs[PUFFS];
extern VECTOR death_way;
extern SVECTOR death_targets_middle;
extern SweepEdge death_sweep_edges[128];
extern SVECTOR death_edge_points[EDGE_POINTS];

extern s32 RotTransPers(SVECTOR *place, u32 *screen, s32 *cue, s32 *flag);
extern MATRIX *TransposeMatrix(MATRIX *m, MATRIX *result);
extern MATRIX *MulMatrix0(MATRIX *a, MATRIX *b, MATRIX *result);
extern void SetDrawMode(DR_MODE *packet, s32 onScreen, s32 dither, s32 texturePage, RECT *window);

extern void DeathPacketBufferTask(void);
extern s32 AngleBetweenVectors(VECTOR *from, VECTOR *to, VECTOR *axis);
extern void BuildAxisAngleMatrix(s32 angle, MATRIX *m, VECTOR *axis);
extern void DrawDeathScytheTrail(s32 growing);
extern void DrawDeathSweep(s32 growing);
extern void RunDeathReaperOnOne(void);
extern void RunDeathReaperOnAll(void);
extern void RunDeathSmoke(void);

#endif
