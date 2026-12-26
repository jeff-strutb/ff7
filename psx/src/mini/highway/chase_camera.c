/* The camera of the motorcycle chase and the paths that it, or a rider, can follow. */
#include "ff7.h"
#include "highway.h"
#include "chase_more.h"

/*
 * @routine highway 800AB674 SetUpChaseCamera
 * WHAT IT DOES: sets up the camera for the start of the chase.
 * HOW: kind 1, which follows the player.
 * Entry: nothing. Exit: chase_camera_kind and the places the camera is worked out from.
 */
void SetUpChaseCamera(void)
{
    chase_camera_kind = CAMERA_FOLLOWS;
    chase_eye.vz = -2000;
    chase_eye.vx = 0;
    chase_eye.vy = 0;
    chase_look_at.vx = 0;
    chase_look_at.vy = 0;
    chase_look_at.vz = 0;
    fixed_camera_target.vx = 0;
    fixed_camera_target.vy = 0;
    fixed_camera_target.vz = 0;
    fixed_camera_eye.vx = 0;
    fixed_camera_eye.vy = 0;
    fixed_camera_eye.vz = -500;
    camera_lift = 0;
    waiting_camera_place = 0;
    waiting_camera_offset.vx = 0;
    waiting_camera_offset.vy = 0;
    waiting_camera_offset.vz = 0;
    chase_path_counts = path_file_counts;
    chase_path_starts = path_file_starts;
}

/*
 * @routine highway 800AB738 AimHighwayCamera
 * WHAT IT DOES: works out the camera for the frame, and how loud the riders are and from which side they are heard.
 * HOW: the player's engine is on sound channels 1, 2 and 4, the nearest enemy's on 3: up to 90 less loud by its distance
 *      from the camera, and to the side by its direction. The camera goes up when a rider comes near to it, or when the
 *      player is far ahead. Kind 1 follows the player, half as far to the side as he is; kind 4 does the same but moves
 *      along a path; kind 5 waits at a place of the road; kind 0 rides at a fixed distance. All look at the player. The
 *      walls on one side are drawn earlier when the camera stands behind them. The view's matrices are the turn to the
 *      target and then the roll of the road.
 * Entry: place = the chase's place on the road. Exit: the matrices of chase_camera, chase_camera_pos, camera_heading the direction
 *      of the view, nearest_enemy the nearest enemy, the volumes motorcycle_volume, nearest_enemy_volume and motorcycle_volume_copy.
 */
