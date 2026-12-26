/* What the files of the submarine game share: its records, its globals and the routines called from several files. */
#ifndef SUBMAR_H
#define SUBMAR_H

#include "ff7.h"

#define SEA_ROW 64                   /* the sea is 64 by 64 cells, each 64 wide */
#define SEA_CELLS 4096
#define ENEMY_SUBS 12
#define FIRST_ENEMY_TORPEDO 16       /* 0-15 are the player's */
#define TORPEDOES 32
#define WAYPOINTS 128
#define ORDER_ENTRIES 0x600
#define CELL_OF(steps) ((steps) << 18) /* a cell's number as a place: 64 to a cell, 12 bits of fraction */

/* The bits of the enemies' flags. */
#define ENEMY_MOVES 1
#define ENEMY_STOPPED 2
#define ENEMY_IN_FRONT 4             /* the player looks at it */
#define ENEMY_SEES 8                 /* it looks at the player */
#define ENEMY_IN_RANGE 0x10
#define ENEMY_SINKS 0x20

/* The levels an enemy's alarm goes through. */
#define ALERT_FOUND 0x100
#define ALERT_LOW 0x200
#define ALERT_HIGH 0x400
#define ALERT_LOCKED 0x800

/* The bits of the game's state, sub_state_flags. */
#define SUB_PAUSED 1
#define SUB_ENDED 2
#define SUB_ASKS_TO_QUIT 4
#define SUB_YES_CHOSEN 8

/* The bits of a cell of the sea. */
#define CELL_MOVES 0x1000            /* its height goes to target, not to ground */
#define CELL_MINE 0x2000
#define CELL_HIT 0x8000              /* the lower eight bits count down */

/* A command for the sound driver. */
typedef struct {
    s16 command;
    s32 values[8];
} SoundCommand;

typedef struct {
    s32 sector, size;
} DiscFile;

/* One entry of the table of sines. */
typedef struct {
    s16 sin, cos;
} SineCosine;

/* The stage's clock. All but seconds and hours are counted in sixtieths. */
typedef struct {
    s32 start;
    s32 last;
    s32 now;
    s32 step;                        /* since the frame before, 0 while the game is paused */
    s32 seconds;
    s32 hours;
    s32 played;
    s32 left;
    s32 limit;
    s32 endTime;                     /* runs down once the stage is over */
} StageClock;

/* A picture in video memory. */
typedef struct {
    s32 mode;                        /* 0: four bits a dot, 1: eight */
    RECT area;
    RECT palette;
    u16 tpage;
    u16 clut;
} PictureInfo;

/* One cell of the sea. */
typedef struct {
    u16 height;                      /* of its ground, as it is drawn; the larger, the deeper */
    u16 nextRow, previous, next, previousRow; /* the heights of the four cells beside it */
    u16 flags;
    u16 target;                      /* a mine's height, or the one the ground goes to */
    u16 ground;
} SeaCell;

/* The light the player's submarine throws on the ground. */
typedef struct {
    SVECTOR place;
    SVECTOR direction;
    u8 r, g, b, pad;
    s32 range;
    s32 limit;                       /* cosine of its angle */
} SubLight;

/* A point of an enemy's route. */
typedef struct EnemyRoutePoint {
    VECTOR pos;
    s32 radius;
    s32 speed;
    struct EnemyRoutePoint *next;    /* a number in the file */
    s32 unk1C;
} EnemyRoutePoint;

/* What a part of a submarine's model is made of; only its address is used here. */
typedef struct {
    s32 unk00, unk04, unk08, unk0C;
} SubModel;

typedef struct {
    VECTOR pos;                      /* 12 bits of fraction */
    s32 hull;
    SVECTOR heading;                 /* 4096 long */
    SVECTOR rot;
    SVECTOR targetRot;
    s32 speed;
    s32 targetSpeed;
    s32 flags;
    u32 alert;
    s32 alertTimer;
    s32 distance;                    /* to the player */
    s32 aheadShare;                  /* how far it lies in the direction the player looks */
    s32 sideShare;
    SVECTOR toPlayer;
    SubModel *model;
    EnemyRoutePoint *waypoint;
    s32 waypointDistance;
    u32 tubes[4];                    /* 0x20000 loaded, 0x10000 and a count while it loads */
    s32 cell;
} EnemySub;

