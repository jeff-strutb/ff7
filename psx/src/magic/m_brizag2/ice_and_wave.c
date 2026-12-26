/* The ice of the spell Ice 3 on all targets: what grows over the ground, the block that falls on it, and the wave that runs out from there. */
#include "ice3_all.h"

#define GROWING_FRAMES 18
#define GROUND_BREAKS_FRAME 36
#define BLOCK_BREAKS_FRAME 2

/*
 * @routine m_brizag2 801B3844 RunIce3AllGroundIce
 * WHAT IT DOES: Grows the ice over the ground and lets it break.
 * HOW: It grows for 18 frames and stands until frame 36, then its pieces are drawn in place of the model. Ends at 50.
 * Entry: nothing; the running task holds place, size and growth. Exit: the packet pointer moves on.
 */
void RunIce3AllGroundIce(void)
{
    SVECTOR turn;
    MATRIX world;
    VECTOR scale;
    Ice3Task *task;
    IceWork *work;

    task = RUNNING(Ice3Task);
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &world);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->size;
    ScaleMatrix(&world, &scale);
    work = (IceWork *)FAST_RAM;
    work->model = ice3_all_ground_model;
    work->order = battle_frame->depths;
    work->depthShift = 12;
    work->packet = ice3_all_next_packet;
    work->alwaysZero = 0;
    SetFarColor(0, 0, 0);
    if (task->frame < GROUND_BREAKS_FRAME) {
        CompMatrix(&battle_camera_matrix, &world, &world);
        SetRotMatrix(&world);
        SetTransMatrix(&world);
        ice3_all_next_packet = DrawIce3AllMesh(work, 0);
    } else {
        CompMatrix(&battle_camera_matrix, &world, &work->camera);
        work->pieces = ice3_all_ground_pieces;
        ice3_all_next_packet = DrawIce3AllPieces(work, 0);
    }
    if (task->frame >= 50) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame < GROWING_FRAMES) {
            task->size += task->growth;
        }
        task->frame++;
    }
}

/*
 * @routine m_brizag2 801B3A1C RunIce3AllBlock
 * WHAT IT DOES: Lets the block of ice fall on the targets and break.
 * HOW: It falls for two frames, then its pieces are drawn in place of the model. Ends at 16.
 * Entry: nothing; the running task holds place, size, how far off its place the block is, and its speed. Exit: the packet pointer moves on.
 */
void RunIce3AllBlock(void)
{
    SVECTOR turn;
    MATRIX world;
    VECTOR scale;
    Ice3Task *task;
    IceWork *work;

    task = RUNNING(Ice3Task);
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &world);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy + task->distance;
    world.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->size;
    ScaleMatrix(&world, &scale);
    work = (IceWork *)FAST_RAM;
    work->model = ice3_all_block_model;
    work->order = battle_frame->depths;
    work->depthShift = 12;
    work->packet = ice3_all_next_packet;
    work->alwaysZero = 0;
    SetFarColor(0, 0, 0);
    if (task->frame < BLOCK_BREAKS_FRAME) {
        CompMatrix(&battle_camera_matrix, &world, &world);
        SetRotMatrix(&world);
        SetTransMatrix(&world);
        ice3_all_next_packet = DrawIce3AllMesh(work, 0);
    } else {
        CompMatrix(&battle_camera_matrix, &world, &work->camera);
        work->pieces = ice3_all_block_pieces;
        ice3_all_next_packet = DrawIce3AllPieces(work, 0);
    }
    if (task->frame >= 16) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame < BLOCK_BREAKS_FRAME) {
            task->distance += task->speed;
        }
        task->frame++;
    }
}

/*
 * @routine m_brizag2 801B3BFC RunIce3AllWave
 * WHAT IT DOES: Draws the wave that runs out over the ground where the block broke.
 * HOW: The model lies flat and grows with each frame. From frame 4 on it goes to black. Ends at 12.
 * Entry: nothing; the running task holds place, size and growth. Exit: the packet pointer moves on.
 */
void RunIce3AllWave(void)
{
    SVECTOR turn;
    MATRIX world;
    VECTOR scale;
    Ice3Task *task;
    ModelDrawRequest *request;

    task = RUNNING(Ice3Task);
    turn.vx = -0x400;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &world);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->size;
    ScaleMatrix(&world, &scale);
    CompMatrix(&battle_camera_matrix, &world, &world);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    request = (ModelDrawRequest *)FAST_RAM;
    request->model = ice3_all_wave_model;
    request->flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (task->frame >= 4) {
        request->fade = (task->frame - 4) * 512;
    }
    SetFarColor(0, 0, 0);
    ice3_all_next_packet = DrawEffectModel(request, battle_frame->depths, 12, ice3_all_next_packet);
    if (task->frame >= 12) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->size += task->growth;
        task->frame++;
    }
}
