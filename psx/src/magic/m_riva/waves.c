/* The water of the summon Leviathan after the ball: a model that pulses, the waves that rise, the tidal wave and its splashes. */
#include "leviathan.h"

#define RISING_FRAMES 45

/* What the rising waves work with, in the fast RAM. */
#define FAST_MATRIX ((MATRIX *)0x1F800000)
#define FAST_VIEW ((MATRIX *)0x1F800020)

/*
 * @routine m_riva 801B21B0 DrawLeviathanPulsingModelTask
 * WHAT IT DOES: Draws a model in the middle of the summon that gets a little larger and smaller all the time.
 * HOW: For 135 frames each face goes into the picture at its own depth, for 47 more frames the whole model lies behind everything near. Then the
 *      task ends.
 * Entry: nothing; the running task. Exit: the packet pointer moves on.
 */
void DrawLeviathanPulsingModelTask(void)
{
    MATRIX view;
    MovingEffectTask *task;
    s32 frame;

    task = &effect_tasks[current_effect_task];
    leviathan_pulsing_model_matrix.m[0][0] = leviathan_pulsing_model_matrix.m[1][1] = leviathan_pulsing_model_matrix.m[2][2] = (rsin(task->frame * 64 & 0xFFF) >> 5) + 0x1000;
    CompMatrix(&leviathan_view_matrix, &leviathan_pulsing_model_matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    frame = task->frame - 135;
    if (frame < 0) {
        leviathan_pulsing_model_request.flags = 0;
        leviathan_pulsing_model_request.fade = 128;
        DRAW_MODEL(&leviathan_pulsing_model_request, battle_packet_pointer);
    } else {
        frame -= 47;
        if (frame < 0) {
            leviathan_pulsing_model_request.flags = 0;
            leviathan_pulsing_model_request.fade = 128;
        } else {
            task->state = -1;
            return;
        }
        battle_packet_pointer = DrawEffectModel(&leviathan_pulsing_model_request, &battle_frame->depths[0xFFF], 0, battle_packet_pointer);
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_riva 801B2308 DrawLeviathanRisingWavesTask
 * WHAT IT DOES: Draws the two waves that rise out of the ground and come nearer.
 * HOW: The first wave turns as it comes, the second one stands and lies one step of depth before it. Both rise by 93 units a frame, the second one
 *      a little faster. The whole of a wave has one depth, that of a point in the middle. The task ends after 45 frames.
 * Entry: nothing; the running task holds the place and the step. Exit: the packet pointer moves on.
 */
void DrawLeviathanRisingWavesTask(void)
{
    s32 unused;                 /* what the depth is worked out with besides goes here */
    MovingEffectTask *waves;
    s32 depth;

    waves = &effect_tasks[current_effect_task];
    SetRotMatrix(&leviathan_view_matrix);
    SetTransMatrix(&leviathan_view_matrix);
    RotMatrixYXZ(&leviathan_turning_wave_turn, FAST_MATRIX);
    FAST_MATRIX->t[0] = waves->place.vx;
    FAST_MATRIX->t[1] = 0x1000 - waves->frame * 93;
    FAST_MATRIX->t[2] = waves->place.vz;
    CompMatrix(&leviathan_view_matrix, FAST_MATRIX, FAST_VIEW);
    SetRotMatrix(FAST_VIEW);
    SetTransMatrix(FAST_VIEW);
    depth = RotTransPers(&leviathan_rising_wave_middle, (u32 *)&unused, &unused, &unused);
    battle_packet_pointer = DrawEffectModel(&leviathan_turning_wave_request, &battle_frame->depths[(depth >> 2) + 1], 0, battle_packet_pointer);
    RotMatrixYXZ(&leviathan_standing_wave_turn, FAST_MATRIX);
    FAST_MATRIX->t[1] -= waves->frame * 100 / RISING_FRAMES;
    CompMatrix(&leviathan_view_matrix, FAST_MATRIX, FAST_VIEW);
    SetRotMatrix(FAST_VIEW);
    SetTransMatrix(FAST_VIEW);
    battle_packet_pointer = DrawEffectModel(&leviathan_standing_wave_request, &battle_frame->depths[depth >> 2], 0, battle_packet_pointer);
    if (!battle_paused) {
        leviathan_turning_wave_turn.vx -= 64;
        waves->place.vz += waves->step.vz;
        waves->frame++;
        if (waves->frame >= RISING_FRAMES) {
            waves->state = -1;
        }
    }
}

/*
 * @routine m_riva 801B254C MeasureLeviathanWaveSteps
 * WHAT IT DOES: Works out how far each point of a model has to go in one frame to get from its place to another.
 * HOW: The way between the two places, divided by the number of frames.
 * Entry: the places now, the places to go to, where the steps go, how many frames it takes, how many points. Exit: the steps.
 */
void MeasureLeviathanWaveSteps(SVECTOR *from, SVECTOR *to, SVECTOR *steps, s32 frames, s32 count)
{
    s32 i;

    for (i = 0; i < count; i++) {
        steps->vx = (to->vx - from->vx) / frames;
        steps->vy = (to->vy - from->vy) / frames;
        steps->vz = (to->vz - from->vz) / frames;
        from++;
        to++;
        steps++;
    }
}

/*
 * @routine m_riva 801B2670 MoveLeviathanWavePoints
 * WHAT IT DOES: Moves each point of a model by its step.
 * HOW: Adds the three parts.
 * Entry: the places, the steps, how many. Exit: the places.
 */
void MoveLeviathanWavePoints(SVECTOR *points, SVECTOR *steps, s32 count)
{
    s32 i;

    for (i = 0; i < count; i++) {
        points->vx += steps->vx;
        points->vy += steps->vy;
        points->vz += steps->vz;
        points++;
        steps++;
    }
}

/*
 * @routine m_riva 801B26E4 DrawLeviathanTidalWaveTask
 * WHAT IT DOES: Draws the tidal wave, lets it roll over and brings it nearer.
 * HOW: In its first 27 frames the points of the model go from shape to shape, four frames for each. From frame 47 on the wave fades to black. It
 *      ends after 62 frames.
 * Entry: nothing; the running task holds the place and the step. Exit: the packet pointer moves on; the model's points are changed.
 */
void DrawLeviathanTidalWaveTask(void)
{
    MATRIX matrix;
    MATRIX view;
    MovingEffectTask *wave;

    wave = &effect_tasks[current_effect_task];
    if (!battle_paused && wave->frame < 27) {
        if (!(wave->frame % WAVE_SHAPE_FRAMES)) {
            MeasureLeviathanWaveSteps(leviathan_tidal_wave_points, leviathan_tidal_wave_shapes[wave->frame / WAVE_SHAPE_FRAMES], leviathan_tidal_wave_steps, WAVE_SHAPE_FRAMES, WAVE_POINTS);
        }
        MoveLeviathanWavePoints(leviathan_tidal_wave_points, leviathan_tidal_wave_steps, WAVE_POINTS);
    }
    RotMatrixYXZ(&leviathan_tidal_wave_turn, &matrix);
    matrix.t[0] = wave->place.vx;
    matrix.t[1] = wave->place.vy;
    matrix.t[2] = wave->place.vz;
    CompMatrix(&leviathan_view_matrix, &matrix, &view);
    if (wave->frame >= 47) {
        SetFarColor(0, 0, 0);
        leviathan_tidal_wave_request.flags = DRAW_OWN_SHADE | 0x40 | DRAW_HALF_CLEAR;
        leviathan_tidal_wave_request.fade = (wave->frame - 47 << 12) / 15;
    } else {
        leviathan_tidal_wave_request.flags = DRAW_OWN_SHADE | 0x40;
        leviathan_tidal_wave_request.fade = 0;
    }
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    DRAW_MODEL(&leviathan_tidal_wave_request, battle_packet_pointer);
    if (!battle_paused) {
        wave->place.vz += wave->step.vz;
        wave->frame++;
        if (wave->frame >= 62) {
            wave->state = -1;
        }
    }
}

/*
 * @routine m_riva 801B28EC DrawLeviathanSplashTask
 * WHAT IT DOES: Draws one splash at a target the tidal wave has reached.
 * HOW: An animated sprite that faces the camera, 500 units before its place and twice as large. It ends with its last picture.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawLeviathanSplashTask(void)
{
    MovingEffectTask *splash;

    splash = &effect_tasks[current_effect_task];
    leviathan_splash_request.frame = splash->frame;
    PlaceScaledBillboard(&splash->place, 0x2000, -500);
    DRAW_SPRITE(&leviathan_splash_request, battle_packet_pointer);
    if (!battle_paused) {
        splash->frame++;
        if (splash->frame >= leviathan_splash_frames) {
            splash->state = -1;
        }
    }
}
