/* The shooting coaster: the records and globals its files share. */
#ifndef COASTER_H
#define COASTER_H

/* A command for the sound driver, which RunSoundCommand runs. */
typedef struct {
    s16 command;
    s32 values[8];
} SoundCommand;

/* Where a file lies on the disc. */
typedef struct {
    s32 sector;
    s32 size;
} DiscFile;

/* What the library says of a picture file. */
typedef struct {
    u32 mode;
    RECT *paletteRect;
    u32 *palette;
    RECT *pictureRect;
    u32 *picture;
} PictureFile;

typedef struct {
    SVECTOR corner[3];
    CVECTOR colour[3];
} Triangle;                     /* 0x24 bytes */

typedef struct {
    SVECTOR corner[4];
    CVECTOR colour[2];
} Quad;                         /* 0x28 bytes */

/* A line of the loaded table of models: how many polygons, and two opposite corners of the box around it. */
typedef struct {
    s16 triangleCount;
    s16 quadCount;
    s16 x1, y1, z1;
    s16 unk0A;
    s16 x2, y2, z2;
    s16 unk12;
} ModelInfo;                    /* 0x14 bytes */

typedef struct {
    s16 polygonCount;
    s16 clearedFirst;
    s16 triangleCount;
    s16 quadCount;
    s16 clearedSecond;
    Triangle *triangles;
    Quad *quads;
    s16 x2, x1, z2, z1;
    s32 unk1C;
} Model;                        /* 0x20 bytes */

/* A place where a model stands, in the tree of all of them. */
typedef struct Node {
    Model *model;
    MATRIX matrix;
    struct Node *parent;
    s16 modelNumber;
    s16 id;
    s16 level;                  /* how deep it lies in the tree, which is also its list */
    struct Node *next;
    struct Node *before;
} Node;                         /* 0x38 bytes */

/* The packets of one display: where the next of each kind goes, then the room for them. */
typedef struct {
    POLY_F3 *f3;
    POLY_F4 *f4;
    POLY_G3 *g3;
    POLY_G4 *g4;
    POLY_FT3 *ft3;
    POLY_FT4 *ft4;
    POLY_GT3 *gt3;
    POLY_GT4 *gt4;
    LINE_F2 *f2;
    POLY_F3 f3Room[1];
    POLY_F4 f4Room[1];
    POLY_G3 g3Room[1600];
    POLY_G4 g4Room[30];
    POLY_FT3 ft3Room[1];
    POLY_FT4 ft4Room[300];
    POLY_GT3 gt3Room[1];
    POLY_GT4 gt4Room[1];
    LINE_F2 f2Room[1];
} Packets;

/* One of the two displays that take turns. */
typedef struct {
    DRAWENV draw;
    DISPENV disp;
    u32 ot[4096];               /* the world, by depth */
    u32 unk4070[10];
    u32 ot2[180];               /* what lies over it */
    Packets packets;
} Display;                      /* 0x1265C bytes */

/* What the triangle routines get. */
typedef struct {
    Triangle *triangles;
    POLY_G3 *packet;
    u32 *ot;
    Model *model;
} DrawRequest;

/* A link of the lists of what is drawn of the track. 0xFFFF is none. */
typedef struct {
    u16 before;
    u16 next;
} TrackLink;

/* What a target does. The work values and most of the parameters mean what its kind makes of them. */
typedef struct {
    s32 kind;
    s32 hit;                    /* 1: the beams are on it */
    s32 model;
    s32 alive;
    s32 isFresh;                /* 1 until its first frame */
    s32 ticks;
    s32 path;
    s32 speed;
    s32 unk20;
    s32 unk24;
    s32 work[10];
    s32 params[20];
} Motion;                       /* 0xA0 bytes */

/* A thing on the track that can be hit, and also pieces, sparks and the like. */
typedef struct {
    s32 x, y, z;
    s32 unk0C;
    s32 unk10[2];
    SVECTOR turn;
    s32 unk20[2];
    Motion motion;
    s32 pathLength;
    SVECTOR *pathPlaces;
    s32 unkD0;
    Node *node;
    s16 id;                     /* -1: free */
    s16 isOn;
    SVECTOR corner[8];          /* the middle of each side of its box */
    s32 screen[8];              /* the same on the screen */
} Target;                       /* 0x13C bytes */

/* An entry of the loaded list of targets. */
typedef struct {
    s16 kind;
    s16 unk02;
    s16 model;
    s16 unk06;
    s32 path;
    s32 speed;
    s32 params[20];
} LevelEntry;                   /* 0x60 bytes */