/* The player's submarine. */
typedef struct {
    VECTOR pos;
    s32 hull;
    SVECTOR rot;
    SVECTOR right;
    SVECTOR up;
    SVECTOR direction;
    SVECTOR steer;
    SVECTOR turnRate;
    SVECTOR viewRot;
    SVECTOR cameraRot;
    SVECTOR unk54;
    SVECTOR courseRot;               /* its heading alone, without the tilt */
    SVECTOR courseDirection;
    s32 view;
    s32 showsFarView;
    s32 cameraOffset;
    VECTOR unk78;
    SVECTOR ahead;                   /* the point the ground is drawn around */
    s32 cell;
    s32 leansInTurns;
    s32 keepsPitch;                  /* the camera does not follow the view's pitch */
    s32 warnings;
    s32 wasBlocked;
    s32 lastTurn;
    s32 throttle;
    s32 speed;
    SubModel *model;
    u32 tubes[4];
} PlayerSub;

/* A torpedo and the trail behind it. */
typedef struct {
    VECTOR pos;                      /* 12 bits of fraction, as the target */
    VECTOR target;
    SVECTOR rot;
    SVECTOR right;                   /* its three axes, 4096 long */
    SVECTOR up;
    SVECTOR direction;
    SVECTOR targetRot;
    SVECTOR targetDirection;
    SVECTOR toPlayer;
    s32 playerDistance;
    s32 playerSideShare;             /* how far it lies to the side of the player */
    s32 playerAheadShare;            /* how far it lies in the direction the player looks */
    s32 targetDistance;
    s32 targetShare;                 /* how far the target lies in the direction it goes */
    s32 topSpeed;
    s32 speed;
    s32 life;                        /* frames until it, or its explosion, is over */
    s32 hitDistance;
    s32 state;
    s32 cell;
    EnemySub *targetSub;             /* the player's record begins as an enemy's does */
    s32 trailTime;
    SVECTOR *trailPoints[5];         /* the newest first */
    SVECTOR trail[5];
} Torpedo;

/* Where the player starts, in cells. */
typedef struct {
    VECTOR cell;
    s32 hull;
    SVECTOR rot;
    s32 speed;
    s32 view;
    s32 model;
} PlayerSubStart;

/* Where an enemy starts, in cells. */
typedef struct {
    VECTOR cell;
    s32 hull;
    SVECTOR rot;
    s32 speed;
    s32 targetSpeed;
    s32 flags;
    s32 model;
    s32 waypoint;
} EnemySubStart;

/* The values of a stage, behind the map in its file. */
typedef struct {
    s32 timeLimit;
    s32 heightShift;
    s32 floor;                       /* the least depth: the submarine rises no higher */
    s32 mineCount;
    s32 sonarAllowed;
    s32 torpedoRange, torpedoSpeed, torpedoLife; /* the life is the range through the speed */
    s32 enemyTorpedoRange, enemyTorpedoSpeed, enemyTorpedoLife;
    PlayerSubStart player;
    EnemySubStart enemies[ENEMY_SUBS];
} SubStage;

/* The turn of the view when a stage is over. */
typedef struct {
    SVECTOR start, end;
    SVECTOR change;
    s32 startOffset, endOffset, changeOffset;
    s32 startLength, endLength, changeLength;
    s32 progress, step;
    s32 isChanging;
} ViewChange;

/* A line of three points; the last word ends it. */
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0, x1, y1, x2, y2;
    u32 pad;
} LINE_F3;

/* A part of the panel: a sprite with the drawing mode it needs. */
typedef struct {
    DR_MODE mode;
    SPRT sprite;
} ModeSprite;

/* How far the picture is moved by the shake. */
typedef struct {
    s16 x, y;
} ShakeOffset;

/* The two lines that make the frame around an enemy: the upper right half and the lower left one. */
typedef struct {
    LINE_F3 upper;
    LINE_F3 lower;
} EnemyFrame;

/* A gauge with a number of four digits: the needle, the first sign and the digits. */
typedef struct {
    SPRT needle;
    SPRT digits[4];
} NumberGauge;

/* A gauge: its picture, then its numbers. */
typedef struct {
    DR_MODE mode;
    SPRT frame;
    DR_MODE numberMode;
    SPRT numbers[7];
} PanelGauge;

/* The bar of the hull: the shaded part and its frame. */
typedef struct {
    DR_MODE barMode;
    POLY_G4 bar;
    DR_MODE frameMode;
    SPRT frame;
} HullBar;

/* A window with a moving picture. */
typedef struct {
    SPRT frame, label;
    POLY_GT4 picture;
    SPRT cover;
} PanelWindow;

typedef struct {
    DR_MODE mode;
    TILE tile;
} FadeTile;

/* The first and last packet of a part of the panel. */
typedef struct {
    u32 *first;
    u32 *last;
} PacketChain;