void AimHighwayCamera(s32 place)
{
    s32 unused1[10];
    VECTOR line;
    VECTOR direction;
    s32 unused2[4];
    SVECTOR turn;
    SVECTOR roadTurn;
    SVECTOR eyePlace;
    SVECTOR targetPlace;
    s32 unused3[4];
    VECTOR ways[RIDERS];
    VECTOR units[RIDERS];
    s32 distances[RIDERS];
    s32 volumes[RIDERS];
    RiderState *state;
    Object *object;
    s32 i;
    s32 side;
    s32 lift;

    i = 0;
    ways[i].vx = riders[i].parts[0]->matrix.t[0] - chase_eye.vx;
    ways[i].vy = riders[i].parts[0]->matrix.t[1] - chase_eye.vy;
    ways[i].vz = riders[i].parts[0]->matrix.t[2] - chase_eye.vz;
    distances[i] = SquareRoot0(ways[i].vx * ways[i].vx + ways[i].vy * ways[i].vy + ways[i].vz * ways[i].vz);
    volumes[i] = distances[i] >> 5;
    VectorNormal(&ways[i], &units[i]);
    side = camera_heading - (ratan2(units[i].vz, units[i].vx) - 0x400);
    if (side > 0x800) {
        side -= 0x1000;
    }
    if (side < -0x800) {
        side += 0x1000;
    }
    side >>= 2;
    side += 64;
    if (side > 127) {
        side = 127;
    }
    if (side < 0) {
        side = 0;
    }
    if (volumes[i] > 90) {
        volumes[i] = 90;
    }
    if (volumes[i] < 0) {
        volumes[i] = 0;
    }
    motorcycle_volume = 127 - volumes[i];
    motorcycle_volume_copy = 127 - volumes[i];
    SetHighwaySoundSide(side, 2);
    SetHighwaySoundSide(side, 4);
    SetHighwaySoundVolume(motorcycle_volume, 1);
    SetHighwaySoundVolume(motorcycle_volume, 4);
    nearest_rider_distance = distances[0];
    nearest_enemy_distance = 0x7FFFFFFF;
    nearest_enemy = 0;
    for (i = 1; i < RIDERS; i++) {
        object = riders[i].parts[0];
        ways[i].vx = object->matrix.t[0] - chase_eye.vx;
        ways[i].vy = object->matrix.t[1] - chase_eye.vy;
        ways[i].vz = object->matrix.t[2] - chase_eye.vz;
        state = &riders[i].state;
        distances[i] = SquareRoot0(ways[i].vx * ways[i].vx + ways[i].vy * ways[i].vy + ways[i].vz * ways[i].vz);
        volumes[i] = distances[i] >> 5;
        if (distances[i] < nearest_rider_distance && i >= 1 && state->mode != RIDER_ABSENT) {
            nearest_rider_distance = distances[i];
        }
        if (distances[i] < nearest_enemy_distance && i >= 2 && state->mode != RIDER_ABSENT) {
            nearest_enemy = i;
            nearest_enemy_distance = distances[i];
        }
    }
    if (nearest_enemy) {
        VectorNormal(&ways[nearest_enemy], &units[nearest_enemy]);
        side = camera_heading - (ratan2(units[nearest_enemy].vz, units[nearest_enemy].vx) - 0x400);
        if (side > 0x800) {
            side -= 0x1000;
        }
        if (side < -0x800) {
            side += 0x1000;
        }
        side >>= 2;
        side += 64;
        if (side > 127) {
            side = 127;
        }
        if (side < 0) {
            side = 0;
        }
        if (volumes[nearest_enemy] > 90) {
            volumes[nearest_enemy] = 90;
        }
        if (volumes[nearest_enemy] < 0) {
            volumes[nearest_enemy] = 0;
        }
        nearest_enemy_volume = 127 - volumes[nearest_enemy];
        SetHighwaySoundSide(side, 3);
        SetHighwaySoundVolume(nearest_enemy_volume, 3);
    } else {
        SetHighwaySoundVolume(0, 3);
    }
    state = &riders[0].state;
    camera_lift = 0;
    if (nearest_rider_distance < 800) {
        camera_lift = (800 - nearest_rider_distance) >> 2;
    }
    lift = (state->ahead - 0x55730) >> 11;
    if (lift < 0) {
        lift = 0;
    }
    if (camera_lift < lift) {
        camera_lift = lift;
    }
    switch (chase_camera_kind) {
    case CAMERA_FOLLOWS:
        eyePlace.vx = -(state->side >> 9) * 4 / 3;
        eyePlace.vy = 85;
        eyePlace.vz = state->ahead >> 9;
        targetPlace.vx = state->side >> 8;
        targetPlace.vy = 120;
        targetPlace.vz = state->ahead >> 8;
        FindRoadPlaceAndTurn(place + eyePlace.vz, eyePlace.vx, &chase_eye, &roadTurn);
        FindRoadPlace(place + targetPlace.vz, targetPlace.vx, &chase_look_at);
        left_wall_order = 150;
        right_wall_order = 150;
        rider_order_shift = 0;
        chase_eye.vy -= eyePlace.vy;
        chase_look_at.vy -= targetPlace.vy;
        chase_look_at.vy += lift * 2;
        break;
    case CAMERA_ON_PATH:
        HighwayPathPoint(camera_path_place, camera_path, &camera_path_point, 1);
        eyePlace.vx = -(state->side >> 9) * 4 / 3 + camera_path_point.vx;
        eyePlace.vy = 85;
        eyePlace.vz = (state->ahead >> 9) + camera_path_point.vz;
        targetPlace.vx = state->side >> 8;
        targetPlace.vy = 120;
        targetPlace.vz = state->ahead >> 8;
        FindRoadPlaceAndTurn(place + eyePlace.vz, eyePlace.vx, &chase_eye, &roadTurn);
        FindRoadPlace(place + targetPlace.vz, targetPlace.vx, &chase_look_at);
        left_wall_order = 200;
        right_wall_order = 200;
        chase_eye.vy -= eyePlace.vy;
        chase_eye.vy -= camera_path_point.vy;
        chase_look_at.vy -= targetPlace.vy;
        chase_look_at.vy += lift * 2;
        if (camera_path_point.vx > 350) {
            right_wall_order = 40;
        }
        if (camera_path_point.vx < -350) {
            left_wall_order = 40;
        }
        camera_path_place += camera_path_step;
        if (camera_path_place > camera_path_end) {
            chase_camera_kind = CAMERA_FOLLOWS;
        }
        if (chase_in_arcade == 1) {
            if (chase_eye.vy > -2900 && chase_message == 2) {
                rider_order_shift = 300;
            } else {
                rider_order_shift = 0;
            }
        }
        break;
    case CAMERA_WAITS:
        FindRoadPlaceAndTurn(waiting_camera_place, waiting_camera_offset.vx + fixed_camera_eye.vx, &chase_eye, &roadTurn);
        FindRoadPlace(place + (state->ahead >> 8), state->side >> 8, &chase_look_at);
        left_wall_order = 200;
        right_wall_order = 200;
        chase_eye.vy -= waiting_camera_offset.vy;
        camera_path_point.vx = fixed_camera_eye.vx;
        camera_path_point.vy = fixed_camera_eye.vy;
        camera_path_point.vz = fixed_camera_eye.vz;
        if (camera_path_point.vx > 350) {
            right_wall_order = 40;
        }
        if (camera_path_point.vx < -350) {
            left_wall_order = 40;
        }
        break;
    case CAMERA_FIXED:
        FindRoadPlaceAndTurn(place + fixed_camera_eye.vz, fixed_camera_eye.vx, &chase_eye, &roadTurn);
        FindRoadPlace(place + fixed_camera_target.vz + (state->ahead >> 8), fixed_camera_target.vx, &chase_look_at);
        left_wall_order = 200;
        right_wall_order = 200;
        chase_look_at.vy += fixed_camera_target.vy;
        chase_eye.vy += fixed_camera_eye.vy;
        camera_path_point.vx = fixed_camera_eye.vx;
        camera_path_point.vy = fixed_camera_eye.vy;
        camera_path_point.vz = fixed_camera_eye.vz;
        if (camera_path_point.vx > 350) {
            right_wall_order = 40;
        }
        if (camera_path_point.vx < -350) {
            left_wall_order = 40;
        }
        break;
    }
    line.vx = chase_look_at.vx - chase_eye.vx;
    line.vy = chase_look_at.vy - (chase_eye.vy - camera_lift);
    line.vz = chase_look_at.vz - chase_eye.vz;
    chase_camera_pos.vx = chase_look_at.vx;
    chase_camera_pos.vy = chase_look_at.vy - (camera_lift >> 1);
    chase_camera_pos.vz = chase_look_at.vz;
    if (SquareRoot0(line.vx * line.vx + line.vy * line.vy + line.vz * line.vz) > 0x1000) {
        VectorNormal(&line, &direction);
        turn.vx = ratan2(direction.vy, SquareRoot0(direction.vx * direction.vx + direction.vz * direction.vz));
        turn.vy = ratan2(direction.vz, direction.vx) - 0x400;
        turn.vz = 0;
    } else {
        turn.vx = ratan2(line.vy, SquareRoot0(line.vx * line.vx + line.vz * line.vz));
        turn.vy = ratan2(line.vz, line.vx) - 0x400;
        turn.vz = 0;
    }
    chase_camera->offsetMatrix.t[0] = line.vx;
    chase_camera->offsetMatrix.t[1] = line.vy;
    chase_camera->offsetMatrix.t[2] = line.vz;
    chase_camera->rollAngles[2] = -roadTurn.vz;
    chase_camera_way = chase_camera->rollAngles[2] != 0;
    RotMatrix((SVECTOR *)chase_camera->rollAngles, &chase_camera->rollMatrix);
    RotMatrix(&turn, &chase_camera->turnMatrix);
    CompMatrix(&chase_camera->turnMatrix, &chase_camera->offsetMatrix, &chase_camera->matrix);
    CompMatrix(&chase_camera->turnMatrix, &chase_camera->offsetMatrix, &chase_camera->farMatrix);
    CompMatrix(&chase_camera->rollMatrix, &chase_camera->matrix, &chase_camera->matrix);
    camera_heading = turn.vy;
}

