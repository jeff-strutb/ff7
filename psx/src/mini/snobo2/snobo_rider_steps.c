/* The same code as mini/snobo/rider_steps.c, with the addresses of snobo2 (tools/clone.py). */
#include "ff7.h"
typedef struct { s32 x, y, z; } Place;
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
extern Rider saucer_rider;
void RunRiderScript(void);
void HoldRiderScript(Rider *rider, s32 isNew, MathWork *work);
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
extern s32 saucer_buttons_held;
extern s16 saucer_piece_in_part;
extern CoursePart *saucer_course_part;
extern u8 saucer_ground_kind;
s32 ChooseRiderJump(Rider *rider);
#define BUTTON_LEFT 0x8000
#define BUTTON_RIGHT 0x2000
void RunRiderJump(Rider *rider, s32 isNew, MathWork *work);
void TurnRiderToCourse(Rider *rider);
void RunRiderBigJump(Rider *rider, s32 isNew, MathWork *work);
typedef struct { s16 sin, cos; } TrigRow;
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
extern u8 saucer_script_choice;
extern u8 saucer_script_signal;
extern VECTOR *ApplyMatrixLV(MATRIX *matrix, VECTOR *from, VECTOR *to);
void PushRiderOff(Rider *rider, s32 isNew, MathWork *work);
#define BUTTON_UP 0x1000
extern u8 fall_pose_choice;
extern s16 saucer_path_angle;
void GetRiderUp(Rider *rider, s32 isNew, MathWork *work);
s32 TurnTowardAngle(s32 to, s32 from, s32 most);
void HoldRiderStill(Rider *rider, s32 isNew, MathWork *work);
extern u8 saucer_script_events[4];
void TurnSpinningRider(Rider *rider, MathWork *work);
extern s16 saucer_mistake_count;
extern u16 saucer_frame;
void CrashRider(Rider *rider, s32 isNew, MathWork *work);
void SlideFallenRider(Rider *rider);
void KnockRiderDown(Rider *rider, s32 isNew, MathWork *work);

/*
 * @routine snobo2 800A8684 HoldRiderScript
 * WHAT IT DOES: Calls RunRiderScript, which moves the rider's animation on by a frame.
 * HOW: The same few steps as RiderAnimate of snobo.
 * Entry and exit: those of what it calls.
 */
void HoldRiderScript(Rider *rider, s32 isNew, MathWork *work)
{
    if (isNew != 0) {
        saucer_rider.animationUnread.vx = saucer_rider.animationUnread.vy = saucer_rider.animationUnread.vz = 0;
    }
    RunRiderScript();
}

/*
 * @routine snobo2 800A8DEC ChooseRiderJump
 * WHAT IT DOES: Chooses the jump the rider makes.
 * HOW: A fast rider on ground of kind 8, or on a piece with flag 1, makes the big jump 6. Otherwise the buttons left
 *      and right choose between 5, 4 and 3.
 * Entry: the rider. Exit: the step.
 */
s32 ChooseRiderJump(Rider *rider)
{
    if (rider->speed > 0x400) {
        if (saucer_ground_kind & 8) {
            return 6;
        }
        if (saucer_course_part->pieceFlags[saucer_piece_in_part] & 1) {
            return 6;
        }
    }
    if (saucer_buttons_held & BUTTON_LEFT) {
        return 5;
    }
    if (saucer_buttons_held & BUTTON_RIGHT) {
        return 4;
    }
    return 3;
}

/*
 * @routine snobo2 800A9014 RunRiderJump
 * WHAT IT DOES: Calls RunRiderScript, which moves the rider's animation on by a frame, then TurnRiderToCourse, which turns the rider to
 *      look where he goes, by no more than 16 a frame.
 * HOW: The same few steps as RunRiderJump of snobo.
 * Entry and exit: those of what it calls.
 */
void RunRiderJump(Rider *rider, s32 isNew, MathWork *work)
{
    rider->tilt.vy = 0;
    RunRiderScript();
    TurnRiderToCourse(rider);
}

/*
 * @routine snobo2 800A9048 RunRiderBigJump
 * WHAT IT DOES: Calls RunRiderScript, which moves the rider's animation on by a frame, then TurnRiderToCourse, which turns the rider to
 *      look where he goes, by no more than 16 a frame.
 * HOW: The same few steps as RunRiderJump of snobo.
 * Entry and exit: those of what it calls.
 */
void RunRiderBigJump(Rider *rider, s32 isNew, MathWork *work)
{
    rider->tilt.vy = 0;
    RunRiderScript();
    TurnRiderToCourse(rider);
}

/*
 * @routine snobo2 800A9200 PushRiderOff
 * WHAT IT DOES: The step of pushing off with a foot, which gives a slow rider speed.
 * HOW: The animation says through saucer_script_signal in which frames he is pushed, 12288 a frame in the way he looks. He turns
 *      quickly while he is slow. The animation is told to end when he is fast enough or the button is let go.
 * Entry: the rider, whether the step is new, the fast RAM. Exit: nothing.
 */
