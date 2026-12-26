/* The same code as mini/snobo/rider_movement.c, with the addresses of snobo2 (tools/clone.py). */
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
extern u8 saucer_script_choice;
void SlideFallenRider(Rider *rider);
typedef struct {
    DVECTOR point;
    s32 depth;
    s32 unk08[2];
    SVECTOR corner[2];
    VECTOR vector[2];
    MATRIX turn;
    MATRIX other;
} MathWork;
extern u8 saucer_script_signal;
extern s32 saucer_buttons_held;
void RunRiderScript(void);
void WaitForRiderStart(Rider *rider, s32 isNew, MathWork *work);
extern s32 ratan2(s32 y, s32 x);
void TurnRiderToCourse(Rider *rider);
s32 TurnTowardAngle(s32 to, s32 from, s32 most);
extern u8 bounce_answers[];
extern s16 saucer_face_number;
void PlaySnowboardSound(s32 channel, s32 sound, s32 volume);
void BounceRider(Rider *rider, s32 angle);

/*
 * @routine snobo2 800A9B18 SlideFallenRider
 * WHAT IT DOES: Slows down a rider who slides on the ground after a fall.
 * HOW: He loses a 32nd of his speed with every frame, and the slope drives him less when he is slow. The animation is
 *      told to go on when he is slow enough, or after 240 frames.
 * Entry: the rider. Exit: nothing is done from the fifth frame in the air on.
 */
void SlideFallenRider(Rider *rider)
{
    if (rider->airFrames > 4) {
        return;
    }
    rider->velocity.x -= rider->velocity.x >> 5;
    rider->velocity.z -= rider->velocity.z >> 5;
    if (rider->speed < 384) {
        rider->push.pad = 3;
    }
    if ((saucer_script_choice == 0 && rider->speed < 256) || rider->stepAge > 240) {
        rider->push.pad = 0;
        saucer_script_choice = 1;
    }
}

/*
 * @routine snobo2 800A9BB4 WaitForRiderStart
 * WHAT IT DOES: The step of getting up: when the animation allows it, the button up lets the rider push off.
 * HOW: The script runs first. Its count says from when on he may push off; the button counts as long as it is held,
 *      and leads to step 2.
 * Entry: the rider, whether the step is new, the fast RAM. Exit: the rider's step may be another one.
 */
void WaitForRiderStart(Rider *rider, s32 isNew, MathWork *work)
{
    RunRiderScript();
    if (saucer_script_signal != 0 && saucer_buttons_held & 0x1000) {
        rider->step = 2;
    }
}

/*
 * @routine snobo2 800A9DE4 TurnRiderToCourse
 * WHAT IT DOES: Turns the rider to look where he goes, by no more than 16 a frame. A slow one is not turned.
 * HOW: Below a speed of 128 nothing is done. The angle of his movement gets half a turn added, because with an angle
 *      of 0 he looks towards smaller z, and the angle he looks in goes towards it the shorter way.
 * Entry: the rider. Exit: nothing.
 */
void TurnRiderToCourse(Rider *rider)
{
    if (rider->speed >= 128) {
        rider->angle.vy = TurnTowardAngle(ratan2(rider->velocity.x, rider->velocity.z) + 0x800, rider->angle.vy, 16);
    }
}

/*
 * @routine snobo2 800AA140 TurnTowardAngle
 * WHAT IT DOES: Turns an angle toward another one, the shorter way round.
 * HOW: The way up from the present angle to the other is worked out as 0 to 0xFFF. Below half a turn it is taken as
 *      it is, else as a way down, and either is cut to the most that is allowed. The new angle is between 0 and
 *      0xFFF.
 * Entry: the angle to reach, the present one, the most it may change. Exit: the new angle.
 */
s32 TurnTowardAngle(s32 to, s32 from, s32 most)
{
    s32 change;

    change = (to & 0xFFF) - (from & 0xFFF);
    if (change < 0) {
        change += 0x1000;
    }
    if (change < 0x800) {
        if (change > most) {
            change = most;
        }
    } else {
        change -= 0x1000;
        most = -most;
        if (change < most) {
            change = most;
        }
    }
    return from + change & 0xFFF;
}

/*
 * @routine snobo2 800AA188 BounceRider
 * WHAT IT DOES: Decides what a hit against the edge does to the rider.
 * HOW: A table holds nine answers for each of his steps, by three grades of speed and three of the angle: 255 is
 *      nothing, 254 is a scrape that costs a quarter of the speed, all others are the step he goes on with. For step 8
 *      the side of the course chooses between 8 and 9.
 * Entry: the rider, the angle between his way and the edge. Exit: his step or his speed is changed.
 */
void BounceRider(Rider *rider, s32 angle)
{
    u16 answer;
    s32 index;

    index = (u8)rider->step * 9;
    if (rider->speed > 0x200) {
        index++;
    }
    if (rider->speed > 0x500) {
        index++;
    }
    if (angle > 0x200) {
        index += 3;
    }
    if (angle > 0x400) {
        index += 3;
    }
    answer = bounce_answers[index];
    switch (answer) {
    case 255:
        break;
    case 254:
        PlaySnowboardSound(3, 309, 0);
        rider->velocity.x -= rider->velocity.x >> 2;
        rider->velocity.z -= rider->velocity.z >> 2;
        break;
    case 8:
        if (saucer_face_number % 12 > 6) {
            answer++;
        }
    default:
        PlaySnowboardSound(3, 239, 0);
        rider->step = answer;
        break;
    }
}
