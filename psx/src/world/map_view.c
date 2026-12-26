/* The view of the world map: which way it looks, how far away it is, and its matrices. */
#include "world_map.h"

/* Angles by the slope of the view, for a quotient times 256 from 0 to 511. */
extern s16 world_angle_table[];

s16 UpdateWorldLift(void);

/*
 * @routine world 800A1D04 GetWorldViewMode
 * WHAT IT DOES: Gives the way the map is looked at.
 * HOW: Reads the global.
 * Entry: nothing. Exit: 0 to 3; 3 is the view of a flying craft.
 */
s32 GetWorldViewMode(void)
{
    return world_view_mode;
}

/*
 * @routine world 800A1D14 GetWorldViewAngle
 * WHAT IT DOES: Gives the angle the view is turned to.
 * HOW: Takes the shown angle, not the one it turns to.
 * Entry: nothing. Exit: the angle, 0 to 0xFFF.
 */
s32 GetWorldViewAngle(void)
{
    return world_view_angle & 0xFFF;
}

/*
 * @routine world 800A1D24 SetWorldViewAngleTarget
 * WHAT IT DOES: Sets the angle the view turns to.
 * HOW: Keeps the lower 12 bits. The frame brings the shown angle there step by step.
 * Entry: the angle. Exit: nothing.
 */
void SetWorldViewAngleTarget(s32 angle)
{
    world_view_angle_target = angle & 0xFFF;
}

/*
 * @routine world 800A1D38 SetWorldViewAngle
 * WHAT IT DOES: Turns the view at once.
 * HOW: Sets the shown angle and the one it turns to.
 * Entry: the angle. Exit: nothing.
 */
void SetWorldViewAngle(s32 angle)
{
    world_view_angle = world_view_angle_target = angle & 0xFFF;
}

/*
 * @routine world 800A1D54 SetWorldCameraMode
 * WHAT IT DOES: Says who leads the camera: 0 the game, 1 the scripts, 2 nobody, so that the middle of the view stays.
 * HOW: When the scripts take it, distance and slope begin with those of the present way of looking.
 * Entry: who. Exit: nothing.
 */
void SetWorldCameraMode(s32 mode)
{
    world_camera_mode = mode;
    if (mode == 1) {
        world_fixed_distance = view_mode_distances[world_view_mode];
        world_fixed_slope = view_mode_slopes[world_view_mode];
    }
}

/*
 * @routine world 800A1DB0 GetWorldCameraMode
 * WHAT IT DOES: Gives who leads the camera.
 * HOW: Reads what SetWorldCameraMode kept.
 * Entry: nothing. Exit: 0 the game, 1 the scripts, 2 nobody.
 */
s32 GetWorldCameraMode(void)
{
    return world_camera_mode;
}

/*
 * @routine world 800A1DC0 GetWorldViewRoll
 * WHAT IT DOES: Gives the roll of the view.
 * HOW: Reads the global.
 * Entry: nothing. Exit: the angle.
 */
s32 GetWorldViewRoll(void)
{
    return world_lean;
}

/*
 * @routine world 800A1DD0 SetWorldViewRoll
 * WHAT IT DOES: Sets the roll of the view.
 * HOW: Writes the global.
 * Entry: the angle. Exit: nothing.
 */
void SetWorldViewRoll(s32 angle)
{
    world_lean = angle;
}

/*
 * @routine world 800A1DE0 GetWorldMapKind
 * WHAT IT DOES: Gives which map is in use.
 * HOW: Reads the global.
 * Entry: nothing. Exit: 0 the overworld, 2 under water, 3 the snowfield.
 */
s32 GetWorldMapKind(void)
{
    return world_map_kind;
}

/*
 * @routine world 800A1DF0 MakeWorldViewMatrix
 * WHAT IT DOES: Works the matrices of the view out for this frame.
 * HOW: A point at the view's distance is turned by the slope to find how high the camera stands. Less the
 *      height of the ground looked at, and divided by its distance, this gives the angle to look down at from
 *      a table. The turn is put on that, and the roll on both.
 * Entry: the angle the view is turned to. Exit: the turning, the matrix that moves, and the slope are set.
 */
