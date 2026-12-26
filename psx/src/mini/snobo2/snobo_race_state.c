/* The same code as mini/snobo/race_state.c, with the addresses of snobo2 (tools/clone.py). */
#include "ff7.h"
typedef struct { s32 x, y, z; } Place;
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
typedef struct {
    VECTOR place;
    s16 pieceInPart;
    s16 pieceInCourse;
    s16 faceNumber;
} KeptPlace;
extern Rider saucer_rider;
extern s16 saucer_piece_in_part;
extern s16 saucer_face_number;
extern s16 saucer_piece_in_course;
extern KeptPlace saucer_kept_rider_place;
void KeepRiderPlace(void);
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
extern VECTOR saucer_piece_origin;
extern CoursePart *saucer_course_part;
void TakePiecePlace(void);
void EaseRiderTilt(void);
typedef struct { s16 sin, cos; } TrigRow;
typedef struct {
    s16 kind;                   /* 3: here the way parts in two */
    s16 slope;
    s16 bendCentre;             /* the sign gives the side a bend goes to, 0 is a straight piece */
    s16 bendAngle;
    SVECTOR corner[49];
    u32 colour[49];
    u8 face[72][4];             /* three corners of a triangle, then the kind of ground */
} CoursePiece;
typedef struct {
    DVECTOR point;
    s32 depth;
    s32 unk08[2];
    SVECTOR corner[2];
    VECTOR vector[2];
    MATRIX turn;
    MATRIX other;
} MathWork;
#define FAST_RAM 0x1F800000
#define MATH_WORK ((MathWork *)FAST_RAM)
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
extern TrigRow sin_cos_rows[];
extern CoursePiece saucer_course_pieces[];
extern s16 saucer_path_angle;
extern MATRIX path_matrix;
extern s16 saucer_piece_angle;
extern MATRIX piece_matrix;
extern SVECTOR saucer_rider_in_piece;
void FollowSlopePath(s32 mode);
s16 GetPathAngle(SVECTOR *spot, CoursePiece *piece);
void FindCameraTarget(SVECTOR *spot, CoursePiece *piece, MathWork *work);
void MoveSaucerRaceCamera(MathWork *work);
void MoveSaucerCameraFromPlace(MathWork *work, s32 mode);

/*
 * @routine snobo2 800A2490 KeepRiderPlace
 * WHAT IT DOES: Keeps the rider's place, so that a step off the slope can be undone.
 * HOW: Beside the place it notes three numbers: the piece within the part, the piece within the whole course, and the
 *      triangle. The part itself is not noted, nor the movement.
 * Entry: nothing. Exit: saucer_kept_rider_place.
 */
void KeepRiderPlace(void)
{
    saucer_kept_rider_place.place = saucer_rider.place;
    saucer_kept_rider_place.pieceInPart = saucer_piece_in_part;
    saucer_kept_rider_place.pieceInCourse = saucer_piece_in_course;
    saucer_kept_rider_place.faceNumber = saucer_face_number;
}

/*
 * @routine snobo2 800A2560 TakePiecePlace
 * WHAT IT DOES: Takes over the place at which the rider's piece of the course begins.
 * HOW: The present part has a table with the place of each of its pieces, in whole pixels. The three values are
 *      copied from there.
 * Entry: the piece in saucer_piece_in_part. Exit: saucer_piece_origin.
 */
void TakePiecePlace(void)
{
    Place *place;

    place = &saucer_course_part->places[saucer_piece_in_part];
    saucer_piece_origin.vx = place->x;
    saucer_piece_origin.vy = place->y;
    saucer_piece_origin.vz = place->z;
}

/*
 * @routine snobo2 800A25B0 EaseRiderTilt
 * WHAT IT DOES: Lets the rider's shown tilt follow the slope slowly.
 * HOW: Sideways it takes an eighth of what is missing, forwards a quarter, and at least 1.
 * Entry: nothing. Exit: the rider's tilt.
 */
void EaseRiderTilt(void)
{
    s32 missing;
    s32 step;

    missing = saucer_rider.slope.vz - saucer_rider.tilt.vz;
    if (missing != 0) {
        step = (missing < 0 ? -missing : missing) >> 3;
        if (step == 0) {
            step = 1;
        }
        if (missing < 0) {
            step = -step;
        }
        saucer_rider.tilt.vz += step;
    }
    missing = saucer_rider.slope.vx - saucer_rider.tilt.vx;
    if (missing != 0) {
        step = (missing < 0 ? -missing : missing) >> 2;
        if (step == 0) {
            step = 1;
        }
        if (missing < 0) {
            step = -step;
        }
        saucer_rider.tilt.vx += step;
    }
}

/*
 * @routine snobo2 800A2794 FollowSlopePath
 * WHAT IT DOES: Works out the course's direction at the rider and sets the camera.
 * HOW: Makes the turns of the way and of the piece, then the camera's own height and angle, and then the view: from
 *      behind for mode 0, else one of the others.
 * Entry: the camera's mode. Exit: saucer_path_angle, saucer_piece_angle and their matrices, and the view.
 */
void FollowSlopePath(s32 mode)
{
    CoursePiece *piece;

    piece = &saucer_course_pieces[saucer_course_part->pieces[saucer_piece_in_part]];
    saucer_path_angle = GetPathAngle(&saucer_rider_in_piece, piece) & 0xFFF;
    SET_TURN(&path_matrix, saucer_path_angle);
    saucer_piece_angle = saucer_course_part->angles[saucer_piece_in_part];
    SET_TURN(&piece_matrix, saucer_piece_angle);
    FindCameraTarget(&saucer_rider_in_piece, piece, MATH_WORK);
    if (mode != 0) {
        MoveSaucerCameraFromPlace(MATH_WORK, mode);
    } else {
        MoveSaucerRaceCamera(MATH_WORK);
    }
}
