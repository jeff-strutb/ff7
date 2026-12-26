/* The beam of an attack of the last battle: the shell of the bursting orb, the beam, the rings that run along it and the pieces it throws up. */
#include "orb_beam.h"

/*
 * @routine m_lasboss 801B1B6C DrawLasboss1Debris
 * WHAT IT DOES: A task that draws and moves one piece that is thrown up.
 * HOW: It rises faster in every frame and runs through its animation once.
 * Entry: nothing; the running task has the place and the step. Exit: nothing.
 */
void DrawLasboss1Debris(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    PlaceScaledBillboard(&task->place, 0x2000, 0);
    lasboss1_debris_request.frame = task->frame;
    DRAW_SPRITE(lasboss1_debris_request, lasboss1_next_packet);
    if (!battle_paused) {
        task->place.vx += task->stepX;
        task->place.vy += task->stepY;
        task->place.vz += task->stepZ;
        task->stepY -= 50;
        task->frame++;
        if (task->frame == lasboss1_debris_animation.frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_lasboss 801B1C60 DrawLasboss1Shell
 * WHAT IT DOES: A task that draws the turning shell left when the orb bursts.
 * HOW: Six times the size of its model, for 60 frames. It turns about two axes at once.
 * Entry: nothing; the running task has the place. Exit: nothing.
 */
void DrawLasboss1Shell(void)
{
    MATRIX matrix;
    MATRIX view;
    SVECTOR turn;
    ShownEffectTask *task;

    task = RUNNING_TASK;
    turn.vx = task->frame << 8;
    turn.vy = task->frame << 8;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &matrix);
    ScaleMatrix(&matrix, &lasboss1_shell_scale);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(lasboss1_shell_request, lasboss1_next_packet);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 60) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_lasboss 801B1D88 RunLasboss1Spray
 * WHAT IT DOES: A task that throws up pieces at one place for ten frames.
 * HOW: One in every second frame, near the place and a little above the ground, away from the beam's end.
 * Entry: nothing; the running task has the place. Exit: the tasks it starts.
 */
void RunLasboss1Spray(void)
{
    ShownEffectTask *task;
    ShownEffectTask *made;

    task = RUNNING_TASK;
    if (!battle_paused) {
        if (!(task->frame % 2)) {
            made = START_TASK(DrawLasboss1Debris);
            made->place.vx = task->place.vx;
            made->place.vz = task->place.vz + rand() % 800 - 400;
            made->place.vy = -rand() % 400;
            made->stepX = 100;
            made->stepY = -400;
            made->stepZ = -400 - rand() % 200;
        }
        task->frame++;
        if (task->frame == 10) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_lasboss 801B1F04 DrawLasboss1Beam
 * WHAT IT DOES: A task that draws the beam while it grows longer.
 * HOW: Its model is stretched by 1600 more in each of 20 frames. In the first 15 a place 800 further along throws up pieces.
 * Entry: nothing; the running task has the place. Exit: the tasks it starts.
 */
void DrawLasboss1Beam(void)
{
    MATRIX matrix;
    MATRIX view;
    ShownEffectTask *task;
    ShownEffectTask *made;

    task = RUNNING_TASK;
    RotMatrixYXZ(&lasboss1_beam_turn, &matrix);
    lasboss1_beam_scale.vy = task->frame * 1600;
    ScaleMatrix(&matrix, &lasboss1_beam_scale);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(lasboss1_beam_request, lasboss1_next_packet);
    if (!battle_paused) {
        if (task->frame < 15) {
            made = START_TASK(RunLasboss1Spray);
            made->place.vx = 2000;
            made->place.vz = task->place.vz + task->frame * 800;
            made->place.vy = 0;
        }
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_lasboss 801B2098 DrawLasboss1Ring
 * WHAT IT DOES: A task that draws one ring and moves it along the beam.
 * HOW: Ten steps of 698. Its width is the same for all rings at a time and gets smaller at the end.
 * Entry: nothing; the running task has the place, lasboss1_ring_width the width. Exit: nothing.
 */
void DrawLasboss1Ring(void)
{
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    ShownEffectTask *task;

    task = RUNNING_TASK;
    RotMatrixYXZ(&lasboss1_ring_turn, &matrix);
    scale.vy = 0x5000;
    scale.vx = scale.vz = lasboss1_ring_width;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(lasboss1_ring_request, lasboss1_next_packet);
    if (!battle_paused) {
        task->place.vz += 698;
        task->frame++;
        if (task->frame == 10) {
            task->state = -1;
        }
    }
}