/* The kernel's */
extern SineCosine sin_cos_rows[];
extern s16 arctangents[];
extern SoundCommand sound_command;

/* Files on the disc */
extern DiscFile sub_first_sound_file;
extern DiscFile sub_second_sound_file;
extern DiscFile sub_message_picture_file;
extern DiscFile sub_panel_picture_file;
extern s32 sub_stage_files[];              /* sector and size of each stage */

/* The game's state */
extern u8 sub_stage_number[];
extern u16 sub_stage_won;
extern s32 sub_outcome[];
extern s32 sub_state_flags;
extern StageClock sub_clock;
extern s32 sub_time_bonus;
extern s16 sub_draw_buffer;
extern s16 sub_order_last;
extern s16 sub_order_first;
extern u16 sub_screen_centre_x[];
extern u16 sub_screen_centre_y[];
extern ShakeOffset sub_shake_now;
extern MATRIX sub_identity_matrix;
extern s32 sub_view_length;
extern VECTOR sub_left_axis;
extern VECTOR sub_up_axis;
extern VECTOR sub_back_axis;

/* Buttons */
extern u16 sub_repeat_timers[];
extern u16 sub_repeat_buttons[];
extern u16 sub_buttons[];
extern u16 sub_buttons_before;
extern u16 sub_buttons_pressed[];
extern u16 sub_buttons_repeated;
extern u16 sub_buttons_two[];
extern u16 sub_buttons_two_before;
extern u16 sub_buttons_two_pressed;
extern u16 sub_buttons_two_repeated;

/* The ground */
extern s16 sea_first_column;
extern s16 sea_last_column;
extern s16 sea_first_row;
extern s16 sea_last_row;
extern SubLight sub_light;
extern u16 sub_root_table[];
extern u16 sub_inverse_root_table[];
extern s16 sub_light_shares[];
extern s32 sea_ground_colours[];
extern SeaCell sea_cells[];

/* The enemies */
extern s32 enemy_ahead_limit;
extern s32 enemy_sight_limit;
extern s32 enemy_sub_total[];
extern s32 enemy_subs_sunk[];
extern s32 enemy_subs_sinking[];
extern s32 enemy_hull_total[];
extern s32 enemies_may_shoot;
extern s16 enemy_frame_sizes[];
extern EnemySub enemy_subs[];

/* The panel */
extern PictureInfo sub_panel_picture;
extern PictureInfo sub_message_picture;
extern s32 tube_load_time[];
extern s32 sub_warning_volume;
extern s32 panel_sonar_step[];
extern s32 panel_strip_step[];
extern s32 panel_strip_picture[];
extern s32 panel_run_one[];
extern s32 panel_run_two[];
extern s32 panel_run_three[];
extern ModeSprite panel_warning_lamps[];
extern PanelGauge panel_depth_scale;
extern PanelGauge panel_speed_scale;
extern SPRT panel_pitch_gauge[];
extern NumberGauge panel_depth_needle;
extern NumberGauge panel_speed_needle;
extern SPRT panel_compass[];
extern HullBar panel_hull_bar;
extern u16 panel_strip_places[];
extern PanelWindow panel_right_window;
extern PanelWindow panel_left_window;
extern SPRT panel_picture_one[];
extern SPRT panel_picture_two[];
extern SPRT panel_picture_three[];
extern SPRT panel_tubes[];
extern SPRT panel_pause_picture;
extern DR_MODE panel_message_mode;
extern FadeTile sub_fade_tile;
extern SPRT message_mission_complete[];
extern SPRT message_mission_incomplete[];
extern SPRT message_time_limit[];
extern SPRT panel_time_left[];
extern SPRT message_pause[];
extern SPRT message_quit[];
extern SPRT message_targets[];
extern SPRT message_score[];
extern PacketChain panel_parts[];
extern PacketChain panel_messages[];
extern u32 panel_order_table[];
extern u32 warning_order_table[];

/* The shake of the picture */
extern s32 sub_shake_step[];
extern s32 sub_shake_change;
extern s32 sub_shake;
extern s16 sub_shake_x;
extern s16 sub_shake_y;

/* The player, the sonar and the torpedoes */
extern PlayerSub player_sub;
extern s32 torpedoes_missed;
extern s32 torpedo_trail_time;
extern s32 sonar_ring_active;
extern s32 sonar_range;
extern s32 sonar_ring_width;
extern s32 sonar_ring_radius;
extern SVECTOR sub_model_place;
extern SVECTOR sub_model_turn;
extern SubModel sub_models[];
extern s32 sub_sea_see_through;
extern Torpedo torpedoes[];

