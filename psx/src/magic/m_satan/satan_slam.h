/* The limit break Satan Slam: its records, its globals and what its files share. The stage's ground is copied into the texture memory and laid
 * over a mesh of 309 points. The mesh lifts whoever stands on it, takes another shape, lets ghosts out and breaks into its faces. */
#ifndef SATAN_SLAM_H
#define SATAN_SLAM_H

/* effect.h knows fewer fields of an actor than are used here, and effect_more.h gives the billboard's routine a short size. Their declarations
 * are kept out of the way of the ones below. */
#define battleModels actorsAsInEffectHeader
#define PlaceScaledBillboard placeBillboardAsInEffectMoreHeader
#include "../effect_more.h"
#undef battleModels
#undef PlaceScaledBillboard

/* These would serve other programs too. */

#define ACTORS 10

/* FighterState.displayFlags */
#define ACTOR_NO_SHADOW 0x10

/* A body part of an actor, or the actor itself: where it is and how it is turned. */
typedef struct {
    MATRIX matrix;              /* 00 */
    SVECTOR turn;               /* 20 */
    SVECTOR place;              /* 28 */
    s32 unk30;                  /* 30 */
} BodyPart;

/* Everything that shows one actor, with the fields this effect uses. */
typedef struct {
    u8 unk000[0x25];
    u8 displayFlags;            /* 025 */
    u8 unk026[0x11A];
    BodyPart root;              /* 140 */
    BodyPart parts[50];         /* 174 */
} FighterState;

/* What one picture of the battle is drawn with, in its full size. There are two, one is shown while the other is made. */
typedef struct {
    DRAWENV draw;               /* 0000 */
    u8 unk005C[0x4098];         /* 005C */
} PictureFrame;

extern PictureFrame battle_frames[2];
extern FighterState battleModels[];
extern s16 model_faces_read;
extern s16 model_faces_drawn;
extern s32 battle_frame_side;
extern u8 cinematicEffectActive;
extern s16 currentDrawTask;
extern s32 *stage_ground_model;
extern ShownEffectTask drawTasks[];

extern void RotTransSV(SVECTOR *v, SVECTOR *result, s32 *flag);
extern s32 StartDrawTask(void (*task)(void));
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s32 size, s32 nearer);
extern s32 GetTargetsSoundPan(s32 targets);

#define RUNNING_DRAW_TASK (&drawTasks[currentDrawTask])
#define START_DRAW_TASK(run) (&drawTasks[StartDrawTask(run)])

/* From here on the records are this effect's own. */

/* The bits of the effect's state. */
#define CAMERA_OVER 0x02
#define FIRST_PART_OVER 0x40
#define SECOND_PART_OVER 0x80
#define GROUND_GONE 0x10000000
#define KILLS_ITSELF 0x20000000         /* the attacker is the only target */
#define WAITS_FOR_SECOND_PART 0x40000000
#define EFFECT_OVER 0x80000000

#define PACKET_BYTES 0xC000
#define ATTACK_SOUND 32                 /* the kind of sound PlayEffectSound is asked for */
#define FULL_SIZE 0x1000

/* The mesh of the ground. */
#define GROUND_POINTS 309
#define GROUND_PIECES 521               /* its faces */
#define GROUND_BEYOND 0x888             /* how far it reaches from its middle: to both sides, */
#define GROUND_BEHIND 0xE70             /* the long way */
#define GROUND_BEFORE 0xD58             /* and the short way */

/* The points come first, then the triangles and the quads. There are three of these: the mesh that is drawn, the shape it has when the program is
 * loaded, and the shape it takes before it breaks. The second has points only. */
typedef struct {
    s32 pointBytes;                     /* 000 */
    SVECTOR points[GROUND_POINTS];      /* 004 */
} GroundMesh;

