/* The camera of the chocobo race: the nameless racer it rides on, the cameras of the course, and the angles of directions. */
/* @build new late li unroll addr */
#include "ff7.h"
#define course_record D_800B74F8_word
#include "chocobo.h"
#undef course_record
#include "race_screens.h"

/* The racer the camera rides on, and the one it follows. */
#define CAMERA racers[CAMERA_RACER]
#define FOLLOWED racers[followed_racer]

/* The size and the steps of the course as one record. Most of the code uses the words by their own names. */
typedef struct {
    s32 unk00;
    s32 steps;
    CourseSegment *segments;
} CourseRecord;

extern CourseRecord course_record;

/* The segments of the record, by their address. */
#define COURSE_SEGMENTS (*(CourseSegment **)((s32)&course_record + 8))

/* Bits that stay of a fraction of the way: the sign and what is less than one unit. */
#define FRACTION_BITS 0x80000FFF

/* Steps of the course that are drawn behind and before what the camera looks at. */
#define VIEW_BEHIND 60
#define VIEW_LENGTH 120

/*
 * @routine chocobo 800A6E50 MoveCameraRacer
 * WHAT IT DOES: moves the camera's racer on by one frame.
 * HOW: the same steps as for a real racer, but it keeps to the middle lane. Where it comes to a new step of the course it
 *      starts the standing model and the sound that belong there. It takes the speed of the racer it follows, faster the
 *      farther it is behind, and stands when it is ahead. It keeps the height of the ground under both of them.
 * Entry: not 0 when it is to follow the racer; else it keeps its speed. Exit: nothing.
 */
void MoveCameraRacer(s32 follows)
{
    VECTOR edge;
    VECTOR way;
    VECTOR up;
    VECTOR ahead;
    VECTOR target;
    Racer *racer;
    SVECTOR *left;
    SVECTOR *right;
    CourseSegment *course;
    s32 rest;
    s32 i;
    s32 n;
    s32 last;
    s32 step;
    s32 cue;
    s32 value;
    s32 height;

    racer = &CAMERA;
    left = &course_segments[racer->next].left;
    right = &course_segments[racer->next].right;
    edge.vx = right->vx - left->vx;
    edge.vy = 0;
    edge.vz = right->vz - left->vz;
    way.vx = racer->place.vx - left->vx;
    way.vy = 0;
    way.vz = racer->place.vz - left->vz;
    OuterProduct12(&edge, &way, &edge);
    if (edge.vy >= 0) {
        racer->framesOffTrack = 0;
        last = racer->segment + 60;
        for (i = racer->segment; i < last; i++) {
            n = (i + course_length) % course_length;
            left = &course_segments[n].left;
            right = &course_segments[n].right;
            edge.vx = right->vx - left->vx;
            edge.vy = 0;
            edge.vz = right->vz - left->vz;
            way.vx = racer->place.vx - left->vx;
            way.vy = 0;
            way.vz = racer->place.vz - left->vz;
            OuterProduct12(&edge, &way, &edge);
            if (edge.vy < 0) {
                break;
            }
        }
        racer->segment = racer->next;
        racer->next = n + course_length;
        racer->next = racer->next % course_length;
        course = COURSE_SEGMENTS;
        rest = 256 - racer->lane;
        step = racer->next;
        racer->aim.vx = BETWEEN_EDGES(course[step], vx, racer->lane, rest);
        racer->aim.vy = BETWEEN_EDGES(course[step], vy, racer->lane, rest);
        racer->aim.vz = BETWEEN_EDGES(course[step], vz, racer->lane, rest);
        step = (racer->next + 1) % course_record.steps;
        target.vx = BETWEEN_EDGES(course[step], vx, racer->lane, rest);
        target.vy = BETWEEN_EDGES(course[step], vy, racer->lane, rest);
        target.vz = BETWEEN_EDGES(course[step], vz, racer->lane, rest);
        ahead.vx = target.vx - racer->place.vx;
        ahead.vy = 0;
        ahead.vz = target.vz - racer->place.vz;
        VectorNormal(&ahead, &ahead);
        racer->aimTurn.vy = GetRaceDirectionAngle(ahead.vx, ahead.vz);
        cue = course_segments[racer->segment].right.pad;
        if (cue) {
            StartCourseModel(cue);
        }
        if (player_takes_part) {
            cue = course_segments[racer->segment].left.pad;
            if (cue) {
                cue--;
                SOUND.command = race_course->sounds[cue][0];
                for (value = 0; value < 6; value++) {
                    SOUND.values[value] = race_course->sounds[cue][value + 1];
                }
                RunSoundCommand();
            }
        }
    }
    if (racer->turn.vy - racer->aimTurn.vy > 3000) {
        racer->turn.vy -= 0x1000;
    }
    if (racer->turn.vy - racer->aimTurn.vy < -3000) {
        racer->turn.vy += 0x1000;
    }
    racer->turn.vy = (racer->turn.vy * 7 + racer->aimTurn.vy) / 8;
    racer->fraction.vx += rsin(racer->turn.vy) * racer->speed / 64;
    racer->fraction.vz += -rcos(racer->turn.vy) * racer->speed / 64;
    racer->place.vx += racer->fraction.vx / 0x1000;
    racer->place.vz += racer->fraction.vz / 0x1000;
    racer->fraction.vx &= FRACTION_BITS;
    racer->fraction.vz &= FRACTION_BITS;
    edge.vx = course_segments[racer->next].right.vx - course_segments[racer->next].left.vx;
    edge.vy = course_segments[racer->next].right.vy - course_segments[racer->next].left.vy;
    edge.vz = course_segments[racer->next].right.vz - course_segments[racer->next].left.vz;
    way.vx = course_segments[racer->next].left.vx - course_segments[racer->segment].left.vx;
    way.vy = course_segments[racer->next].left.vy - course_segments[racer->segment].left.vy;
    way.vz = course_segments[racer->next].left.vz - course_segments[racer->segment].left.vz;
    OuterProduct12(&way, &edge, &up);
    if (up.vy) {
        i = ((course_segments[FOLLOWED.segment].left.vx - racer->place.vx) * up.vx + (course_segments[FOLLOWED.segment].left.vz - racer->place.vz) * up.vz + up.vy * course_segments[FOLLOWED.segment].left.vy) / up.vy;
        followed_ground.vy = (followed_ground.vy * 7 + i) / 8;
        i = ((course_segments[racer->segment].left.vx - racer->place.vx) * up.vx + (course_segments[racer->segment].left.vz - racer->place.vz) * up.vz + up.vy * course_segments[racer->segment].left.vy) / up.vy;
    } else {
        i = racer->place.vy;
    }
    height = (racer->lastHeight + i) / 2;
    racer->place.vy = height;
    racer->lastHeight = height;
    if (follows && race_has_started) {
        n = FOLLOWED.segment - racer->segment;
        racer->speed = FOLLOWED.speed;
        if (!FOLLOWED.hasFinished) {
            if (n < 1) {
                racer->speed = 0;
            } else if (n > 2) {
                racer->speed += n * 150;
            }
        }
    }
}

