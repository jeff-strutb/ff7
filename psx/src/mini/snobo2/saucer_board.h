/* The snowboard game of the Gold Saucer: the records and globals its files share. It is the story's game (mini/snobo)
 * made over: three riders, three courses, races for points and against the clock, and a ghost that rides along. */
#ifndef SAUCER_BOARD_H
#define SAUCER_BOARD_H

typedef struct { s16 sin, cos; } TrigRow;                  /* an angle's sine and cosine, 0x1000 is 1 */
typedef struct { s32 x, y, z; } Place;

/* The race's time, a digit in four bits: from bit 16 on the seconds, from bit 24 on the minutes. */
typedef union {
    u32 all;
    u8 digits[4];
} RaceTime;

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

/* A piece of the slope: seven rows of seven corners, with two triangles for each square between them.
 * The fourth value of a corner is no part of the corner: other values of the piece lie there. In the first row
 * they are the two ends of the row's middle (corners 0, 2, 3 and 5), from the eighth corner on the angle of
 * the edge that goes with a corner. */
typedef struct {
    s16 kind;                   /* 3: here the way parts in two */
    s16 slope;
    s16 bendCentre;             /* the sign gives the side a bend goes to, 0 is a straight piece */
    s16 bendAngle;
    SVECTOR corner[49];
    u32 colour[49];
    u8 face[72][4];             /* three corners of a triangle, then the kind of ground */
} CoursePiece;

/* A part of the course: a run of pieces. */
typedef struct {
    s16 pieceCount;
    u8 isClosed;
    u8 before;                  /* the part before this one, 255 is none */
    u8 next;
    u8 otherNext;               /* the other way behind a parting */
    u8 *pieces;                 /* which piece each one is */
    u8 *pieceFlags;             /* 4: other sound, 0x80: end of the race */
    u8 *piecesAhead;            /* how many pieces are drawn before the rider */
    u32 *things;                /* up to four things standing on a piece, a byte each */
    s16 *angles;
    Place *places;
} CoursePart;

/* A piece that was drawn in this frame. */
typedef struct {
    s16 part;
    s16 piece;
    s32 unk04;
    CoursePiece *coursePiece;
    MATRIX screen;
} DrawnPiece;

/* A thing that stands on the slope in this frame. */
typedef struct {
    MATRIX screen;
    s16 kind;                   /* 0: has its own matrix, 2: stands where the one before it stands */
    s16 model;
    s32 drawMode;
    s32 drawValue;
} SlopeThing;

typedef union { s32 all; DVECTOR at; } ScreenWord;
typedef union { u32 all; CVECTOR rgb; } ColourWord;

/* What drawing the slope keeps in the fast RAM. */
typedef struct {
    u8 isFlat;                  /* flat triangles in two colours instead of the shaded ones */
    u8 unk01;
    u8 hasParted;
    u8 clearedEachPart;
    s16 column;
    s16 unk06[3];
    u32 flatColour[2];
    s32 clip;
    Place origin;               /* place of the piece the rider is on */
    s16 piece;
    s16 part;
    s16 otherPart;              /* the other way behind a parting, still to be drawn */
    s16 unk2A[2];
    s16 left;                   /* how many pieces are still to be drawn */
    s16 leftAtParting;
    s16 riderPart;
    s16 riderPiece;
    s16 drawnCount;
    CoursePart *coursePart;
    CoursePiece *coursePiece;
    Place *place;
    MATRIX screen;              /* the piece's matrix */
    MATRIX turn;
    MATRIX view;
    u32 colour[49];
    u32 sideColour[13];         /* a parting's last row, with a corner put between each two */
    s32 xy[51];
    s32 sideXy[13];
    u32 depth[51];
    u32 sideDepth[13];
    u32 *orderTable;
    u32 *packet;
    SVECTOR point;
} SlopeWork;

/* What looking for the ground keeps in the fast RAM. */
typedef struct {
    s16 part;
    s16 piece;
    s16 face;
    s16 edge;                   /* the edge the rider goes over */
    s16 tries;
    s32 clip;
    CoursePart *coursePart;
    MATRIX turn;
    SVECTOR place;              /* the place within the piece */
    CoursePiece *coursePiece;
    VECTOR from;
    VECTOR to;
    u8 corner[4];               /* corners of the face, then the kind of ground */
} GroundWork;

