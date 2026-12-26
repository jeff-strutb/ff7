/* What the earthquake spells share: the tasks of what is seen, and the ground that breaks into its faces, each of which flies on its own. */
#ifndef QUAKE_H
#define QUAKE_H

#include "../effect_more.h"
#include "gte.h"

#define ACTORS 10
#define ALL 0x1000                      /* the whole of a size, a turn or a part */

/* The running task and a new one, as the record each kind of task has. */
#define RUNNING(type) ((type *)&effect_tasks[current_effect_task])
#define START(type, run) ((type *)&effect_tasks[StartEffectTask(run)])

/* How far the points of the models lie from their middle. */
#define ROCK_RADIUS 1450
#define GROUND_RADIUS 1900
#define LIGHT_RADIUS 2500

/* A fresh colour of a face, plain and half clear. */
#define TRIANGLE_COLOUR 0x24808080
#define QUAD_COLOUR 0x2C808080
#define TRIANGLE_HALF_CLEAR 0x26000000
#define QUAD_HALF_CLEAR 0x2E000000
#define COLOUR_ALL_GONE 0x808080

/* The task that starts the parts of the spell one after the other. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 step;                   /* 0C: what comes next */
    s16 unk0E[2];               /* 0E */
    s16 radius;                 /* 12: how far the spell reaches */
    s16 unk14[4];               /* 14 */
    s16 flashes;                /* 1C: how many flashes of the ground it has started */
    s16 unk1E;                  /* 1E */
} CourseTask;

/* The task of the ground that rises. */
typedef struct {
    s16 state;                  /* 00 */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 unk0C[3];               /* 0C */
    s16 radius;                 /* 12 */
    s16 growth;                 /* 14: of the radius, for each frame */
    s16 shape;                  /* 16: how far the points are on the way to their second places */
    s16 shapeStep;              /* 18 */
    s16 unk1A[3];               /* 1A */
} GroundTask;

/* The task of one stone that is thrown up. */
typedef struct {
    s16 state;                  /* 00 */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 unk0C[3];               /* 0C */
    s16 picture;                /* 12: where the picture begins in the texture */
    s16 size;                   /* 14 */
    s16 speed;                  /* 16: upwards is below 0 */
    s16 pull;                   /* 18: added to the speed */
    s16 unk1A[3];               /* 1A */
} StoneTask;

/* The task of one ring of light. */
typedef struct {
    s16 state;                  /* 00 */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 fadeFrame;              /* 0C: when it begins to go */
    s16 turn;                   /* 0E */
    s16 firstTurn;              /* 10 */
    s16 radius;                 /* 12 */
    s16 model;                  /* 14: which of the models it is */
    s16 height;                 /* 16 */
    s16 growth;                 /* 18: of the height, or of the radius */
    s16 severalTargets;                  /* 1A: set to 1 for several targets; nothing reads it */
    s16 unk1C[2];               /* 1C */
} LightTask;

/* What a course starts. */
typedef union {
    GroundTask ground;
    LightTask light;
} QuakePart;

/* The picture a stone is drawn with. */
typedef struct {
    s16 x, y;                   /* 00: from its place to its corner */
    u8 u, v;                    /* 04 */
    u8 width, height;           /* 06 */
    u32 colour;                 /* 08 */
    u16 texturePage;            /* 0C */
    u16 palette;                /* 0E */
} StonePicture;

/* One face of the ground while it flies. */
typedef struct {
    s16 x, y, z;                /* 00: its middle */
    s16 delay;                  /* 06: the frame it starts in */
    s16 turnX, turnY, turnZ;    /* 08 */
    s16 age;                    /* 0E: how many frames it has flown */
    s16 turnStepX;              /* 10 */
    s16 height;                 /* 12: how far it is from where it lay */
    s16 turnStepZ;              /* 14 */
    s16 speed;                  /* 16 */
} GroundPiece;

/* The middle and the turn of a piece as vectors. */
#define PIECE_MIDDLE(piece) (*(SVECTOR *)&(piece).x)
#define PIECE_TURN(piece) ((SVECTOR *)&(piece).turnX)

/* The faces of a model. A corner is the distance in bytes from the first point. */
typedef struct {
    u16 corners[3];             /* 00 */
    u16 unk06;                  /* 06 */
    u32 uv0Palette;             /* 08 */
    u16 uv1;                    /* 0C */
    u16 uv2;                    /* 0E */
} TriangleFace;

typedef struct {
    u16 corners[4];             /* 00 */
    u32 uv0Palette;             /* 08 */
    u16 uv1;                    /* 0C */
    u16 uv2;                    /* 0E */
    u16 uv3;                    /* 10 */
    u16 unk12;                  /* 12 */
} QuadFace;

#define CORNER(points, face, n) ((SVECTOR *)((points) + (face)->corners[n]))

/* What the pieces are prepared with, in the fast RAM. */
typedef struct {
    s32 *model;                 /* 00: the length of its points, the points, then the faces */
    u8 *shape;                  /* 04: the points as they are when it breaks */
    s32 unk08[3];               /* 08 */
    s32 longestDelay;           /* 14: how many frames the lowest pieces wait for the highest */
    s32 firstSpeed;             /* 18 */
    s32 unk1C[2];               /* 1C */
    s32 pieceCount;             /* 24 */
} PieceSetup;