void PushRiderOff(Rider *rider, s32 isNew, MathWork *work)
{
    u16 most;
    s16 turn;

    if (isNew != 0) {
        rider->push.pad = 1;
    }
    if (saucer_script_signal != 0) {
        work->vector[0].vx = 0;
        work->vector[0].vy = 0;
        work->vector[0].vz = -12288;
        SET_TURN(&work->turn, rider->angle.vy);
        ApplyMatrixLV(&work->turn, &work->vector[0], &work->vector[0]);
        rider->velocity.x += work->vector[0].vx;
        rider->velocity.z += work->vector[0].vz;
        saucer_script_signal--;
    }
    most = 32 - (rider->speed >> 4);
    turn = saucer_buttons_held & BUTTON_LEFT ? -most : saucer_buttons_held & BUTTON_RIGHT ? most : 0;
    if (turn != 0) {
        rider->angle.vy += turn;
        SET_TURN(&work->turn, turn);
        ApplyMatrixLV(&work->turn, (VECTOR *)&rider->velocity, (VECTOR *)&rider->velocity);
    }
    saucer_script_choice = rider->speed >= 256 || !(saucer_buttons_held & BUTTON_UP);
    RunRiderScript();
    if ((u8)rider->step != 2) {
        rider->push.pad = 0;
    }
}

/*
 * @routine snobo2 800A93EC GetRiderUp
 * WHAT IT DOES: The step in which the rider sits after a fall: he stands still and is then turned back to the course.
 * HOW: When the step is new he loses his movement and is held, and the way he sits is handed to the script as its
 *      choice. From the moment the script sets its count, he turns towards the way the course goes, by 16 a frame at
 *      most.
 * Entry: the rider, whether the step is new, the fast RAM; fall_pose_choice has the way he sits. Exit: nothing.
 */
void GetRiderUp(Rider *rider, s32 isNew, MathWork *work)
{
    if (isNew != 0) {
        saucer_script_choice = fall_pose_choice;
        rider->velocity.x = 0;
        rider->velocity.z = 0;
        rider->flags |= 1;
    }
    RunRiderScript();
    if (saucer_script_signal != 0) {
        rider->angle.vy = TurnTowardAngle(saucer_path_angle, rider->angle.vy, 16);
    }
}

/*
 * @routine snobo2 800A946C HoldRiderStill
 * WHAT IT DOES: A step in which the rider stands still, until the button up is held.
 * HOW: When the step is new he loses his movement and is held. In every frame the script is told by its choice, 1 or
 *      0, whether the button is held, and the script then leads to the next step.
 * Entry: the rider, whether the step is new, the fast RAM. Exit: nothing.
 */
void HoldRiderStill(Rider *rider, s32 isNew, MathWork *work)
{
    if (isNew != 0) {
        rider->velocity.x = rider->velocity.z = 0;
        rider->flags |= 1;
    }
    saucer_script_choice = saucer_buttons_held & BUTTON_UP ? 1 : 0;
    RunRiderScript();
}

/*
 * @routine snobo2 800A9900 TurnSpinningRider
 * WHAT IT DOES: Spins the rider.
 * HOW: The spin comes up to its speed in eight frames, goes on until its time is over or he is slow, and stops in two
 *      frames. Then the animation is told so.
 * Entry: the rider, the fast RAM. Exit: nothing.
 */
void TurnSpinningRider(Rider *rider, MathWork *work)
{
    if (rider->speed < 512) {
        rider->spinTime = 0;
    }
    if (rider->spinTime != 0) {
        if (rider->spin != rider->spinNow) {
            rider->spinNow += rider->spin >> 3;
        }
        rider->spinTime--;
    } else if (rider->spinNow != 0) {
        rider->spinNow -= rider->spin >> 1;
    } else {
        saucer_script_events[1] = 1;
    }
    rider->angle.vy += rider->spinNow;
    RunRiderScript();
}

/*
 * @routine snobo2 800A99C8 CrashRider
 * WHAT IT DOES: The steps of a bad fall.
 * HOW: The rider loses half of his speed; in step 12 he is thrown back. After a fast fall one of three ways to sit is
 *      taken by the frame's number.
 * Entry: the rider, whether the step is new, the fast RAM. Exit: two more mistakes are counted.
 */
void CrashRider(Rider *rider, s32 isNew, MathWork *work)
{
    if (isNew != 0) {
        if ((u8)rider->step == 12) {
            rider->velocity.x = -rider->velocity.x;
            rider->velocity.z = -rider->velocity.z;
        }
        rider->velocity.x >>= 1;
        rider->velocity.z >>= 1;
        rider->tilt.vy = 0;
        rider->push.pad = 0;
        saucer_mistake_count += 2;
        fall_pose_choice = rider->speed > 0x500 ? saucer_frame % 3 + 1 : 0;
    }
    if (saucer_script_signal != 0) {
        SlideFallenRider(rider);
    }
    RunRiderScript();
    TurnRiderToCourse(rider);
}

/*
 * @routine snobo2 800A9AC0 KnockRiderDown
 * WHAT IT DOES: A step of sliding after a fall.
 * HOW: When the step is new the lean that is shown is taken away. Every frame slows him down on the ground, runs the
 *      script and turns him towards his movement.
 * Entry: the rider, whether the step is new, the fast RAM. Exit: one more mistake is counted.
 */
void KnockRiderDown(Rider *rider, s32 isNew, MathWork *work)
{
    if (isNew != 0) {
        rider->tilt.vy = 0;
        saucer_mistake_count++;
    }
    SlideFallenRider(rider);
    RunRiderScript();
    TurnRiderToCourse(rider);
}