/* What the camera and the rider's steps keep in the fast RAM. */
typedef struct {
    DVECTOR point;
    s32 depth;
    s32 unk08[2];
    SVECTOR corner[2];
    VECTOR vector[2];
    MATRIX turn;
    MATRIX other;
} MathWork;

/* The rider. */
typedef struct {
    s32 flags;                  /* 1: he does not move */
    s16 spin;                   /* how fast he spins after a crash, */
    s16 spinNow;                /* and how fast he does it now, */
    s16 spinTime;               /* and for how long he goes on like that */
    s16 turnTime;               /* grows while he turns sharply */
    s16 step;                   /* what he is doing; 0x8000 is set when it is no longer new */
    s16 stepAge;                /* frames since the step began */
    s16 turn;                   /* how far he leans into a turn */
    s16 airFrames;              /* frames since he left the ground */
    s16 speed;
    s32 groundHeight;           /* height of the ground under him */
    s32 landingSwitch[2];
    VECTOR place;               /* a pixel is 0x1000 */
    Place velocity;             /* movement per frame */
    s32 fallStep;               /* how much faster he falls with each frame */
    VECTOR direction;
    s32 unk54[2];
    SVECTOR slope;              /* turns that lay him on the slope */
    SVECTOR tilt;               /* the same as shown, which follow slowly; y is his lean */
    SVECTOR push;               /* how the slope drives him; the fourth value is a shift that weakens it */
    SVECTOR angle;              /* y is the way he looks */
    s32 unk7C[4];
    SVECTOR animationUnread;
    s32 unk94;
    MATRIX screen;              /* his model's matrix */
} Rider;

/* The place the rider was at before he moved. */
typedef struct {
    VECTOR place;
    s16 pieceInPart;
    s16 pieceInCourse;
    s16 faceNumber;
} KeptPlace;

/* Where the camera is, measured from the rider. */
typedef struct {
    SVECTOR angle;
    SVECTOR place;
} CameraPlace;

typedef struct {
    SVECTOR angle;
    SVECTOR target;
} CameraState;

typedef struct {
    s32 time;                   /* frames of the present step */
    s32 shade;                  /* how far the screen is faded */
} StepTimers;

/* The packets, as whole words. */
typedef struct {
    u32 tag;
    u32 colour0;
    s32 xy0;
    u32 colour1;
    s32 xy1;
    u32 colour2;
    s32 xy2;
} ShadedTriangle;

typedef struct {
    u32 tag;
    u32 colour0;
    s32 xy0;
    u32 colour1;
    s32 xy1;
    u32 colour2;
    s32 xy2;
    u32 colour3;
    s32 xy3;
} ShadedSquare;

typedef struct {
    u32 tag;
    u32 colour;
    s32 xy0;
    s32 xy1;
    s32 xy2;
} FlatTriangle;

/* a box in one colour, with nothing on it */
typedef struct {
    u32 tag;
    u32 colour;
    u32 xy;
    u32 size;
} FlatBox;

typedef s16 Pose[64];           /* the turns of the rider's joints; how many there are depends on the rider */

typedef struct StoryActor StoryActor;

/* What an actor begins with. Each kind has one of these; what differs from actor to actor is filled in
 * before it is copied. */
typedef struct {
    s16 model;
    s16 secondModel;            /* drawn at the same place, 0 for none */
    s16 scaleShift;             /* how often its size is doubled */
    s16 unk06;
    s32 drawMode;               /* how the model is coloured, */
    s32 drawValue;              /* and the value that goes with it */
    s16 radius;                 /* distance at which it is hit, 0 when it cannot be */
    s16 height;                 /* height up to which it is hit */
    s16 lowHeight;              /* height above which a hit is one from above */
    u8 hitSteps[4];             /* the rider's step after a hit: slow, slow from above, fast, fast from above */
    SVECTOR turn;               /* the fourth value is set while the matrix fits the turns */
    s16 unk22;
    Place place;                /* a pixel is 0x1000 */
    s32 floor;                  /* height of the ground under it */
    void (*move)(StoryActor *actor);
    s32 values[4];              /* for its routine */
} ActorStart;

