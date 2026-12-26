/* The lights of the lance: what darkens the summon's place, the rays, the lightning and the light of the stage. */
#include "lance.h"

extern ModelDrawRequest odin_lance_centre_request;
extern MATRIX odin_lance_centre_matrix;
extern MATRIX *odin_lance_centre_work;
extern SVECTOR odin_lance_sky_ray_corners[4];
extern RayWork *odin_lance_sky_ray_work;
extern SVECTOR odin_lance_fall_ray_corners[3];
extern RayWork *odin_lance_fall_ray_work;
extern s16 odin_lance_lightning_times[];
extern TILE odin_lance_lightning_tiles[2];
extern s32 odin_lance_lightning_side;
extern s32 odin_lance_lightning_brightness;

/*
 * @routine m_odin1 801B4654 DrawOdinLanceCentreModel
 * WHAT IT DOES: Draws the model in the middle of the summon's place, for 185 frames.
 * HOW: It grows to three quarters of its size in 15 frames, stays, and goes in 60 frames.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawOdinLanceCentreModel(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 part;
    s32 size;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 15) {
        part = (frame << 12) / 15;
        size = part * 0xC00 >> 12;
    } else {
        frame -= 15;
        if (frame < 110) {
            size = 0xC00;
        } else {
            frame -= 110;
            if (frame < 60) {
                part = (frame << 12) / 60;
                size = (0x1000 - part) * 0xC00 >> 12;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    odin_lance_centre_matrix.m[0][0] = odin_lance_centre_matrix.m[1][1] = odin_lance_centre_matrix.m[2][2] = size;
    CompMatrix(&odin_lance_view_matrix, &odin_lance_centre_matrix, odin_lance_centre_work);
    SetRotMatrix(odin_lance_centre_work);
    SetTransMatrix(odin_lance_centre_work);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawOdinLanceDarkeningMesh(&odin_lance_centre_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_odin1 801B47E0 DrawOdinLanceSkyRay
 * WHAT IT DOES: Draws one ray of light out of the open sky.
 * HOW: A quad, dark at one end, that gets bright in five frames and dark in five. All rays have the tilt the summon's timetable gives.
 * Entry: nothing; the running task has the place, the turn (step), the size (valueC), the frame, and in its state the frame of the section it
 *        began in: the ray ends with the section. Exit: the packet pointer moves on.
 */
