/* The motorcycle chase: its records and the globals its files share.
 * The road is a ring of 80 pieces that is laid ahead of the riders and drawn from the nearest piece on.
 * Places on the road count 0x100 for each piece. */
#ifndef HIGHWAY_H
#define HIGHWAY_H

typedef struct Object Object;

#define ROAD_PIECES 80
#define RIDERS 6
#define OBJECT_LEVELS 10

/* ---- pictures ---- */

/* The place of a four-cornered picture in the texture memory: the texture words of a POLY_FT4. */
typedef struct {
    u8 u0, v0;
    u16 clut;
    u8 u1, v1;
    u16 tpage;
    u8 u2, v2;
    u16 pad0A;
    u8 u3, v3;
    u16 pad0E;
} Picture;

/* One of the five strength gauges: where it stands on the screen and its pictures. */
typedef struct {
    s16 x, y;
    s16 barX, barY;
    u8 u[4];                    /* 0 the plate, 1 to 3 the faces */
    u8 v[4];
    u8 w, h;                    /* of the plate */
    u8 faceSize;
    u8 faceLeft;                /* the face's distance from x */
} Gauge;

/* The strength a gauge shows. */
typedef struct {
    u16 full;
    u16 left;
    s16 damageTaken;
    s16 clearedAtStart;
    u8 flash;
    u8 face;
} Strength;

/* What ReadTIM tells of a picture file. */
typedef struct {
    u32 mode;
    RECT *clutPlace;
    u32 *clut;
    RECT *pixelPlace;
    u32 *pixels;
} TimImage;

/* ---- drawing ---- */

/* The room for a frame's polygons, and the next free one of each kind. */
typedef struct {
    POLY_G3 *f3;                /* 00  f3, f4 and g3 share one room */
    POLY_G3 *f4;                /* 04 */
    POLY_G3 *g3;                /* 08 */
    POLY_G4 *g4;                /* 0C */
    POLY_FT3 *ft3;              /* 10 */
    POLY_FT4 *ft4;              /* 14 */
    void *gt3;                  /* 18  no room: the end */
    void *gt4;                  /* 1C */
    POLY_G3 g3s[2500];          /* 20 */
    POLY_G4 g4s[2];             /* 11190 */
    POLY_FT3 ft3s[800];         /* 111D8 */
    POLY_FT4 ft4s[800];         /* 175D8 */
} Packets;                      /* 1F2D8 bytes */

/* One of the two frames that take turns. */
typedef struct {
    DRAWENV draw;               /* 0000 */
    DISPENV disp;               /* 005C */
    u32 topOt[10];              /* 0070  drawn last */
    u32 mainOt[0x1000];         /* 0098 */
    u32 unk4098[1000];
    u32 farOt[20];              /* 5038  drawn first: the sky and the town */
    Packets packets;            /* 5088 */
} Frame;                        /* 24360 bytes */

/* What the polygon drawers of a model without textures take. */
typedef struct Model Model;
typedef struct {
    void *meshes;
    POLY_G3 *packet;
    u32 *ot;
    Model *model;
} MeshRequest;

/* A model that is ready to be drawn. */
struct Model {
    s16 polygonCount;           /* 00 */
    s16 clearedFirst;
    s16 g3Count;                /* 04 */
    s16 ft3Count;               /* 06 */
    s16 clearedSecond;
    u8 *g3Meshes;               /* 0C  36 bytes for each polygon */
    u8 *ft3Meshes;              /* 10  40 bytes for each polygon */
    s16 x2;
    s16 x1;
    s16 z2;
    s16 z1;
    s16 size;                   /* 1C  how far it reaches, for the test whether it is in the picture */
    s16 pad1E;
};

/* A model in the model file's table. */
typedef struct {
    s16 g3Count;                /* 00 */
    s16 ft3Count;               /* 02 */
    s16 x1;
    s16 pad06;
    s16 z1;
    s16 pad0A;
    s16 x2;
    s16 pad0E;
    s16 z2;
    s16 pad12;
    s16 size;                   /* 14 */
    s16 pad16;
} ModelEntry;

/* A thing in the world. Its place counts from its parent's; objects of equal depth in the tree form a list. */
struct Object {
    Model *model;               /* 00 */
    MATRIX matrix;              /* 04 */
    Object *parent;             /* 24 */
    s16 kind;                   /* 28  the model's number */
    s16 slot;                   /* 2A  its own number */
    s16 level;                  /* 2C  how many parents it has */
    s16 pad2E;
    Object *prev;               /* 30 */
    Object *next;               /* 34 */
};