struct StoryActor {
    u8 isUsed;
    u8 hitFlags;                /* 1: the rider touches it, 2: he does so at a speed above 256 */
    s16 piece;                  /* the piece of the course it stands on */
    ActorStart look;
    MATRIX turnMatrix;
    Place velocity;             /* movement per frame */
    s32 goal;                   /* which of two places it goes to */
    s32 hitVelocityX;           /* the rider's movement when he hit it */
    s32 hitVelocityZ;
    s16 timer;
    s16 counter;
    s16 extraCount;
    s16 fadeFrames;             /* with an odd number it is not drawn */
};

/* What drawing and moving the rider needs to know of each of the three riders. A pose goes with an offset of three
 * values. */
typedef struct {
    s16 poseAngles;             /* angles in a pose */
    s16 poseWords;              /* the same in whole words */
    s32 *poses;
    s16 (*poseOffsets)[3];
    u8 (*scripts)[4];           /* the animation's rows, 64 for each step */
    s16 *ridePose;              /* where a turn begins */
    s16 *rideOffset;
    s16 *standPose;             /* where braking begins */
    s16 *standOffset;
    s16 *leftPose;              /* leaning to the left */
    s16 *leftOffset;
    s16 *rightPose;
    s16 *rightOffset;
    s16 *brakePose;
    s16 *brakeOffset;
} RiderModel;

/* A ride of the past that rides along as a ghost. The first of the four is the present ride. */
typedef struct {
    s16 isKept;
    s16 frame;
    s16 frameCount;
    s16 unk06;
    u8 *frames;                 /* 15 bytes each: the place, 24 bits for each value, then the three turns */
    RaceTime time;
} GhostRide;

/* The time and one more value of the present step of the game. */
typedef struct {
    s32 time;                   /* frames of the present step, or the shade of a fade */
    s32 isRecord;               /* the time is better than the best one of the course */
} StepState;

typedef struct {
    s32 held;
    s32 pressed;
} KeptButtons;

typedef struct {
    s32 choice;                 /* the line that is chosen in the menu behind the race */
} EndMenu;

/* the four numbers of points in saucer_points */
enum { POINTS_MISTAKES, POINTS_TIME, POINTS_BALLOONS, POINTS_ALL };

/* The turns of a matrix alone. */
typedef struct {
    s16 m[3][3];
    s16 spare;
} ShortMatrix;

/* A joint of the rider's body. */
typedef struct {
    ShortMatrix *place;         /* the way along it to the next one */
    ShortMatrix *turn;          /* its turn at rest */
    ShortMatrix *toModel;       /* from the joint to its model */
    s16 parent;                 /* the joint it hangs on, below 0 none */
    s16 turnedBy;               /* the joint that turns it, below 0 none */
    s16 length;
    s16 isFixed;                /* it has no length */
} RiderJoint;

/* A part of the rider's model. The list ends with -1. */
typedef struct {
    s16 model;
    s16 drawMode;
    s16 turn;                   /* the joint that turns it */
    s16 place;                  /* the joint it stands at, below 0 the rider's own place */
} RiderPart;

/* The race's time with a name for each digit. */
typedef union {
    RaceTime time;
    struct {
        u32 tenThousandths : 4;
        u32 thousandths : 4;
        u32 hundredths : 4;
        u32 tenths : 4;
        u32 seconds : 4;
        u32 tensOfSeconds : 4;
        u32 minutes : 4;
        u32 tensOfMinutes : 4;
    } digit;
} ClockDigits;

/* What the saved game keeps of the snowboard game. */
typedef struct {
    u8 times[3][4];             /* the best times, the last digits first */
    u8 points[3];               /* and the best points */
} SavedScores;

#define FAST_RAM 0x1F800000
#define FAST_RAM_END 0x1F8003FC
#define MATH_WORK ((MathWork *)FAST_RAM)

/* The matrix of a turn about the upright axis. */
#define SET_TURN(matrix, angle) { \
    s16 *entry = &(matrix)->m[0][0]; \
    s16 *row = &sin_cos_rows[(angle) & 0xFFF].sin; \
    s16 sine = *row; \
    s16 cosine = row[1]; \
    *entry = cosine; \
    entry[1] = 0; \
    entry[2] = sine; \
    entry[3] = 0; \
    entry[4] = 0x1000; \
    entry[5] = 0; \
    entry[6] = -sine; \
    entry[7] = 0; \
    entry[8] = cosine; \
}

