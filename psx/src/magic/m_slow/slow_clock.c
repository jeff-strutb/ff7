/* The spell Slow: a clock flies out of a corner of the view to the targets, turns to the camera and melts away. */
#include "../m_hado/attack_effects.h"

#define CLOCK_POINTS 274
#define CLOCK_MODEL_SIZE 0x21E4         /* in bytes */
#define FLIGHT_FRAMES 30
#define SHOW_FRAMES 15
#define MELT_FRAMES 15

extern u8 slow_textures[];
extern s32 slow_clock_working_model[];
extern SVECTOR slow_clock_points[CLOCK_POINTS];
extern s32 slow_clock_model[];
extern SVECTOR slow_clock_flat_shape[CLOCK_POINTS];
extern SVECTOR slow_clock_melted_shape[CLOCK_POINTS];
extern SVECTOR slow_clock_spin;
extern ModelDrawRequest slow_clock_request;
extern ModelDrawRequest slow_hand_request;
extern SVECTOR slow_clock_steps[CLOCK_POINTS];
extern s16 slow_targets;
extern SVECTOR slow_targets_centre;
extern MATRIX slow_clock_matrix;
extern void *slow_packet_pointer;

extern void OuterProduct12(VECTOR *a, VECTOR *b, VECTOR *cross);
extern MATRIX *TransposeMatrix(MATRIX *m, MATRIX *result);

extern void SlowPacketBufferTask(void);

/*
 * @routine m_slow 801B0020 SetSlowClockSteps
 * WHAT IT DOES: Works out how each point of the clock moves in one frame to get from one shape to another.
 * HOW: The way of each point divided by the number of frames.
 * Entry: the points as they are, the points as they are to be, the number of frames. Exit: the steps of all points.
 */
void SetSlowClockSteps(SVECTOR *from, SVECTOR *to, s32 frames)
{
    s32 i;

    for (i = 0; i < CLOCK_POINTS; i++) {
        slow_clock_steps[i].vx = (to->vx - from->vx) / frames;
        slow_clock_steps[i].vy = (to->vy - from->vy) / frames;
        slow_clock_steps[i].vz = (to->vz - from->vz) / frames;
        from++;
        to++;
    }
}

/*
 * @routine m_slow 801B013C MoveSlowClockPoints
 * WHAT IT DOES: Moves the points of the clock by one frame.
 * HOW: Adds to each its step.
 * Entry: the points. Exit: they are changed.
 */
void MoveSlowClockPoints(SVECTOR *points)
{
    s32 i;

    for (i = 0; i < CLOCK_POINTS; i++) {
        points->vx += slow_clock_steps[i].vx;
        points->vy += slow_clock_steps[i].vy;
        points->vz += slow_clock_steps[i].vz;
        points++;
    }
}

/*
 * @routine m_slow 801B01B8 RunSlowClock
 * WHAT IT DOES: Draws the clock of Slow with its hand and moves it.
 * HOW: For 30 frames it flies to the targets, and its points go from the first shape to the second. In the next 15 frames it turns to the camera:
 *      its first axis goes over to the camera's, and the two others are made to fit. In the last 15 frames the points go to a third shape while the
 *      clock tumbles, grows to four times its size and fades to black; the targets are hit when that begins. The hand is a model of its own that
 *      turns by 256 in each frame. While the battle is paused the clock is drawn but does not move.
 * Entry: nothing; the running task has the place and its step. Exit: the packet pointer moves on.
 */
