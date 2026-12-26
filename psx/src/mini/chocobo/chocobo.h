/* What the parts of the chocobo race share: its records, its globals and its routines. */
#ifndef CHOCOBO_H
#define CHOCOBO_H

#include "ff7.h"

/* The sums of the buttons of the first pad. */
#define PAD_SPURT 0x20
#define PAD_SLOWER 0x40
#define PAD_FASTER 0x80
#define PAD_SELECT 0x100
#define PAD_START 0x800
#define PAD_RIGHT 0x2000
#define PAD_LEFT 0x8000

#define RACERS 6
#define CAMERA_RACER 6                          /* the seventh racer is nobody's: the camera rides on it */

/* A point between the two edges of the course. lane is the left edge's part of 256, rest the right edge's. */
#define BETWEEN_EDGES(segment, axis, lane, rest) (((segment).left.axis * (lane) + (segment).right.axis * (rest)) / 256)

/* One of the six racers of a race, or the camera's place among them. */
typedef struct {
    s16 segment;                                /* the part of the course it is on */
    s16 next;                                   /* and the one it runs to */
    s16 speed;
    s16 tactic;                                 /* 0 to 3 */
    s16 unk08;
    s16 lastHeight;
    s16 unk0C;
    s16 unk0E;
    SVECTOR place;                              /* 10 */
    VECTOR fraction;                            /* 18: what of the way was less than one unit */
    SVECTOR aim;                                /* 28 */
    SVECTOR turn;                               /* 30 */
    SVECTOR aimTurn;                            /* 38 */
    SVECTOR start;                              /* 40 */
    s16 sprint;                                 /* 48: frames it still sprints */
    s16 meanLane;
    s16 kind;                                   /* 4C: 1 and 2 are special */
    s16 wantedSpeed;
    s16 laneOffset;                             /* 50 */
    s16 hintRow;                                /* which of the course's four rows of hints it follows */
    s16 pace;
    s16 cruiseSpeed;
    s16 sprintSpeed;                            /* 58 */
    s16 push;                                   /* what the wanted speed changes by, in hundredths */
    s16 unreadIntelligence;
    s16 acceleration;
    s16 isAutomatic;                            /* 60 */
    s16 response;
    s16 intelligence;
    s16 sideStep;                               /* the most its lane changes by at a time */
    s32 stamina;                                /* 68 */
    s32 fullStamina;
    s16 finishPlace;                            /* 70: 1 is the winner, 0 not in yet */
    s16 frame;                                  /* of the animation, in 256ths */
    s16 framesRun;
    s16 frameStep;
    s16 shownAnimation;                         /* 78 */
    s16 unk7A;
    s16 lane;                                   /* 7C: 0 the right edge, 256 the left one */
    s16 hasFinished;
    s16 animation;                              /* 80 */
    s16 rank;                                   /* 0 leads */
    s16 framesOffTrack;
    s16 groundMask;                             /* the kinds of ground that slow it down */
    u8 name[8];                                 /* 88 */
    s16 rider;                                  /* 90: number of the rider's model */
    s16 chocobo;                                /* and of the chocobo's */
    s16 bumpWait;
    s16 startLane;
    s16 spurtSegment;                           /* 98: from here on it gives all it has */
    s16 maySpurt;
    s16 hasTraitSeven;
    s16 clearedAtStart;
    s16 bolts;                                  /* A0: too fast at the start */
    s16 isEven;                                 /* always at its cruising speed */
} Racer;                                        /* 0xA4 bytes */

/* One step of the course, a line from its left edge to its right one. */
typedef struct {
    SVECTOR left;                               /* pad: number of a sound that starts here */
    SVECTOR right;                              /* pad: number of a standing model that starts to move */
    s8 camera;                                  /* 10: number of the camera that takes over */
    u8 standing;                                /* number of the standing model that is drawn here */
    u8 seenAhead;
    s8 ground;                                  /* bit 7: what lies here is seen from one side only */
    u8 r, g, b;                                 /* 14: the sky */
    u8 sky;                                     /* 17: bit 0 a backdrop, bit 1 a screen of one colour */
} CourseSegment;                                /* 0x18 bytes */

/* The pads of the corners hold the colours of the other corners: red and green in one, blue in half of another. */
typedef struct {
    SVECTOR corner[4];
    u32 colour3;                                /* 20: and in its highest byte the blue of corner 2 */
    u32 colour0;
} CourseQuad;                                   /* 0x28 bytes */

typedef struct {
    SVECTOR corner[3];
    u32 colour0;                                /* 18 */
} CourseTriangle;                               /* 0x1C bytes */

