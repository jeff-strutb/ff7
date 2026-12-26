/* The records and globals the parts of the summon Hades share. */
#ifndef HADES_H
#define HADES_H

#include "../effect.h"

#define SUMMON_SCALE 0xE00             /* of Hades himself and of what is his; 0x1000 is 1 */
#define SUMMON_ACTOR 3                  /* the summon's place among the actors */

/* These would serve other programs too. */

/* A running effect task with every value on its own. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 stepX;                  /* 0C */
    s16 stepY;                  /* 0E: often an angle */
    s16 stepZ;                  /* 10 */
    s16 valueB;                 /* 12: often how fast that angle grows */
    s16 valueC;                 /* 14 */
    s16 stepC;                  /* 16 */
    s16 valueD;                 /* 18 */
    s16 stepD;                  /* 1A */
    s16 valueE;                 /* 1C: often which one of several it is */
    s16 valueF;                 /* 1E */
} ShownEffectTask;

#define RUNNING_TASK ((ShownEffectTask *)&effect_tasks[current_effect_task])
#define START_TASK(run) ((ShownEffectTask *)&effect_tasks[StartEffectTask(run)])

/* The distance from an actor's middle to its outside. */
#define BODY_RADIUS(actor) (*(s16 *)&battleModels[actor].unk008[0xA])

/* What the battle is told while an effect runs. */
typedef struct {
    s16 target;                 /* 00 */
    s16 unk02;                  /* 02 */
    s16 x, y, z;                /* 04 */
    s16 unk0A;                  /* 0A */
    s32 *data;                  /* 0C */
    s16 angle;                  /* 10 */
    s16 unk12;                  /* 12 */
} EffectMessage;

/* A request for an animated sprite whose colour is set byte by byte. */
typedef struct {
    SpriteAnimation *animation; /* 00 */
    CVECTOR colour;             /* 04 */
    u16 frame;                  /* 08 */
    s16 palette;                /* 0A */
} TintedSpriteRequest;

/* Colour and kind of such a request, set as one word. */
#define setSpriteColour(request, c) (*(u32 *)&(request).colour = (c))

/* The stack goes to the end of the fast RAM while a mesh is drawn, and back. */
#define SetFastStack(top) \
    __asm__ volatile("move $8,%0" : : "r"(top) : "$8", "memory"); \
    __asm__ volatile("sw $29,0($8)" : : : "$8", "memory"); \
    __asm__ volatile("addiu $8,$8,-4" : : : "$8", "memory"); \
    __asm__ volatile("move $29,$8" : : : "$8", "memory")
#define ResetStack() \
    __asm__ volatile("addiu $29,$29,4" : : : "$8", "memory"); \
    __asm__ volatile("lw $29,0($29)" : : : "$8", "memory")
#define FAST_STACK_TOP 0x1F8003FC

extern s32 SquareRoot0(s32 n);
extern s32 VectorNormal(VECTOR *v, VECTOR *unit);
extern VECTOR *ApplyMatrix(MATRIX *m, SVECTOR *v, VECTOR *result);
extern VECTOR *ApplyMatrixLV(MATRIX *m, VECTOR *v, VECTOR *result);
extern MATRIX *MulMatrix2(MATRIX *a, MATRIX *b);
extern void DpqColor(CVECTOR *colour, s32 part, CVECTOR *result);

extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern EffectMessage *NewEffectMessage(s32 kind);

/* From here on the records are this summon's own. */

/* A colour, whole or by its parts. */
typedef union {
    u32 word;
    CVECTOR part;
} Shade;

/* The colours of one edge of a ribbon, from its new end to its old one. */
typedef struct {
    Shade end;                  /* 00 */
    Shade start;                /* 04 */
    Shade now;                  /* 08: where the ribbon is drawn */
    Shade last;                 /* 0C: one piece before */
} RibbonShades;

typedef union {
    u16 word;
    struct { u8 u, v; } at;
} TexturePoint;

/* The working memory of the meshes and ribbons, at the start of the fast RAM. */
typedef struct {
    s32 *model;                 /* 000 */
    u32 *order;                 /* 004 */
    s32 shift;                  /* 008: taken from 14 to make a depth coarser */
    void *packet;               /* 00C */
    s32 texturePage;            /* 010 */
    s32 facing;                 /* 014 */
    s32 unk018;                 /* 018 */
    s32 depth;                  /* 01C */
    s32 lastDepth;              /* 020: of the ribbon's edge before */
    s32 flag;                   /* 024 */
    SVECTOR corners[4];         /* 028: of a face; for a ribbon the way to its two sides and the point it goes through */
    SVECTOR edge[4];            /* 048: the ribbon's points across */
    u32 screen[8];              /* 068: the same on the screen */
    u32 lastScreen[8];          /* 088: those of the edge before */
    RibbonShades outer;         /* 0A8 */
    RibbonShades inner;         /* 0B8 */
    SVECTOR turn;               /* 0C8 */
    MATRIX matrix;              /* 0D0 */
    u8 unk0F0[0x20];            /* 0F0 */
    VECTOR sides[2];            /* 110: two sides of a triangle */
    TexturePoint uv[4];         /* 130 */
    Shade ringColour;           /* 138 */
    Shade nextRingColour;       /* 13C */
} HadesWork;