#define SET_RGB(p, red, green, blue) (p)->r0 = (red), (p)->g0 = (green), (p)->b0 = (blue)
#define SET_XY4(p, xa, ya, xb, yb, xc, yc, xd, yd) \
    (p)->x0 = (xa), (p)->y0 = (ya), (p)->x1 = (xb), (p)->y1 = (yb), \
    (p)->x2 = (xc), (p)->y2 = (yc), (p)->x3 = (xd), (p)->y3 = (yd)
#define SET_UV4(p, ua, va, ub, vb, uc, vc, ud, vd) \
    (p)->u0 = (ua), (p)->v0 = (va), (p)->u1 = (ub), (p)->v1 = (vb), \
    (p)->u2 = (uc), (p)->v2 = (vc), (p)->u3 = (ud), (p)->v3 = (vd)

/* the kernel */
extern SoundCommand sound_command;

/* data of the program */
extern u8 coaster_turn_order;
extern DiscFile coaster_files[4];
extern s32 coaster_unread_volume;
extern s32 coaster_second_unread_volume;
extern s32 coaster_car_volume;
extern s32 coaster_beam_volume;
extern MATRIX coaster_lean_matrix;
extern SVECTOR coaster_lean;
extern VECTOR coaster_camera;
extern VECTOR coaster_car_place;
extern VECTOR coaster_start_place;
extern VECTOR coaster_test_point;

/* its variables */
extern s16 *coaster_work_point;
extern s16 *coaster_second_work_point;
extern u8 coaster_sound_channel;
extern VECTOR coaster_first_normal;
extern VECTOR coaster_second_normal;
extern s32 coaster_frame_steps;
extern s32 coaster_first_inside;
extern SVECTOR *coaster_path;
extern s32 coaster_last_beam_volume;
extern s16 coaster_left_gun_x;
extern s16 coaster_left_gun_end_x;
extern s16 coaster_left_gun_y;
extern s32 coaster_second_inside;
extern s16 coaster_left_gun_end_y;
extern s16 coaster_right_gun_x;
extern s16 coaster_right_gun_end_x;
extern s16 coaster_right_gun_y;
extern s32 coaster_speed;
extern s16 coaster_right_gun_end_y;
extern s32 coaster_path_length;
extern SVECTOR *coaster_chosen_track;
extern s32 coaster_target_step;
extern u16 coaster_picture_pages[12];
extern s16 coaster_shot_frames;
extern s32 coaster_fog_near;
extern s32 coaster_fog_far;
extern ModelInfo *coaster_model_table;
extern u16 coaster_first_piece;
extern s32 coaster_next_entry;
extern u32 *coaster_picture_files[9];
extern s32 coaster_first_offset;
extern u16 coaster_first_triangle;
extern s32 coaster_second_offset;
extern u16 coaster_fade_colours;
extern s32 coaster_pad_direction;
extern s32 coaster_triangle_count;
extern Node *coaster_shot_node[2];
extern s32 coaster_pad_unread;
extern s32 coaster_start_frames;
extern volatile s32 coaster_load_stage;
extern s16 coaster_shot_model;
extern s32 coaster_model_count;
extern Node coaster_list_tails[10];
extern s32 *coaster_track_offsets;
extern s16 coaster_shot_points;
extern u32 coaster_old_position;
extern Triangle *coaster_model_triangles;
extern Node coaster_nodes[200];
extern s32 coaster_first_normal_length;
extern u16 coaster_fade_page;
extern Display coaster_displays[2];
extern s32 coaster_second_normal_length;
extern Model coaster_models[];
extern u8 *coaster_fast_ram;
extern s32 coaster_score;
extern u8 coaster_is_paused;
extern s32 coaster_step;
extern Node coaster_root_node;
extern s32 coaster_quad_count;
extern u8 coaster_beam_phase;
extern s32 coaster_track_length;
extern MATRIX *coaster_plain_matrix;
extern u32 coaster_position;
extern Model *coaster_model_by_number[100];
extern u8 coaster_is_playing;
extern Display *coaster_display;
extern Quad *coaster_model_quads;
extern u16 *coaster_pieces_in;
extern s16 coaster_free_targets[100];
extern SVECTOR *coaster_work_vector;
extern SVECTOR *coaster_second_work_vector;
extern s16 coaster_free_nodes[200];
extern MATRIX *coaster_work_matrix;
extern u8 coaster_is_firing;
extern u16 coaster_piece_count;
extern s32 coaster_car_position;
extern SVECTOR *coaster_left_rail;
extern s16 coaster_power;
extern u16 *coaster_triangles_in;
extern u16 coaster_listed_triangles;
extern u8 coaster_fire_delay;
extern u16 coaster_last_piece;
extern Target coaster_new_target;
extern Target coaster_targets[100];
extern u16 coaster_last_triangle;
extern DR_MODE coaster_draw_mode;
extern s16 coaster_first_free_target;
extern s16 coaster_first_free_node;
extern TrackLink coaster_piece_links[9000];
extern u8 coaster_shot_is_shown;
extern s16 coaster_sight_x;
extern s16 coaster_sight_y;
extern u8 coaster_picture_is_on;
extern u8 coaster_is_first_frame;
extern volatile s32 coaster_zero_each_frame;
extern u8 coaster_is_over;
extern s32 *coaster_track_lengths;
extern TrackLink coaster_triangle_links[12000];
extern u16 *coaster_pieces_out;
extern SVECTOR coaster_shot_turn;
extern SVECTOR *coaster_right_rail;
extern u16 coaster_picture_colours[12];
extern Node coaster_list_heads[10];
extern MATRIX coaster_view;
extern SVECTOR *coaster_turns;
extern u16 *coaster_triangles_out;
extern s16 coaster_target_count;
extern u8 *coaster_fast_ram_copy;