typedef struct {
    SVECTOR corner[3];
    u32 colour0, colour1, colour2;              /* 18 */
} BackdropTriangle;                             /* 0x24 bytes */

/* A picture that stands beside the course and always faces the camera. */
typedef struct {
    s16 x, y, z;
    u16 clut;
    u16 tpage;                                  /* 08 */
    s16 width;
    s16 height;                                 /* in quarters */
    u16 uv1, uv3, uv0, uv2;                     /* 0E */
} CourseScenery;                                /* 0x16 bytes */

/* What a row of hints says of a step of the course, for each of the four rows. */
typedef struct {
    u8 lane[4];
    s8 speed[4];                                /* in 1024ths of the pace */
} CourseHint;

typedef struct {
    s8 kind;
    s8 isFixed;
    s16 height;
    SVECTOR from;                               /* pad: first step in view */
    SVECTOR to;                                 /* pad: last step in view */
} CourseCamera;                                 /* 0x14 bytes */

/* A model that belongs to the course. */
typedef struct {
    s16 x, y, z;
    s16 flags;                                  /* 06: 1 is see-through, 2 starts again at its end */
    s16 frameStep;
    s16 frame;
    u8 angleX, angleY, angleZ;                  /* 0C */
    u8 model;
} StandingModel;                                /* 0x10 bytes */

/* A word of the lists that say what is drawn. A word below zero begins the next step of the course, -1 ends the list. */
typedef union {
    s32 word;
    struct {
        s16 number;
        u8 kind;                                /* 0 a triangle, 1 a quad, 33 a picture */
        u8 unk03;
    } part;
} CourseItem;

/* The file of a course, at 80110000. */
typedef struct {
    s32 segmentCount;
    s32 spurtSegment;
    CourseSegment *segments;
    s32 quadCount;
    CourseQuad *quads;                          /* 10 */
    s32 triangleCount;
    CourseTriangle *triangles;
    s16 *listStarts;                            /* where the items of each step begin */
    CourseItem *items;                          /* 20 */
    s16 backdropCount;
    s16 unk26;
    BackdropTriangle *backdrop;
    s32 sceneryCount;
    CourseScenery *scenery;                     /* 30 */
    CourseHint *hints;
    CourseCamera *cameras;
    s32 standingCount;
    StandingModel *standing;                    /* 40 */
    u16 (*sounds)[8];
} Course;

/* A model of the field's kind. */
typedef struct {
    u8 on;
    s8 effect;
    u8 boneCount, partCount, animationCount;
    u8 angleX, angleY, angleZ;
    s32 x, y, z;
    u8 id, palette;                             /* 14 */
    s16 scale;
    u16 partsAt, animationsAt;
    u8 *data;
    MATRIX *matrices;                           /* 20 */
} Model;                                        /* 0x24 bytes */

typedef struct {
    u16 frameCount;
    u16 unk02[7];
} ModelAnimation;

#define MODEL_ANIMATIONS(model) ((ModelAnimation *)((model)->data + (model)->animationsAt))

typedef struct {
    u8 count;
    Model *models;
} ModelList;

/* What the player's chocobo brings along. It lies in the script variables that are saved. */
typedef struct {
    u8 name[6];
    u8 rider;
    u8 course;                                  /* 0 the long one, else the short one */
    u8 isShort;                                 /* 08: no betting and no result screen */
    u8 takesPart;
    u8 sprintSpeed[2];                          /* low byte first */
    u8 cruiseSpeed[2];
    u8 acceleration;
    u8 response;
    u8 intelligence;                            /* 10 */
    u8 colour;
    u8 kind;
    u8 unk13[3];
    u8 hasRival;                                /* 16: racer 1 is the famous rival */
    u8 raceClass;
    u8 unk18;                                   /* 18 */
    u8 finishPlace;                             /* 0 is the winner */
    u8 stamina[2];
    u8 prize;
} RaceEntry;

/* How strong the racers of a class are. */
typedef struct {
    s16 sprintSpeed, sprintRange;
    s16 cruiseSpeed, cruiseRange;
} RaceClass;

typedef struct { u8 part[4]; } RaceColour;

/* A colour or a place on the screen that is put together in a register. */
typedef union {
    s32 word;
    struct { u16 rg; u8 b, pad; } colour;
    struct { s16 x, y; } at;
} PackedWord;

typedef union {
    POLY_G3 g3;
    POLY_G4 g4;
    POLY_FT4 ft4;
} CoursePacket;                                 /* 0x28 bytes */

#define COURSE_PACKETS 2495                     /* as many as are drawn of the 2500 */
#define BACKDROP_PACKETS 249