/* The rider's place in pixels, measured from the piece he is on. */
#define SET_RIDER_SPOT(spot) { \
    (spot)->vx = (saucer_rider.place.vx >> 12) - saucer_piece_origin.vx; \
    (spot)->vy = (saucer_rider.place.vy >> 12) - saucer_piece_origin.vy; \
    (spot)->vz = (saucer_rider.place.vz >> 12) - saucer_piece_origin.vz; \
}

/* Copies a pose by whole words. */
#define COPY_POSE(toPose, fromPose) { \
    s32 *to = (s32 *)(toPose); \
    s32 *from = (s32 *)(fromPose); \
    s32 count = saucer_rider_model->poseWords; \
    while (--count != -1) { \
        *to++ = *from++; \
    } \
}

/* Links a packet into the ordering table. */
#define LINK_PACKET(table, depth, packet) addPrim(&(table)[depth], packet)

/* the kernel's */
extern TrigRow sin_cos_rows[];
extern SoundCommand sound_command;
extern SavedScores saved_saucer_snowboard_scores;
extern u8 saved_saucer_rider;                   /* the character who rides: 2 is Tifa, 8 is Cid, else Cloud */

/* the program's tables */
extern DiscFile saucer_sound_file;
extern DiscFile saucer_picture_file;
extern DiscFile saucer_effect_file;
extern DRAWENV snowboard_draw_environments[2];
extern DISPENV snowboard_display_environments[2];
extern s16 saucer_part_first_pieces[6];               /* the first piece of each part within the course */
extern s32 saucer_quiet_sound_offset;                  /* where the three pieces of the sound file begin */
extern s32 saucer_race_music_offset;
extern s32 saucer_finish_music_offset;
extern CameraPlace saucer_camera_place;
extern CameraPlace saucer_camera_start_place;
extern GhostRide saucer_ghost_rides[4];
extern s16 saucer_ghost_look;                  /* how the ghost looks, 0 for none */
extern RECT saucer_screen_rect;
extern s32 saucer_picture_offsets[18];
extern s16 saucer_ghost_models[2][2];
extern s16 saucer_third_ghost_models[4];
extern u32 saucer_flat_slope_colours[7][2];
extern s16 saucer_edge_thing_corners[6];
extern u8 ground_search_kinds[64];
extern s32 (*ground_searches[9])(GroundWork *work);
extern u8 saucer_step_camera_kinds[32];
extern s16 saucer_course_target_seconds[4];               /* the seconds that are worth all points of the time, for each course */
#ifdef JAPAN
#define TIME_RANK_LIMITS 9
#else
#define TIME_RANK_LIMITS 8
#endif
extern u32 saucer_time_rank_limits[3][TIME_RANK_LIMITS]; /* the times that end each rank of a race against the clock */
extern CoursePiece saucer_course_pieces[];
extern CoursePart saucer_course_parts[5];

/* the rider */
extern s16 saucer_pose_frames_left;                  /* frames until the pose is reached */
extern s16 saucer_pose_number;                  /* the pose that is gone to */
extern s32 (*saucer_pose_easings[4])(s32 amount);
extern s16 saucer_rider_model_turn[3][3];
extern u8 saucer_is_shadow_shown;                   /* the shadow is drawn */
extern RiderModel saucer_rider_models[3];
extern Rider saucer_rider;
extern s32 (*saucer_script_row_functions[14])(u8 *row);
extern u16 script_buttons[8];
extern u16 script_sound_values[8];
extern void (*saucer_rider_step_functions[32])(Rider *rider, s32 isNew, MathWork *work);
extern s16 saucer_shadow_heights[32];
extern u8 bounce_answers[];
extern s16 saucer_step_board_sounds[32];              /* the board's sound for each step */
extern s16 saucer_rider_joint_counts[3];
extern RiderJoint *saucer_rider_joints[3];
extern RiderPart *saucer_rider_parts[3];
extern SVECTOR saucer_pose_offset_from;              /* offset of the pose that is left */
extern SVECTOR saucer_pose_offset_to;              /* offset of the pose that is gone to */
extern Pose saucer_pose_from;
extern Pose saucer_pose_to;
extern s32 (*saucer_pose_easing)(s32 amount);
extern s16 saucer_pose_frames;                  /* frames from pose to pose */
extern s16 saucer_board_sound;                  /* the board's sound */
extern s16 saucer_board_volume;                  /* and how loud it is */
extern u8 script_loop_rows[4];
extern u8 script_loop_counts[4];
extern s16 saucer_script_loop_depth;
extern s16 saucer_script_row;                  /* the script's row */
extern u8 saucer_script_waits[4];                /* the four things the script waits for, */
extern u8 saucer_script_events[4];                /* those that happened, */
extern u8 saucer_script_event_rows[4];                /* and the row to go to */
extern u8 saucer_script_choice;                   /* the step's choice for the script */
extern u8 saucer_script_signal;                   /* the script's count for the step */
extern u8 fall_pose_choice;
extern RiderModel *saucer_rider_model;
extern s16 saucer_rider_number;                  /* the rider: 0 is Cloud, 1 Tifa, 2 Cid */
extern SVECTOR saucer_pose_offset;              /* offset of the present pose */
extern Pose saucer_pose;                 /* the present pose */

