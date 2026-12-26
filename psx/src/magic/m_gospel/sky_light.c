/* The light in the sky of Great Gospel, and what comes down from it: turning figures, thin beams, spots of light in the camera's
 * glass, and last the thick beams. */
#include "gospel.h"

#define SHAPES 10
#define SHAPE_POINTS 259

extern SVECTOR gospel_figure_points[SHAPE_POINTS];
extern ModelDrawRequest gospel_sky_light_request;
extern MATRIX gospel_sky_light_matrix;
extern MATRIX *gospel_sky_light_work;
extern ModelDrawRequest gospel_turning_light_request;
extern MATRIX gospel_turning_light_matrix;
extern MATRIX *gospel_turning_light_work;
extern ModelDrawRequest gospel_figure_request;
extern SVECTOR *gospel_figure_shapes[SHAPES];
extern ScaledModelWork *gospel_figure_work;
extern ModelDrawRequest gospel_thin_beam_request;
extern ScaledModelWork *gospel_thin_beam_work;
extern ModelDrawRequest gospel_lens_spot_request;
extern MATRIX gospel_lens_spot_matrix;
extern ModelDrawRequest gospel_thick_beam_request;
extern ScaledModelWork *gospel_thick_beam_work;
extern s32 gospel_thick_beam_angle;

/*
 * @routine m_gospel 801B2418 DrawGreatGospelSkyLight
 * WHAT IT DOES: Draws the light that opens in the sky.
 * HOW: A model behind all else whose texture moves on by one step in every 2 or 3 of its 40 frames, 16 in all.
 * Entry: nothing. Exit: the packet pointer moves on.
 */
void DrawGreatGospelSkyLight(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 part;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 40) {
        part = (frame << 12) / 40;
        gospel_sky_light_request.textureScroll = PART_OF(16, part);
    } else {
        task->state = -1;
        return;
    }
    CompMatrix(&gospel_view_matrix, &gospel_sky_light_matrix, gospel_sky_light_work);
    SetRotMatrix(gospel_sky_light_work);
    SetTransMatrix(gospel_sky_light_work);
    gospel_packet_pointer = DrawEffectModel(&gospel_sky_light_request, &battle_frame->depths[FARTHEST_DEPTH], 0, gospel_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_gospel 801B252C DrawGreatGospelTurningLight
 * WHAT IT DOES: Draws the light in the sky while it turns slowly.
 * HOW: A model behind all else that turns by 4 in each of its 30 frames.
 * Entry: nothing. Exit: the packet pointer moves on.
 */
void DrawGreatGospelTurningLight(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    CompMatrix(&gospel_view_matrix, &gospel_turning_light_matrix, gospel_turning_light_work);
    SetRotMatrix(gospel_turning_light_work);
    SetTransMatrix(gospel_turning_light_work);
    gospel_packet_pointer = DrawEffectModel(&gospel_turning_light_request, &battle_frame->depths[FARTHEST_DEPTH], 0, gospel_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 30) {
            task->state = -1;
        } else {
            RotMatrixY(-4, &gospel_turning_light_matrix);
        }
    }
}

/*
 * @routine m_gospel 801B2620 DrawGreatGospelFigure
 * WHAT IT DOES: Draws one of the figures that go round in the sky.
 * HOW: Its model has ten shapes; the points of the one wanted are copied into the model, and the next frame takes the next shape. It goes round
 *      the middle at the distance in place.vx and rises or sinks by place.vz, for 30 frames. A record of zeros on its stack is never used.
 * Entry: nothing; the running task has the shape in state, the turn in step and in valueD how fast it goes round.
 * Exit: the packet pointer moves on.
 */
