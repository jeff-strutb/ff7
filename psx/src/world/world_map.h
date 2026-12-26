/* What the main loop of the world map, its view and the loading of its meshes share. */
#ifndef WORLD_MAP_H
#define WORLD_MAP_H

#include "world_models.h"
#include "gpu_values.h"

/* The two picture buffers. Each has its own ordering table and its own room for packets. */
#define OT_LENGTH 0x1000
#define PACKET_COUNT 0xD00
#define SKY_DEPTH 2500          /* the entry of the ordering table the sky goes into */

typedef struct {
    DRAWENV draw;
    DISPENV disp;               /* 5C */
    u32 ot[OT_LENGTH];          /* 70 */
    POLY_GT3 *packets;          /* 4070 */
} PictureBuffer;

/* The ordering table as the drawing of models takes it. */
typedef struct {
    u8 buffer;
    u8 bits;                    /* 01: its length as a power of two */
    u32 *ot;                    /* 04 */
} ModelOrdering;

/* Part of a file on the disc, or a whole one. */
typedef struct {
    s32 sector;
    s32 size;
} DiscFile;

/* Pictures of the ground that change with time. All offsets are in bytes from the start of the table. */
typedef struct {
    u32 images;
    u16 size;                   /* 04: of one picture with its header */
    u8 frames;
    u8 ticks;                   /* 07: how long each picture stays */
} TextureAnimation;

typedef struct {
    u32 count;
    TextureAnimation entries[1];
} TextureAnimations;

/* The ground: a mesh is a square of 0x2000 with its triangles. */
typedef struct {
    u8 vertexA, vertexB, vertexC;
    u8 ground;                  /* 03: bits 0-4 the kind of ground, 5-7 the script of the ground */
    u8 unk04[7];
    u8 flags;                   /* 0B */
} WorldTriangle;

typedef struct WorldMesh {
    struct WorldMesh *next;
    WorldTriangle *triangles;   /* 04 */
    SVECTOR *vertices;          /* 08 */
    SVECTOR *normals;           /* 0C */
    s16 column, row;            /* 10: the place on the map */
    s16 triangleCount;          /* 14 */
    s16 age;                    /* 16: frames since it was asked for */
} WorldMesh;

#define MESH_SIZE 0x2000
#define MESH_COLUMNS 36
#define MESH_ROWS 28

/* Globals of the map's main loop. The meanings are those of the names file. */
extern PictureBuffer world_picture_buffers[2];
extern ModelOrdering world_model_ordering;
extern s32 world_buffer_index;
extern DRAWENV *world_draw_env;
extern POLY_GT3 *world_prims_start;
extern POLY_GT3 *world_prims_next;
extern u32 *world_ordering_table;
extern DR_MODE world_draw_modes[2];
extern s32 world_screen_distance;
extern s32 world_cleared_value;
extern s32 world_middle_y;
extern s32 world_sky_is_on;
extern s32 world_is_high;
extern s32 world_player_can_move;
extern s32 world_control_owner;
extern s32 world_view_roll;
extern s32 world_view_angle_target;
extern s32 world_view_angle;
extern s32 world_view_slope;
extern s32 world_view_distance;
extern s32 world_camera_mode;
extern s32 world_turn_step;
extern s32 world_pitch_step;
extern s32 world_zoom_step;
extern s32 world_position_text_is_on;
extern s32 world_is_shaking;
extern s32 world_map_kind;
extern s32 world_fixed_distance;
extern s32 world_fixed_slope;
extern s32 world_highest_place;
extern s32 world_dive_step;
extern s32 world_view_mode;
extern s32 world_middle_y_target;
extern s32 world_view_mode_before;
extern s32 world_lean;
extern s32 world_lift_direction;
extern s32 world_lift_step;
extern s32 world_lift_done;
extern s32 world_view_lift;
extern s32 world_walk_angle;
extern s32 world_progress;
extern s32 world_small_frames;
extern s32 world_chocobo_colour;
extern s32 world_curve_start;
extern MATRIX world_view_matrix;
extern MATRIX world_view_shift;
extern s16 world_view_look_down;
extern s32 view_mode_slopes[4];
extern s32 view_mode_distances[4];