/* ---- the road ---- */

typedef struct {
    VECTOR pos;                 /* 000 */
    SVECTOR turn;               /* 010 */
    MATRIX matrix;              /* 018  its place in here is seen from the camera */
    s32 unk38;
    s32 length;                 /* 03C  the course step's length number */
    s32 bend;                   /* 040  0 straight, 1 one way, 2 the other */
    s16 width;                  /* 044 */
    s16 pictures[10];           /* 046  0 the road, 3 the sides, 9 set: not drawn, the tunnel is there */
    s16 unk5A;
    SVECTOR corners[4];         /* 05C  far edge seen from the camera: road left, right, wall left, right */
    u8 unk7C[0x74];
    Object *things[20];         /* 0F0 */
    u8 thingCount;              /* 140 */
    u8 pad141[3];
} RoadPiece;                    /* 144 bytes */

/* A step of the course. */
typedef struct {
    u8 bend;                    /* 0 straight, 1 one way, 2 the other */
    u8 length;                  /* gives the bend's radius */
    s16 count;                  /* pieces of road */
    s16 roll;                   /* the angles the road has at the end of the step */
    s16 pitch;
    s16 width;
    s16 pattern;                /* the order of its road pictures */
} CourseStep;

/* The front or back edge of a piece of road on the screen. */
typedef struct {
    s32 xy[4];                  /* road left, right, wall left, right */
    s32 z[4];
} RoadEdge;

/* The work place in the fast RAM. */
typedef struct {
    u8 unk00[0x30];
    VECTOR side;                /* 030  a place beside the middle of the road */
    VECTOR here;                /* 040  the same turned with a piece and with the next one */
    VECTOR ahead;               /* 050 */
    VECTOR from;                /* 060  the two places in the world */
    VECTOR to;                  /* 070 */
    u8 unk80[0x88];
    SVECTOR mids[11];           /* 108  points between the corners of a piece that is split up */
    s32 midXy[11];              /* 160 */
    RoadEdge near;              /* 18C */
    u8 unk1AC[0x20];
    RoadEdge far;               /* 1CC */
} WorkRam;

/* The camera. */
typedef struct {
    MATRIX matrix;              /* 00 */
    MATRIX offsetMatrix;
    MATRIX turnMatrix;
    MATRIX rollMatrix;
    MATRIX farMatrix;           /* 80  for the sky and the town */
    s16 rollAngles[4];
    SVECTOR corners[4];         /* A8  the edge of a piece of road before it is turned */
} Camera;

/* ---- the riders ---- */

enum { RIDER_RIDES = 0, RIDER_HURT = 1, RIDER_FALLS = 2, RIDER_ABSENT = 5, RIDER_LEAVES = 6 };
enum { KIND_PLAYER = 0, KIND_TRUCK = 1, KIND_ENEMY = 2, KIND_BOSS = 10 };