/* the game */
extern SVECTOR saucer_race_rider_spot;              /* the rider's place on his piece: in the race, */
extern SVECTOR saucer_finish_rider_spot;              /* behind the finish, */
extern SVECTOR saucer_circle_rider_spot;              /* and while the camera goes round him */
extern s16 saucer_pause_choice;                  /* the line that is chosen in the pause */
extern SVECTOR saucer_rider_corners[3];
extern SVECTOR *saucer_first_row_corners;
extern u8 saucer_is_game_running;                   /* cleared to end the game */
extern u8 saucer_was_race_finished;                   /* the race was ridden to its end */
extern void (*saucer_step)(void);
extern s32 saucer_buffer;
extern u8 snowboard_packets[2][0xD000];
extern u32 snowboard_order_tables[2][0x1000];
extern u32 snowboard_order_table_ends[][0x1000];
extern StepState saucer_step_state;
extern EndMenu saucer_end_menu;
extern s32 saucer_record_sign_time;                  /* frames of the sign for a new record */
extern s32 saucer_time_rank;                  /* the time's place among the five best ones, 5 for none */
extern s32 saucer_result_picture;                  /* the picture that tells how good the ride was */
extern KeptButtons saucer_kept_buttons;
extern SVECTOR saucer_intro_rider_spot;              /* the rider's place on his piece before the race */
extern RaceTime saucer_race_time_before;             /* the time one frame ago */
extern s16 saucer_pause_menu;                  /* which of its menus the pause shows */
extern s16 saucer_is_slope_flat;                  /* with the clock: 1 for a slope of flat triangles */
extern s16 snowboard_frame_unread;
extern DrawnPiece saucer_drawn_pieces[20];
extern CameraState saucer_camera;
extern StoryActor saucer_actors[32];
extern s16 saucer_actor_slot;
extern u8 saucer_pieces_reached[640];              /* the pieces of the course that were drawn before */
extern s16 saucer_frame;                  /* the number of the frame */
extern u32 *saucer_order_table;                 /* the ordering table */
extern s16 saucer_slope_thing_count;                  /* how many things stand on the slope */
extern s16 saucer_has_boost;                  /* the rider gains speed twice as fast */
extern u32 *saucer_packet;                 /* the next packet */
extern s16 saucer_points[4];               /* the points */
extern u8 saucer_is_race_timed;                   /* the clock runs */
extern s32 button_repeat_time;
extern s32 saucer_buttons_held;                  /* the buttons that are held */
extern s16 saucer_is_race_against_clock;                  /* it is a race against the clock */
extern s32 snowboard_buttons_before;
extern s32 snowboard_buttons_repeated;
extern s32 saucer_buttons_pressed;                  /* the buttons that are new */
extern s16 saucer_path_angle;                  /* the way the course goes at the rider */
extern SlopeThing saucer_slope_things[128];
extern s16 saucer_balloon_points_taken;                  /* the balloons he took, as points */
extern RaceTime saucer_best_times[3];          /* the best time of each course */
extern s16 saucer_piece_in_part;                  /* the rider's piece within the part */
extern s16 saucer_face_number;                  /* his triangle */
extern s16 saucer_mistake_count;                  /* his mistakes */
extern MATRIX path_matrix;
extern s16 saucer_spray_wait;                  /* frames until the next spray of snow */
extern MATRIX saucer_view;               /* the view */
extern s16 saucer_course_number;                  /* the course, 1 to 3; 0 until the way has parted */
extern s16 saucer_piece_angle;                  /* the angle of his piece */
extern s16 saucer_piece_in_course;                  /* his piece within the course */
extern MATRIX piece_matrix;
extern s16 saucer_is_race_paused;                  /* the race is paused */
extern VECTOR saucer_piece_origin;               /* the place his piece begins at */
extern s32 saucer_kept_stack;
extern u8 saucer_best_points[3];                /* the best points of each course */
extern CoursePart *saucer_course_part;
extern RaceTime saucer_race_time;
extern s16 angle_in_piece;
extern s16 saucer_course_part_number;                  /* the part of the course he is on */
extern RaceTime saucer_ranked_times[3][5];       /* the five best times of each course */
extern SVECTOR saucer_rider_in_piece;              /* his place within the piece */
extern u8 saucer_ground_kind;                   /* the kind of ground under him */
extern s16 saucer_is_race_moving;                  /* the race goes on in this frame */
extern KeptPlace saucer_kept_rider_place;            /* his place before he moved */
extern u16 saucer_shown_speed;                  /* the speed on the screen, a digit in four bits */