/* world_progress, what the map is doing. Below 0 it counts the frames until the picture opens. */
#define MAP_OPENING 0
#define MAP_RUNS 1
#define MAP_TO_MENU 2
#define MAP_TO_BATTLE 3
#define MAP_DIVES 4
#define MAP_RISES 5
#define MAP_IS_UNDER 6
#define MAP_IS_ABOVE 7
#define MAP_TO_FIELD 8
#define MAP_LEFT 9

/* world_map_kind, the map in use. */
#define MAP_OVERWORLD 0
#define MAP_UNDERWATER 2
#define MAP_SNOWFIELD 3

/* world_view_mode, the way the map is looked at. */
#define VIEW_LOW 2
#define VIEW_FLYING 3

/* The PlayStation's own library. */
s32 VSync(s32);
s32 DrawSync(s32);
s32 ResetGraph(s32);
s32 LoadImage(RECT *, u32 *);
s32 ClearImage(RECT *, u8, u8, u8);
u32 *ClearOTagR(u32 *, s32);
void DrawOTag(u32 *);
DRAWENV *PutDrawEnv(DRAWENV *);
DISPENV *PutDispEnv(DISPENV *);
DRAWENV *SetDefDrawEnv(DRAWENV *, s32, s32, s32, s32);
DISPENV *SetDefDispEnv(DISPENV *, s32, s32, s32, s32);
void SetGeomScreen(s32);
void SetGeomOffset(s32, s32);
MATRIX *RotMatrix(SVECTOR *, MATRIX *);
MATRIX *RotMatrixX(s32, MATRIX *);
MATRIX *RotMatrixY(s32, MATRIX *);
MATRIX *RotMatrixZ(s32, MATRIX *);
MATRIX *TransMatrix(MATRIX *, VECTOR *);
MATRIX *MulMatrix0(MATRIX *, MATRIX *, MATRIX *);
void SetRotMatrix(MATRIX *);
void SetTransMatrix(MATRIX *);
void RotTrans(SVECTOR *, VECTOR *, s32 *);

/* Routines of this part that more than one file calls. */
void ReportWorldError(s32);
s32 GetWorldBufferIndex(void);
POLY_GT3 *AllocWorldPrims(s32);
void ResetWorldPrims(void);
void SetWorldScreenOffset(void);
void EndWorldPicture(s16);
s32 FindWorldGround(WorldMesh *, SVECTOR *, Ground *, s16 *, WorldTriangle **, s16 *, u8);
s32 GetWorldCameraMode(void);
s32 GetWorldMapKind(void);
void MakeWorldViewMatrix(s16);
void SetWorldPointMatrix(SVECTOR *);
void SetWorldViewMode(s32);
void SetWorldPlayerControl(s32, s32);
void MoveWorldPlayer(void);
s32 ShowsWorldPositionText(void);
void SetWorldFlightCamera(void);
s32 GetWorldCurveStart(void);
void StartSubmarineRise(void);
void StartSubmarineDive(void);
s32 GetWorldChocoboColour(void);
void UnpackWorldMesh(u8 *, u8 *);
void GetWorldMeshPlace(VECTOR *, SVECTOR *, s16 *, s16 *);
void WrapWorldPosition(VECTOR *);
void MoveWorldViewCentre(VECTOR *, s32);
void GetWorldViewCentre(VECTOR *);

/* Routines of the next part of the map. */
void SelectPlayerEntity(void);
s32 GetPlayerEntityModel(void);
s32 GetPlayerTerrain(void);
void GetPlayerEntityPosition(VECTOR *);
void GetPlayerEntityLastPosition(VECTOR *);
s32 GetWorldRandom(void);
s32 GetWorldDismountStep(void);
void StartWorldFadeOut(s32, s32);

#endif
