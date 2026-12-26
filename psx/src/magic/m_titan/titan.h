/* The summon Titan: the pieces of ground and of the lifted slab, what the parts of the show share, and its globals. */
#ifndef TITAN_H
#define TITAN_H

#include "../m_odin1/odin.h"

#define GROUND_CORNERS 101
#define GROUND_PIECES 171
#define SLAB_CORNERS 108
#define SLAB_PIECES 204
#define SLAB_HINGE 5000                 /* how far behind the scene's middle the slab turns */
#define FIRST_ENEMY 4
#define ACTOR_COUNT 10

/* A triangle of a mesh whose pieces come loose. Its shade is read with 16 bits. */
typedef struct {
    s16 points[3];              /* 00 */
    s16 shade;                  /* 06 */
    u32 uv0;                    /* 08: with the palette */
    u16 uv1, uv2;               /* 0C */
} LooseTriangle;

/* One face of a mesh that flies away on its own. */
typedef struct {
    s16 fade;                   /* 00: from 0x800 on it is half clear, at 0x1000 it is gone */
    s16 unk02;                  /* 02 */
    SVECTOR place;              /* 04: how far it has gone */
    SVECTOR step;               /* 0C */
    SVECTOR turn;               /* 14 */
    SVECTOR turnStep;           /* 1C */
} FlyingPiece;

/* A clod of earth. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    s16 size;                   /* 14 */
    s16 unk16;                  /* 16 */
    u8 turnX, turnY, turnZ;     /* 18: 256 is a full turn */
    u8 unk1B;                   /* 1B */
    u8 turnStepX, turnStepY, turnStepZ;     /* 1C */
    u8 unk1F;                   /* 1F */
} ClodTask;

/* Working memory for one piece, in the fast RAM. */
typedef struct {
    SVECTOR corners[4];         /* 00: seen from the piece's middle */
    SVECTOR center;             /* 20 */
    MATRIX matrix;              /* 28 */
} PieceWork;

/* How an actor stands: the part of its record from 160 on. */
typedef struct {
    SVECTOR turn;               /* 00 */
    SVECTOR place;              /* 08 */
    u8 unk10[0xB8C];            /* 10 */
} ActorStand;

/* What one picture of the battle is drawn with, in its whole length. */
typedef struct {
    DRAWENV drawing;            /* 0000 */
    u8 unk005C[0x4098];         /* 005C */
} DrawnFrame;

/* A drawing command that sets the area or the offset. */
typedef struct {
    u32 tag;                    /* 00 */
    u32 code[2];                /* 04 */
} DrawSetting;

/* One column of a matrix, or a matrix's place, through the matrix that is set. */
#define gte_SetTurn(m) gte_Address12(m); \
    GTE("lw $13,0($12)"); GTE("lw $14,4($12)"); GTE("ctc2 $13,$0"); GTE("ctc2 $14,$1"); \
    GTE("lw $13,8($12)"); GTE("lw $14,12($12)"); GTE("lw $15,16($12)"); \
    GTE("ctc2 $13,$2"); GTE("ctc2 $14,$3"); GTE("ctc2 $15,$4")
#define gte_SetPlace(m) gte_Address12(m); \
    GTE("lw $13,20($12)"); GTE("lw $14,24($12)"); GTE("ctc2 $13,$5"); GTE("lw $15,28($12)"); \
    GTE("ctc2 $14,$6"); GTE("ctc2 $15,$7")
#define gte_LoadColumn(a) gte_Address12(a); \
    GTE("lhu $13,0($12)"); GTE("lhu $14,6($12)"); GTE("lhu $15,12($12)"); \
    GTE("mtc2 $13,$9"); GTE("mtc2 $14,$10"); GTE("mtc2 $15,$11")
#define gte_TurnColumn() GTE("nop"); GTE("nop"); GTE("cop2 0x049E012")
#define gte_StoreColumn(a) gte_Address12(a); \
    GTE("mfc2 $13,$9"); GTE("mfc2 $14,$10"); GTE("mfc2 $15,$11"); \
    GTE("sh $13,0($12)"); GTE("sh $14,6($12)"); GTE("sh $15,12($12)")
#define gte_LoadPlace(a) gte_Address12(a); \
    GTE("lhu $14,4($12)"); GTE("lhu $13,0($12)"); GTE("sll $14,$14,16"); GTE("or $13,$13,$14"); \
    GTE("mtc2 $13,$0"); GTE("lwc2 $1,8($12)")
#define gte_TurnAndMove() GTE("nop"); GTE("nop"); GTE("cop2 0x0480012")
#define gte_StorePlace(a) gte_Address12(a); \
    GTE("swc2 $9,0($12)"); GTE("swc2 $10,4($12)"); GTE("swc2 $11,8($12)")