/* the kernel and the libraries */
extern s32 PadReadBoth(s32 pad);
extern s32 RunSoundCommand(void);
extern s32 DiscReadPacked(s32 sector, s32 size, s32 to, s32 then);
extern s32 DiscStep(void);
extern s32 rand(void);
extern s32 abs(s32 value);
extern s32 rsin(s32 angle);
extern s32 ratan2(s32 y, s32 x);
extern s32 SquareRoot0(s32 value);
extern s32 VectorNormal(VECTOR *from, VECTOR *to);
extern MATRIX *CompMatrix(MATRIX *first, MATRIX *second, MATRIX *to);
extern MATRIX *MulMatrix0(MATRIX *first, MATRIX *second, MATRIX *to);
extern VECTOR *ApplyMatrix(MATRIX *matrix, SVECTOR *from, VECTOR *to);
extern VECTOR *ApplyMatrixLV(MATRIX *matrix, VECTOR *from, VECTOR *to);
extern SVECTOR *ApplyMatrixSV(MATRIX *matrix, SVECTOR *from, SVECTOR *to);
extern MATRIX *RotMatrix(SVECTOR *angle, MATRIX *to);
extern MATRIX *RotMatrixYXZ(SVECTOR *angle, MATRIX *to);
extern void SetRotMatrix(MATRIX *matrix);
extern void SetTransMatrix(MATRIX *matrix);
extern void SetGeomOffset(s32 x, s32 y);
extern void SetGeomScreen(s32 distance);
extern s32 SetSp(s32 stack);
extern s32 VSync(s32 mode);
extern s32 DrawSync(s32 mode);
extern void SetDispMask(s32 on);
extern s32 GetGraphType(void);
extern s32 ClearImage(RECT *rect, s32 r, s32 g, s32 b);
extern s32 LoadImage(RECT *rect, u32 *from);
extern u32 *ClearOTagR(u32 *table, s32 count);
extern void DrawOTag(u32 *table);
extern DRAWENV *PutDrawEnv(DRAWENV *environment);
extern DISPENV *PutDispEnv(DISPENV *environment);
extern void SetDrawMode(DR_MODE *packet, s32 dfe, s32 dtd, s32 page, RECT *window);
extern void AddPrim(u32 *table, void *packet);
extern s32 OpenTIM(u32 *file);
extern PictureFile *ReadTIM(PictureFile *to);

/* the game's steps, the sound and the frames */
void RunSaucerSnowboard(void);
void BeginSnowboardStep(void);
void FadeInSnowboardStep(void);
void ShowStartStep(void);
void RaceStep(void);
void RunSnowboardPause(void);
void StopRiderStep(void);
void CircleRiderStep(void);
void ShowScoreStep(void);
void ShowRecordStep(void);
void EndMenuStep(void);
void RetryFadeStep(void);
void LeaveFadeStep(void);
void RideOnStep(void);
void CircleOnStep(void);
void MoveRiderOnSlope(void);
void PlaySnowboardSound(s32 channel, s32 sound, s32 volume);
void ResetSnowboardSound(void);
void FadeSnowboardSounds(void);
void PlaySnowboardSong(void);
void ReadSnowboardButtons(void);
void LoadSaucerSounds(void);
void LoadSaucerPictures(void);
void LoadSaucerEffects(void);
void ReadSnowboardTimes(void);
void WriteSnowboardTimes(void);
void KeepBestScore(void);
s32 EnterRaceTime(void);
void OpenSnowboardFrame(void);
void CloseSnowboardFrame(void);
void KeepRiderPlace(void);
void RestoreRiderPlace(void);
void TakePiecePlace(void);
void EaseRiderTilt(void);
void GetRiderPlace(void);
void TellSaucerRideSpeed(void);
void FollowSlopePath(s32 mode);
void KeepRideAsGhost(void);
void RecordRide(void);
void DrawGhost(void);
void ResetRide(s32 part, s32 piece, s32 step);

