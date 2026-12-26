/* The light that gathers at the eye before Emerald Beam: the flash, the balls and the lines. */
/* @build old late */
#include "emerald_beam.h"

#define PALE 128
#define FLASH_FADE_STEP 819
#define LARGEST 0x7000                  /* the size of the flash and the length of a line */

extern s32 emerald_flash_model[];
extern s32 emerald_ball_model[];
extern VECTOR emerald_line_axis;
extern SpriteFrameRequest emerald_line_request;

/*
 * @routine m_wep3 801B0510 DrawEmeraldBeamFlash
 * WHAT IT DOES: Draws the flash at the eye when the first shot is near.
 * HOW: It faces the camera and grows faster in every frame, up to 7 times its size. It goes dark from frame 1 on and ends after frame 6. While the
 *      battle is paused it is drawn but does not go on.
 * Entry: nothing; the running task is the flash: valueC is its size. Exit: the packet pointer moves on.
 */
void DrawEmeraldBeamFlash(void)
{
    s32 spare[18];              /* never used; the original keeps room for it */
    MovingEffectTask *flash;
    ModelDrawRequest *request;

    flash = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&flash->place, flash->valueC, -(flash->valueC >> 4));
    request = (ModelDrawRequest *)0x1F800000;
    request->model = emerald_flash_model;
    request->flags = DRAW_HALF_CLEAR | DRAW_OWN_SHADE;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (flash->frame > 0) {
        request->fade = (flash->frame - 1) * FLASH_FADE_STEP;
    }
    SetFarColor(0, 0, 0);
    emerald_beam_packets = DrawEffectModel(request, battle_frame->depths, 12, emerald_beam_packets);
    if (flash->frame >= 6) {
        flash->state = -1;
    }
    if (!battle_paused) {
        flash->valueC += flash->stepC;
        if (flash->valueC > LARGEST) {
            flash->valueC = LARGEST;
        }
        flash->stepC += flash->stepC >> 3;
        flash->frame++;
    }
}

/*
 * @routine m_wep3 801B0B4C DrawEmeraldBeamLine
 * WHAT IT DOES: Draws one line of light that shoots out of the eye.
 * HOW: The sprite is turned from its own axis to the line's direction. The line gets wider for 5 frames and then narrower, and longer all the time.
 *      It ends after frame 10. While the battle is paused it is drawn but does not go on.
 * Entry: nothing; the running task is the line. Exit: the packet pointer moves on.
 */
void DrawEmeraldBeamLine(void)
{
    MATRIX matrix;
    VECTOR scale;
    VECTOR direction;
    VECTOR axis;
    BeamLineTask *line;

    line = (BeamLineTask *)&effect_tasks[current_effect_task];
    direction = line->direction;
    BuildAxisAngleMatrix(AngleBetweenVectors(&emerald_line_axis, &direction, &axis), &matrix, &axis);
    matrix.t[0] = emerald_beam_eye.vx;
    matrix.t[1] = emerald_beam_eye.vy;
    matrix.t[2] = emerald_beam_eye.vz;
    scale.vx = scale.vz = line->width;
    scale.vy = line->length;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    emerald_beam_packets = DrawEffectSpriteFrame(&emerald_line_request, battle_frame->depths, 12, emerald_beam_packets);
    if (line->frame >= 10) {
        line->state = -1;
    }
    if (!battle_paused) {
        if (line->frame < 5) {
            line->width += line->widthStep;
        } else {
            line->width -= line->widthStep;
            line->widthStep += line->widthStep >> 5;
            if (line->width < 0) {
                line->width = 0;
            }
        }
        line->length += line->lengthStep;
        line->lengthStep += line->lengthStep >> 5;
        if (line->length > LARGEST) {
            line->length = LARGEST;
        }
        line->frame++;
    }
}

/*
 * @routine m_wep3 801B0D34 DrawEmeraldBeamBall
 * WHAT IT DOES: Draws one of the balls of light that gather at the eye.
 * HOW: It waits its own number of frames first. It turns about x and z, slower in every frame, and grows until its last growing frame. It fades from
 *      frame 36 on and ends after frame 44. While the battle is paused it is drawn but does not go on.
 * Entry: nothing; the running task is the ball: target is its wait, step.vx and step.vz are its turns, step.vy and step.pad what they change by,
 *        valueC its size and otherActor the frame in which it stops growing. Exit: the packet pointer moves on.
 */
void DrawEmeraldBeamBall(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    MovingEffectTask *ball;
    ModelDrawRequest *request;

    ball = &effect_tasks[current_effect_task];
    if (ball->target > 0) {
        if (!battle_paused) {
            ball->target--;
        }
    } else {
        turn.vx = ball->step.vx;
        turn.vy = 0;
        turn.vz = ball->step.vz;
        RotMatrix(&turn, &matrix);
        matrix.t[0] = ball->place.vx;
        matrix.t[1] = ball->place.vy;
        matrix.t[2] = ball->place.vz;
        scale.vx = scale.vy = scale.vz = ball->valueC;
        ScaleMatrix(&matrix, &scale);
        CompMatrix(&battle_camera_matrix, &matrix, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        request = (ModelDrawRequest *)0x1F800000;
        request->model = emerald_ball_model;
        request->flags = DRAW_HALF_CLEAR;
        request->textureScroll = 0;
        request->fade = PALE;
        request->texturePage = 32;
        request->palette = 0;
        if (ball->frame >= 36) {
            request->fade = PALE - (ball->frame - 36) * 16;
        }
        emerald_beam_packets = DrawEffectModel(request, battle_frame->depths, 12, emerald_beam_packets);
        if (ball->frame >= 44) {
            ball->state = -1;
        }
        if (!battle_paused) {
            ball->step.vx += ball->step.vy;
            ball->step.vz += ball->step.pad;
            ball->step.vy--;
            if (ball->step.vy <= 0) {
                ball->step.vy = 1;
            }
            ball->step.pad--;
            if (ball->step.pad <= 0) {
                ball->step.pad = 1;
            }
            if (ball->frame < ball->otherActor) {
                ball->valueC += ball->stepC;
            }
            ball->frame++;
        }
    }
}

/*
 * @routine m_wep3 801B1514 StartEmeraldBeamLines
 * WHAT IT DOES: Starts the lines of light around the eye.
 * HOW: For 27 frames one to four lines begin in every frame, the most in the middle of that time. Each goes in a direction of its own and grows by
 *      its own step. Nothing happens while the battle is paused.
 * Entry: nothing. Exit: the lines' tasks run.
 */
void StartEmeraldBeamLines(void)
{
    MovingEffectTask *task;
    BeamLineTask *line;
    s32 i, count, size, part;

    if (!battle_paused) {
        task = &effect_tasks[current_effect_task];
        if (task->frame < 13) {
            count = (task->frame >> 2) + 1;
        } else {
            count = (26 - task->frame >> 2) + 1;
        }
        if (count) {
            for (i = 0; i < count; i++) {
                line = (BeamLineTask *)&effect_tasks[StartEffectTask(DrawEmeraldBeamLine)];
                line->direction.vx = rand() % 0x1000 - 0x800;
                line->direction.vy = rand() % 0x1000 - 0x800;
                line->direction.vz = rand() % 0x800;
                VectorNormal(&line->direction, &line->direction);
                size = 0x17C0;
                part = rand() % 0xA00 + 0xA00;
                size = size * part >> 12;
                line->length = 0;
                line->width = 0;
                line->widthStep = size / 5;
                line->lengthStep = size / 5;
            }
        }
        if (task->frame >= 26) {
            task->state = -1;
        }
        task->frame++;
    }
}
