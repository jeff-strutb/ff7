/* The same code as mini/snobo/camera.c, with the addresses of snobo2 (tools/clone.py). */
#include "ff7.h"
#include "gte.h"
typedef struct { s16 sin, cos; } TrigRow;
typedef struct { s32 x, y, z; } Place;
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
typedef struct {
    DVECTOR point;
    s32 depth;
    s32 unk08[2];
    SVECTOR corner[2];
    VECTOR vector[2];
    MATRIX turn;
    MATRIX other;
} MathWork;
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
    SVECTOR angle;
    SVECTOR target;
} CameraState;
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
extern Rider saucer_rider;
extern CameraState saucer_camera;
extern s16 saucer_piece_in_part;
extern VECTOR saucer_piece_origin;
extern CoursePart *saucer_course_part;
extern s16 angle_in_piece;
extern SVECTOR *ApplyMatrixSV(MATRIX *matrix, SVECTOR *from, SVECTOR *to);
void FindCameraTarget(SVECTOR *spot, CoursePiece *piece, MathWork *work);
#define GTE_STEP(text) __asm__ volatile(text : : : "$12", "$13", "$14", "$15")
#define GTE_COMMAND(text) { \
    GTE_STEP("nop"); \
    GTE_STEP("nop"); \
    GTE_STEP(text); \
}
#undef gte_rtps
#undef gte_rtpt
#undef gte_rt
#undef gte_rtv0
#undef gte_rtir
#undef gte_nclip
#undef gte_avsz3
#undef gte_dpct
#define gte_rtps() GTE_COMMAND("cop2 0x0180001")
#define gte_rtpt() GTE_COMMAND("cop2 0x0280030")
#define gte_rt() GTE_COMMAND("cop2 0x0480012")
#define gte_rtv0() GTE_COMMAND("cop2 0x0486012")
#define gte_rtir() GTE_COMMAND("cop2 0x049E012")
#define gte_nclip() GTE_COMMAND("cop2 0x1400006")
#define gte_avsz3() GTE_COMMAND("cop2 0x158002D")
#define gte_dpct() GTE_COMMAND("cop2 0x0F8002A")
typedef struct {
    SVECTOR angle;
    SVECTOR place;
} CameraPlace;
#define SET_RIDER_SPOT(spot) { \
    (spot)->vx = (saucer_rider.place.vx >> 12) - saucer_piece_origin.vx; \
    (spot)->vy = (saucer_rider.place.vy >> 12) - saucer_piece_origin.vy; \
    (spot)->vz = (saucer_rider.place.vz >> 12) - saucer_piece_origin.vz; \
}
extern CameraPlace saucer_camera_place;
extern MATRIX saucer_view;
extern s16 saucer_piece_angle;
extern MATRIX *RotMatrix(SVECTOR *angle, MATRIX *to);
void AimSlopeCamera(MathWork *work);

/*
 * @routine snobo2 800A5C54 FindCameraTarget
 * WHAT IT DOES: Finds the place the camera looks at.
 * HOW: The place on the course's middle line beside the rider. Its height lies between the heights of the piece's
 *      first and last row, by the way the rider has gone inside the piece. It is no more than 64 below the rider. In
 *      the end only the height is used: the other two values are the rider's own.
 * Entry: the rider's place within the piece, the piece, the fast RAM. Exit: saucer_camera.target.
 */
void FindCameraTarget(SVECTOR *spot, CoursePiece *piece, MathWork *work)
{
    SVECTOR *corner;
    s32 floor;
    s32 first;
    s32 second;
    s32 height;
    s32 limit;
    s32 bend;
    s32 angle;

    floor = saucer_course_part->places[saucer_piece_in_part].y;
    corner = saucer_course_pieces[saucer_course_part->pieces[saucer_piece_in_part]].corner;
    first = floor;
    second = floor + corner[6].vy;
    height = (first + second >> 1) - saucer_piece_origin.vy;
    first = floor + corner[42].vy;
    second = floor + corner[48].vy;
    limit = (first + second >> 1) - saucer_piece_origin.vy;
    bend = piece->bendCentre;
    if (bend != 0) {
        work->corner[0].vy = 0;
        work->corner[0].vz = 0;
        angle = angle_in_piece;
        SET_TURN(&work->turn, angle);
        if (bend > 0) {
            work->corner[0].vx = bend + piece->corner[3].vx;
            ApplyMatrixSV(&work->turn, &work->corner[0], &work->corner[0]);
            work->corner[0].vx -= bend;
        } else {
            bend = piece->corner[3].vx - bend;
            work->corner[0].vx = -bend;
            ApplyMatrixSV(&work->turn, &work->corner[0], &work->corner[0]);
            work->corner[0].vx += bend + piece->corner[3].vx;
        }
        height = (limit - height) * abs(angle_in_piece) / piece->bendAngle + height;
    } else {
        work->corner[0].vx = piece->corner[3].vx;
        work->corner[0].vz = spot->vz;
        height = (limit - height) * spot->vz / piece->corner[5].pad + height;
    }
    limit = (saucer_rider.place.vy >> 12) - saucer_piece_origin.vy + 64;
    saucer_camera.target.vy = height < limit ? height : limit;
    saucer_camera.target.vx = (saucer_rider.place.vx >> 12) - saucer_piece_origin.vx;
    saucer_camera.target.vz = (saucer_rider.place.vz >> 12) - saucer_piece_origin.vz;
}

/*
 * @routine snobo2 800A66D0 AimSlopeCamera
 * WHAT IT DOES: Sets the camera behind the rider at once.
 * HOW: The turns are those of saucer_camera_place with the piece's angle taken off, the place is its place.
 * Entry: the fast RAM. Exit: the view's matrix saucer_view.
 */
void AimSlopeCamera(MathWork *work)
{
    SET_RIDER_SPOT(&saucer_camera.target);
    saucer_camera.angle.vx = saucer_camera_place.angle.vx;
    saucer_camera.angle.vy = -saucer_piece_angle + saucer_camera_place.angle.vy & 0xFFF;
    saucer_camera.angle.vz = saucer_camera_place.angle.vz;
    RotMatrix(&saucer_camera.angle, &work->turn);
    ApplyMatrixSV(&work->turn, &saucer_camera.target, &work->corner[0]);
    work->turn.t[0] = saucer_camera_place.place.vx - work->corner[0].vx;
    work->turn.t[1] = saucer_camera_place.place.vy - work->corner[0].vy;
    work->turn.t[2] = saucer_camera_place.place.vz - work->corner[0].vz;
    saucer_view = work->turn;
}
