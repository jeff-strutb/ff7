/* The snowboard game: the records and globals its files share. */
#ifndef SNOBO_H
#define SNOBO_H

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

typedef s16 Pose[58];           /* the turns of the rider's joints */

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
    (spot)->vx = (story_rider.place.vx >> 12) - piece_origin.vx; \
    (spot)->vy = (story_rider.place.vy >> 12) - piece_origin.vy; \
    (spot)->vz = (story_rider.place.vz >> 12) - piece_origin.vz; \
}

/* Copies a pose by whole words. */
#define COPY_POSE(toPose, fromPose) { \
    s32 *to = (s32 *)(toPose); \
    s32 *from = (s32 *)(fromPose); \
    s32 count = 29; \
    while (--count != -1) { \
        *to++ = *from++; \
    } \
}

/* Links a packet into the ordering table. */
#define LINK_PACKET(table, depth, packet) addPrim(&(table)[depth], packet)

/* the kernel's */
extern TrigRow sin_cos_rows[];
extern SoundCommand sound_command;
extern u8 saved_snowboard_course_end;

/* the program's tables */
extern DiscFile snowboard_sound_file;
extern DiscFile snowboard_picture_file;
extern DiscFile snowboard_effect_file;
extern DRAWENV snowboard_draw_environments[2];
extern DISPENV snowboard_display_environments[2];
extern s16 camera_mode;
extern s16 part_first_pieces[8];
extern s16 part_last_pieces[8];
extern CameraPlace camera_place;
extern CameraPlace camera_start_place;
extern s32 first_sound_offset;
extern s32 second_sound_offset;
extern RECT snowboard_screen_rect;
extern u8 course_numbers[8];
extern s32 snowboard_picture_offsets[7];
extern u32 flat_slope_colours[7][2];
extern s16 edge_thing_corners[6];
extern s16 finish_edge_corners[6];
extern u8 ground_search_kinds[64];
extern s32 (*ground_searches[9])(GroundWork *work);
extern u8 step_camera_kinds[32];
extern CoursePiece course_pieces[];
extern u8 course_piece_kinds[];
extern Place course_places[];
extern CoursePart course_parts[];

/* the rider */
extern u8 is_shadow_shown;
extern Rider story_rider;
extern SVECTOR race_rider_spot;
extern SVECTOR finish_rider_spot;
extern SVECTOR intro_rider_spot;

extern u8 rider_scripts[][64][4];
extern s16 rider_pose_offsets[][3];
extern Pose rider_poses[];
extern s32 (*pose_easings[4])(s32 amount);
extern s16 rider_model_turn[3][3];
extern s16 pose_frames_left;
extern s16 pose_number;
extern s32 (*script_row_functions[14])(u8 *row);
extern u16 script_buttons[8];
extern u16 script_sound_values[8];
extern void (*rider_step_functions[32])(Rider *rider, s32 isNew, MathWork *work);
extern s16 shadow_heights[32];
extern u8 bounce_answers[];
extern SVECTOR pose_offset_from;
extern SVECTOR pose_offset_to;
extern Pose pose_from;
extern Pose pose_to;
extern s32 (*pose_easing)(s32 amount);
extern s16 pose_frames;
extern s16 board_sound;
extern s16 board_sound_volume;
extern u8 script_loop_rows[4];
extern u8 script_loop_counts[4];
extern s16 script_loop_depth;
extern s16 script_row;
extern u8 script_waits[4];
extern u8 script_events[4];
extern u8 script_event_rows[4];
extern u8 script_choice;
extern u8 script_signal;
extern u8 fall_pose_choice;
extern SVECTOR pose_offset;
extern Pose rider_pose;