typedef struct {
    s32 mode;                   /* 00  RIDER_... */
    s32 kind;                   /* 04  KIND_... */
    s32 motion;                 /* 08  its entries in the table of motions */
    s32 otherMotion;            /* 0C */
    s32 count;                  /* 10  number of parts that are drawn */
    s32 partCount;              /* 14 */
    s32 side;                   /* 18  place across the road, 0 the middle */
    s32 unk1C;
    s32 ahead;                  /* 20  place along the road from the chase's place on */
    s32 unk24;
    s32 unk28;
    s32 aheadMost;              /* 2C */
    s32 unk30;
    s32 unk34;
    s32 aheadLeast;             /* 38 */
    s32 baseSide;               /* 3C  where a path began */
    s32 baseAhead;              /* 40 */
    s32 lastX;                  /* 44 */
    s32 clearedWhenMade;
    s32 level[3];               /* 4C  where its parts go in the drawing order */
    s32 unk58;
    s32 unk5C;
    s32 back;                   /* 60  the room it takes */
    s32 front;                  /* 64 */
    s32 leftWidth;              /* 68 */
    s32 rightWidth;             /* 6C */
    s32 unk70;
    s32 unk74;
    s32 chance;                 /* 78  of a new push, in 4096ths */
    s32 power;                  /* 7C  of a push */
    s32 aim;                    /* 80  chance that a push goes towards the truck, in 4096ths */
    s32 longestPush;            /* 84 */
    s32 strength;               /* 88 */
    s32 fullStrength;           /* 8C */
    s32 sort;
    s32 unk94;
    s32 unk98;
    s32 unk9C;
    s32 setWhenMade;
    s32 sideSpeed;              /* A4 */
    s32 unkA8;
    s32 aheadSpeed;             /* AC */
    s32 motionOn;               /* B0 */
    s32 motionNumber;           /* B4 */
    s32 motionFrame;            /* B8 */
    s32 otherOn;                /* BC */
    s32 otherNumber;            /* C0 */
    s32 otherFrame;             /* C4 */
    s32 lean;                   /* C8 */
    s32 onPath;                 /* CC  0 no, 1 yes, 2 its path is at the end */
    s32 path;                   /* D0 */
    s32 pathEnd;                /* D4 */
    s32 pathPlace;              /* D8 */
    s32 unkDC[6];
    s32 push;                   /* F4  the truck: frames of the push that are left */
    s32 pushA;                  /* F8  the truck: the push's direction. The boss: frames left */
    s32 pushB;                  /* FC  the truck: it was hit and has lost its power. The boss: the direction */
    s32 hurtFrames;
    s32 swing;                  /* 104  frames of the swing with the sword, its sign the side */
    s32 fallFrames;
    s32 tilt;                   /* 10C  the player: how far he leans. The boss: 3 while its fire is lit */
    s32 turn;                   /* 110 */
    s32 unk114[6];
    s32 damage;                 /* 12C */
    s32 unk130[4];
} RiderState;                   /* 140 bytes */

typedef struct {
    VECTOR pos;                 /* 00 */
    SVECTOR turn;               /* 10 */
    Object *parts[10];          /* 18 */
    RiderState state;           /* 40 */
} Rider;                        /* 180 bytes */

/* A motion that is being played. */
typedef struct {
    u8 inUse;                   /* 00 */
    u8 unk01[25];
    u16 unk1A;
    s32 unk1C;
    s32 unk20;
} Motion;

/* ---- globals ---- */

extern u8 savedVars[];             /* the saved variables */
extern u8 saved_chase_score_low;
extern u8 saved_chase_score_high;
extern u8 saved_chase_record_low;
extern u8 saved_chase_record_high;

