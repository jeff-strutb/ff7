/* The orb of an attack of the last battle: the flash when it bursts, the sparks and bolts around it, and the dust below it. */
#include "orb_beam.h"

/*
 * @routine m_lasboss 801B1288 FlashLasboss1Screen
 * WHAT IT DOES: A task that flashes the whole picture, white at first, then red.
 * HOW: Red goes down over 60 frames, green and blue over 20.
 * Entry: nothing. Exit: nothing.
 */
void FlashLasboss1Screen(void)
{
    ShownEffectTask *task;
    s16 red;
    s16 rest;

    task = RUNNING_TASK;
    red = (60 - task->frame) * 4;
    rest = (60 - task->frame * 3) * 4;
    if (rest < 0) {
        rest = 0;
    }
    battle_packet_pointer = AddScreenColour(red, rest, rest);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 60) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_lasboss 801B1344 DrawLasboss1OrbSpark
 * WHAT IT DOES: A task that draws and moves one spark that flies into the orb.
 * HOW: Straight on for ten frames, always with the same picture.
 * Entry: nothing; the running task has the place and the step. Exit: nothing.
 */
void DrawLasboss1OrbSpark(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    PlaceScaledBillboard(&task->place, 0x1000, 0);
    DRAW_SPRITE(lasboss1_orb_spark_request, lasboss1_next_packet);
    if (!battle_paused) {
        task->place.vx += task->stepX;
        task->place.vy += task->stepY;
        task->place.vz += task->stepZ;
        task->frame++;
        if (task->frame == 10) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_lasboss 801B14D4 DrawLasboss1Bolt
 * WHAT IT DOES: A task that draws one bolt.
 * HOW: Three times as large as its picture and with the turn of the task before the camera. It runs through its animation once.
 * Entry: nothing; the running task has the place and the turn. Exit: nothing.
 */
void DrawLasboss1Bolt(void)
{
    MATRIX turn;
    MATRIX matrix;
    SVECTOR unused;             /* the original leaves room for it */
    s32 flag;
    ShownEffectTask *task;
    s16 i;

    task = RUNNING_TASK;
    for (i = 0; i < 3; i++) {
        matrix.m[0][i] = matrix.m[1][i] = matrix.m[2][i] = 0;
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&task->place, (VECTOR *)matrix.t, &flag);
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = 0x3000;
    RotMatrixYXZ((SVECTOR *)&task->stepX, &turn);
    MulMatrix(&matrix, &turn);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    lasboss1_bolt_request.frame = task->frame;
    DRAW_SPRITE(lasboss1_bolt_request, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == lasboss1_bolt_frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_lasboss 801B1620 DrawLasboss1Orb
 * WHAT IT DOES: A task that draws the orb and starts the sparks and bolts around it.
 * HOW: It grows for 70 frames and shrinks for 40. In the first 60, two sparks in each frame begin ten steps away and fly into the middle; and
 *      one time in four a bolt with a hit picture stands somewhere on its edge.
 * Entry: nothing; the running task has the place and the size. Exit: the tasks it starts.
 */
void DrawLasboss1Orb(void)
{
    SVECTOR turn;
    SVECTOR place;
    MATRIX matrix;
    s32 flag;
    ShownEffectTask *task;
    ShownEffectTask *made;
    s16 i;
    s16 angle;
    s16 distance;

    task = RUNNING_TASK;
    PlaceScaledBillboard(&task->place, task->valueD, -400);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(lasboss1_orb_request, lasboss1_next_packet);
    if (!battle_paused) {
        if (task->frame < 60) {
            for (i = 0; i < 2; i++) {
                made = START_TASK(DrawLasboss1OrbSpark);
                made->place.vx = task->place.vx;
                made->place.vy = task->place.vy;
                made->place.vz = task->place.vz;
                turn.vx = rand() % 1600 - 800;
                turn.vy = rand() % 1600 - 800;
                turn.vz = 0;
                RotMatrixZYX(&turn, &matrix);
                matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                SetRotMatrix(&matrix);
                SetTransMatrix(&matrix);
                RotTransSV(&lasboss1_orb_spark_step, (SVECTOR *)&made->stepX, &flag);
                made->place.vx += -made->stepX * 10;
                made->place.vy += -made->stepY * 10;
                made->place.vz += -made->stepZ * 10;
            }
            if (!(rand() % 4)) {
                angle = rand() % 0x1000;
                distance = task->valueD / 5 + 200;
                place.vx = task->place.vx + (rcos(angle) * distance >> 12);
                place.vy = task->place.vy + (rsin(angle) * distance >> 12);
                place.vz = task->place.vz;
                made = START_TASK(DrawLasboss1Bolt);
                made->place.vx = place.vx;
                made->place.vy = place.vy;
                made->place.vz = place.vz;
                made->stepX = 0;
                made->stepY = 0;
                made->stepZ = rand() % 800 + 0x670;
                made = START_TASK(DrawLasboss1HitPicture);
                made->place.vx = place.vx;
                made->place.vy = place.vy;
                made->place.vz = place.vz;
            }
        }
        if (task->frame < 70) {
            task->valueD += 80;
        } else {
            task->valueD -= 40;
        }
        task->frame++;
        if (task->frame == 110) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_lasboss 801B1A1C DrawLasboss1Dust
 * WHAT IT DOES: A task that draws one puff of dust that circles around a place and rises.
 * HOW: The circle gets wider and the puff rises faster in every frame. It runs through its animation once.
 * Entry: nothing; the running task has the middle, the angle, the distance and the size. Exit: nothing.
 */
void DrawLasboss1Dust(void)
{
    SVECTOR place;
    ShownEffectTask *task;

    task = RUNNING_TASK;
    place.vx = task->place.vx + (rsin(task->valueC) * task->valueD >> 12);
    place.vz = task->place.vz + (rcos(task->valueC) * task->valueD >> 12);
    place.vy = task->place.vy;
    PlaceScaledBillboard(&place, task->stepD, 0);
    lasboss1_dust_request.frame = task->frame;
    DRAW_SPRITE(lasboss1_dust_request, lasboss1_next_packet);
    if (!battle_paused) {
        task->place.vy += task->stepY;
        task->valueC -= 64;
        task->valueD += 40;
        task->stepY -= 40;
        task->frame++;
        if (task->frame == lasboss1_dust_animation.frames) {
            task->state = -1;
        }
    }
}