/*
 * @routine highway 800AC2FC DoNothingInChase
 * WHAT IT DOES: nothing. Nothing is known to call it.
 * HOW: it is empty.
 * Entry: nothing. Exit: nothing.
 */
void DoNothingInChase(void)
{
}

/*
 * @routine highway 800AC304 StartHighwayCameraPath
 * WHAT IT DOES: sends the camera along a path of the path file.
 * HOW: the path begins at 0 and ends with its last point.
 * Entry: path = the path's number, kind = the camera's kind, always 4, speed = the way in a frame, 0x10000 a point.
 * Exit: the camera's kind and path.
 */
void StartHighwayCameraPath(path, kind, speed)
u8 path;
s32 kind;
s32 speed;
{
    chase_camera_kind = kind;
    FindHighwayPath(path);
    camera_path_place = 0;
    camera_path_step = speed;
    camera_path = found_path;
    camera_path_end = ((found_path_points - 1) << 16) - 1;
}

/*
 * @routine highway 800AC374 FindHighwayPath
 * WHAT IT DOES: finds a path in the path file.
 * HOW: one table gives how many points each has, one where it begins.
 * Entry: path = its number. Exit: found_path_points the number of points, found_path the first of them.
 */
void FindHighwayPath(u8 path)
{
    s32 *lengths;
    s32 *starts;
    s32 start;

    lengths = path_file_counts;
    starts = path_file_starts;
    found_path_points = lengths[path];
    start = starts[path];
    found_path = start + path_file_points;
}