void DrawOdinLanceSkyRay(void)
{
    MovingEffectTask *task;
    POLY_G4 *quad;
    s32 frame;
    s32 part;

    task = &effect_tasks[current_effect_task];
    quad = battle_packet_pointer;
    frame = task->frame;
    if (frame < 5) {
        part = (frame << 12) / 5;
        quad->r2 = quad->r3 = part * 255 >> 12;
        quad->g2 = quad->g3 = part * 255 >> 12;
        quad->b2 = quad->b3 = part * 255 >> 12;
    } else {
        frame -= 5;
        if (frame < 5) {
            part = (frame << 12) / 5;
            quad->r2 = quad->r3 = (part * -255 >> 12) + 255;
            quad->g2 = quad->g3 = (part * -255 >> 12) + 255;
            quad->b2 = quad->b3 = (part * -255 >> 12) + 255;
        } else {
            task->state = -1;
            return;
        }
    }
    task->step.vz = odin_lance_ray_tilt;
    RotMatrixYXZ(&task->step, &odin_lance_sky_ray_work->matrix);
    odin_lance_sky_ray_work->matrix.t[0] = task->place.vx;
    odin_lance_sky_ray_work->matrix.t[1] = task->place.vy;
    odin_lance_sky_ray_work->matrix.t[2] = task->place.vz;
    odin_lance_sky_ray_work->scale.vx = odin_lance_sky_ray_work->scale.vy = odin_lance_sky_ray_work->scale.vz = task->valueC;
    ScaleMatrix(&odin_lance_sky_ray_work->matrix, &odin_lance_sky_ray_work->scale);
    CompMatrix(&odin_lance_view_matrix, &odin_lance_sky_ray_work->matrix, &odin_lance_sky_ray_work->matrix);
    SetRotMatrix(&odin_lance_sky_ray_work->matrix);
    SetTransMatrix(&odin_lance_sky_ray_work->matrix);
    odin_lance_sky_ray_work->depth = RotAverage4(&odin_lance_sky_ray_corners[0], &odin_lance_sky_ray_corners[1], &odin_lance_sky_ray_corners[2], &odin_lance_sky_ray_corners[3], (u32 *)&quad->x0, (u32 *)&quad->x1,
                                    (u32 *)&quad->x2, (u32 *)&quad->x3, &odin_lance_sky_ray_work->cue, &odin_lance_sky_ray_work->flag);
    if (!(odin_lance_sky_ray_work->flag & TOO_FAR_OUT)) {
        quad->tag = 0x08000000;
        setColour1(quad, 0x3A000000);
        setColour0(quad, 0x3A000000);
        AddPrim(&battle_frame->behind, quad);
        battle_packet_pointer = quad + 1;
    }
    if (!battle_paused) {
        task->frame++;
        if (task->frame + task->state >= 15) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_odin1 801B4A38 DrawOdinLanceFallRay
 * WHAT IT DOES: Draws one ray of light round the falling lance.
 * HOW: A triangle, bright at its point, that gets bright in five frames and dark in five.
 * Entry: nothing; the running task has the place, the turn (step), the size (valueC), half the width at the far end (stepC), the frame, and in
 *        its state the frame of the section it began in: the ray ends with the section. Exit: the packet pointer moves on.
 */
void DrawOdinLanceFallRay(void)
{
    MovingEffectTask *task;
    POLY_G3 *triangle;
    s32 frame;
    s32 part;

    task = &effect_tasks[current_effect_task];
    triangle = battle_packet_pointer;
    frame = task->frame;
    if (frame < 5) {
        part = (frame << 12) / 5;
        triangle->r0 = part * 255 >> 12;
        triangle->g0 = part * 255 >> 12;
        triangle->b0 = part * 255 >> 12;
    } else {
        frame -= 5;
        if (frame < 5) {
            part = (frame << 12) / 5;
            triangle->r0 = (part * -255 >> 12) + 255;
            triangle->g0 = (part * -255 >> 12) + 255;
            triangle->b0 = (part * -255 >> 12) + 255;
        } else {
            task->state = -1;
            return;
        }
    }
    RotMatrixYXZ(&task->step, &odin_lance_fall_ray_work->matrix);
    odin_lance_fall_ray_work->matrix.t[0] = task->place.vx;
    odin_lance_fall_ray_work->matrix.t[1] = task->place.vy;
    odin_lance_fall_ray_work->matrix.t[2] = task->place.vz;
    odin_lance_fall_ray_work->scale.vx = odin_lance_fall_ray_work->scale.vy = odin_lance_fall_ray_work->scale.vz = task->valueC;
    ScaleMatrix(&odin_lance_fall_ray_work->matrix, &odin_lance_fall_ray_work->scale);
    CompMatrix(&odin_lance_view_matrix, &odin_lance_fall_ray_work->matrix, &odin_lance_fall_ray_work->matrix);
    SetRotMatrix(&odin_lance_fall_ray_work->matrix);
    SetTransMatrix(&odin_lance_fall_ray_work->matrix);
    odin_lance_fall_ray_corners[1].vz = -task->stepC;
    odin_lance_fall_ray_corners[2].vz = task->stepC;
    odin_lance_fall_ray_work->depth = RotTransPers3(&odin_lance_fall_ray_corners[0], &odin_lance_fall_ray_corners[1], &odin_lance_fall_ray_corners[2], (u32 *)&triangle->x0, (u32 *)&triangle->x1,
                                      (u32 *)&triangle->x2, &odin_lance_fall_ray_work->cue, &odin_lance_fall_ray_work->flag);
    if (!(odin_lance_fall_ray_work->flag & TOO_FAR_OUT)) {
        triangle->tag = 0x06000000;
        triangle->code = 0x32;
        setColour1(triangle, 0x32000000);
        setColour2(triangle, 0x32000000);
        AddPrim(&battle_frame->behind, triangle);
        battle_packet_pointer = triangle + 1;
    }
    if (!battle_paused) {
        task->frame++;
        if (task->frame + task->state >= 25) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_odin1 801B4DBC FlashOdinLanceLightning
 * WHAT IT DOES: A task that lets lightning light up the whole view at the frames of a table.
 * HOW: Each flash is a clear tile behind everything, bright in its first frame, half as bright in its second.
 * Entry: nothing; the running task counts the frames, and its state is the next flash. Exit: nothing.
 */
void FlashOdinLanceLightning(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (odin_lance_lightning_times[task->state] == -1) {
        if (!odin_lance_lightning_brightness) {
            task->state = -1;
            return;
        }
    } else if (task->frame == odin_lance_lightning_times[task->state]) {
        odin_lance_lightning_brightness = 0xFFFF;
        task->state++;
    }
    if (odin_lance_lightning_brightness) {
        odin_lance_lightning_tiles[odin_lance_lightning_side].r0 = odin_lance_lightning_tiles[odin_lance_lightning_side].g0 = odin_lance_lightning_tiles[odin_lance_lightning_side].b0 = odin_lance_lightning_brightness >> 8;
        AddPrim(&battle_frame->behind, &odin_lance_lightning_tiles[odin_lance_lightning_side]);
        odin_lance_lightning_side ^= 1;
        odin_lance_lightning_brightness -= 0x8000;
        if (odin_lance_lightning_brightness < 0) {
            odin_lance_lightning_brightness = 0;
        }
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_odin1 801B4F30 LightOdinLanceStage
 * WHAT IT DOES: A task that brings the stage from the dark through white back to its own colours, for 65 frames.
 * HOW: One number goes from dark (above 0) to white (below 0) in 15 frames, stays for ten, and goes to 0 in 40.
 * Entry: nothing; the running task counts the frames. Exit: the stage's colour and how far it goes to it.
 */
void LightOdinLanceStage(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 part;
    s32 level;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        frame = task->frame;
        if (frame < 15) {
            part = (frame << 12) / 15;
            level = (part * -0x1FF0 >> 12) + 0xFF0;
        } else {
            frame -= 15;
            if (frame < 10) {
                level = -0x1000;
            } else {
                frame -= 10;
                if (frame >= 40) {
                    stage_fade_level = 0;
                    task->state = -1;
                    return;
                }
                part = (frame << 12) / 40;
                level = (part * 0x1000 >> 12) - 0x1000;
            }
        }
        if (level > 0) {
            stage_colour_red = 16;
            stage_colour_green = 16;
            stage_colour_blue = 0;
            stage_fade_level = level;
        } else {
            stage_colour_red = 255;
            stage_colour_green = 255;
            stage_colour_blue = 255;
            stage_fade_level = -level;
        }
        if (!battle_paused) {
            task->frame++;
        }
    }
}