/* What one of the two pictures is drawn from. */
typedef struct {
    u32 table[0x1000];
    u8 unk4000[0x10];
    CoursePacket packets[2500];                 /* 4010 */
    POLY_F4 marks[RACERS];                      /* 1C6B0 */
    POLY_FT4 panel;                             /* 1C740 */
    u8 unk1C768[0x18];
    POLY_F4 bar;                                /* 1C780 */
    u8 unk1C798[0x28];
    POLY_FT4 sign;                              /* 1C7C0 */
    u32 backdropTable[4];                       /* 1C7E8 */
    POLY_G3 backdrop[250];                      /* 1C7F8 */
    POLY_F4 sky;                                /* 1E350 */
    u8 unk1E368[0x708];
    DRAWENV drawEnv;                            /* 1EA70 */
    DISPENV dispEnv;                            /* 1EACC */
} FrameBuffer;                                  /* 0x1EAE0 bytes */

/* The command for the sound driver as one record. Most of the code uses its words as globals of their own. */
typedef struct {
    s16 command;
    s32 values[8];
} SoundCommand;

/* The fast RAM: the model routines read here how to draw, and work in what follows. */
#define MODEL_DRAW_MODE (*(s32 *)0x1F800000)
#define MODEL_TINT_MODE (*(s32 *)0x1F800200)
#define MODEL_FADE ((u8 *)0x1F800200)
#define FAST_STACK 0x1F8003FC

/* The kernel's. */
extern u8 race_song[];                         /* music of the race */
extern u8 betting_song[];
extern u8 race_won_song[];                         /* music for a winner */
extern u8 race_lost_song[];                         /* and for the others */
extern s16 sound_command[];                        /* the command for the sound driver, and its values */
extern s32 sound_first_value;
extern s32 sound_second_value;
extern s32 sound_third_value;
extern s32 sound_fourth_value;
extern s32 sound_fifth_value;
extern u8 savedVars;                           /* the GP a player has at the Gold Saucer, low byte and high byte */
extern u8 savedVarsHigh;
extern RaceEntry race_entry;

/* Globals written with [0] are arrays of one: the race keeps their addresses in registers. */
extern u8 *model_tint[];                        /* the six bytes of a tint and its strength */
extern ModelList *race_models;                   /* the models of the race */
extern RaceColour racer_colours[];                 /* the colours of the six racers */
extern RaceColour player_colours[];                 /* the player's, by the colour of the chocobo, and a second set */
extern RaceColour player_colours_second[];
extern POLY_FT4 race_panel_packet;
extern POLY_FT4 race_sign_packet;
extern RaceClass race_classes[];
extern u8 rival_name[];                         /* the rival's name */
#ifdef JAPAN
/* Names of the other racers in two halves of so many letters, eight bytes a row. Behind the six letters stand the trait that
 * comes with the row's first half and the one that comes with its second. */
extern u8 racer_names_three_three[];
extern u8 racer_names_two_four[];
extern u8 racer_names_four_two[];
#else
extern u8 racer_names[][8];                      /* names of the other racers */
#endif
extern u8 picture_number[];                         /* which of the two pictures is drawn */
extern FrameBuffer *model_frame;                 /* the picture the models are drawn into */
extern s32 last_racer;                          /* the last of the racers */
extern s32 second_place_taken;                          /* the second place is taken */
extern s32 has_enough_gp;                          /* the player can pay */
extern s32 course_record;
extern s32 course_length;                          /* steps of the course */
extern CourseSegment *course_segments;  
extern s32 screen_darkness;                          /* how dark the screen is */
extern RaceColour race_colours[];                 /* the colours the racers have */
extern s32 race_cleared_start[];                        /* the first word that is cleared before a race */
extern s32 race_buttons;                          /* the buttons that are down */
extern s32 race_frames;                          /* frames of the race */
extern s32 followed_racer;                          /* the racer the camera follows */
extern MATRIX race_view;                       /* the view */
extern s32 racers_seen[];                        /* the racers that are seen */
extern s32 winning_racer;                          /* the winner */
extern s32 view_first_segment;                          /* first step of the course in view */
extern s32 camera_view_begins_anew;                          /* the camera begins anew */
extern s32 racer_depths[];                        /* how far away the racers are */
extern Racer racers[];                      /* the six racers and the camera's */
extern s32 player_takes_part;                          /* the player takes part */
extern s32 race_has_started;                          /* the race has started */
extern FrameBuffer race_frame_buffers[];
extern s32 race_cleared_end[];                        /* the end of what is cleared */
extern s32 course_packet_count;                          /* polygons of the course so far */
extern SVECTOR race_unread_vector;
extern s32 frames_since_start;                          /* frames since the start */
extern s32 spurt_has_begun;                          /* a racer has begun its spurt */
extern s32 standing_racer_frames;                          /* counts up for every racer that stands */
extern s32 race_unread_flag;
extern s32 animation_divisor;                          /* a racer's speed is divided by it for the steps of its animation */
extern CourseCamera race_camera;
extern s16 frame_start_lines;                          /* screen lines at the start of a frame */
extern s32 screen_darkness_step;                          /* what the darkness changes by */
extern FrameBuffer *race_frame;  
extern s32 drawn_model_count;                          /* models that are drawn, and which they are */
extern s32 view_last_segment;                          /* last step of the course in view */
extern s32 race_buttons_before;                          /* the buttons that were down before */
extern Course *race_course;  
extern s32 copied_racer;                          /* the racer the camera's was copied from */
extern s32 course_camera_racer;
extern s16 frame_work_lines;                          /* screen lines after the work, and after the drawing */
extern s16 frame_drawing_lines;
extern s32 race_class;                          /* class of the race */
extern Model *drawn_models[];
extern u8 *model_packets;                          /* where the next polygons of a model go */
extern s32 camera_seat_number;  