/* the slope */
void DrawSlope(s32 behind, s32 left);
void NoteDrawnPiece(SlopeWork *work);
void SetSlopePiece(SlopeWork *work);
s32 ProjectNextPiece(SlopeWork *work, s32 *xy, u32 *depth, u32 *colour);
void DrawSlopePiece(SlopeWork *work);
void ProjectFirstPiece(SlopeWork *work);
void WidenForkRow(SlopeWork *work);
void PlaceSlopeThings(SlopeWork *work);
void UpdatePieceActors(SlopeWork *work);
void FollowRiderPlace(VECTOR *place, VECTOR *before);
void TurnPlaceIntoPiece(GroundWork *work, s16 piece);
s32 FindSlopeFace();             /* its third argument is left out at the start of a race */
s32 StayOnPiece(GroundWork *work);
s32 EnterNextPiece(GroundWork *work);
s32 EnterPieceBefore(GroundWork *work);
s32 StayOrEnterNext(GroundWork *work);
s32 EnterFirstWay(GroundWork *work);
s32 EnterCoursePart(GroundWork *work);
s32 EnterSecondWay(GroundWork *work);
s32 StayOrEnterFirstWay(GroundWork *work);
s32 StayOrEnterSecondWay(GroundWork *work);
s32 HitSideOfPiece(GroundWork *work);
void HitSlopeEdge(GroundWork *work, VECTOR *place, VECTOR *before);
s32 TurnFromSlopeEdge(GroundWork *work);
s32 HeightOnFace(SVECTOR *place, SVECTOR *first, SVECTOR *second, SVECTOR *third);
s16 GetPathAngle(SVECTOR *spot, CoursePiece *piece);
void GetSlopeAngles(SVECTOR *push, SVECTOR *slope);
void GetFaceUpright(s32 pieceInPart, s32 faceNumber, SVECTOR *push, MathWork *work);

/* the camera, the sky and the points */
void FindCameraTarget(SVECTOR *spot, CoursePiece *piece, MathWork *work);
void MoveSaucerRaceCamera(MathWork *work);
void MoveSaucerCameraFromPlace(MathWork *work, s32 mode);
void AimSlopeCamera(MathWork *work);
void CircleSlopeCamera(MathWork *work);
void DrawSaucerSky(void);
void DarkenSaucerScreen(s32 shade, u32 *orderTable);
void ShadeSnowboardScreen(s32 shade, u32 *orderTable);
void FillSnowboardScreen(u32 colour, u32 *orderTable);
void CountRidePoints(void);
void MeasureFinishStride(void);
s32 ChooseResultPicture(void);
void RestartRideStep(void);

/* the rider's animation */
void RunRiderScript(void);
s32 SaucerRowStay(u8 *row);
s32 ScriptRiderPose(u8 *row);
s32 ScriptRiderLoop(u8 *row);
s32 ScriptRiderLoopEnd(u8 *row);
s32 ScriptRiderJumpTo(u8 *row);
s32 ScriptRiderAwaitEvent(u8 *row);
s32 ScriptRiderWait(u8 *row);
s32 ScriptRiderStep(u8 *row);
s32 ScriptRiderLeap(u8 *row);
s32 ScriptRiderAwaitButton(u8 *row);
s32 ScriptRiderChoose(u8 *row);
s32 ScriptRiderForgetEvent(u8 *row);
s32 ScriptRiderSetSignal(u8 *row);
s32 RowSound(u8 *row);
void StartSaucerRiderPose(s32 frames, s32 easing);
void CopySaucerRiderPose(s32 *to, s32 *from);
void BlendSaucerRiderPose(void);
s32 SaucerEaseEvenly(s32 amount);
s32 EaseInOut(s32 amount);
s32 EaseIn(s32 amount);
s32 EaseOut(s32 amount);
void ResetRiderModelAndSound(void);
void ReportRiderEvent(s32 event);