/* The stage's file: the map, the values, the routes; the sounds */
extern u8 sea_map[];
extern SubStage sub_stage;
extern EnemyRoutePoint enemy_route_points[];
extern u8 sub_first_sound_data[];
extern u8 sub_second_sound_data[];

/* The screen and the packets, for each of the two picture buffers */
extern DRAWENV sub_draw_envs[];
extern DISPENV sub_display_envs[];
extern VECTOR sub_up_direction;
extern MATRIX sub_camera_matrix;
extern u8 enemy_model_packets[][0x10680];
extern u8 sea_ground_packets[][0x30000];
extern u32 sub_order_tables[][ORDER_ENTRIES];
extern ViewChange sub_view_change;
extern u8 player_model_packets[][0x15E0];
extern u8 enemy_line_packets[][0x1440];
extern LINE_F3 enemy_frame_packets[][ENEMY_SUBS * 2];

/* The library */
extern s32 PadReadBoth();
extern s32 RunSoundCommand();
extern s32 DiscRead();
extern s32 DiscReadPacked();
extern s32 DiscStep();
extern s32 VSync();
extern s32 rand();
extern void srand();
extern void SetDefDrawEnv();
extern void SetDefDispEnv();
extern s32 GetGraphType();
extern void SetDispMask();
extern s32 DrawSync();
extern void ClearImage();
extern void LoadImage();
extern void ClearOTag();
extern void ClearOTagR();
extern void DrawOTag();
extern void PutDrawEnv();
extern void PutDispEnv();
extern void SetDrawMode();
extern void MargePrim();

/* The first half */
extern void StartSubEndView(void);
extern void SubOrderTableTrim(void);
extern void StartSubNoises(s32 stage);
extern void SubPictureLoad(u32 *file, PictureInfo *picture);
extern void SubPanelPicturesLoad(void);
extern void SubStageLoad(u8 stage);
extern void SubDisplayInit(void);
extern void SubPadsRead(void);
extern void UpdateSubCamera(void);
extern void SubCameraTurnMatrix(SVECTOR *angles, MATRIX *matrix);
extern POLY_F4 *SeaGroundDraw(void);
extern void LoadSeaHeights(void);
extern void ScatterSubMines(s16 count);
extern void UpdateSeaCells(void);
extern void AimEnemySubs(void);
extern s32 GetEnemySubAngle(s32 height, s32 length);
extern s32 MakeEnemySubUnitVector(VECTOR *way);
extern void UpdateEnemySubs(void);
extern void LockEnemySub(void);
extern void DrawEnemySubs(void);
extern void DrawEnemyDepthLines(void);
extern void DrawEnemyFrames(void);
extern void LoadEnemyRoutes(EnemyRoutePoint *point);
extern void PlaceEnemySubs(EnemySubStart *start);
extern void SubPanelInit(void);
extern void SetSubScoreDigits(void);
extern void SetSubTargetDigits(void);
extern void SubQuitAnswerShow(s32 yes);
extern void SubPanelPartShow(s32 layer, s32 on);
extern void SubMessageShow(s32 message);
extern void SubSecondMessageShow(s32 message);
extern void SubWarningsShow(void);
extern void UpdateSubHud(void);

/* The second half */
extern void ShakeSubPicture();
extern void PlayTorpedoNoise();
extern void PlayEnemySubNoise();
extern void SteerPlayerSub();
extern void MovePlayerSub();
extern void PlayerSubTouch();
extern void DrawPlayerDepthLine();
extern void PlacePlayerSub();
extern void UpdateTorpedoes();
extern void DrawTorpedoes();
extern void ResetTorpedoes();
extern void SeaMinesList();
extern void SeaMinesDraw();
extern u8 *SubModelDraw(u8 *packet, SubModel *model);
extern void SeaBedDraw();

/* Sony's macros that ff7.h lacks */
#define getTPage(mode, mix, x, y) ((GetGraphType() == 1 || GetGraphType() == 2) ? \
    ((((mode) & 3) << 9) | (((mix) & 3) << 7) | (((y) & 0x300) >> 3) | (((x) & 0x3FF) >> 6)) : \
    ((((mode) & 3) << 7) | (((mix) & 3) << 5) | (((y) & 0x100) >> 4) | (((x) & 0x3FF) >> 6) | (((y) & 0x200) << 2)))
#define getClut(x, y) (((y) << 6) | (((x) >> 4) & 0x3F))
#define termPrim(p) setaddr(p, 0xFFFFFF)
#define addPrims(ot, first, last) setaddr(last, getaddr(ot)), setaddr(ot, first)

#endif
