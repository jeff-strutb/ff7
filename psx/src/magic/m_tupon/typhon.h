/* The summon Typhon: the records of its show, what its parts share, and the battle's records with the fields they use. */
#ifndef TYPHON_H
#define TYPHON_H

/* effect.h and effect_more.h know fewer fields of these three than are used here. Their declarations are kept out of the way. */
#define battleModels actorsAsInEffectHeader
#define battle_frame frameAsInEffectHeader
#define battle_camera_matrix cameraAsInEffectHeader
#include "../effect_more.h"
#undef battleModels
#undef battle_frame
#undef battle_camera_matrix

#define SUMMON_ACTOR 3                  /* the summon's place among the actors */
#define ACTOR_COUNT 10
#define PARTS 50                        /* the most parts an actor can have */
#define PIECES 300                      /* the most pieces in the air at once */
#define SCENE_DISTANCE 7000             /* how far the middle of the targets is from the middle of the scene */
#define SKY_HEIGHT -20000               /* where things land that fall into the sky */

/* A value times a part of one, where 0x1000 is one. */
#define PART_OF(value, part) ((value) * (part) >> 12)

/* A part of a body, the camera, or whatever else stands somewhere. */
typedef struct {
    MATRIX matrix;              /* 00 */
    SVECTOR turn;               /* 20 */
    SVECTOR place;              /* 28 */
    MATRIX *parent;             /* 30 */
} BodyPart;

/* Everything that shows one actor in the battle. */
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[8];
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    s16 transparency;           /* 014: 0 solid, 0x1000 invisible */
    u8 unk016[0x12];
    u8 red, green, blue;        /* 028 */
    u8 unk02B[0x14];
    u8 partFlags[PARTS];        /* 03F: as ModelDrawRequest.flags */
    u8 unk071[7];
    s32 *models[PARTS];         /* 078: 0 for a part that shows nothing */
    MATRIX matrix;              /* 140 */
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    MATRIX *parent;             /* 170: the camera's, for most actors */
    BodyPart parts[PARTS];      /* 174 */
} ActorFigure;

/* What one picture of the battle is drawn with. */
typedef struct {
    u8 screen[0x70];            /* 0000: drawing and display settings */
    u32 depths[0x1000];         /* 0070 */
    u8 unk4070[0x14];           /* 4070 */
    u32 behind;                 /* 4084: drawn before all else */
    u32 list4088;               /* 4088 */
    u8 unk408C[0x18];           /* 408C */
    u32 list40A4;               /* 40A4 */
} BattlePicture;

/* A piece of ground or a puff of smoke, in the summon's own list. */
typedef struct {
    s16 state;                  /* 00: -1 ends it; before that which of three models it has */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    union {
        struct {
            u8 x, y, z;         /* 256 is a full turn */
            u8 unk03;
        } angle;
        u32 all;
    } turn;                     /* 14 */
    s16 size;                   /* 18 */
    u16 texturePlace;           /* 1A: the two texture coordinates of a dot of the ground */
} TyphonPiece;

/* What runs a piece. The result is not used. */
typedef s32 (*PieceRoutine)(TyphonPiece *piece);

/* The same, as a running effect task. */
typedef struct {
    TyphonPiece piece;          /* 00 */
    u8 unk1C[4];                /* 1C */
} PieceTask;

/* Working memory of a model that keeps its turn elsewhere, in the fast RAM. */
typedef struct {
    VECTOR scale;               /* 00 */
    MATRIX matrix;              /* 10 */
} ScaledModelWork;

/* The battle's globals. */
extern ActorFigure battleModels[];
extern BattlePicture *battle_frame;
extern BodyPart battle_camera_matrix;
extern s16 hitTargetMask;

/* Where the scene stands, how it is turned, and the same seen from the camera. */
extern MATRIX typhon_scene_matrix;
extern SVECTOR typhon_scene_turn;
extern MATRIX typhon_scene_view_matrix;

extern s32 typhon_targets;

extern void ApplyRotMatrix(SVECTOR *v, VECTOR *result);
extern void ChangeTexturePage(u32 *order, s32 texturePage);
extern void ForEachTarget(s32 targets, s32 attacker, s32 pause, void (*start)());

extern MATRIX *PlaceTyphonBillboard(SVECTOR *place, s16 size, s32 nearer);
extern TyphonPiece *TakeTyphonPiece(PieceRoutine run);
extern void StartTyphonWhite(s32 frames);
extern void EndTyphonWhite(s32 frames);
extern void DrawTyphonGroundPiece(MATRIX *matrix, s32 shape, s32 texturePlace);

#endif