/* where the parts of the loaded file lie */
extern s32 coaster_song;
extern u16 *coaster_piece_in_runs;
extern u16 *coaster_piece_out_runs;
extern u8 *coaster_tracks;
extern s32 *coaster_loaded_track_offsets;
extern s32 *coaster_loaded_track_lengths;
extern SVECTOR *coaster_loaded_turns;
extern u16 *coaster_triangle_in_runs;
extern u16 *coaster_triangle_out_runs;
extern Triangle *coaster_land_triangles;
extern u8 *coaster_paths;
extern s32 *coaster_path_offsets;
extern s32 *coaster_path_lengths;
extern LevelEntry *coaster_target_list;
extern u8 *coaster_target_counts;

/* the kernel */
extern s32 PadReadBoth(s32 pad);
extern s32 RunSoundCommand(void);
extern s32 DiscRead(s32 sector, s32 size, void *to, void (*whenDone)(void));
extern s32 DiscReadPacked(s32 sector, s32 size, void *to, void (*whenDone)(void));
extern s32 DiscStep(void);

/* the library */
extern s32 rsin(s32 angle);
extern s32 ratan2(s32 y, s32 x);
extern s32 rand(void);
extern s32 SquareRoot0(s32 value);
extern s32 VectorNormal(VECTOR *from, VECTOR *to);
extern void OuterProduct0(VECTOR *first, VECTOR *second, VECTOR *to);
extern MATRIX *CompMatrix(MATRIX *by, MATRIX *from, MATRIX *to);
extern MATRIX *RotMatrix(SVECTOR *turn, MATRIX *to);
extern MATRIX *RotMatrixYXZ(SVECTOR *turn, MATRIX *to);
extern MATRIX *RotMatrixZYX(SVECTOR *turn, MATRIX *to);
extern void SetFogNearFar(s32 near, s32 far, s32 screen);
extern void SetBackColor(s32 red, s32 green, s32 blue);
extern void SetFarColor(s32 red, s32 green, s32 blue);
extern void SetGeomOffset(s32 x, s32 y);
extern void SetGeomScreen(s32 distance);
extern s32 VSync(s32 mode);
extern s32 DrawSync(s32 mode);
extern s32 ResetGraph(s32 mode);
extern void SetDispMask(s32 isOn);
extern s32 ClearImage(RECT *area, s32 red, s32 green, s32 blue);
extern u32 *ClearOTagR(u32 *ot, s32 count);
extern void DrawOTag(u32 *ot);
extern DRAWENV *PutDrawEnv(DRAWENV *env);
extern DISPENV *PutDispEnv(DISPENV *env);
extern DRAWENV *SetDefDrawEnv(DRAWENV *env, s32 x, s32 y, s32 w, s32 h);
extern DISPENV *SetDefDispEnv(DISPENV *env, s32 x, s32 y, s32 w, s32 h);
extern void SetDrawMode(DR_MODE *packet, s32 onDisplay, s32 dither, s32 tpage, RECT *window);
extern u16 GetTPage(s32 mode, s32 blend, s32 x, s32 y);
extern u16 GetClut(s32 x, s32 y);
extern void SetSemiTrans(void *packet, s32 isOn);
extern void SetPolyF3(POLY_F3 *packet);
extern void SetPolyF4(POLY_F4 *packet);
extern void SetPolyG3(POLY_G3 *packet);
extern void SetPolyG4(POLY_G4 *packet);
extern void SetPolyFT3(POLY_FT3 *packet);
extern void SetPolyFT4(POLY_FT4 *packet);
extern void SetPolyGT3(POLY_GT3 *packet);
extern void SetPolyGT4(POLY_GT4 *packet);
extern void SetLineF2(LINE_F2 *packet);
extern s32 OpenTIM(u32 *file);
extern PictureFile *ReadTIM(PictureFile *picture);