/*
 * @routine chocobo 800A7840 StartRaceCamera
 * WHAT IT DOES: switches to another camera of the course.
 * HOW: a racer that comes to a step of the course with a camera calls this. In a race with the player the chasing camera
 *      stays, and only the numbers are kept.
 * Entry: the number of the camera, from 1 on, and of the racer. Exit: nothing.
 */
void StartRaceCamera(s16 camera, s16 number)
{
    if (player_takes_part == -1) {
        race_camera.kind = -1;
        kept_followed_racer = number;
        kept_race_camera = camera;
    } else {
        camera_racer_is_unset = -1;
        if (camera != -1) {
            course_camera_racer = followed_racer = number;
            race_camera = race_course->cameras[camera - 1];
        }
    }
}

/*
 * @routine chocobo 800A7924 BuildRaceLookMatrix
 * WHAT IT DOES: makes the matrix of a view from one point to another.
 * HOW: the direction, an axis at right angles to it and to the vertical, and one at right angles to both are its rows. The
 *      eye's place is turned by it and taken away.
 * Entry: where the matrix goes, the eye and the point it looks at. Exit: nothing.
 */
void BuildRaceLookMatrix(MATRIX *view, SVECTOR *eye, SVECTOR *target)
{
    VECTOR way;
    VECTOR side;
    VECTOR forward;
    VECTOR up = { 0, 0x1000, 0, 0 };

    way.vx = target->vx - eye->vx;
    way.vy = target->vy - eye->vy;
    way.vz = target->vz - eye->vz;
    VectorNormal(&way, &forward);
    OuterProduct12(&forward, &up, &way);
    VectorNormal(&way, &side);
    OuterProduct12(&forward, &side, &way);
    VectorNormal(&way, &up);
    view->m[0][0] = side.vx;
    view->m[0][1] = side.vy;
    view->m[0][2] = side.vz;
    view->m[1][0] = up.vx;
    view->m[1][1] = up.vy;
    view->m[1][2] = up.vz;
    view->m[2][0] = forward.vx;
    view->m[2][1] = forward.vy;
    view->m[2][2] = forward.vz;
    ApplyMatrix(view, eye, &way);
    view->t[0] = -way.vx;
    view->t[1] = -way.vy;
    view->t[2] = -way.vz;
}

