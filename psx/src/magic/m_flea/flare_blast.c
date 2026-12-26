/* The spell Flare: the parts of the blast. They all grow from nothing at the target, fade and end. */
#include "flare.h"

extern s32 flare_shell_model[];
extern s32 flare_ground_fire_model[];
extern TintedSpriteRequest flare_ball_request;
extern TintedSpriteRequest flare_ring_request;

/*
 * @routine m_flea 801B0074 DrawFlareShell
 * WHAT IT DOES: Draws a shell of fire round the blast.
 * HOW: Place, angle and size make a matrix; the request for the model is made in the fast RAM. It fades from frame 16 on and ends after
 *      frame 24.
 * Entry: nothing; the running task has the place, the angle and the size, and how both change. Exit: the packet pointer moves on.
 */
void DrawFlareShell(void)
{
    BlastTask *task;
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;

    task = THIS_TASK(BlastTask);
    turn.vx = 0;
    turn.vy = task->angle + task->firstAngle;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    WORK_REQUEST->model = flare_shell_model;
    WORK_REQUEST->flags = DRAW_HALF_CLEAR;
    WORK_REQUEST->textureScroll = 0;
    WORK_REQUEST->fade = MIDDLE_BRIGHTNESS;
    WORK_REQUEST->texturePage = 0x20;
    WORK_REQUEST->palette = 0;
    if (task->frame >= FADE_FRAME) {
        WORK_REQUEST->fade -= (task->frame - FADE_FRAME) * 16;
    }
    DRAW_MODEL(WORK_REQUEST, flare_packet_pointer);
    if (task->frame >= LAST_FRAME) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->size += task->growth;
        if (task->size < 0) {
            task->size = LARGEST_SIZE;
        }
        task->angle += task->spin;
        task->frame++;
    }
}

/*
 * @routine m_flea 801B0234 DrawFlareGroundFire
 * WHAT IT DOES: Draws the ring of fire on the ground.
 * HOW: As the shell, with another model and one angle. It fades from frame 16 on and ends after frame 24.
 * Entry: nothing; the running task has the place, the angle and the size, and how both change. Exit: the packet pointer moves on.
 */
void DrawFlareGroundFire(void)
{
    BlastTask *task;
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;

    task = THIS_TASK(BlastTask);
    turn.vx = 0;
    turn.vy = task->angle;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    WORK_REQUEST->model = flare_ground_fire_model;
    WORK_REQUEST->flags = DRAW_HALF_CLEAR;
    WORK_REQUEST->textureScroll = 0;
    WORK_REQUEST->fade = MIDDLE_BRIGHTNESS;
    WORK_REQUEST->texturePage = 0x20;
    WORK_REQUEST->palette = 0;
    if (task->frame >= FADE_FRAME) {
        WORK_REQUEST->fade -= (task->frame - FADE_FRAME) * 16;
    }
    DRAW_MODEL(WORK_REQUEST, flare_packet_pointer);
    if (task->frame >= LAST_FRAME) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->size += task->growth;
        if (task->size < 0) {
            task->size = LARGEST_SIZE;
        }
        task->angle += task->spin;
        task->frame++;
    }
}

/*
 * @routine m_flea 801B03EC DrawFlareGroundFireSlow
 * WHAT IT DOES: Draws the slower ring of fire on the ground.
 * HOW: The same model once more. It fades from frame 18 on and ends after frame 26.
 * Entry: nothing; the running task has the place, the angle and the size, and how both change. Exit: the packet pointer moves on.
 */
void DrawFlareGroundFireSlow(void)
{
    BlastTask *task;
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;

    task = THIS_TASK(BlastTask);
    turn.vx = 0;
    turn.vy = task->angle;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    WORK_REQUEST->model = flare_ground_fire_model;
    WORK_REQUEST->flags = DRAW_HALF_CLEAR;
    WORK_REQUEST->textureScroll = 0;
    WORK_REQUEST->fade = MIDDLE_BRIGHTNESS;
    WORK_REQUEST->texturePage = 0x20;
    WORK_REQUEST->palette = 0;
    if (task->frame >= 18) {
        WORK_REQUEST->fade -= (task->frame - 18) * 16;
    }
    DRAW_MODEL(WORK_REQUEST, flare_packet_pointer);
    if (task->frame >= 26) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->size += task->growth;
        if (task->size < 0) {
            task->size = LARGEST_SIZE;
        }
        task->angle += task->spin;
        task->frame++;
    }
}

/*
 * @routine m_flea 801B05A4 DrawFlareBall
 * WHAT IT DOES: Draws the ball of fire in the middle of the blast.
 * HOW: A sprite that grows. Its picture stays the first one for five frames, then steps once in each frame up to the sixteenth.
 * Entry: nothing; the running task has the place, the size and its growth, the picture and how much nearer it is drawn. Exit: the packet pointer
 *        moves on.
 */
void DrawFlareBall(void)
{
    BlastTask *task;
    u8 shade;
    SVECTOR unusedTurn;
    MATRIX unusedMatrix;
    VECTOR unusedScale;

    task = THIS_TASK(BlastTask);
    PlaceScaledBillboard(&task->place, task->size, -task->spin);
    shade = MIDDLE_BRIGHTNESS;
    if (task->frame >= FADE_FRAME) {
        shade -= (task->frame - FADE_FRAME) * 16;
    }
    flare_ball_request.colour.r = flare_ball_request.colour.g = flare_ball_request.colour.b = shade;
    flare_ball_request.frame = task->picture;
    DRAW_SPRITE(&flare_ball_request, flare_packet_pointer);
    if (task->frame >= LAST_FRAME) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->size += task->growth;
        if (task->size < 0) {
            task->size = LARGEST_SIZE;
        }
        if (task->frame > 4) {
            task->picture++;
        }
        if (task->picture > 15) {
            task->picture = 15;
        }
        task->frame++;
    }
}

/*
 * @routine m_flea 801B06F8 DrawFlareRing
 * WHAT IT DOES: Draws the wave of light on the ground.
 * HOW: The first picture of a sprite, laid flat, that grows. It fades from frame 16 on and ends after frame 24.
 * Entry: nothing; the running task has the place, the size and its growth. Exit: the packet pointer moves on.
 */
void DrawFlareRing(void)
{
    BlastTask *task;
    SVECTOR turn;
    VECTOR scale;
    MATRIX matrix;
    u8 shade;

    task = THIS_TASK(BlastTask);
    turn.vx = 0x400;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    shade = MIDDLE_BRIGHTNESS;
    if (task->frame >= FADE_FRAME) {
        shade -= (task->frame - FADE_FRAME) * 16;
    }
    flare_ring_request.colour.r = flare_ring_request.colour.g = flare_ring_request.colour.b = shade;
    flare_ring_request.frame = 0;
    DRAW_SPRITE(&flare_ring_request, flare_packet_pointer);
    if (task->frame >= LAST_FRAME) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->size += task->growth;
        if (task->size < 0) {
            task->size = LARGEST_SIZE;
        }
        task->frame++;
    }
}