/* A face names its points by their distance in bytes from the first one. */
typedef struct {
    u16 points[3];              /* 00 */
    u8 shade;                   /* 06 */
    u8 unk07;                   /* 07 */
    u32 uv0;                    /* 08: with the palette */
    u16 uv1, uv2;               /* 0C */
} GroundTriangle;

typedef struct {
    u16 points[4];              /* 00 */
    u32 uv0;                    /* 08: with the palette */
    u16 uv1, uv2, uv3;          /* 0C */
    u8 shade;                   /* 12 */
    u8 unk13;                   /* 13 */
} GroundQuad;

/* The drawing commands, with texture places as words. */
typedef struct {
    u32 tag;
    u8 red, green, blue, code;
    u32 point0, uv0;
    u32 point1, uv1;
    u32 point2;
    u16 uv2, pad2;
} GroundTrianglePacket;

typedef struct {
    u32 tag;
    u8 red, green, blue, code;
    u32 point0, uv0;
    u32 point1, uv1;
    u32 point2;
    u16 uv2, pad2;
    u32 point3;
    u16 uv3, pad3;
} GroundQuadPacket;

/* GroundWork.options */
#define DRAW_BOTH_SIDES_TOO 1
#define DRAW_FAR_COLOUR_FROM_FACE 2

/* What the ground is drawn and searched with, at the start of the fast RAM. */
typedef struct {
    s32 *model;                 /* 00 */
    void *order;                /* 04: the order table; while the pieces are made ready, the points they are measured from */
    s32 shift;                  /* 08: taken from 14 to make a depth coarser */
    void *packet;               /* 0C */
    s32 options;                /* 10: while an actor is looked for, set when the ground is turned round */
    u32 texturePage;            /* 14: in the upper half */
    s32 facing;                 /* 18 */
    s32 unk1C;                  /* 1C */
    s32 depth;                  /* 20 */
    s32 flag;                   /* 24 */
    u32 colour;                 /* 28 */
    s32 piece;                  /* 2C: number of the next piece */
    MATRIX view;                /* 30: the ground as the camera sees it */
    MATRIX matrix;              /* 50: of one piece */
    SVECTOR corners[4];         /* 70 */
    SVECTOR middle;             /* 90: of one piece */
    SVECTOR place;              /* 98: of an actor, from the ground's middle */
    SVECTOR planePoint;         /* A0: a corner of the face the actor stands on */
    VECTOR normal;              /* A8: of that face */
    VECTOR secondSide;          /* B8 */
    VECTOR firstSide;           /* C8 */
    s32 facesFound;             /* D8 */
    s32 squaresSearched;        /* DC */
} GroundWork;

#define GROUND_WORK ((GroundWork *)0x1F800000)
#define FAST_REQUEST ((ModelDrawRequest *)0x1F800000)

/* A place among the points of a mesh, copied as a whole. */
#define COPY_PLACE(to, from) (*(SVECTOR *)(to) = *(SVECTOR *)(from))

/* One face of the ground after it has broken. */
typedef struct {
    s16 x, y, z;                /* 00: its middle */
    s16 wait;                   /* 06: it sets out when this many frames are over */
    s16 turnX, turnY, turnZ;    /* 08 */
    s16 frame;                  /* 0E */
    s16 turnStepX;              /* 10 */
    s16 lift;                   /* 12: how far it has moved up or down */
    s16 turnStepZ;              /* 14 */
    s16 liftStep;               /* 16 */
} GroundPiece;

/* A square of the ground has a list of the faces whose middle lies in it. */
#define SQUARE 512
#define SQUARE_ROWS 14
#define SQUARE_COLUMNS 9
#define LIST_END ((GroundFace *)1)

typedef struct GroundFace {
    struct GroundFace *next;    /* 00: LIST_END after the last one */
    u16 *points;                /* 04 */
    s32 isQuad;                 /* 08 */
} GroundFace;

/* A ghost that flies out of the ground, first to one target and then to a second. */
#define GHOSTS 8
#define GHOST_TRAIL 8

