/* What the parts of the spell Ice 3 on all targets share: the tasks, the pieces a model of ice comes apart into, and the working memory the models
 * are drawn with. */
#ifndef ICE3_ALL_H
#define ICE3_ALL_H

#include "../m_hado/attack_effects.h"
#include "gte.h"

#define ALL 0x1000                      /* the whole of a size or a part */
#define FAST_RAM 0x1F800000

/* The task of the spell's course, and of the ice on the ground, the block and the wave. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 turnX;                  /* 0C: the way a shard points */
    s16 turnY;                  /* 0E */
    s16 size;                   /* 10 */
    s16 growth;                 /* 12: of the size, for each frame */
    s16 distance;               /* 14: how far a shard still is from the target, or how far below its place the block is */
    s16 speed;                  /* 16 */
    s16 lastFrame;              /* 18: of a shard */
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

/* One face of a model that flies away on its own. */
typedef struct {
    SVECTOR middle;             /* 00: where the middle of its corners was */
    s16 turnX, turnY, turnZ;    /* 08 */
    s16 gone;                   /* 0E: it came too near to the camera and is not drawn any more */
    s16 turnStepX;              /* 10 */
    s16 unk12;                  /* 12 */
    s16 turnStepZ;              /* 14 */
    s16 unk16;                  /* 16 */
    s16 movedX, movedY, movedZ; /* 18: how far it is from where it was */
    s16 unk1E;                  /* 1E */
    s16 speedX, speedY, speedZ; /* 20 */
    s16 fall;                   /* 26: added to the speed downwards in each frame; it grows itself */
} IcePiece;

/* What a model of ice is prepared and drawn with, in the fast RAM. */
typedef struct {
    s32 *model;                 /* 00: the length of its points, the points, then the four lists of faces */
    u32 *order;                 /* 04 */
    s32 depthShift;             /* 08 */
    void *packet;               /* 0C: where the next packet goes */
    s32 alwaysZero;                  /* 10 */
    u32 texturePage;            /* 14: in the upper half */
    s32 facing;                 /* 18: above 0 when a face is turned to the camera */
    s32 unk1C;                  /* 1C */
    s32 depth;                  /* 20 */
    s32 flag;                   /* 24: what the geometry processor says of the last points */
    u32 shade;                  /* 28: a face's brightness as a colour */
    IcePiece *pieces;           /* 2C: the next piece */
    s32 unk30;                  /* 30 */
    MATRIX camera;              /* 34: the camera's matrix with the place and the size of the whole model */
    MATRIX piece;               /* 54 */
    VECTOR scale;               /* 74 */
    VECTOR way;                 /* 84: which way a piece or a puff flies */
    VECTOR axis;                /* 94 */
    s32 unkA4[4];               /* A4 */
    SVECTOR source;             /* B4: the point in the model all pieces fly away from */
    SVECTOR corners[4];         /* BC */
    SVECTOR middle;             /* DC */
} IceWork;

/* The faces of a model. A corner is the distance in bytes from the first point. */
typedef struct {
    u16 corners[3];             /* 00 */
    u16 shade;                  /* 06: the brightness, and above it the kind of the packet */
    u32 uv0;                    /* 08: with the palette */
    u16 uv1, uv2;               /* 0C */
} TexturedTriangle;

typedef struct {
    u16 corners[4];             /* 00 */
    u32 uv0;                    /* 08: with the palette */
    u16 uv1, uv2, uv3;          /* 0C */
    u16 shade;                  /* 12 */
} TexturedQuad;

typedef struct {
    u16 corners[3];             /* 00 */
    u16 unk06;                  /* 06 */
    u32 colours[3];             /* 08: the first with the kind of the packet */
} ShadedTriangle;

typedef struct {
    u16 corners[4];             /* 00 */
    u32 colours[4];             /* 08 */
} ShadedQuad;

#define CORNER(points, face, n) ((SVECTOR *)((points) + (face)->corners[n]))

/* The drawing commands, with colours and texture places as words. */
typedef struct {
    u32 tag, colour;
    u32 point0, uv0;
    u32 point1, uv1;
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

typedef struct {
    u32 tag;
    u32 colour0, point0;
    u32 colour1, point1;
    u32 colour2, point2;
} PsxShadedTriangle;

typedef struct {
    u32 tag;
    u32 colour0, point0;
    u32 colour1, point1;
    u32 colour2, point2;
    u32 colour3, point3;
} PsxShadedQuad;

/* The models: the block, the ice on the ground and the wave. */
extern s32 ice3_all_block_model[];
extern s32 ice3_all_ground_model[];
extern s32 ice3_all_wave_model[];

extern void *ice3_all_next_packet;
extern s32 ice3_all_targets;
extern SVECTOR ice3_all_targets_middle;
extern IcePiece ice3_all_block_pieces[];
extern IcePiece ice3_all_ground_pieces[];

extern void DpqColor3(CVECTOR *a, CVECTOR *b, CVECTOR *c, s32 part, CVECTOR *toA, CVECTOR *toB, CVECTOR *toC);
extern void FadeScreenToWhite(s32 frames);
extern void FadeScreenFromWhite(s32 frames);

extern s32 AngleBetweenVectors(VECTOR *from, VECTOR *to, VECTOR *axis);
extern void BuildAxisAngleMatrix(s32 angle, MATRIX *m, VECTOR *axis);
extern void *DrawIce3AllMesh(IceWork *work, s32 fade);
extern void SetUpIce3AllPieces(IceWork *work);
extern void *DrawIce3AllPieces(IceWork *work, s32 fade);
extern void RunIce3AllLightLine(void);
extern void RunIce3AllGroundIce(void);
extern void RunIce3AllBlock(void);
extern void RunIce3AllWave(void);
extern void RunIce3AllShards(void);
extern void RunIce3AllSmoke(void);
extern void RunIce3AllRibbon(void);

#endif