extern s32 chase_frame_lines;              /* time of the last frame in lines */
extern VECTOR chase_camera_pos;           /* the camera's place */
extern s32 left_wall_order;              /* moves the left walls in the drawing order */
extern s32 right_wall_order;              /* the same for the right walls */
extern ModelEntry *model_file_entries;      /* parts of the model file */
extern u8 *model_file_plain;
extern u8 *model_file_textured;
extern CourseStep *story_course;      /* the course and its picture patterns in the story */
extern u8 *story_road_patterns;
extern CourseStep *arcade_course;      /* and in the arcade */
extern u8 *arcade_road_patterns;
extern u32 *chase_picture_files[];           /* the 52 picture files */
extern u8 chase_frame_parity[];             /* 0 and 1 in turn */
extern u32 *model_ot;             /* the frame's drawing order moved by rider_order_shift */
extern Rider riders[];          /* 0 the player, 1 the truck, 2 to 4 enemies, 5 the boss */
extern Object chase_objects[];         /* the 400 objects */
extern u8 chase_in_arcade;               /* 1 the arcade's chase, 0 the story's */
extern s32 player_out_of_control;              /* the player has no hold of the motorcycle */
extern u8 chase_fade;               /* a fade is going on */
extern s32 burst_first_models;              /* first models of the riders */
extern s32 player_smoke_first_model;
extern s32 enemy_burst_model;
extern s32 boss_fire_model;
extern u16 road_texture_pages[];            /* the road's texture pages */
extern u16 wall_texture_pages[];            /* the walls' texture pages */
extern s32 rider_order_shift;
extern MATRIX unit_matrix;           /* a matrix that changes nothing */
extern s32 course_step_length;              /* length number of the course step */
extern u16 chase_unread_second_page;
extern u8 enemies_stopped;               /* no more enemies come */
extern VECTOR row_places[];         /* last place of each of the ten rows of things */
extern Motion *motions;
extern ModelEntry *open_model_entries;
extern u16 chase_picture_pages[];
extern s32 riders_place;              /* the chase's place, for the riders */
extern Model *chase_models[];         /* the 181 models */
extern Picture wall_pictures[];        /* the eight walls */
extern s32 chase_pad_direction;              /* the pad's direction as a number pad gives it */
extern s32 chase_score;              /* the score */
extern u8 enemies_come;               /* enemies that have come */
extern s32 plain_meshes_used;              /* polygons without texture given out */
extern s32 player_swing;              /* the player swings: 1 one side, 2 the other */
extern s16 next_free_objects[];            /* the free object that follows each one */
extern u8 enemy_wait;               /* frames until enemies may come */
extern s32 chase_begun;
extern Frame *riders_frame;           /* the frame, for the riders */
extern s32 chase_models_used;              /* models set up */
extern Object object_list_heads[];         /* heads of the lists of objects, one for each level */
extern s16 course_steps_begun;              /* course steps begun */
extern RoadPiece road_pieces[];
extern u16 chase_unread_palette;
extern u8 *open_plain_meshes;
extern CourseStep *next_course_step;      /* the next step */
extern Frame chase_frames[];          /* the two frames */
extern Model chase_model_room[];
extern MATRIX *chase_work_matrix;          /* work matrix in the fast RAM */
extern s16 first_free_object;              /* first free object */
extern Picture wall_upper_pictures[];        /* upper halves of the walls */
extern s32 step_roll_gained;              /* roll gained in the step, << 16 */
extern u8 chase_camera_way;               /* the way the camera looks */
extern Picture wall_lower_pictures[];        /* lower halves of the walls */
extern s32 road_pieces_passed;              /* road pieces passed */
extern s32 roll_per_piece;              /* roll gained in a piece, << 16 */
extern Object chase_root_object;           /* the root of the objects */
extern s16 chase_root_level;              /* the root's level */
extern u8 tunnel_laid;               /* the tunnel's mouth has been laid */
extern s32 textured_meshes_used;              /* polygons with texture given out */
extern s32 step_start_roll;              /* roll at the step's start */
extern s16 step_pieces_left;              /* pieces left in the step */
extern Picture road_pictures[];        /* the eleven road pictures */
extern u8 new_step_due;               /* a new course step is to begin */
extern u16 chase_unread_page;
extern VECTOR road_end_pos;           /* where the road has come to */
extern s16 step_pattern;              /* picture pattern of the step */
extern Picture road_half_pictures[];        /* left and right halves of the road pictures */
extern Strength chase_strengths[];
extern Picture road_part_pictures[];        /* eight parts of each road picture */
extern Frame *chase_frame;           /* the frame that is being made */
extern u8 *open_textured_meshes;
extern u8 chase_over;               /* the chase is over */
extern u16 gauge_palette;
extern u32 chase_high_score;              /* the high score */
extern s32 step_end_roll;              /* roll at the step's end */
extern s32 road_heading;              /* the way the road runs */
extern s32 step_pitch_gained;              /* pitch gained in the step, << 16 */
extern u8 *step_road_pattern;
extern WorkRam *chase_work_ram;
extern s32 pitch_per_piece;              /* pitch gained in a piece, << 16 */
extern u8 *step_road_pattern_copy;
extern u8 pattern_place;               /* place in the picture pattern */
extern u8 pattern_length;               /* its length */
extern s32 step_start_pitch;              /* pitch at the step's start */
extern u8 pattern_place_copy;
extern u8 pattern_length_copy;
extern u8 step_bend;               /* the step's bend */
extern Gauge strength_gauges[];
extern SVECTOR *split_points[];       /* the points between the corners, in the fast RAM */
extern DR_MODE chase_draw_mode;
extern u16 gauge_texture_page;
extern s32 *split_points_xy[];           /* the same points on the screen */
extern u8 chase_message;               /* number of the message on the screen, 0 none */
extern s32 next_road_piece;              /* the road piece that is laid next */
extern u16 road_palettes[];            /* the road's palettes */
extern u8 *road_patterns;              /* the picture patterns */
extern Camera *chase_camera;
extern s32 step_turn_gained;              /* turn since the step's start */
extern s32 turn_per_piece;              /* turn in a piece */
extern u16 wall_palettes[];            /* the walls' palettes */
extern s32 chase_view_reach;              /* how far the picture reaches */
extern s32 step_end_pitch;              /* pitch at the step's end */
extern Object object_list_ends[];         /* ends of the lists of objects */
extern u16 chase_unread_second_palette;
extern s16 step_width;              /* width of the step's road */
extern s32 chase_place;              /* the chase's place on the road */
extern u16 chase_picture_palettes[];