/* the race */
extern u8 is_other_piece_sound;
extern u8 is_game_running;
extern u8 is_past_course;
extern void (*snowboard_step)(void);
extern s32 snowboard_buffer;
extern u8 snowboard_packets[2][0xD000];
extern u32 snowboard_order_tables[2][0x1000];
extern u32 snowboard_order_table_ends[][0x1000];
extern StepTimers step_timers;
extern s16 snowboard_frame_unread;
extern DrawnPiece drawn_pieces[20];
extern CameraState rider_camera;
extern SlopeThing slope_things[];
extern u32 *snowboard_order_table;
extern u32 *snowboard_packet;
extern s16 mistake_points;
extern s16 time_points;
extern s16 balloon_points;
extern s16 total_points;
extern u8 is_race_timed;
extern s32 button_repeat_time;
extern s32 snowboard_buttons_held;
extern s32 snowboard_buttons_before;
extern s32 snowboard_buttons_repeated;
extern s32 snowboard_buttons_pressed;
extern s16 path_angle;
extern s16 balloon_count;
extern s16 piece_in_part;
extern s16 face_number;
extern s16 mistake_count;
extern MATRIX path_matrix;
extern s16 spray_wait;
extern MATRIX snowboard_view;
extern s16 are_points_counted;
extern s16 piece_angle;
extern s16 piece_in_course;
extern MATRIX piece_matrix;
extern s16 is_race_paused;
extern VECTOR piece_origin;
extern s32 kept_stack;
extern CoursePart *course_part;
extern RaceTime race_time;
extern s16 angle_in_piece;
extern s16 course_part_number;
extern SVECTOR rider_in_piece;
extern u8 ground_kind;
extern s16 are_points_counted_copy;
extern s16 is_race_moving;
extern KeptPlace kept_rider_place;
extern u16 shown_speed;
extern s16 slope_thing_count;
extern u16 snowboard_frame;

/* the kernel and the libraries */
extern s32 PadReadBoth(s32 pad);
extern s32 RunSoundCommand(void);
extern s32 DiscReadPacked(s32 sector, s32 size, s32 to, s32 then);
extern s32 DiscStep(void);
extern s32 rand(void);
extern s32 rsin(s32 angle);
extern s32 ratan2(s32 y, s32 x);
extern s32 SquareRoot0(s32 value);
extern s32 VectorNormal(VECTOR *from, VECTOR *to);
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

/* other files of this program */
extern s32 UpdateBoardSound(Rider *rider);
extern s32 AddRiderBody(MATRIX *model, MATRIX *view);
extern s32 InitFigurePage(void);
extern RaceTime AdvanceRaceTime(RaceTime time);
extern s32 DrawClockFigures(RaceTime time, s32 x, s32 y);
extern s32 DrawRaceSpeed(u16 speed, s32 x, s32 y);
extern s32 DrawRacePause(void);
extern u16 ConvertToDecimal(u16 value);
extern s32 ClearSnowPuffs(void);
extern s32 AddSnowPuff(Rider *rider);
extern s32 DrawSnowSpray(Rider *rider, MATRIX *view, void *work, s32 moves);
extern s32 PrepareSnowboardModels(s32 file);
extern u32 *DrawSlopeThings(s32 file, u32 *orderTable, u32 *packet);
extern s32 ClearStoryPieces(void);
extern s32 PlaceStoryPieceThings(s32 pieceInCourse);
extern s32 ClearStoryActors(void);
extern s32 MoveStoryActors(SlopeWork *work);