/* the program */
extern u16 CoasterRun(void);
extern void DrawCoasterTarget(Display *display, Node *node, s16 depth, s32 unused, Target *target);
extern void CoasterDrawCar(Display *display, Node *node, s16 depth, s32 unused, Target *target);
extern void CoasterDrawShotModel(Display *display, Node *node, s16 depth, s32 unused, Target *target);
extern void DrawCoasterScenery(void);
extern void DrawCoasterTrack(void);
extern void CoasterSetTrackView(void);
extern void GetTrackPlace(u32 place, s32 height, VECTOR *position, SVECTOR *turn);
extern void CoasterDrawPowerGauge(void);
extern void ShowCoasterHit(Display *display, s16 model, s32 turnX, s32 turnY, s32 turnZ);
extern void CoasterDrawNumber(s32 number, s16 x, s16 y, s16 showsZeros, s16 v);
extern void CoasterDrawPicture(s16 id, s16 x, s16 y, s16 w, s16 h, u8 u, u8 v, u8 uw, u8 vh, u8 isSemi);
extern void CoasterSetBlendPages(void);
extern void SetUpCoasterGame(void);
extern void CoasterLoadFiles(void);
extern void CoasterLoadPictures(void);
extern void LoadCoasterPictureFile(u32 *file);
extern void StartCoasterSounds(void);
extern void FadeCoasterSounds(void);
extern void PlayCoasterSound(s16 sound);
extern void SetBeamSound(u8 volume);
extern void SetCoasterVolumes(void);
extern void CoasterSetUpCamera(void);
extern void CoasterMoveCar(void);
extern void CoasterChooseTrack(u8 track, s32 unused);
extern void CoasterDoNothing(void);
extern void CoasterReadPad(void);
extern void SetUpCoasterScenery(void);
extern void MoveCoasterScenery(s32 speed);
extern void AddCoasterScenery(s32 speed);
extern void RemoveCoasterScenery(s32 speed);
extern void ShowSceneryTriangle(u16 triangle);
extern void HideSceneryTriangle(u16 triangle);
extern void ShowTrackPiece(u16 piece);
extern void HideTrackPiece(u16 piece);
extern void SetUpCoasterTargets(void);
extern void GetTargetPathPlace(u32 place, SVECTOR *path, VECTOR *position, u8 isPlain);
extern void CoasterDrawSight(Display *display);
extern void CoasterDrawBeams(void);
extern s16 AddCoasterTarget(Target *from, s16 parent);
extern s16 TakeTargetSlot(void);
extern void ReturnTargetSlot(s16 id);
extern void AddTargetsOfRide(void);
extern void AddListedTarget(s16 x, s16 y, s16 z, s16 kind, s16 model);
extern void RunCoasterTargets(Display *display);
extern void HitCoasterTarget(Target *target);
extern void DestroyCoasterTarget(Target *target);
extern void CoasterMakeViewPlanes(void);
extern s32 CoasterIsInView(VECTOR *point);
extern Model *CreateCoasterModel(s32 number);
extern Model *TakeCoasterModelHeader(void);
extern Triangle *TakeCoasterTriangles(s32 count);
extern Quad *TakeCoasterQuads(s32 count);
extern void SetUpCoasterModels(void);
extern void CoasterSetUpDisplays(void);
extern void CoasterSetUpPackets(Packets *packets);
extern void CoasterResetPackets(Packets *packets);
extern void SetUpCoasterInstances(void);
extern void ResetCoasterInstance(Node *node, s16 id);
extern Node *CreateCoasterInstance(s16 model, s32 unused1, s32 unused2, s32 unused3, Node *parent, s32 x, s32 y, s32 z,
                           s16 turnX, s16 turnY, s16 turnZ);
extern void FreeCoasterInstance(Node *node);
extern s16 TakeCoasterInstanceNumber(void);
extern void ReturnCoasterInstanceNumber(s16 id);
extern void LinkCoasterInstance(Node *node, Node *parent);
extern void CoasterProjectCorners(SVECTOR *corners, s32 *screen);
extern void ProjectCoasterTriangle(Triangle *triangle, s32 *points);
extern POLY_G3 *CoasterDrawModelTriangles(DrawRequest *request);
extern POLY_G3 *CoasterDrawShotTriangles(DrawRequest *request);
extern POLY_G3 *CoasterDrawTriangle(Triangle *triangle, POLY_G3 *packet, u32 *ot, Triangle *same);
extern POLY_FT4 *CoasterDrawTrackPiece(SVECTOR *left, POLY_FT4 *packet, u32 *ot, SVECTOR *right);

#endif