void MakeWorldViewMatrix(s16 turn)
{
    SVECTOR angles;
    VECTOR place;
    VECTOR camera;
    MATRIX view;
    MATRIX roll;
    s32 slope;

    angles.vx = UpdateWorldLift();
    angles.vy = angles.vz = 0;
    RotMatrix(&angles, &view);
    place.vx = place.vy = place.vz = 0;
    TransMatrix(&view, &place);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    angles.vx = angles.vy = 0;
    angles.vz = world_view_distance;
    RotTrans(&angles, &camera, &slope);
    place.vx = 0;
    place.vy = 0;
    slope = camera.vy * 16 - worldViewHeight;
    place.vz = world_view_distance;
    TransMatrix(&world_view_shift, &place);
    slope = slope * 256 / (camera.vz * 16);
    if (slope < 0) {
        slope = 0;
    } else if (slope >= 512) {
        slope = 511;
    }
    world_view_look_down = angles.vx = world_angle_table[slope] + 0x800;
    angles.vy = turn;
    angles.vz = 0;
    RotMatrix(&angles, &view);
    angles.vx = angles.vy = 0;
    angles.vz = world_lean;
    RotMatrix(&angles, &roll);
    MulMatrix0(&roll, &view, &world_view_matrix);
}

/*
 * @routine world 800A1FAC SetWorldPointMatrix
 * WHAT IT DOES: Loads the view's matrix, moved to a place, for what is drawn there.
 * HOW: The height the view follows is taken off. The place is brought to the view, and the result is the new
 *      translation.
 * Entry: the place, counted from the middle of the view. Its height is not used. Exit: the geometry processor is set.
 */
void SetWorldPointMatrix(SVECTOR *place)
{
    MATRIX moved;
    SVECTOR point;
    VECTOR seen;
    s32 flag;

    point = *place;
    point.vy = -worldViewHeight;
    SetRotMatrix(&world_view_matrix);
    SetTransMatrix(&world_view_shift);
    RotTrans(&point, &seen, &flag);
    TransMatrix(&moved, &seen);
    SetTransMatrix(&moved);
}

/*
 * @routine world 800A2078 GetWorldViewPitch
 * WHAT IT DOES: Gives the angle the view looks down at.
 * HOW: Reads what MakeWorldViewMatrix worked out.
 * Entry: nothing. Exit: the angle; 0x800 is level.
 */
s16 GetWorldViewPitch(void)
{
    return world_view_look_down;
}

/*
 * @routine world 800A2088 SetWorldViewMode
 * WHAT IT DOES: Chooses the way the map is looked at.
 * HOW: Keeps the way before. With 0 and 1 north is always up, so the view turns back, but not on the
 *      snowfield. The middle of the picture goes to line 120 for 0 and to 160 for the others.
 * Entry: 0 to 3. Exit: nothing.
 */
void SetWorldViewMode(s32 mode)
{
    world_view_mode_before = world_view_mode;
    world_view_mode = mode;
    if ((world_view_mode == 0 || world_view_mode == 1) && world_map_kind != MAP_SNOWFIELD) {
        world_view_angle_target = 0;
    }
    world_middle_y_target = world_view_mode == 0 ? 120 : 160;
    world_view_roll = world_view_mode != VIEW_FLYING ? 120 : 0;
}

/*
 * @routine world 800A2108 SetWorldPlayerControl
 * WHAT IT DOES: Gives or takes the player's control on behalf of one who asks for it.
 * HOW: Only the one who took it can give it back, but what 6 took anybody can give. Then the view goes to the player,
 *      softly except when 3 gives it.
 * Entry: 1 to give, 0 to take; and who asks. Exit: nothing.
 */
void SetWorldPlayerControl(s32 on, s32 who)
{
    VECTOR place;

    if (on) {
        if (who == world_control_owner || world_control_owner == 6) {
            world_player_can_move = 1;
            GetPlayerEntityPosition(&place);
            MoveWorldViewCentre(&place, who != 3 || world_control_owner == 6);
        }
    } else {
        world_player_can_move = 0;
        world_control_owner = who;
    }
}

/*
 * @routine world 800A21A4 HasWorldPlayerControl
 * WHAT IT DOES: Tells whether the player may move.
 * HOW: Reads the global.
 * Entry: nothing. Exit: 1 or 0.
 */
s32 HasWorldPlayerControl(void)
{
    return world_player_can_move;
}