/* ---- Sony's library ---- */

extern s32 rand(void);
extern s32 abs(s32 value);
extern s32 rsin(s32 angle);
extern s32 rcos(s32 angle);
extern s32 ratan2(s32 y, s32 x);
extern s32 csqrt(s32 value);
extern s32 SquareRoot0(s32 value);
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *out);
extern VECTOR *ApplyMatrixLV(MATRIX *matrix, VECTOR *in, VECTOR *out);
extern SVECTOR *ApplyMatrixSV(MATRIX *matrix, SVECTOR *in, SVECTOR *out);
extern MATRIX *RotMatrix(SVECTOR *turn, MATRIX *out);
extern MATRIX *RotMatrixYXZ(SVECTOR *turn, MATRIX *out);
extern void SetBackColor(s32 r, s32 g, s32 b);
extern void SetFarColor(s32 r, s32 g, s32 b);
extern void SetGeomOffset(s32 x, s32 y);
extern void SetGeomScreen(s32 h);
extern void SetFogNearFar(s32 near, s32 far, s32 h);
extern s32 VSync(s32 mode);
extern s32 DrawSync(s32 mode);
extern s32 ResetGraph(s32 mode);
extern void SetDispMask(s32 on);
extern DRAWENV *SetDefDrawEnv(DRAWENV *env, s32 x, s32 y, s32 w, s32 h);
extern DISPENV *SetDefDispEnv(DISPENV *env, s32 x, s32 y, s32 w, s32 h);
extern DRAWENV *PutDrawEnv(DRAWENV *env);
extern DISPENV *PutDispEnv(DISPENV *env);
extern s32 ClearImage(RECT *place, s32 r, s32 g, s32 b);
extern s32 LoadImage(RECT *place, u32 *data);
extern u32 *ClearOTagR(u32 *ot, s32 count);
extern void DrawOTag(u32 *ot);
extern void SetDrawMode(DR_MODE *mode, s32 dfe, s32 dtd, s32 tpage, RECT *window);
extern u16 GetTPage(s32 depth, s32 mix, s32 x, s32 y);
extern u16 GetClut(s32 x, s32 y);
extern void SetPolyG3(POLY_G3 *poly);
extern void SetPolyG4(POLY_G4 *poly);
extern void SetPolyFT3(POLY_FT3 *poly);
extern void SetPolyFT4(POLY_FT4 *poly);
extern s32 OpenTIM(u32 *file);
extern TimImage *ReadTIM(TimImage *image);

/* ---- the chase's own routines ---- */