void DrawGreatGospelFigure(void)
{
    SVECTOR unused = {0, 0, 0, 0};
    MovingEffectTask *task;
    SVECTOR *shape;
    SVECTOR *point;
    s32 i;

    point = gospel_figure_points;
    task = &effect_tasks[current_effect_task];
    shape = gospel_figure_shapes[task->state];
    for (i = 0; i < SHAPE_POINTS; i++) {
        *point++ = *shape++;
    }
    RotMatrixYXZ(&task->step, &gospel_figure_work->matrix);
    gospel_figure_work->matrix.t[0] = task->place.vx * rsin(task->step.vy) >> 12;
    gospel_figure_work->matrix.t[1] = task->place.vy;
    gospel_figure_work->matrix.t[2] = task->place.vx * rcos(task->step.vy) >> 12;
    gospel_figure_work->scale.vx = gospel_figure_work->scale.vy = gospel_figure_work->scale.vz = 0x100;
    ScaleMatrix(&gospel_figure_work->matrix, &gospel_figure_work->scale);
    CompMatrix(&gospel_view_matrix, &gospel_figure_work->matrix, &gospel_figure_work->matrix);
    SetRotMatrix(&gospel_figure_work->matrix);
    SetTransMatrix(&gospel_figure_work->matrix);
    gospel_packet_pointer = DrawEffectModel(&gospel_figure_request, battle_frame->depths, 12, gospel_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 30) {
            task->state = -1;
        } else {
            task->state = (task->state + 1) % SHAPES;
            task->place.vy += task->place.vz;
            task->step.vy += task->valueD;
        }
    }
}

/*
 * @routine m_gospel 801B286C DrawGreatGospelThinBeam
 * WHAT IT DOES: Draws one thin beam.
 * HOW: A model that grows to its width in 5 frames and goes to black in 5.
 * Entry: nothing; the running task has the place and the turn in step. Exit: the packet pointer moves on.
 */
