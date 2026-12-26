/* Steps over the map: the walk of the cursor, steps and angles of units; and the choice of what the battle's state
 * runs. */
#include "condor.h"
#include "condor_inline.h"

/*
 * @routine condor 800A71D8 StepFortCursorGlide
 * WHAT IT DOES: Lets the cursor walk one step on its way to a place.
 * HOW: Adds the step in both directions to rests in 256ths. When one is over a pixel, the arrow button for that way is
 *      made up, and the distance left goes down by one. The made-up buttons then move the cursor.
 * Entry: nothing. Exit: fort_state is 0 when no distance is left.
 */
void StepFortCursorGlide(void)
{
    fort_buttons_made_up = 0;
    fort_walk_rest_x += fort_walk_step_x;
    fort_walk_rest_y += fort_walk_step_y;
    if (!fort_walk_step_x) {
        fort_walk_left_x = 0;
    } else if (fort_walk_rest_x & 0xFF00) {
        if (fort_walk_goes_left) {
            fort_buttons_made_up |= 0x8000;
        } else {
            fort_buttons_made_up |= 0x2000;
        }
        if (fort_walk_left_x) {
            fort_walk_left_x--;
        } else {
            fort_walk_step_x = fort_walk_rest_x = 0;
        }
    }
    if (!fort_walk_step_y) {
        fort_walk_left_y = 0;
    } else if (fort_walk_rest_y & 0xFF00) {
        if (fort_walk_goes_up) {
            fort_buttons_made_up |= 0x1000;
        } else {
            fort_buttons_made_up |= 0x4000;
        }
        if (fort_walk_left_y) {
            fort_walk_left_y--;
        } else {
            fort_walk_step_y = fort_walk_rest_y = 0;
        }
    }
    fort_walk_rest_x &= 255;
    fort_walk_rest_y &= 255;
    MoveFortCursor(fort_buttons_made_up);
    if (!((fort_walk_left_x | fort_walk_left_y) & 0xFFFF)) {
        fort_state = FORT_RUNS;
    }
}

/*
 * @routine condor 800A73AC SetFortStep
 * WHAT IT DOES: Works out the step per frame that leads from one place to another.
 * HOW: The longer way gets a step of one pixel, 256, and the shorter one its part of that, but at least 1. The original
 *      has this both as a routine and copied into the last routine of this file.
 * Entry: the two places. Exit: fort_step_x and fort_step_y are the step, fort_walk_left_x and fort_walk_left_y the distances,
 *      fort_walk_goes_left and fort_walk_goes_up tell which way goes back.
 */
__inline__ void SetFortStep(s32 fromX, s32 fromY, s32 toX, s32 toY)
{
    s32 part;

    fort_walk_rest_x = fort_walk_rest_y = 0;
    fort_walk_goes_left = fort_walk_goes_up = 0;
    fort_walk_left_x = toX - fromX;
    if (fort_walk_left_x < 0) {
        fort_walk_goes_left = 1;
        fort_walk_left_x = -fort_walk_left_x;
    }
    fort_walk_left_y = toY - fromY;
    if (fort_walk_left_y < 0) {
        fort_walk_goes_up = 1;
        fort_walk_left_y = -fort_walk_left_y;
    }
    if (fort_walk_left_x >= fort_walk_left_y) {
        fort_step_x = 256;
        part = fort_walk_left_y * 256;
        if (!part) {
            fort_step_y = 1;
        } else {
            fort_step_y = part / fort_walk_left_x;
        }
        if (!fort_step_y) {
            fort_step_y = 1;
        }
    } else {
        fort_step_y = 256;
        part = fort_walk_left_x * 256;
        if (!part) {
            fort_step_x = 1;
        } else {
            fort_step_x = part / fort_walk_left_y;
        }
        if (!fort_step_x) {
            fort_step_x = 1;
        }
    }
    if (fort_walk_goes_left) {
        fort_step_x = -fort_step_x;
    }
    if (fort_walk_goes_up) {
        fort_step_y = -fort_step_y;
    }
}

