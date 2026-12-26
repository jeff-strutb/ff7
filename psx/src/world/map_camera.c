/* The camera of the world map: its slope and distance, the take off and landing of the airship, and the matrix of a model. */
#include "world_map.h"
#include "gte.h"
#include "world_gte.h"

/* A loaded model with the place it is drawn at. Only what is used here. */
typedef struct {
    s32 unk00, unk04;
    s32 x, y, z;                /* 08 */
} WorldModelSlot;

extern s32 world_lift_angle;
extern s32 previous_world_music;

s32 GetPlayerGroundHeight(void);
void HoldPlayerEntityHeight(s32);
void PlayWorldMusic(s32);

/*
 * @routine world 800A31E8 ShowsWorldPositionText
 * WHAT IT DOES: Tells whether the usual work of the map is on. A frame of the ground then calls an empty routine.
 * HOW: Tests the switch world_position_text_is_on, which only the loading of a map writes, with 0.
 * Entry: nothing. Exit: 1 while it is 0.
 */
s32 ShowsWorldPositionText(void)
{
    return !world_position_text_is_on;
}

/*
 * @routine world 800A31F8 SetWorldFlightCamera
 * WHAT IT DOES: Sets the picture for how far the airship is on its way up.
 * HOW: With the height, from 0 to 256, the middle of the picture goes to line 90, the screen comes nearer, the
 *      camera comes nearer, and the ground begins to curve sooner.
 * Entry: nothing. Exit: the four globals are set.
 */
void SetWorldFlightCamera(void)
{
    world_middle_y = world_view_mode_before == 0 ? 120 - (world_lift_done * 30 >> 8) : 160 - (world_lift_done * 70 >> 8);
    world_screen_distance = 400 - (world_lift_done * 200 >> 8);
    world_view_distance = 10000 - (world_lift_done * 6000 >> 8);
    world_curve_start = 5000 - (world_lift_done * 2500 >> 8);
}

/*
 * @routine world 800A32F4 GetWorldCurveStart
 * WHAT IT DOES: Gives the distance from which the ground curves down.
 * HOW: Reads the global.
 * Entry: nothing. Exit: the distance.
 */
s32 GetWorldCurveStart(void)
{
    return world_curve_start;
}

/*
 * @routine world 800A3304 UpdateWorldLift
 * WHAT IT DOES: Moves the camera for one frame, with the airship when it takes off or lands, and gives its slope.
 * HOW: In the air the way up grows faster and faster to its middle and then slower and slower. The height goes
 *      between the ground and the height of flight, or the one before, and in the views with north up the view
 *      turns along. At the end of a landing the view before comes back. Slope and distance go to the ones of the way
 *      of looking, or to the fixed ones, by a part of the way each frame.
 * Entry: nothing. Exit: the slope, mixed with the one in flight.
 */
s16 UpdateWorldLift(void)
{
    VECTOR place;
    VECTOR before;
    s32 floor;
    s32 mode;
    s32 pitch;
    s32 distance;

    if (world_lift_direction != 0) {
        if (world_lift_step == 0) {
            if (world_lift_direction > 0) {
                SetWorldViewMode(VIEW_FLYING);
                world_highest_place = GetPlayerEntityModel() == 3 ? 4000 : 2000;
            }
            world_lift_angle = world_view_angle_target;
            if (world_lift_angle >= 0x800) {
                world_lift_angle -= 0x1000;
            }
        }
        world_lift_step += worldFrameStep * (world_lift_done < 128 ? 1 : -1);
        if (world_lift_step != 0) {
            world_lift_done += world_lift_step;
            if (world_lift_done < 0) {
                world_lift_done = 0;
            } else if (world_lift_done > 256) {
                world_lift_done = 256;
            }
            SetWorldFlightCamera();
            GetPlayerEntityPosition(&place);
            GetPlayerEntityLastPosition(&before);
            floor = GetPlayerGroundHeight();
            HoldPlayerEntityHeight(floor + (((world_lift_direction > 0 ? world_highest_place : before.vy) - floor) * world_lift_done >> 8));
            if (world_view_mode_before == 0 || world_view_mode_before == 1) {
                world_view_angle_target = world_lift_done * world_lift_angle >> 8;
            }
        } else {
            if (world_lift_direction < 0) {
                SetWorldViewMode(world_view_mode_before);
                SetWorldPlayerControl(0, 2);
            }
            world_lift_direction = 0;
        }
    }
    mode = world_lift_direction < 0 && world_view_mode_before == 0 ? 0 : world_view_mode;
    pitch = world_fixed_slope ? world_fixed_slope : view_mode_slopes[mode] + world_view_lift;
    world_view_slope = worldFrameStep == 1 ? world_view_slope * 7 + pitch >> 3 : world_view_slope * 3 + pitch >> 2;
    distance = world_fixed_distance ? world_fixed_distance : view_mode_distances[mode];
    world_view_distance = worldFrameStep == 1 ? world_view_distance * 7 + distance >> 3 : world_view_distance * 3 + distance >> 2;
    return world_lift_done * ((worldViewHeight >> 5) + 0x6D6) + (256 - world_lift_done) * world_view_slope >> 8;
}