/* result = parent * own, both the turn and the place. */
#define gte_CompMatrix(parent, own, result) \
    gte_SetTurn(parent); \
    gte_LoadColumn(&(own)->m[0][0]); gte_TurnColumn(); gte_StoreColumn(&(result)->m[0][0]); \
    gte_LoadColumn(&(own)->m[0][1]); gte_TurnColumn(); gte_StoreColumn(&(result)->m[0][1]); \
    gte_LoadColumn(&(own)->m[0][2]); gte_TurnColumn(); gte_StoreColumn(&(result)->m[0][2]); \
    gte_SetPlace(parent); \
    gte_LoadPlace(&(own)->t[0]); gte_TurnAndMove(); gte_StorePlace(&(result)->t[0])

/* The battle's globals. */
extern s16 hitTargetMask;
extern ActorStand actor_stands[];          /* the part of battleModels from 160 on */
extern DrawnFrame battle_frames[];
extern s32 battle_frame_side;
extern s32 *stage_ground_model;

/* The program's globals. A mesh is the size of its corners in bytes, the corners, and the lists of faces. */
extern u8 titan_textures[];
extern s32 titan_ground_mesh[];
extern SVECTOR titan_ground_corners[];
extern SVECTOR titan_bulge_corners[];
extern s32 titan_slab_mesh;
extern SVECTOR titan_slab_corners[];
extern s32 titan_pit_mesh[];
extern SVECTOR titan_pit_corners[];
extern SpriteAnimation titan_dust_animation;
extern SpriteAnimation titan_smoke_animation;
extern SVECTOR titan_scene_turn;
extern VECTOR titan_piece_scale;
extern s16 titan_camera_script_a[];
extern s16 titan_camera_script_b[];
extern ShownEffectTask *titan_shake_task;
extern ModelDrawRequest titan_stage_request;
extern MATRIX titan_view_matrix_a;
extern MATRIX titan_view_matrix_b;
extern POLY_FT4 titan_brightening_quad;
extern TILE titan_clearing_tile;
extern SpriteFrameRequest titan_dust_request;
extern ModelDrawRequest titan_ground_request;
extern ModelDrawRequest titan_hollow_request;
extern MATRIX titan_ground_matrix;
extern SpriteFrameRequest titan_smoke_request;
extern SVECTOR titan_smoke_tilt;
extern SVECTOR titan_pit_angles;
extern VECTOR titan_pit_scale;
extern ModelDrawRequest titan_clod_request;
extern MATRIX titan_slab_dust_matrix;
extern ModelDrawRequest titan_slab_request;
extern ModelDrawRequest titan_pit_request;
extern SVECTOR titan_slab_angles;
extern MATRIX titan_pit_matrix;
extern RECT titan_copy_area;
extern SVECTOR titan_view_a;
extern SVECTOR titan_view_b;
extern u16 titan_black_pixels[];
extern RECT titan_black_area;
extern DR_ENV titan_copy_drawing;
extern DrawSetting titan_area_packet;
extern DrawSetting titan_offset_packet;
extern s16 titan_copy_offset[];
extern SVECTOR titan_flat_corners[];
extern MATRIX titan_scene_matrix;
extern s32 titan_targets;
extern s32 titan_lifted;
extern SVECTOR titan_actor_places[];
extern FlyingPiece titan_ground_pieces[];
extern FlyingPiece titan_slab_pieces[];

extern void SetGeomOffset(s32 x, s32 y);
extern void ReadGeomOffset(s32 *x, s32 *y);
extern void SetDrawEnv(DR_ENV *packet, DRAWENV *env);
extern void SetDrawArea(DrawSetting *packet, RECT *area);
extern void SetDrawOffset(DrawSetting *packet, s16 *offset);
extern void SetPolyFT4(POLY_FT4 *packet);
extern void OuterProduct0(VECTOR *a, VECTOR *b, VECTOR *result);
extern MATRIX *MulMatrix(MATRIX *a, MATRIX *b);
extern void LoadAverageShort12(SVECTOR *a, SVECTOR *b, s32 partA, s32 partB, SVECTOR *result);

extern void MagicNothing(s32 targets, s32 enemies, s32 lifted);
extern void ImageQueueLoad(RECT *area, u16 *picture);
extern void BuildDirectionMatrix(SVECTOR *direction, MATRIX *matrix);
extern void OrthonormalizeFromSecondColumn(MATRIX *matrix);

extern void *DrawTitanMesh(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern void *DrawTitanGroundPieces(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, MATRIX *view, FlyingPiece *piece);
extern void *DrawTitanSlabPieces(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, MATRIX *view, FlyingPiece *piece);
extern void StartTitanCameraScript(s16 *script, MATRIX *parentMatrix, s32 actor);
extern void ShakeTitanCamera(s32 strength, s32 fall);
extern void CopyTitanGroundTextures(SVECTOR *view, RECT *area);
extern void DrawTitanDustTask(void);
extern void RaiseTitanDust(void);
extern void BreakTitanGroundTask(void);
extern void DrawTitanSmokeTask(void);
extern void BlowTitanSmokeTask(void);
extern void DrawTitanClodTask(void);
extern void RaiseTitanSlabDustTask(void);
extern void LiftTitanSlabTask(void);
extern void LeadTitanSummon(void);
extern void PrepareTitanGroundPieces(void);
extern void PrepareTitanSlabPieces(void);

#endif