/*
 * @routine condor 800A7584 GetFortStepAngle
 * WHAT IT DOES: Gives the angle of a step.
 * HOW: One of the two parts of a step is always 256. In each quarter of the circle the other part gives the angle
 *      without a table: two parts of the angle for each.
 * Entry: the step. Exit: the angle, 4096 to the circle, 0 or 4096 going down the map.
 */
s16 GetFortStepAngle(FortStep *step)
{
    s16 angle;
    s16 y;
    s16 x;
    s16 signs;

    signs = 0;
    angle = 0;
    x = step->x;
    if (x < 0) {
        x = -x;
        angle++;
    }
    y = step->y;
    if (y < 0) {
        y = -y;
        signs = 2;
    }
    switch ((s16)(angle | signs)) {
    case 0:
        if (x == 256) {
            angle = (y << 1) + 3072;
        } else {
            angle = 4096 - (x << 1);
        }
        break;
    case 1:
        if (y == 256) {
            angle = x << 1;
        } else {
            angle = 1024 - (y << 1);
        }
        break;
    case 2:
        if (y == 256) {
            angle = (x << 1) + 2048;
        } else {
            angle = 3072 - (y << 1);
        }
        break;
    case 3:
        if (x == 256) {
            angle = (y << 1) + 1024;
        } else {
            angle = 2048 - (x << 1);
        }
        break;
    default:
        angle = 0;
        break;
    }
    return angle;
}

/*
 * @routine condor 800A76BC SetFortStepFromAngle
 * WHAT IT DOES: Works out the step per frame that goes in an angle.
 * HOW: The other way round: in each eighth of the circle one part of the step is 256 and the other half the rest of the
 *      angle.
 * Entry: the angle, 4096 to the circle. Exit: fort_step_x and fort_step_y are the step.
 */
void SetFortStepFromAngle(s16 angle)
{
    s16 part;

    part = (angle & 0x1FF) >> 1;
    switch (angle & 0xE00) {
    case 0x000:
        fort_step_x = -part;
        fort_step_y = 256;
        break;
    case 0x200:
        fort_step_x = -256;
        fort_step_y = 255 - part;
        break;
    case 0x400:
        fort_step_x = -256;
        fort_step_y = -part;
        break;
    case 0x600:
        fort_step_x = -(255 - part);
        fort_step_y = -256;
        break;
    case 0x800:
        fort_step_x = part;
        fort_step_y = -256;
        break;
    case 0xA00:
        fort_step_x = 256;
        fort_step_y = -(255 - part);
        break;
    case 0xC00:
        fort_step_x = 256;
        fort_step_y = part;
        break;
    case 0xE00:
        fort_step_x = 255 - part;
        fort_step_y = 256;
        break;
    }
}

/* The first blow of a fight that is shown to the player. When it is done the other unit strikes back. */
extern __inline__ void RunFirstFortBlow(void)
{
    s32 attacker;
    s32 target;
    s16 result;

    fort_notice = 0;
    attacker = fort_fight_unit;
    target = fort_units[fort_fight_unit].opponent;
    if (CanFortUnitFight(&fort_units[attacker])) {
        result = RunFortHit(attacker, target);
    } else {
        result = 1;
    }
    if (result == 2) {
        EndFortFight(attacker, target);
    }
    if (result == 1) {
        fort_state = FORT_SECOND_BLOW;
        fort_units[fort_units[fort_fight_unit].opponent].hitStep = 1;
    }
}

extern __inline__ void RunSecondFortBlow(void)
{
    s32 attacker;
    s32 target;
    s16 result;

    target = fort_fight_unit;
    attacker = fort_units[fort_fight_unit].opponent;
    if (CanFortUnitFight(&fort_units[fort_fight_unit])) {
        result = RunFortHit(attacker, target);
        if (result == 2) {
            EndFortFight(attacker, target);
        }
        if (result == 1) {
            EndFortFight(attacker, target);
        }
    } else {
        EndFortFight(attacker, target);
    }
}