s32 PadReadBoth(void);
void RunSoundCommand(void);
void DiscReadPacked(s32 sector, s32 size, void *to, s32 atEnd);
s32 DiscStep(void);
s32 rand(void);
void srand(u32 seed);
s32 rsin(s32 angle);
s32 rcos(s32 angle);
s32 SquareRoot0(s32 square);
void VectorNormal(VECTOR *from, VECTOR *to);
void OuterProduct12(VECTOR *a, VECTOR *b, VECTOR *to);
void PushMatrix(void);
void PopMatrix(void);
void SetBackColor(s32 r, s32 g, s32 b);
void SetGeomOffset(s32 x, s32 y);
void SetGeomScreen(s32 distance);
s32 VSync(s32 mode);
s32 DrawSync(s32 mode);
void SetDispMask(s32 mask);
void SetDefDrawEnv(DRAWENV *env, s32 x, s32 y, s32 w, s32 h);
void SetDefDispEnv(DISPENV *env, s32 x, s32 y, s32 w, s32 h);
void PutDrawEnv(DRAWENV *env);
void PutDispEnv(DISPENV *env);
void ClearImage(RECT *rect, u8 r, u8 g, u8 b);
void LoadImage(RECT *rect, void *from);
void ClearOTag(u32 *table, s32 count);
void ClearOTagR(u32 *table, s32 count);
void DrawOTag(u32 *table);
u16 GetTPage(s32 depth, s32 blend, s32 x, s32 y);
u16 GetClut(s32 x, s32 y);
void SetSemiTrans(void *packet, s32 on);
void SetPolyF4(POLY_F4 *packet);
void SetPolyFT4(POLY_FT4 *packet);

void RunRaceStage(void);
void DrawCourseModelsInView(void);
void DrawCourseModels(s32 from, s32 to);
void ResetRacerModelAngles(void);
void ReadRaceSettings(void);
void StopRaceSounds(void);
void LoadRace(void);
void ColourRaceModels(ModelList *list, s32 course);
void LoadRaceCourse(s32 course, s32 raceClass);
void LoadRaceMusic(void);
void BuildBackdropTriangles(void);
void DrawCourseInView(void);
void DrawCourseSegments(s32 from, s32 to);
void ApplyRacerTrait(s32 number, s32 trait);
void SetUpRacers(void);
void MoveRacers(void);
void MoveRacer(s16 number);
void RunRacer(s16 number);
void FollowRacerWithCamera(s32 number);
void PlaceCameraRacer(s32 number, s32 speed, s32 segment);

void MoveCameraRacer(s32 follows);
void StartRaceCamera(s16 camera, s16 number);
void UpdateRaceCamera(void);
void StartCourseModel(s16 number);
s16 GetRaceDirectionAngle(s16 x, s16 z);
s16 GetRacePointsAngle(SVECTOR *from, SVECTOR *to);
void DrawRaceStandings(void);
void LoadRaceStandingsPalettes(void);
void RunBettingScreen(void);
void RunResultScreen(void);
void FadeRaceScreen(void);

/* the field's */
u8 *ModelMemoryGive(Model *model, u8 *to, s32 number);
void ModelDraw(Model *model);
void ModelPose(Model *model, MATRIX *root, s32 animation, s32 frame);
s32 ModelTint(Model *model, u8 *tint);
s32 ModelSeeThroughSet(Model *model, u8 *fade);

#endif