/*
 * @routine chocobo 800A7AB8 ChooseRaceCamera
 * WHAT IT DOES: gets the camera's racer ready for the camera in use, and goes over to the winner at the end.
 * HOW: a camera of kind 2 sets it on its own step of the course, with none, half, all or twice the speed of the racer it
 *      follows. Any other kind sets it beside that racer. When a racer stands, or the player is in, camera 10 circles the
 *      winner.
 * Entry: nothing. Exit: nothing.
 */
void ChooseRaceCamera(void)
{
    s32 speed;

    if (race_camera.kind == 2) {
        switch (race_camera.isFixed) {
        case 0:
            speed = 0;
            break;
        case 1:
            speed = FOLLOWED.speed / 2;
            break;
        case 2:
            speed = FOLLOWED.speed;
            break;
        case 3:
            speed = FOLLOWED.speed * 2;
            break;
        }
        if (camera_racer_is_unset) {
            PlaceCameraRacer(followed_racer, speed, race_camera.from.pad);
            camera_racer_is_unset = 0;
        }
    } else {
        FollowRacerWithCamera(followed_racer);
    }
    if ((standing_racer_frames && !player_takes_part) || (player_takes_part && racers[0].hasFinished)) {
        race_camera.kind = 10;
        camera_view_begins_anew = -1;
        followed_racer = winning_racer;
    }
}

/*
 * @routine chocobo 800A7CA4 UpdateRaceCamera
 * WHAT IT DOES: works out the view of this frame and which part of the course is in it.
 * HOW: each kind of camera has its own way. 1 stands at a fixed place and looks at the racer or at another place. 2 rides on
 *      the camera's racer. 3 swings around the racer, 10 circles the winner. All others chase the racer from one of three
 *      seats and get there bit by bit.
 * Entry: nothing. Exit: nothing; the eye, the point it looks at and the first and last step in view are globals, and the
 *      view is in the geometry processor.
 */
void UpdateRaceCamera(void)
{
    ChooseRaceCamera();
    switch (race_camera.kind) {
    case -1:
    default:
        view_first_segment = (CAMERA.segment - 10 + course_length) % course_length;
        view_last_segment = (view_first_segment + course_segments[CAMERA.segment].seenAhead) % course_length;
        camera_eye_goal.vy = followed_ground.vy + camera_seats[camera_seat_number].height;
        camera_eye_goal.vx = (camera_eye_goal.vx + CAMERA.place.vx - (rsin(CAMERA.turn.vy) >> camera_seats[camera_seat_number].nearness)) / 2;
        camera_eye_goal.vz = (camera_eye_goal.vz + CAMERA.place.vz - (-rcos(CAMERA.turn.vy) >> camera_seats[camera_seat_number].nearness)) / 2;
        camera_target_goal.vy = (camera_target_goal.vy * 3 + FOLLOWED.place.vy + camera_seats[camera_seat_number].lookHeight) / 4;
        camera_target_goal.vx = (FOLLOWED.place.vx * 7 + CAMERA.place.vx) / 8;
        camera_target_goal.vz = (FOLLOWED.place.vz * 7 + CAMERA.place.vz) / 8;
        break;
    case 1:
        camera_eye_goal = race_camera.from;
        if (race_camera.isFixed) {
            view_first_segment = (FOLLOWED.segment - VIEW_BEHIND + course_length) % course_length;
            view_last_segment = (view_first_segment + VIEW_LENGTH) % course_length;
            copyVector(&camera_target_goal, &FOLLOWED.place);
        } else {
            view_first_segment = race_camera.from.pad;
            view_last_segment = race_camera.to.pad;
            camera_target_goal = race_camera.to;
        }
        break;
    case 2:
        if (CAMERA.segment > FOLLOWED.segment) {
            view_first_segment = (FOLLOWED.segment - 100 + course_length) % course_length;
            view_last_segment = CAMERA.segment + 10;
        } else {
            view_first_segment = CAMERA.segment - 15;
            view_last_segment = (FOLLOWED.segment + 100 + course_length) % course_length;
        }
        camera_eye_goal.vy = CAMERA.place.vy + race_camera.height;
        camera_eye_goal.vx = CAMERA.place.vx - (rsin(CAMERA.turn.vy) >> camera_seats[camera_seat_number].nearness);
        camera_eye_goal.vz = CAMERA.place.vz - (-rcos(CAMERA.turn.vy) >> camera_seats[camera_seat_number].nearness);
        camera_target_goal.vx = (FOLLOWED.place.vx + CAMERA.place.vx) / 2;
        camera_target_goal.vy = (FOLLOWED.place.vy + CAMERA.place.vy) / 2 + 200;
        camera_target_goal.vz = (FOLLOWED.place.vz + CAMERA.place.vz) / 2;
        break;
    case 3:
        view_first_segment = (FOLLOWED.segment - VIEW_BEHIND + course_length) % course_length;
        view_last_segment = (view_first_segment + VIEW_LENGTH) % course_length;
        copyVector(&camera_eye_goal, &FOLLOWED.place);
        camera_eye_goal.vy += race_camera.from.vy + rcos(race_frames * 16) / race_camera.from.vx;
        camera_eye_goal.vx -= rcos(race_frames * 16) / race_camera.from.vz;
        camera_eye_goal.vz -= rsin(race_frames * 16) / race_camera.from.pad;
        copyVector(&camera_target_goal, &FOLLOWED.place);
        break;
    case 10:
        view_first_segment = course_length - 20;
        view_last_segment = 70;
        copyVector(&camera_eye_goal, &FOLLOWED.place);
        camera_eye_goal.vy += 800;
        camera_eye_goal.vx -= rcos(race_frames * 16) / 6;
        camera_eye_goal.vz -= rsin(race_frames * 16) / 6;
        copyVector(&camera_target_goal, &FOLLOWED.place);
        camera_target_goal.vy += 200;
        break;
    }
    ApplyRaceCamera();
}