/* the rider */
void UpdateRider(SVECTOR *spot, MathWork *work, s32 moves, s32 hasShadow);
void AddRiderShadow(MathWork *work);
void HoldRiderScript(Rider *rider, s32 isNew, MathWork *work);
void SaucerRiderRide(Rider *rider, s32 isNew, MathWork *work);
void SaucerRiderTurnLeft(Rider *rider, s32 isNew, MathWork *work);
void SaucerRiderTurnRight(Rider *rider, s32 isNew, MathWork *work);
s32 ChooseRiderJump(Rider *rider);
void TurnRiderCourse(Rider *rider, s32 turn, MathWork *work);
s32 LosesRiderFooting(Rider *rider);
void RunRiderJump(Rider *rider, s32 isNew, MathWork *work);
void RunRiderBigJump(Rider *rider, s32 isNew, MathWork *work);
void StumbleRider(Rider *rider, s32 isNew, MathWork *work);
void PushRiderOff(Rider *rider, s32 isNew, MathWork *work);
void GetRiderUp(Rider *rider, s32 isNew, MathWork *work);
void HoldRiderStill(Rider *rider, s32 isNew, MathWork *work);
void BrakeRider(Rider *rider, s32 isNew, MathWork *work);
void SaucerRiderSpinLeft(Rider *rider, s32 isNew, MathWork *work);
void SaucerRiderSpinRight(Rider *rider, s32 isNew, MathWork *work);
void TurnSpinningRider(Rider *rider, MathWork *work);
void CrashRider(Rider *rider, s32 isNew, MathWork *work);
void KnockRiderDown(Rider *rider, s32 isNew, MathWork *work);
void SlideFallenRider(Rider *rider);
void WaitForRiderStart(Rider *rider, s32 isNew, MathWork *work);
void HoldRiderInPlace(Rider *rider, s32 isNew, MathWork *work);
void StopRiderAtGoal(Rider *rider, s32 isNew, MathWork *work);
void MixSaucerRiderPoses(s16 *from, s16 *to, s16 *offsetFrom, s16 *offsetTo, s32 amount);
void TurnRiderToCourse(Rider *rider);
void AccelerateRider(Rider *rider, MathWork *work);
void LandRider(Rider *rider);
s32 TurnTowardAngle(s32 to, s32 from, s32 most);
void BounceRider(Rider *rider, s32 angle);
void UpdateBoardSound(Rider *rider);
void DrawSaucerRiderBody(MATRIX *model, MATRIX *view);

/* the figures, words and pictures on the screen, the effects and the things on the slope */
extern s32 InitFigurePage(void);
RaceTime AdvanceSaucerClock(RaceTime time, u16 step);
void DrawSaucerRaceClock(RaceTime time, s16 x, s16 y);
extern s32 WriteTimeDigits(u8 *text, RaceTime time, s32 font);
extern s32 DrawRiderSpeed(u16 speed, s16 x, s16 y);
extern s32 DrawPanelMenu(s32 menu, s32 choice);
extern s32 DrawNewRecordTitle(s32 time);
extern s32 DrawResultPicture(s32 picture);
extern s32 DrawScorePanel(void *work, s32 time, u32 *orderTable);
extern s32 DrawRecordPanel(s32 course, s32 rank, s32 time);
extern s32 DrawPanelText(u8 *text, s32 x, s32 y, s32 colour);
extern u16 ConvertToDecimal(u16 value);
extern s32 ClearSnowPuffs(void);
extern s32 AddSnowPuff(Rider *rider);
extern s32 DrawSaucerSnowSpray(Rider *rider, MATRIX *view, void *work, s32 moves);
extern s32 PrepareSnowboardModels(s32 file);
extern u32 *DrawSlopeThings(s32 file, u32 *orderTable, u32 *packet);
extern s32 ClearSlopePieces(void);
extern s32 PlaceSlopePieceThings(s32 pieceInCourse);
extern s32 ClearSlopeActors(void);
extern s32 MoveSlopeActors(SlopeWork *work);

#endif