#define FAST_WORK ((HadesWork *)0x1F800000)
#define FAST_MODEL_REQUEST ((ModelDrawRequest *)0x1F800000)

/* The last points something went through; a ribbon is drawn along them. */
#define TRAILS 32
#define TRAIL_POINTS 64

typedef struct {
    s32 next;                   /* 000: where the next point goes */
    s32 first;                  /* 004: the oldest point */
    s32 count;                  /* 008 */
    s32 size;                   /* 00C: how many it may hold */
    s32 last;                   /* 010: the newest point */
    SVECTOR *points[TRAIL_POINTS];      /* 014 */
} HadesTrail;

/* The wall of light is a ring of 32 sides. */
#define WALL_SIDES 32

typedef struct {
    s16 x, y, z;                /* 0 */
    s16 depth;                  /* 6 */
} WallPoint;

/* A cloud of dust or smoke on the ground, at a pillar or over the cauldron. */
typedef struct {
    s16 active;                 /* 00 */
    s16 frame;                  /* 02 */
    s16 x, y, z;                /* 04 */
    s16 shrink;                 /* 0A */
    s16 stepX, stepY, stepZ;    /* 0C */
    s16 fall;                   /* 12: added to stepY */
    s16 colour;                 /* 14 */
    s16 size;                   /* 16 */
} HadesDust;

/* A drop of the spray that shoots out of the cauldron. */
typedef struct {
    s16 active;                 /* 00 */
    s16 frame;                  /* 02 */
    s16 x, y, z;                /* 04 */
    s16 growth;                 /* 0A */
    s16 stepX, stepY, stepZ;    /* 0C */
    s16 fall;                   /* 12: added to stepY */
    s16 red, blue;              /* 14: read as one colour */
    s16 shadeStep;              /* 18 */
    s16 toBlue;                 /* 1A: set while red goes down */
    s16 unk1C;                  /* 1C */
    s16 size;                   /* 1E */
} HadesSpray;

/* A puff of the smoke that covers the enemies. */
typedef struct {
    s16 frame;                  /* 00: 0 for a free place */
    s16 lastFrame;              /* 02 */
    s16 x, y, z;                /* 04 */
    s16 unk0A;                  /* 0A */
    s16 red, blue;              /* 0C: read as one colour */
    s16 shadeStep;              /* 10 */
    s16 toBlue;                 /* 12: set while red goes down */
    s16 slowness;               /* 14: what a current's push is divided by */
    s16 size;                   /* 16 */
} HadesPuff;

#define DUST_SETS 5
#define DUST_CLOUDS 300
#define CAULDRON_CLOUDS 200
#define SPRAY_DROPS 300
#define CLOUD_PUFFS 430

/* All of them lie where the summon's pictures were, once those are in the texture memory. */
typedef struct {
    union {
        HadesDust dust[DUST_SETS][DUST_CLOUDS];         /* 0000: the ground's and one set for each pillar */
        HadesPuff puffs[CLOUD_PUFFS];
    } early;
    HadesDust smoke[CAULDRON_CLOUDS];                   /* 8CA0 */
    HadesSpray spray[SPRAY_DROPS];                      /* 9F60 */
} HadesParticles;

/* The summon's globals. */
extern SpriteAnimation smoke_sprite;
extern s32 glow_model[];
extern s32 ground_mesh[];
extern s32 pillar_mesh[];
extern MATRIX summon_space;
extern MATRIX ground_matrix;
extern SVECTOR summon_turn;
extern HadesParticles *particles;
extern s32 summon_targets;
extern s32 summon_caller;
extern s32 shafts_started;
extern HadesTrail trails[TRAILS];
extern SVECTOR trail_points[TRAILS][TRAIL_POINTS];
extern WallPoint wall_points[];
extern u32 wall_screen_now[];
extern u32 wall_screen_last[];
extern s32 ground_radius;
extern s32 summon_over;
extern MATRIX summon_view;
extern MATRIX ground_view;
extern MATRIX holder_view;
extern MATRIX hades_matrix;
extern MATRIX hades_view;
extern u16 cauldron_palettes[15][16];
extern MATRIX battle_camera_matrix;

extern void *DrawHadesPillar(HadesWork *work, s32 limit);
extern void *DrawHadesGround(HadesWork *work, s32 limit);
extern void *DrawHadesRing(HadesWork *work, s32 part);
extern void DrawHadesBandPiece(HadesWork *work, s32 piece, s32 pieces);
extern void DrawHadesWallPiece(HadesWork *work, s32 piece, s32 pieces, s32 sides);
extern void DrawHadesRibbonPiece(HadesWork *work, s32 piece, s32 pieces);
extern void DrawHadesShaftPiece(HadesWork *work, s32 piece, s32 pieces);
extern void ProjectHadesRibbonEdge(HadesWork *work, SVECTOR *a, SVECTOR *b, SVECTOR *c);
extern void ProjectHadesWallRing(HadesWork *work, s32 sides);
extern void PlaceHadesWallRing(HadesWork *work, SVECTOR *middle, s32 sides, s16 radius);
extern void AddHadesTrailPoint(HadesTrail *trail, SVECTOR *point);

#endif
