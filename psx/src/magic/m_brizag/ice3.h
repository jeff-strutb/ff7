/* What the parts of the spell Ice 3 share: the tasks, the pieces the block of ice comes apart into, and the working memory they are drawn with. */
#ifndef ICE3_H
#define ICE3_H

#include "../m_hado/attack_effects.h"
#include "gte.h"

#define ALL 0x1000                      /* the whole of a size or a part */
#define FAST_RAM 0x1F800000

/* The task of the shards' course, of one shard, and of the block they leave. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 turnX;                  /* 0C: the way a shard points */
    s16 turnY;                  /* 0E */
    s16 size;                   /* 10 */
    s16 unk12;                  /* 12 */
    s16 distance;               /* 14: how far a shard still is from the target */
    s16 speed;                  /* 16 */
    s16 value;                  /* 18: a shard's last frame; in the course, 1 when the ribbons came first */
    s16 volley;                 /* 1A: how many volleys of shards have started */
    s16 unk1C[2];               /* 1C */
} Ice3Task;

/* The task of one ribbon. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    s16 height;                 /* 04: of its middle; upwards is below 0 */
    s16 turn;                   /* 06: where round the targets it begins */
    s16 turnStep;               /* 08 */
    s16 length;                 /* 0A: in steps */
    s16 growth;                 /* 0C: of the length, for each frame */
    s16 longest;                /* 0E */
    s16 stepAngle;              /* 10: from one step to the next */
    s16 endFrame;               /* 12 */
    s16 fadeFrame;              /* 14: when it begins to go */
    s16 fadeFrames;             /* 16 */
    s16 radius;                 /* 18 */
    s16 halfWidth;              /* 1A */
    s16 slant;                  /* 1C: how much farther in the middle and the upper edge lie */
    s16 colour;                 /* 1E: the first of its four */
} RibbonTask;

#define RUNNING(type) ((type *)&effect_tasks[current_effect_task])
#define START(type, run) ((type *)&effect_tasks[StartEffectTask(run)])

/* One triangle of the block while it melts. */
typedef struct {
    s16 x, y, z;                /* 00: its middle */
    s16 delay;                  /* 06: the frame it starts in */
    s16 turnX, turnY, turnZ;    /* 08 */
    s16 age;                    /* 0E: how many frames it has moved */
    s16 turnStepX;              /* 10 */
    s16 height;                 /* 12: how far it is from where it was */
    s16 turnStepZ;              /* 14 */
    s16 speed;                  /* 16 */
} MeltPiece;

/* One triangle of the block while it bursts. */
typedef struct {
    s16 x, y, z;                /* 00: how far it is from where it was */
    s16 unk06;                  /* 06 */
    s16 speedX, speedY, speedZ; /* 08 */
    s16 unk0E;                  /* 0E */
    s16 dragX, dragY, dragZ;    /* 10: taken from the speed in each frame */
    s16 unk16;                  /* 16 */
} BurstPiece;

/* A triangle of the model. A corner is the distance in bytes from the first point. */
typedef struct {
    u16 corners[3];             /* 00 */
    u16 unk06;                  /* 06 */
    u32 colours[3];             /* 08 */
} IceFace;

#define CORNER(points, face, n) ((SVECTOR *)((points) + (face)->corners[n]))

/* What the pieces are prepared with, in the fast RAM. */
typedef struct {
    s32 *model;                 /* 00: the length of its points, the points, then the triangles */
    s32 unk04[4];               /* 04 */
    s32 longestDelay;           /* 14: how many frames the last pieces wait */
    s32 firstSpeed;             /* 18 */
    s32 unk1C[2];               /* 1C */
    s32 pieceCount;             /* 24 */
    u8 unk28[0x54];             /* 28 */
    VECTOR edgeA;               /* 7C */
    VECTOR edgeB;               /* 8C */
    VECTOR normal;              /* 9C */
} IceSetup;

/* What the pieces are drawn with, in the fast RAM. */
typedef struct {
    s32 *model;                 /* 00 */
    u32 *order;                 /* 04 */
    s32 depthShift;             /* 08 */
    POLY_G3 *packet;            /* 0C */
    s32 texturePage;            /* 10: in the upper half; the triangles have no texture */
    s32 facing;                 /* 14: above 0 when the triangle is turned to the camera */
    s32 unk18;                  /* 18 */
    s32 depth;                  /* 1C */
    s32 unk20;                  /* 20 */
    s32 pieceCount;             /* 24 */
    s32 fadeAge;                /* 28: how old a piece is when it begins to go */
    MATRIX camera;              /* 2C */
    MATRIX piece;               /* 4C */
    VECTOR scale;               /* 6C */
    u8 unk7C[0x30];             /* 7C */
    SVECTOR origin;             /* AC: the place of the whole block */
    SVECTOR corners[4];         /* B4 */
    SVECTOR middle;             /* D4 */
} IceWork;

#define gte_ldclmv(r) __asm__ volatile("lhu $12,0(%0);lhu $13,6(%0);lhu $14,12(%0);mtc2 $12,$9;mtc2 $13,$10;mtc2 $14,$11" : : "r"(r) : "$12", "$13", "$14")
#define gte_stclmv(r) __asm__ volatile("mfc2 $12,$9;mfc2 $13,$10;mfc2 $14,$11;sh $12,0(%0);sh $13,6(%0);sh $14,12(%0)" : : "r"(r) : "$12", "$13", "$14", "memory")
#define gte_ldlv0(r) __asm__ volatile("lhu $13,4(%0);lhu $12,0(%0);sll $13,$13,16;or $12,$12,$13;mtc2 $12,$0;lwc2 $1,8(%0)" : : "r"(r) : "$12", "$13")

/* Three colours; the last one also gives the results their code. */
#define gte_ldrgb3(a, b, c) __asm__ volatile("lwc2 $20,0(%0);lwc2 $21,0(%1);lwc2 $22,0(%2);lwc2 $6,0(%2)" : : "r"(a), "r"(b), "r"(c))
#define gte_SetFarColor(r, g, b) __asm__ volatile("sll $12,%0,4;sll $13,%1,4;sll $14,%2,4;ctc2 $12,$21;ctc2 $13,$22;ctc2 $14,$23" : : "r"(r), "r"(g), "r"(b) : "$12", "$13", "$14")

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

/* The model of the block of ice, and that of one shard. */
extern s32 ice3_block_model[];
extern s32 ice3_shard_model[];

extern void *ice3_next_packet;
extern s32 ice3_targets;
extern SVECTOR ice3_targets_middle;
extern s16 stage_fade_level;

/* The colour of the stage while it is dark. */
#define STAGE_COLOUR (*(CVECTOR *)&stage_colour_red)

extern void OuterProduct12(VECTOR *a, VECTOR *b, VECTOR *result);
extern void DpqColor3(CVECTOR *a, CVECTOR *b, CVECTOR *c, s32 part, CVECTOR *toA, CVECTOR *toB, CVECTOR *toC);
extern void FadeScreenToWhite(s32 frames);
extern void FadeScreenFromWhite(s32 frames);

extern void SetUpIce3Melt(IceSetup *setup);
extern POLY_G3 *DrawIce3MeltBlock(IceWork *work, s32 frame);
extern void SetUpIce3Burst(IceSetup *setup);
extern POLY_G3 *DrawIce3BurstBlock(IceWork *work, s32 frame);
extern void RunIce3Melt(void);
extern void RunIce3Burst(void);
extern void RunIce3StuckShard(void);
extern void RunIce3Shard(void);
extern void RunIce3Shards(void);
extern void RunIce3Ribbons(void);

#endif