/*
 * @routine highway 800AC3C4 HighwayPathPoint
 * WHAT IT DOES: works out where on a path something stands.
 * HOW: the upper half of the place is the point of the path, the lower half the way to the next one. The sides are the
 *      other way round in the file.
 * Entry: place, path, smooth = 1: height and way ahead keep their signs, else they change too; all callers give 1.
 * Exit: out = side, height and way ahead.
 */
void HighwayPathPoint(s32 place, s32 path, VECTOR *out, u8 smooth)
{
    SVECTOR first;
    SVECTOR second;
    VECTOR step;
    s32 part;
    s32 point;

    point = (u32)place >> 16;
    part = place & 0xFFFF;
    first.vx = ((SVECTOR *)path)[point].vx;
    first.vy = ((SVECTOR *)path)[point].vy;
    first.vz = ((SVECTOR *)path)[point].vz;
    second.vx = ((SVECTOR *)path)[point + 1].vx;
    second.vy = ((SVECTOR *)path)[point + 1].vy;
    second.vz = ((SVECTOR *)path)[point + 1].vz;
    step.vx = second.vx - first.vx;
    step.vy = second.vy - first.vy;
    step.vz = second.vz - first.vz;
    step.vx *= part;
    step.vy *= part;
    step.vz *= part;
    step.vx >>= 16;
    step.vy >>= 16;
    step.vz >>= 16;
    if (smooth == 0) {
        out->vx = -((SVECTOR *)path)[point].vx - step.vx;
        out->vy = -((SVECTOR *)path)[point].vy - step.vy;
        out->vz = -((SVECTOR *)path)[point].vz - step.vz;
    } else {
        out->vx = -((SVECTOR *)path)[point].vx - step.vx;
        out->vy = ((SVECTOR *)path)[point].vy + step.vy;
        out->vz = ((SVECTOR *)path)[point].vz + step.vz;
    }
}