void StepWhiteFadeIn(void);
void StepRaceIntro(void);
void StepRace(void);
void RunOffStep(void);
void LeapOffStep(void);
void WhiteToBlackStep(void);
void MoveOnLastSlope(s32 moves, s32 draws);
void ReportCourseTaken(void);
void PlaySnowboardSound(s32 channel, s32 sound, s32 volume);
void ResetSnowboardSound(void);
void ReadSnowboardButtons(void);
void LoadSnowboardSounds(void);
void LoadSnowboardPictures(void);
void LoadSnowboardEffects(void);
void OpenSnowboardFrame(void);
void CloseSnowboardFrame(void);
void KeepRiderPlace(void);
void RestoreRiderPlace(void);
void SetPieceOrigin(void);
void FollowSlopeTilt(void);
void DrawRaceClock(void);
void MuffleSlopeMusic(void);
void FollowSlopePath(s32 mode);
void StartRace(s32 part, s32 piece, s32 step);
void DrawSlope(s32 isFlat, s32 behind, s32 left);
void NoteDrawnPiece(SlopeWork *work);
void SetSlopePiece(SlopeWork *work);
s32 ProjectNextPiece(SlopeWork *work, s32 *xy, u32 *depth, u32 *colour);
void DrawPieceTriangles(SlopeWork *work);
void ProjectFirstPiece(SlopeWork *work);
void WidenForkRow(SlopeWork *work);
void ListSlopeThings(SlopeWork *work);
void UpdateDrawnPieces(SlopeWork *work);
void FollowRiderPlace(VECTOR *place, VECTOR *before);
void TurnPlaceIntoPiece(GroundWork *work, s16 piece);
s32 FindSlopeFace();             /* its third argument is left out at the start of a race */
s32 StayOnPiece(GroundWork *work);
s32 EnterNextPiece(GroundWork *work);
s32 EnterPieceBefore(GroundWork *work);
s32 StayOrEnterNext(GroundWork *work);
s32 FindInFirstWay(GroundWork *work);
s32 EnterCoursePart(GroundWork *work);
s32 FindInOtherWay(GroundWork *work);
s32 FindInPieceOrFirstWay(GroundWork *work);
s32 FindInPieceOrOtherWay(GroundWork *work);
s32 HitSideOfPiece(GroundWork *work);
void HitCourseEdge(GroundWork *work, VECTOR *place, VECTOR *before);
s32 ReflectRiderMovement(GroundWork *work);
s32 HeightOnFace(SVECTOR *place, SVECTOR *first, SVECTOR *second, SVECTOR *third);
s16 GetPathAngle(SVECTOR *spot, CoursePiece *piece);
void GetSlopeAngles(SVECTOR *push, SVECTOR *slope);
void GetFaceUpright(s32 pieceInPart, s32 faceNumber, SVECTOR *push, MathWork *work);
void FindCameraTarget(SVECTOR *spot, CoursePiece *piece, MathWork *work);
void MoveRaceCamera(MathWork *work);
void MoveCameraFromPlace(MathWork *work, s32 mode);
void SetLastPieceView(MathWork *work);
void SetCameraBehindRider(MathWork *work);
void AimStillCamera(MathWork *work);
void DrawSnowboardSky(void);
void ShadeSnowboardScreen(s32 shade, u32 *orderTable);
void FillSnowboardScreen(u32 colour, u32 *orderTable);
void CheckRacePoints(void);
void CountRacePoints(void);
void UpdateRiderAnimation(void);
s32 RowStay(u8 *row);
s32 RowPose(u8 *row);
s32 RowLoopBegin(u8 *row);
s32 RowLoopEnd(u8 *row);
s32 RowGoto(u8 *row);
s32 RowWaitEvent(u8 *row);
s32 RowHold(u8 *row);
s32 RowSetStep(u8 *row);
s32 RowJump(u8 *row);
s32 RowWaitButton(u8 *row);
s32 RowChoose(u8 *row);
s32 RowDropEvent(u8 *row);
s32 RowSignal(u8 *row);
s32 RowSound(u8 *row);
void StartRiderPose(s32 change, s32 frames, s32 easing);
void CopyRiderPose(s32 *to, s32 *from);
void BlendRiderPose(void);
s32 EaseEvenly(s32 amount);
s32 EaseInOut(s32 amount);
s32 EaseIn(s32 amount);
s32 EaseOut(s32 amount);
void ResetRiderEffects(void);
void UpdateRider(SVECTOR *spot, MathWork *work, s32 moves, s32 hasShadow);
void AddRiderShadow(MathWork *work);
void RiderAnimate(Rider *rider, s32 isNew, MathWork *work);
void RiderRide(Rider *rider, s32 isNew, MathWork *work);
void RiderTurnLeft(Rider *rider, s32 isNew, MathWork *work);
void RiderTurnRight(Rider *rider, s32 isNew, MathWork *work);
s32 ChooseRiderJump(Rider *rider);
void TurnRiderCourse(Rider *rider, s32 turn, MathWork *work);
s32 LosesRiderFooting(Rider *rider);
void RunRiderJump(Rider *rider, s32 isNew, MathWork *work);
void RunRiderBigJump(Rider *rider, s32 isNew, MathWork *work);
void StumbleRider(Rider *rider, s32 isNew, MathWork *work);
void PushRiderOff(Rider *rider, s32 isNew, MathWork *work);
void GetRiderUp(Rider *rider, s32 isNew, MathWork *work);
void HoldRiderStill(Rider *rider, s32 isNew, MathWork *work);
void RiderBrake(Rider *rider, s32 isNew, MathWork *work);
void RiderSpinLeft(Rider *rider, s32 isNew, MathWork *work);
void RiderSpinRight(Rider *rider, s32 isNew, MathWork *work);
void TurnSpinningRider(Rider *rider, MathWork *work);
void CrashRider(Rider *rider, s32 isNew, MathWork *work);
void KnockRiderDown(Rider *rider, s32 isNew, MathWork *work);
void SlideFallenRider(Rider *rider);
void WaitForRiderStart(Rider *rider, s32 isNew, MathWork *work);
void RiderIdle(Rider *rider, s32 isNew, MathWork *work);
void MixRiderPoses(s16 *from, s16 *to, s16 *offsetFrom, s16 *offsetTo, s32 amount);
void TurnRiderToCourse(Rider *rider);
void AccelerateRider(Rider *rider, MathWork *work);
void LandRider(Rider *rider);
s32 TurnTowardAngle(s32 to, s32 from, s32 most);
void BounceRider(Rider *rider, s32 angle);

#endif