/* What the pieces of a rock are drawn with, in the fast RAM. */
typedef struct {
    s32 *model;                 /* 00 */
    u32 *order;                 /* 04 */
    s32 depthShift;             /* 08 */
    void *packet;               /* 0C */
    s32 texturePage;            /* 10: in the upper half */
    s32 facing;                 /* 14: above 0 when the face is turned to the camera */
    s32 unk18;                  /* 18 */
    s32 depth;                  /* 1C */
    s32 unk20;                  /* 20 */
    s32 pieceCount;             /* 24 */
    s32 fadeAge;                /* 28: how old a piece is when it begins to go */
    MATRIX camera;              /* 2C */
    MATRIX piece;               /* 4C */
    u8 unk6C[0x20];             /* 6C */
    VECTOR scale;               /* 8C */
    u8 unk9C[0x10];             /* 9C */
    SVECTOR origin;             /* AC: the place of the whole rock */
    SVECTOR corners[4];         /* B4: seen from the piece's middle */
    SVECTOR middle;             /* D4 */
} RockPieceWork;

/* The same for the ground, which has no size of its own. */
typedef struct {
    s32 *model;                 /* 00 */
    u32 *order;                 /* 04 */
    s32 depthShift;             /* 08 */
    void *packet;               /* 0C */
    s32 texturePage;            /* 10: in the upper half */
    s32 facing;                 /* 14: above 0 when the face is turned to the camera */
    s32 unk18;                  /* 18 */
    s32 depth;                  /* 1C */
    s32 unk20;                  /* 20 */
    s32 pieceCount;             /* 24 */
    MATRIX camera;              /* 28 */
    MATRIX piece;               /* 48 */
    u8 unk68[0x10];             /* 68 */
    VECTOR originSeen;          /* 78: the place of the ground, turned by the camera */
    SVECTOR origin;             /* 88 */
    SVECTOR corners[4];         /* 90: seen from the piece's middle */
    SVECTOR middle;             /* B0 */
} GroundPieceWork;

#define FAST_RAM 0x1F800000

/* A texture word of a packet: its place and the palette or the page after it. */
#define setUV0Palette(p, w) (*(u32 *)&(p)->u0 = (w))
#define setUV1Page(p, w) (*(u32 *)&(p)->u1 = (w))
#define setUV0(p, w) (*(u16 *)&(p)->u0 = (w))
#define setUV1(p, w) (*(u16 *)&(p)->u1 = (w))
#define setUV2(p, w) (*(u16 *)&(p)->u2 = (w))
#define setUV3(p, w) (*(u16 *)&(p)->u3 = (w))

#define setPoint(v, a, b, c) ((v).vx = (a), (v).vy = (b), (v).vz = (c))

/* Takes the middle of a piece from one of its corners. */
#define SUBTRACT(v, middle) ((v).vx -= (middle).vx, (v).vy -= (middle).vy, (v).vz -= (middle).vz)

#define gte_ldclmv(r) __asm__ volatile("lhu $12,0(%0);lhu $13,6(%0);lhu $14,12(%0);mtc2 $12,$9;mtc2 $13,$10;mtc2 $14,$11" : : "r"(r) : "$12", "$13", "$14")
#define gte_stclmv(r) __asm__ volatile("mfc2 $12,$9;mfc2 $13,$10;mfc2 $14,$11;sh $12,0(%0);sh $13,6(%0);sh $14,12(%0)" : : "r"(r) : "$12", "$13", "$14", "memory")
#define gte_ldlv0(r) __asm__ volatile("lhu $13,4(%0);lhu $12,0(%0);sll $13,$13,16;or $12,$12,$13;mtc2 $12,$0;lwc2 $1,8(%0)" : : "r"(r) : "$12", "$13")

/* Puts one matrix behind another. */
#define gte_CompMatrix(a, b, result) \
    gte_SetRotMatrix(a); \
    gte_ldclmv(b); \
    gte_rtir(); \
    gte_stclmv(result); \
    gte_ldclmv((char *)(b) + 2); \
    gte_rtir(); \
    gte_stclmv((char *)(result) + 2); \
    gte_ldclmv((char *)(b) + 4); \
    gte_rtir(); \
    gte_stclmv((char *)(result) + 4); \
    gte_SetTransMatrix(a); \
    gte_ldlv0((char *)(b) + 20); \
    gte_rt(); \
    gte_stlvl((char *)(result) + 20)

/* Turns a short vector by a matrix. */
#define gte_ApplyMatrix(m, v, result) \
    gte_SetRotMatrix(m); \
    gte_ldv0(v); \
    gte_rtv0(); \
    gte_stlvnl(result)

extern s32 RotAverage4(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, u32 *sa, u32 *sb, u32 *sc, u32 *sd, s32 *cue, s32 *flag);
extern void gteMIMefunc(SVECTOR *points, SVECTOR *steps, s32 count, s32 part);

extern void PlaceBillboard(SVECTOR *place, s32 nearer, MATRIX *matrix);
extern s32 GetTargetsSoundPan(s32 targets);
extern void *DrawEffectSprite(StonePicture *picture, u32 *order, s32 shift, void *packet);

#endif
