/* The records and globals the parts of the summon Kjata share. */
#ifndef KJATA_H
#define KJATA_H

#include "../effect_more.h"

#define SUMMON_ACTOR 3                  /* the summon's place among the actors */
#define SHELL_FACES 280                 /* the triangles the shell round the summon is made of */
#define TRAIL_LIGHTS 160
#define CIRCLE_Z -5000                  /* where the summon stands, seen from the middle of the stage */

/* The byte at 25 of an actor's record. Its bit 10 takes the shadow away. */
#define DISPLAY_FLAGS(body) ((body)->unk000[0x25])
#define ACTOR_NO_SHADOW 0x10

/* One piece of the lightning that comes down on the summon. */
typedef struct {
    u8 parent;                  /* 00: the piece it hangs on, 0 for the first of a bolt */
    u8 picture;                 /* 01: which part of the texture; LIGHTNING_TIP for the last piece */
    u8 trunk;                   /* 02: which bolt it is the first piece of */
    u8 sparkFrame;              /* 03: not 0 on the piece that throws sparks */
    s16 radius;                 /* 04: how far it swings */
    s16 width;                  /* 06 */
    s16 angle0;                 /* 08: the two turns of its swing */
    s16 angle1;                 /* 0A */
    s16 x, y, z;                /* 0C */
    s16 unk12;                  /* 12 */
} LightningPiece;

#define LIGHTNING_TIP 0x10

/* How the first piece of a bolt swings. */
typedef struct {
    s16 turn0, turn1;           /* 00 */
    s16 swing;                  /* 04 */
    s16 swingTurn;              /* 06 */
    s16 thickness;              /* 08 */
    s16 thicknessTurn;          /* 0A */
} LightningTrunk;

/* The corners of a piece of a texture, each as one halfword. */
typedef struct {
    u16 uv0, uv1, uv2, uv3;
} TextureCorners;

/* The three corners of a triangle cut out of the lightning's texture. */
typedef struct {
    u16 uv[3];
} TriangleCut;

/* One light of the trail the jumping lights leave behind. */
typedef struct {
    s16 active;                 /* 00 */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
} TrailLight;

/* A textured triangle and quad with their colours, points and corners as words. */
typedef struct {
    u32 tag, colour;
    u32 point0, uv0;
    u32 point1;
    u16 uv1, texturePage;
    u32 point2;
    u16 uv2, pad2;
} PsxTexturedTriangle;

typedef struct {
    u32 tag, colour;
    u32 point0, uv0;
    u32 point1, uv1;
    u32 point2;
    u16 uv2, pad2;
    u32 point3;
    u16 uv3, pad3;
} PsxTexturedQuad;

/* Working memory in the fast RAM, one record for each kind of task. */
typedef struct {
    SVECTOR corners[4];         /* 00 */
    u8 unk20[0x30];             /* 20 */
    s32 depth;                  /* 50 */
    s32 cue;                    /* 54 */
    s32 flag;                   /* 58 */
} LightningDrawWork;

typedef struct {
    SVECTOR way;                /* 00 */
    SVECTOR turn;               /* 08 */
    MATRIX matrix;              /* 10 */
} LightningGrowWork;

typedef struct {
    SVECTOR turn;               /* 00 */
    VECTOR scale;               /* 08 */
    MATRIX view;                /* 18 */
    MATRIX own;                 /* 38 */
} ShellWork;

typedef struct {
    SVECTOR turn;               /* 00 */
    MATRIX view;                /* 08 */
    MATRIX own;                 /* 28 */
} GatheringWork;

typedef struct {
    VECTOR side0;               /* 00 */
    VECTOR side1;               /* 10 */
    VECTOR normal;              /* 20 */
} NormalWork;

typedef struct {
    VECTOR scale;               /* 00 */
    MATRIX matrix;              /* 10 */
} ScaledModelWork;

typedef struct {
    MATRIX matrix;              /* 00 */
    s32 flag;                   /* 20 */
    SpriteFrameRequest sprite;  /* 24 */
} TrailWork;

typedef struct {
    SVECTOR way;                /* 00 */
    VECTOR apart;               /* 08 */
} WayWork;

typedef struct {
    VECTOR place;               /* 00 */
    s32 flag;                   /* 10 */
} PlaceWork;

/* The program's data. */
extern s32 kjata_textures[];
extern SVECTOR shell_ways[];
extern MATRIX summon_space;
extern SVECTOR summon_turn;
extern ModelDrawRequest shell_request;
extern MATRIX shell_place;
extern MATRIX summon_view;
extern SVECTOR *shell_normals;
extern SVECTOR *shell_piece_ways;
extern SVECTOR *lightning_piece_places;
extern TriangleCut *lightning_cuts;

extern void DpqColor(CVECTOR *colour, s32 part, CVECTOR *result);
extern s32 VectorNormalS(VECTOR *v, SVECTOR *unit);
extern void OuterProduct0(VECTOR *a, VECTOR *b, VECTOR *result);
extern s32 RotAverage4(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, u32 *sa, u32 *sb, u32 *sc, u32 *sd, s32 *cue, s32 *flag);

extern MATRIX *PlaceKjataBillboard(SVECTOR *place, s16 size, s32 nearer);
extern s32 EaseKjataValue(s32 value, s32 curve);

extern void *DrawKjataLightningShell(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, SVECTOR *from, SVECTOR *to, TriangleCut *cut,
    s16 part, s16 fade, MATRIX *view, MATRIX *own);
extern void *DrawKjataClosingShell(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, SVECTOR *way, TriangleCut *cut,
    s16 part, s16 fade, MATRIX *view, MATRIX *own);
extern void *DrawKjataBurstingShell(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, SVECTOR *way,
    s16 part, s16 fade, MATRIX *view, MATRIX *own);
extern void *DrawKjataGatheringLights(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, SVECTOR *way,
    s16 part, MATRIX *view, MATRIX *own, SpriteFrameRequest *sprite);
extern void StartKjataStageColour(CVECTOR *colour, s32 frames);
extern void StartKjataLightning(void);
extern void RunKjataLightning(void);
extern void StartKjataFlashes(void);
extern void MeasureKjataShell(void);
extern void RunKjataShell(void);
extern void StartKjataRays(void);
extern void RunKjataShellFlash(void);
extern void RunKjataGatheringLights(void);
extern void RunKjataGroundGlow(void);
extern void StartKjataGroundBursts(void);
extern void ClearKjataTrailLights(void);
extern void RunKjataTrailLights(void);
extern void StartKjataJumpingLights(void);
extern void RunKjataCircle(void);
extern void StartKjataCircleRays(void);
extern void StartKjataGlints(void);
extern void RunKjataGroundWave(void);

#endif