void RunSlowClock(void)
{
    MATRIX view;
    MATRIX turn;
    SVECTOR handTurn;
    VECTOR scale;
    VECTOR side;
    VECTOR up;
    VECTOR front;
    ShownEffectTask *clock;
    s32 frame;
    s32 fade;
    s32 flags;
    s32 i;

    clock = RUNNING_TASK;
    frame = clock->frame;
    if (frame < FLIGHT_FRAMES) {
        if (!battle_paused) {
            if (frame == 0) {
                SetSlowClockSteps(slow_clock_points, slow_clock_flat_shape, FLIGHT_FRAMES);
            }
            MoveSlowClockPoints(slow_clock_points);
            clock->place.vx += clock->stepX;
            clock->place.vy += clock->stepY;
            clock->place.vz += clock->stepZ;
        }
        fade = 0;
        flags = 0;
        scale.vx = scale.vy = scale.vz = 0x1000;
    } else {
        frame -= FLIGHT_FRAMES;
        if (frame < SHOW_FRAMES) {
            fade = 0;
            flags = 0;
            scale.vx = scale.vy = scale.vz = 0x1000;
        } else {
            frame -= SHOW_FRAMES;
            if (frame < MELT_FRAMES) {
                if (!battle_paused) {
                    if (frame == 0) {
                        SetSlowClockSteps(slow_clock_points, slow_clock_melted_shape, MELT_FRAMES);
                        for (i = 0; i < ACTORS; i++) {
                            if (slow_targets & 1 << i) {
                                ShowTargetHit(i);
                            }
                        }
                        slow_clock_spin.vx = slow_clock_spin.vy = slow_clock_spin.vz = 0;
                    }
                    MoveSlowClockPoints(slow_clock_points);
                    slow_clock_spin.vx += 260;
                    slow_clock_spin.vy += 135;
                }
                fade = (frame << 12) / MELT_FRAMES;
                flags = DRAW_HALF_CLEAR;
                scale.vx = scale.vy = scale.vz = frame * 0x3000 / MELT_FRAMES + 0x1000;
            } else {
                clock->state = -1;
                return;
            }
        }
    }
    slow_clock_matrix.t[0] = clock->place.vx;
    slow_clock_matrix.t[1] = clock->place.vy;
    slow_clock_matrix.t[2] = clock->place.vz;
    CompMatrix(&battle_camera_matrix, &slow_clock_matrix, &view);
    frame = clock->frame;
    if (frame >= FLIGHT_FRAMES) {
        frame -= FLIGHT_FRAMES;
        if (frame < SHOW_FRAMES) {
            side.vx = ((frame << 12) + view.m[0][0] * (SHOW_FRAMES - frame)) / SHOW_FRAMES;
            side.vy = view.m[1][0] * (SHOW_FRAMES - frame) / SHOW_FRAMES;
            side.vz = view.m[2][0] * (SHOW_FRAMES - frame) / SHOW_FRAMES;
            VectorNormal(&side, &side);
            view.m[0][0] = side.vx;
            view.m[1][0] = side.vy;
            view.m[2][0] = side.vz;
            up.vx = view.m[0][1] * (SHOW_FRAMES - frame) / SHOW_FRAMES;
            up.vy = view.m[1][1];
            up.vz = view.m[2][1];
            VectorNormal(&up, &up);
            view.m[0][1] = up.vx;
            view.m[1][1] = up.vy;
            view.m[2][1] = up.vz;
            OuterProduct12(&side, &up, &front);
            VectorNormal(&front, &front);
            view.m[0][2] = front.vx;
            view.m[1][2] = front.vy;
            view.m[2][2] = front.vz;
        } else {
            side.vx = view.m[0][0] = 0x1000;
            side.vy = view.m[1][0] = side.vz = view.m[2][0] = 0;
            up.vx = 0;
            up.vy = view.m[1][1];
            up.vz = view.m[2][1];
            VectorNormal(&up, &up);
            view.m[0][1] = up.vx;
            view.m[1][1] = up.vy;
            view.m[2][1] = up.vz;
            OuterProduct12(&side, &up, &front);
            VectorNormal(&front, &front);
            view.m[0][2] = front.vx;
            view.m[1][2] = front.vy;
            view.m[2][2] = front.vz;
            RotMatrixYXZ(&slow_clock_spin, &turn);
            MulMatrix(&view, &turn);
        }
    }
    ScaleMatrix(&view, &scale);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    slow_clock_request.flags = flags | DRAW_OWN_SHADE;
    slow_clock_request.fade = fade;
    slow_packet_pointer = DrawEffectModel(&slow_clock_request, battle_frame->depths, 12, slow_packet_pointer);
    handTurn.vx = handTurn.vy = 0;
    handTurn.vz = -(clock->frame << 8);
    RotMatrixYXZ(&handTurn, &turn);
    turn.t[0] = turn.t[1] = turn.t[2] = 0;
    CompMatrix(&view, &turn, &turn);
    SetRotMatrix(&turn);
    SetTransMatrix(&turn);
    SetFarColor(0, 0, 0);
    slow_hand_request.flags = flags | DRAW_OWN_SHADE;
    slow_hand_request.fade = fade;
    slow_packet_pointer = DrawEffectModel(&slow_hand_request, battle_frame->depths, 12, slow_packet_pointer);
    if (!battle_paused) {
        clock->frame++;
    }
}

/*
 * @routine m_slow 801B07FC StartSlowTasks
 * WHAT IT DOES: Starts Slow.
 * HOW: Loads the textures, starts the task of the packet buffers and copies the model of the clock, as its points are going to be changed. The clock
 *      starts in the corner of the view that lies across from the middle of the targets: that corner is turned back from the camera's axes to the
 *      battle's. In 30 frames it is to be 1000 above the targets. The sound comes from the side where they stand.
 * Entry: the targets as bits. Exit: the tasks run.
 */
void StartSlowTasks(s32 targets)
{
    SVECTOR corner;
    SVECTOR way;
    MATRIX back;
    VECTOR seen;
    s32 flag;
    ShownEffectTask *clock;
    s32 *from;
    s32 *to;
    s32 i;

    EffectTexturesLoad(slow_textures, 0, 0, 0);
    StartEffectTask(SlowPacketBufferTask);
    from = slow_clock_model;
    to = slow_clock_working_model;
    for (i = 0; i < CLOCK_MODEL_SIZE; i += 4) {
        *to++ = *from++;
    }
    slow_targets = targets;
    GetTargetsCentre(targets, &slow_targets_centre);
    clock = START_TASK(RunSlowClock);
    RotTrans(&slow_targets_centre, &seen, &flag);
    if (seen.vx < 0) {
        corner.vx = 2000;
    } else {
        corner.vx = -2000;
    }
    if (seen.vy < 0) {
        corner.vy = 1000;
    } else {
        corner.vy = -1000;
    }
    corner.vx -= battle_camera_matrix.t[0];
    corner.vy -= battle_camera_matrix.t[1];
    corner.vz = -battle_camera_matrix.t[2];
    TransposeMatrix(&battle_camera_matrix, &back);
    ApplyMatrixSV(&back, &corner, &clock->place);
    way.vx = clock->stepX = (slow_targets_centre.vx - clock->place.vx) / FLIGHT_FRAMES;
    way.vy = clock->stepY = (slow_targets_centre.vy - 1000 - clock->place.vy) / FLIGHT_FRAMES;
    way.vz = clock->stepZ = (slow_targets_centre.vz - clock->place.vz) / FLIGHT_FRAMES;
    BuildDirectionMatrix(&way, &slow_clock_matrix);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 65);
}
