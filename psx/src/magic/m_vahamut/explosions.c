/* The explosions the summon Bahamut ends with: flashes, balls of fire, blast waves and animated bursts. */
#include "bahamut_program.h"

#define BURST_FRAMES 16
#define BURST_RATE 512                  /* bursts in each frame, in 256ths */

extern ModelDrawRequest flash_request;
extern ModelDrawRequest blast_wave_request;
extern ModelDrawRequest fireball_request;
extern ModelWork *fireball_work;
extern SpriteAnimation *burst_frames[BURST_FRAMES];
extern SpriteFrameRequest burst_request;

/*
 * @routine m_vahamut 801B1C48 DrawBahamutLight
 * WHAT IT DOES: Draws one flash.
 * HOW: One flat model that is turned to the camera, drawn before everything else. It grows for four frames and fades out in four.
 * Entry: nothing; the running task holds its place and its size (valueC). Exit: the packet pointer moves on.
 */
void DrawBahamutLight(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 size;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 4) {
        size = frame * 0x1600 / 4 + 0x200;
        flash_request.fade = 0;
    } else {
        frame -= 4;
        if (frame < 4) {
            size = 0x1800;
            flash_request.fade = frame * 0x1000 / 4;
        } else {
            task->state = -1;
            return;
        }
    }
    size = size * task->valueC >> 12;
    PlaceBahamutBillboard(&task->place, size, 0);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&flash_request, &battle_frame->behind, 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_vahamut 801B1D60 TurnBahamutBlast
 * WHAT IT DOES: Makes a matrix from three angles, turned round y first, then x, then z.
 * HOW: Sony's routine makes the turn round y; the two others are multiplied in.
 * Entry: the angles, the matrix. Exit: the matrix's turn.
 */
void TurnBahamutBlast(SVECTOR *angles, MATRIX *matrix)
{
    SVECTOR turn;

    turn.vx = 0;
    turn.vy = angles->vy;
    turn.vz = 0;
    RotMatrixYXZ(&turn, matrix);
    RotMatrixX(angles->vx, matrix);
    RotMatrixZ(angles->vz, matrix);
}

/*
 * @routine m_vahamut 801B1DC0 DrawBahamutBlastRing
 * WHAT IT DOES: Draws and grows the blast wave of one explosion.
 * HOW: Solid for ten frames, then it fades out in five. Its growth loses a sixteenth in each frame.
 * Entry: nothing; the running task holds place, turn (step), size (valueC) and growth (stepC). Exit: the packet pointer moves on.
 */
void DrawBahamutBlastRing(void)
{
    MovingEffectTask *task;
    MATRIX *matrix;
    VECTOR *scale;
    s32 frame;

    task = &effect_tasks[current_effect_task];
    matrix = (MATRIX *)FAST_RAM;
    scale = (VECTOR *)(matrix + 1);
    frame = task->frame;
    if (frame < 10) {
        blast_wave_request.fade = 0;
    } else {
        frame -= 10;
        if (frame < 5) {
            blast_wave_request.fade = (frame << 12) / 5;
        } else {
            task->state = -1;
            return;
        }
    }
    scale->vx = scale->vy = scale->vz = task->valueC;
    TurnBahamutBlast(&task->step, matrix);
    matrix->t[0] = task->place.vx;
    matrix->t[1] = task->place.vy;
    matrix->t[2] = task->place.vz;
    ScaleMatrix(matrix, scale);
    CompMatrix(&summon_space, matrix, matrix);
    CompMatrix(&battle_camera_matrix, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&blast_wave_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->valueC += task->stepC;
        task->stepC = task->stepC * 15 >> 4;
        task->frame++;
    }
}

/*
 * @routine m_vahamut 801B1F70 DrawBahamutBlast
 * WHAT IT DOES: Draws and grows the ball of fire of one explosion.
 * HOW: Starts all orange and comes to its own colours in 15 frames, then it fades to black in ten. Its growth loses a sixteenth in each
 *      frame, and it turns slowly.
 * Entry: nothing; the running task holds place, turn (step), size (valueC) and growth (stepC). Exit: the packet pointer moves on.
 */
void DrawBahamutBlast(void)
{
    MovingEffectTask *task;
    s32 frame;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 15) {
        SetFarColor(255, 128, 0);
        fireball_request.fade = frame * -0x1000 / 15 + 0x1000;
    } else {
        frame -= 15;
        if (frame < 10) {
            SetFarColor(0, 0, 0);
            fireball_request.fade = (frame << 12) / 10;
        } else {
            task->state = -1;
            return;
        }
    }
    TurnBahamutBlast(&task->step, &fireball_work->matrix);
    fireball_work->matrix.t[0] = task->place.vx;
    fireball_work->matrix.t[1] = task->place.vy;
    fireball_work->matrix.t[2] = task->place.vz;
    fireball_work->scale.vx = fireball_work->scale.vy = fireball_work->scale.vz = task->valueC;
    ScaleMatrix(&fireball_work->matrix, &fireball_work->scale);
    CompMatrix(&summon_view, &fireball_work->matrix, &fireball_work->matrix);
    SetRotMatrix(&fireball_work->matrix);
    SetTransMatrix(&fireball_work->matrix);
    battle_packet_pointer = DrawEffectModel(&fireball_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->valueC += task->stepC;
        task->stepC = task->stepC * 15 >> 4;
        task->step.vy += 64;
        task->frame++;
    }
}

/*
 * @routine m_vahamut 801B2170 DrawBahamutBomb
 * WHAT IT DOES: Shows one animated burst, over sixteen frames.
 * HOW: A sprite turned to the camera; each frame is an animation of its own from a table.
 * Entry: nothing; the running task holds its place and its size (valueC). Exit: the packet pointer moves on.
 */
void DrawBahamutBomb(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, task->valueC, -256);
    burst_request.animation = burst_frames[task->frame];
    battle_packet_pointer = DrawEffectSpriteFrame(&burst_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= BURST_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_vahamut 801B2238 StartBahamutBombs
 * WHAT IT DOES: Lets bursts go off for fifteen frames.
 * HOW: Two in each frame, at random places round the targets and up to 4000 above the ground, with random sizes. The rate could also be a
 *      broken number: what is left over from the frames before is counted in 256ths.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void StartBahamutBombs(void)
{
    MovingEffectTask *task;
    MovingEffectTask *burst;
    SVECTOR *place;
    VECTOR *world;
    s32 *flag;
    s32 due;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        place = (SVECTOR *)FAST_RAM;
        world = (VECTOR *)(place + 1);
        flag = (s32 *)(world + 1);
        SetRotMatrix(&summon_space);
        SetTransMatrix(&summon_space);
        due = (task->frame * BURST_RATE & 0xFF) + BURST_RATE;
        while (due >= 256) {
            due -= 256;
            burst = &effect_tasks[StartEffectTask(DrawBahamutBomb)];
            place->vx = rand() % 8000 - 4000;
            place->vy = rand() % 4000 - 4000;
            place->vz = rand() % 10000 + 5000;
            RotTrans(place, world, flag);
            burst->place.vx = world->vx;
            burst->place.vy = world->vy;
            burst->place.vz = world->vz;
            burst->valueC = rand() % 0x3800 + 0x3000;
        }
        task->frame++;
        if (task->frame >= 15) {
            task->state = -1;
        }
    }
}