/*
 * @routine chocobo 800A869C ApplyRaceCamera
 * WHAT IT DOES: brings the camera nearer to where it is to be and sets the view for the frame.
 * HOW: sideways it goes a quarter of the way, up and down an eighth. When the camera begins anew it jumps there.
 * Entry: nothing. Exit: nothing; the matrix of the view is a global and in the geometry processor.
 */
void ApplyRaceCamera(void)
{
    VECTOR origin = { 0, 0, 0, 0 };
    MATRIX look;
    SVECTOR noTurn = { 0, 0, 0, 0 };
    s32 flags;

    if (camera_view_begins_anew) {
        race_camera_eye = camera_eye_goal;
        race_camera_target = camera_target_goal;
        camera_view_begins_anew = 0;
    }
    race_camera_target.vx = (race_camera_target.vx * 3 + camera_target_goal.vx) / 4;
    race_camera_target.vy = (race_camera_target.vy * 7 + camera_target_goal.vy) / 8;
    race_camera_target.vz = (race_camera_target.vz * 3 + camera_target_goal.vz) / 4;
    race_camera_eye.vx = (race_camera_eye.vx * 3 + camera_eye_goal.vx) / 4;
    race_camera_eye.vy = (race_camera_eye.vy * 7 + camera_eye_goal.vy) / 8;
    race_camera_eye.vz = (race_camera_eye.vz * 3 + camera_eye_goal.vz) / 4;
    BuildRaceLookMatrix(&look, &race_camera_eye, &race_camera_target);
    RotMatrixYXZ(&noTurn, &race_view);
    TransMatrix(&race_view, &origin);
    MulMatrix2(&look, &race_view);
    SetRotMatrix(&look);
    SetTransMatrix(&look);
    RotTrans((SVECTOR *)&origin, (VECTOR *)race_view.t, &flags);
    SetRotMatrix(&race_view);
    SetTransMatrix(&race_view);
}

/*
 * @routine chocobo 800A8940 StartCourseModel
 * WHAT IT DOES: lets a model that stands beside the course start to move.
 * HOW: numbers over 128 are played backwards.
 * Entry: the number of the model. Exit: nothing.
 */
void StartCourseModel(s16 number)
{
    if (number > 128) {
        race_course->standing[number - 128].frameStep = -1;
    } else {
        race_course->standing[number].frameStep = 1;
    }
}

/*
 * @routine chocobo 800A89A0 GetRaceDirectionAngle
 * WHAT IT DOES: gives the angle of a direction on the ground.
 * HOW: a table has the arc cosine for each value of x; the sign of z says which half of the circle it is.
 * Entry: x and z of a direction whose length is 4096. Exit: the angle, 4096 for the full circle.
 */
__inline__ s16 GetRaceDirectionAngle(s16 x, s16 z)
{
    if (x >= 0x1000) {
        return 0x400;
    }
    if (x <= -0x1000) {
        return 0xC00;
    }
    x += 0x1000;
    x &= 0x1FFF;
    if (z > 0) {
        return (arc_sine_table[x] + 0x400) & 0xFFF;
    }
    return (arc_sine_table[0x2000 - x] + 0xC00) & 0xFFF;
}

/*
 * @routine chocobo 800A8A18 GetRacePointsAngle
 * WHAT IT DOES: gives the angle of the way from one point to another.
 * HOW: brings the way to the length of 4096 and takes the angle of that.
 * Entry: the two points. Exit: the angle, 4096 for the full circle.
 */
s16 GetRacePointsAngle(SVECTOR *from, SVECTOR *to)
{
    VECTOR way;

    way.vx = to->vx - from->vx;
    way.vy = to->vy - from->vy;
    way.vz = to->vz - from->vz;
    VectorNormal(&way, &way);
    return GetRaceDirectionAngle(way.vx, way.vz);
}