extern void RunChase(void);
extern void MeasureChaseFrameTime(void);
extern void DrawChaseRoad(Frame *frame);
extern void DrawChaseObject(Frame *frame, Object *object, s16 order, s32 unused);
extern void DrawChaseTown(Frame *frame, Object *object, s16 height);
extern void DrawChaseSky(Frame *frame, Object *object, s16 height);
extern MATRIX *PlaceChaseObjectInView(Frame *frame, Object *object, MATRIX *out);
extern void DrawChaseArcadeScore(Frame *frame);
extern void SetUpChase(void);
extern void SetUpChaseFrames(void);
extern void EmptyChaseFrame(void);
extern void SetUpChasePolygons(Packets *packets);
extern void FreeChasePolygons(Packets *packets);
extern void ClearChaseObjects(void);
extern void ResetChaseObject(Object *object, s16 slot);
extern Object *MakeChaseObject(s16 kind, s32 unused1, s32 unused2, s32 unused3, Object *parent, s32 x, s32 y, s32 z, s16 turnX, s16 turnY, s16 turnZ);
extern void MoveChaseObject(Object *object, SVECTOR *turn, VECTOR *pos);
extern Object *MakeChaseObjectFromVectors(s16 kind, Object *parent, VECTOR *pos, SVECTOR *turn);
extern void RemoveChaseObject(Object *object);
extern s16 TakeChaseObjectSlot(void);
extern void FreeChaseObjectSlot(s16 slot);
extern void LinkChaseObject(Object *object, Object *parent);
extern void UnlinkChaseObject(Object *object);
extern void OpenChaseModels(void);
extern Model *MakeChaseModel(s32 number);
extern Model *TakeChaseModel(void);
extern u8 *TakeChasePlainMeshes(s32 count);
extern u8 *TakeChaseTexturedMeshes(s32 count);
extern void LoadChasePictures(void);
extern void LoadChasePictureFile(u32 *file);
extern void PlaceRoadPictures(void);
extern void HalveWallPicture(Picture *whole, Picture *upper, Picture *lower);
extern void SplitRoadPicture(Picture *whole, s32 number);
extern void HalveRoadPicture(Picture *whole, s32 number);
extern void StartRoad(void);
extern void LayRoadPiece(void);
extern void RemoveRoadThings(void);
extern void FindRoadPlace(s32 place, s32 side, VECTOR *pos);
extern void FindRoadPlaceAndTurn(s32 place, s32 side, VECTOR *pos, SVECTOR *turn);
extern void FindRoadPlaceAndHeading(s32 place, s32 side, VECTOR *pos, SVECTOR *turn);
extern void MakeRoadThings(void);
extern void StartHighwayActors(void);
extern void RunHighwayActors(s32 place, Frame *frame);
extern void ClearHighwayActor(s32 number);
extern void MakeHighwayActors(void);
extern void MakeHighwayEnemy(s32 number);
extern void DoNothingForRiders(void);
extern void LimitHighwayActors(void);
extern void LimitHighwayActor(s32 number);
extern void SpawnHighwayEnemies(void);
extern void StartHighwayEnemy(s32 number);
extern void RemoveHighwayActor(s32 number);
extern void MoveHighwayActors(void);
extern void MoveHighwayActor(s32 number);
extern void MoveHighwayEnemy(s32 number);
extern void PoseHighwayActors(void);
extern void DrawHighwayActors(void);
extern void DrawHighwayBursts(void);
extern s32 AngleToHighwayActor(Rider *from, Rider *to);
extern void CollideHighwayActors(void);
extern void SetUpThingRows(void);
extern void StepThingRow(u8 row, u8 *kind, s16 *side, s16 *drop, s16 *flags, s16 *turn);
extern void SetUpChaseCamera(void);
extern void AimHighwayCamera(s32 place);
extern void HighwayPathPoint(s32 place, s32 path, VECTOR *out, u8 smooth);
extern void ClearChasePad(void);
extern void ReadHighwayButtons(void);
extern void MakeChaseViewPlanes(void);
extern s32 IsInChaseView(VECTOR *pos);
extern s32 IsShortPointInChaseView(SVECTOR *pos);
extern s32 IsNearChaseView(VECTOR *pos, s16 size);
extern void ShareChaseFastRam(void);
extern void MakeHighwayBackdrop(void);
extern void DrawChaseBackdrop(Frame *frame);
extern void ResetHighwayGame(void);
extern void LoadChaseFiles(void);
extern void StartHighwayMusic(void);
extern void PlayHighwaySound(s32 sound, s32 channel, s32 pan);
extern void AdvanceHighwayRoad(void);
extern void RunHighwayEvents(void);
extern u8 FadeChasePicture(Frame *frame, s32 step);
extern void DrawStrengthGauges(Frame *frame);
extern void DrawChaseLargeNumber(Frame *frame, s32 number, u16 x, s32 y, s16 order);
extern void DrawChaseSmallNumber(Frame *frame, s32 number, u16 x, s32 y, s16 order);
extern void DrawChasePicture(Frame *frame, s16 order, s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 uw, s32 vh, u8 mix);
extern void SetUpRiderModels(void);
extern void DrawRiderModels(void);
extern void ResetHighwayEffects(void);
extern void RunHighwayEffects(Frame *frame);
extern POLY_G3 *DrawChasePlainMeshes(MeshRequest *request);
extern POLY_G3 *DrawChaseFarPlainMeshes(MeshRequest *request);
extern POLY_FT3 *DrawChaseFarTexturedMesh(u8 *mesh, POLY_FT3 *packet, u32 *ot);
extern POLY_FT3 *DrawChaseTexturedMesh(u8 *mesh, POLY_FT3 *packet, u32 *ot);

#endif