#define GHOST_TURNS_SLOWLY 0x4000000
#define GHOST_STOPS_AT_TARGET 0x8000000
#define GHOST_KEEPS_AXIS 0x10000000
#define GHOST_HAS_SECOND_TARGET 0x40000000
#define GHOST_ARRIVED 0x80000000

typedef struct {
    s32 frame;                  /* 00: when it comes out; -1 for one that does not, or is out already */
    SVECTOR start;              /* 04 */
    SVECTOR target;             /* 0C */
    SVECTOR secondTarget;       /* 14 */
    VECTOR way;                 /* 1C */
    s32 turnLimit;              /* 2C: the most it turns in one frame */
    s32 speed;                  /* 30 */
    s32 secondTurnLimit;        /* 34 */
} GhostPlan;

typedef struct {
    s32 flags;                  /* 00: below 0 once it has arrived */
    SVECTOR place;              /* 04 */
    SVECTOR lastPlace;          /* 0C */
    VECTOR way;                 /* 14: of length one */
    u8 unk24[0x10];             /* 24 */
    SVECTOR target;             /* 34 */
    VECTOR targetWay;           /* 3C: of length one */
    s32 turnLimit;              /* 4C */
    s32 turned;                 /* 50: in this frame */
    s32 targetAngle;            /* 54: between its way and the target */
    s32 speed;                  /* 58 */
    s32 moved;                  /* 5C: in this frame */
    s32 distance;               /* 60: to the target */
    s32 nearEnough;             /* 64: the distance at which it has arrived */
    VECTOR front;               /* 68: which way its model looks */
    MATRIX matrix;              /* 78 */
} Ghost;

/* The last places of a ghost; they go round in a list. */
typedef struct {
    s32 next;                   /* 00: where the next place goes */
    s32 first;                  /* 04: the oldest one */
    s32 count;                  /* 08 */
    SVECTOR *places[GHOST_TRAIL];       /* 0C */
} GhostTrail;

/* The effect's globals. */
extern GroundMesh satan_ground_mesh;
extern GroundMesh satan_loaded_shape;
extern GroundMesh satan_second_shape;
extern void *satan_packet_pointer;
extern s32 satan_targets;
extern s32 satan_attacker;
extern s32 satan_turned_round;
extern SVECTOR satan_actor_places[ACTORS];
extern u8 satan_actor_flags[ACTORS];
extern MATRIX satan_ground_space;
extern SVECTOR satan_point_moves[GROUND_POINTS];
extern s32 satan_state;
extern GroundPiece satan_pieces[GROUND_PIECES];

extern s32 AngleBetweenVectors(VECTOR *from, VECTOR *to, VECTOR *axis);
extern void BuildAxisAngleMatrix(s32 angle, MATRIX *m, VECTOR *axis);
extern s16 DistanceDownToPlane(SVECTOR *point, SVECTOR *origin, VECTOR *normal);
extern void *DrawSatanSlamGround(GroundWork *work, s32 fade);
extern void PrepareSatanSlamPieces(GroundWork *work);
extern void *DrawSatanSlamPieces(GroundWork *work, s32 frame);
extern void BuildSatanSlamGrid(GroundWork *work);
extern void FindSatanSlamGroundUnder(GroundWork *work, SVECTOR *place);
extern void StartSatanSlamCamera(s16 *script, MATRIX *parentMatrix, s32 actor);
extern void ClearSatanSlamTrails(void);
extern void ClearSatanSlamGhosts(void);
extern void StartSatanSlamGhosts(void);
extern void UpdateSatanSlamFlashes(void);
extern void CopyStageForSatanSlam(RECT *area);
extern void ResetSatanSlamPoints(SVECTOR *points);
extern void FindSatanSlamPointMoves(SVECTOR *from, SVECTOR *to, SVECTOR *ways);
extern void LiftActorsOnSatanSlamGround(GroundWork *work, s32 part);
extern void UpdateSatanSlamGround(void);

#endif