void DrawGreatGospelThinBeam(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 part;

    task = &effect_tasks[current_effect_task];
    gospel_thin_beam_work->scale.vy = gospel_thin_beam_work->scale.vz = 0x1000;
    frame = task->frame;
    if (frame < 5) {
        part = (frame << 12) / 5;
        gospel_thin_beam_work->scale.vx = PART_OF(0x1000, part);
        gospel_thin_beam_request.fade = 0;
    } else {
        frame -= 5;
        if (frame < 5) {
            part = (frame << 12) / 5;
            gospel_thin_beam_work->scale.vx = 0x1000;
            gospel_thin_beam_request.fade = part;
        } else {
            task->state = -1;
            return;
        }
    }
    RotMatrixYXZ(&task->step, &gospel_thin_beam_work->matrix);
    gospel_thin_beam_work->matrix.t[0] = task->place.vx;
    gospel_thin_beam_work->matrix.t[1] = task->place.vy;
    gospel_thin_beam_work->matrix.t[2] = task->place.vz;
    ScaleMatrix(&gospel_thin_beam_work->matrix, &gospel_thin_beam_work->scale);
    CompMatrix(&gospel_view_matrix, &gospel_thin_beam_work->matrix, &gospel_thin_beam_work->matrix);
    SetRotMatrix(&gospel_thin_beam_work->matrix);
    SetTransMatrix(&gospel_thin_beam_work->matrix);
    SetFarColor(0, 0, 0);
    gospel_packet_pointer = DrawEffectModel(&gospel_thin_beam_request, battle_frame->depths, 12, gospel_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_gospel 801B2A2C StartGreatGospelThinBeams
 * WHAT IT DOES: Starts the thin beams.
 * HOW: One in each of 20 frames, from a chance side of a circle high up, tilted outwards.
 * Entry: nothing. Exit: nothing.
 */
void StartGreatGospelThinBeams(void)
{
    MovingEffectTask *task;
    MovingEffectTask *started;
    s32 angle;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        for (i = 0; i < 1; i++) {
            started = &effect_tasks[StartEffectTask(DrawGreatGospelThinBeam)];
            angle = rand() & 0xFFF;
            started->place.vx = rsin(angle) * 500 >> 12;
            started->place.vy = -10000;
            started->place.vz = rcos(angle) * 500 >> 12;
            started->step.vx = 0x200;
            started->step.vy = angle;
            started->step.vz = 0;
        }
        task->frame++;
        if (task->frame >= 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_gospel 801B2B38 DrawGreatGospelLensSpot
 * WHAT IT DOES: Draws one spot of light in the camera's glass.
 * HOW: A model that stands before the camera and is drawn behind all else. It goes along its way in 10 frames and then goes to black in 5.
 * Entry: nothing; the running task has the place, the way in step and the size in valueC. Exit: the packet pointer moves on.
 */
void DrawGreatGospelLensSpot(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 part;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 10) {
        part = (frame << 12) / 10;
        gospel_lens_spot_matrix.t[0] = task->place.vx + PART_OF(task->step.vx, part);
        gospel_lens_spot_matrix.t[1] = task->place.vy + PART_OF(task->step.vy, part);
        gospel_lens_spot_matrix.t[2] = task->place.vz + PART_OF(task->step.vz, part);
        gospel_lens_spot_request.fade = 0;
    } else {
        frame -= 10;
        if (frame < 5) {
            part = (frame << 12) / 5;
            gospel_lens_spot_matrix.t[0] = task->place.vx + task->step.vx;
            gospel_lens_spot_matrix.t[1] = task->place.vy + task->step.vy;
            gospel_lens_spot_matrix.t[2] = task->place.vz + task->step.vz;
            gospel_lens_spot_request.fade = part;
        } else {
            task->state = -1;
            return;
        }
    }
    gospel_lens_spot_matrix.m[0][0] = gospel_lens_spot_matrix.m[1][1] = gospel_lens_spot_matrix.m[2][2] = task->valueC;
    SetRotMatrix(&gospel_lens_spot_matrix);
    SetTransMatrix(&gospel_lens_spot_matrix);
    SetFarColor(0, 0, 0);
    gospel_packet_pointer = DrawEffectModel(&gospel_lens_spot_request, &battle_frame->behind, 0, gospel_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_gospel 801B2D34 DrawGreatGospelThickBeam
 * WHAT IT DOES: Draws one thick beam.
 * HOW: As DrawGreatGospelThinBeam, two and three times as large, and it goes to black in 10 frames.
 * Entry: nothing; the running task has the place and the turn in step. Exit: the packet pointer moves on.
 */
void DrawGreatGospelThickBeam(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 part;

    task = &effect_tasks[current_effect_task];
    gospel_thick_beam_work->scale.vy = gospel_thick_beam_work->scale.vz = 0x2000;
    frame = task->frame;
    if (frame < 5) {
        part = (frame << 12) / 5;
        gospel_thick_beam_work->scale.vx = PART_OF(0x3000, part);
        gospel_thick_beam_request.fade = 0;
    } else {
        frame -= 5;
        if (frame < 10) {
            part = (frame << 12) / 10;
            gospel_thick_beam_work->scale.vx = 0x3000;
            gospel_thick_beam_request.fade = part;
        } else {
            task->state = -1;
            return;
        }
    }
    RotMatrixYXZ(&task->step, &gospel_thick_beam_work->matrix);
    gospel_thick_beam_work->matrix.t[0] = task->place.vx;
    gospel_thick_beam_work->matrix.t[1] = task->place.vy;
    gospel_thick_beam_work->matrix.t[2] = task->place.vz;
    ScaleMatrix(&gospel_thick_beam_work->matrix, &gospel_thick_beam_work->scale);
    CompMatrix(&gospel_view_matrix, &gospel_thick_beam_work->matrix, &gospel_thick_beam_work->matrix);
    SetRotMatrix(&gospel_thick_beam_work->matrix);
    SetTransMatrix(&gospel_thick_beam_work->matrix);
    SetFarColor(0, 0, 0);
    gospel_packet_pointer = DrawEffectModel(&gospel_thick_beam_request, battle_frame->depths, 12, gospel_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_gospel 801B2F00 StartGreatGospelThickBeams
 * WHAT IT DOES: Starts the thick beams.
 * HOW: One in each of 15 frames. Each comes from a side that lies 90 to 270 degrees further round than the last. The count of beams for a
 *      frame could hold a part of one, but its rate is exactly one.
 * Entry: nothing. Exit: nothing.
 */
void StartGreatGospelThickBeams(void)
{
    MovingEffectTask *task;
    MovingEffectTask *started;
    s32 amount;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        amount = (task->frame * 0x100 & 0xFF) + 0x100;
        while (amount >= 0x100) {
            amount -= 0x100;
            started = &effect_tasks[StartEffectTask(DrawGreatGospelThickBeam)];
            gospel_thick_beam_angle += (rand() & 0x7FF) + 0x400;
            started->place.vx = rsin(gospel_thick_beam_angle) * 500 >> 12;
            started->place.vy = -7500;
            started->place.vz = rcos(gospel_thick_beam_angle) * 500 >> 12;
            started->step.vx = 0xC0;
            started->step.vy = gospel_thick_beam_angle;
            started->step.vz = 0;
        }
        task->frame++;
        if (task->frame >= 15) {
            task->state = -1;
        }
    }
}