/* The message that the battle is lost comes down and stays for 600 frames or until a button. */
extern __inline__ void RunFortDefeat(void)
{
    s16 done;

    done = 0;
    fort_state_time++;
    if (fort_state_time > 600) {
        done++;
    }
    fort_message_y++;
    if (fort_message_y >= 64) {
        fort_message_y = 64;
        if (fort_buttons_pressed & 0x60) {
            done++;
        }
    }
    if (done) {
        fort_way_out = 4;
    }
}

extern __inline__ void RunFortVictory(void)
{
    if (fort_state_time < 360) {
        fort_state_time++;
        fort_message_y++;
        if (fort_message_y >= 64) {
            fort_message_y = 64;
        }
    } else {
        fort_way_out = 5;
    }
}

extern __inline__ void WalkFortCursor(void)
{
    s32 i;

    SpeedUpFortCursor();
    for (i = 0; i < fort_cursor_steps; i++) {
        StepFortCursorGlide();
    }
}

/* The message of a notice comes down to its place. */
extern __inline__ void LowerFortNotice(void)
{
    fort_message_y += 4;
    if (fort_message_y >= fort_message_rest_y) {
        fort_message_y = fort_message_rest_y;
        fort_state = FORT_RUNS;
    }
}

/*
 * @routine condor 800A77EC RunFortState
 * WHAT IT DOES: Runs the state the battle is in, while the units wait.
 * HOW: One case for each state; the short ones are done here. State 0 is the battle itself and does nothing here, nor
 *      does the open list of units.
 * Entry: nothing. Exit: fort_state is 0 when the state is over; fort_way_out is 4 or 5 when the battle is lost or won.
 */
void RunFortState(void)
{
    switch (fort_state) {
    case FORT_WALKS_TO_NOTICE:
        GlideFortCursorToNotice();
        break;
    case FORT_WALKS_TO_UNIT:
        GlideFortCursorHome();
        break;
    case FORT_OPENS:
        RunFortOpening();
        break;
    case FORT_FIRST_BLOW:
        RunFirstFortBlow();
        break;
    case FORT_SECOND_BLOW:
        RunSecondFortBlow();
        break;
    case FORT_HIRES:
        RunHireWheel();
        break;
    case FORT_AIMS_NEW_UNIT:
        AimNewFortUnit();
        break;
    case FORT_LOOKS_ROUND:
        RunFortPause();
        break;
    case FORT_ASKS:
        RunFortStartQuestion();
        break;
    case FORT_ENDS_IN_DEFEAT:
        RunFortDefeat();
        break;
    case FORT_ENDS_IN_VICTORY:
        RunFortVictory();
        break;
    case FORT_WALKS:
        WalkFortCursor();
        break;
    case FORT_SHOWS_HELP:
        RunFortHelp();
        break;
    case FORT_SHOWS_LIST:
        break;
    case FORT_AIMS_UNIT:
        AimFortUnit();
        break;
    case FORT_SHOWS_NOTICE:
        LowerFortNotice();
        break;
    case FORT_CANCELS:
        fort_state = FORT_RUNS;
        break;
    }
}

/*
 * @routine condor 800A7BF4 GetFortDirection
 * WHAT IT DOES: Gives the angle from one place on the map to another.
 * HOW: Works out the step between them, with 16384 added to all four values, and takes its angle.
 * Entry: the two places. Exit: the angle; fort_step_x and fort_step_y are the step.
 */
s16 GetFortDirection(FortCursor *from, FortCursor *to)
{
    FortStep step;

    SetFortStep(from->x + 0x4000, from->y + 0x4000, to->x + 0x4000, to->y + 0x4000);
    step.x = fort_step_x;
    step.y = fort_step_y;
    step.z = 0;
    return GetFortStepAngle(&step);
}