/*
 * @routine world 800A368C SetWorldLiftDirection
 * WHAT IT DOES: Lets the airship take off or land.
 * HOW: Keeps the direction. The camera's routine does the rest.
 * Entry: 1 for up, -1 for down. Exit: nothing.
 */
void SetWorldLiftDirection(s32 direction)
{
    world_lift_direction = direction;
}

/*
 * @routine world 800A369C GetWorldLiftDirection
 * WHAT IT DOES: Tells whether the airship takes off or lands.
 * HOW: Reads the direction, which is 0 again at the end of the way.
 * Entry: nothing. Exit: 1, -1 or 0.
 */
s32 GetWorldLiftDirection(void)
{
    return world_lift_direction;
}

/*
 * @routine world 800A36AC PlaceWorldModelInView
 * WHAT IT DOES: Makes the matrix a model on the world map is drawn with.
 * HOW: Turns about x, z and y, then with the view. The model stands at a quarter of the view's distance. For
 *      the 30 frames after a battle that was not allowed the player's model stands at an eighth, so it looks
 *      twice as large, and at their end a sound comes. The model's own shift is added to the place and
 *      cleared.
 * Entry: the model, its angles, the matrix to fill, and whether it is the player's. Exit: the matrix is loaded.
 */
void PlaceWorldModelInView(WorldModelSlot *model, SVECTOR *angles, MATRIX *matrix, s32 is_player)
{
    MATRIX turned;
    VECTOR place;
    SVECTOR shift;

    turned.m[0][0] = turned.m[1][1] = turned.m[2][2] = 0x1000;
    turned.m[0][1] = turned.m[0][2] = turned.m[1][0] = turned.m[1][2] = turned.m[2][0] = turned.m[2][1] = 0;
    RotMatrixX(angles->vx, &turned);
    RotMatrixZ(angles->vz, &turned);
    RotMatrixY(angles->vy, &turned);
    MulMatrix0(&world_view_matrix, &turned, matrix);
    SetRotMatrix(&world_view_matrix);
    if (world_small_frames > 0 && is_player) {
        place.vx = world_view_shift.t[0] / 8;
        place.vy = world_view_shift.t[1] / 8;
        place.vz = world_view_shift.t[2] / 8;
        world_small_frames--;
        if (world_small_frames == 0) {
            PlayWorldMusic(previous_world_music);
        }
    } else {
        place.vx = world_view_shift.t[0] / 4;
        place.vy = world_view_shift.t[1] / 4;
        place.vz = world_view_shift.t[2] / 4;
    }
    TransMatrix(matrix, &place);
    SetTransMatrix(matrix);
    shift.vx = model->x;
    shift.vy = model->y;
    shift.vz = model->z;
    gte_LoadV0(&shift);
    gte_rt();
    gte_StoreVector(&place);
    model->x = model->y = model->z = 0;
    TransMatrix(matrix, &place);
}
