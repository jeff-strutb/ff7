/* What rises from the ground and the slab: dust, smoke that is blown outwards, and clods that fall off the slab. */
#include "titan.h"

/* Working memory of a puff of smoke, in the fast RAM. */
typedef struct {
    MATRIX matrix;              /* 00 */
    MATRIX tilt;                /* 20 */
    VECTOR scale;               /* 40 */
} SmokeWork;

#define SMOKE_WORK ((SmokeWork *)0x1F800000)

/*
 * @routine m_titan 801B30F8 DrawTitanDustTask
 * WHAT IT DOES: Draws one puff of dust.
 * HOW: An animated sprite that stands still, drawn a little nearer than it is. The task ends with the sprite's last frame.
 * Entry: nothing; the running task holds the place and the size. Exit: the packet pointer moves on.
 */
void DrawTitanDustTask(void)
{
    ShownEffectTask *puff;

    puff = RUNNING_TASK;
    PlaceScaledBillboard(&puff->place, puff->valueC, -128);
    titan_dust_request.frame = puff->frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&titan_dust_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        puff->frame++;
        if (puff->frame >= titan_dust_animation.frames) {
            puff->state = -1;
        }
    }
}

/*
 * @routine m_titan 801B31B8 RaiseTitanDust
 * WHAT IT DOES: Raises five puffs of dust round the middle of the scene.
 * HOW: Each lies on the ground in a random direction, 500 to 1999 from the middle, and has a random size.
 * Entry: nothing. Exit: nothing.
 */
void RaiseTitanDust(void)
{
    VECTOR *place;
    s32 *flag;
    SVECTOR *offset;
    ShownEffectTask *puff;
    s32 radius;
    s32 angle;
    s32 i;

    place = (VECTOR *)0x1F800300;
    flag = (s32 *)(place + 1);
    offset = (SVECTOR *)(flag + 1);
    SetRotMatrix(&titan_scene_matrix);
    SetTransMatrix(&titan_scene_matrix);
    offset->vy = 0;
    for (i = 0; i < 5; i++) {
        puff = START_TASK(DrawTitanDustTask);
        radius = rand() % 1500 + 500;
        angle = rand() & 0xFFF;
        offset->vx = radius * rsin(angle) >> 12;
        offset->vz = radius * rcos(angle) >> 12;
        RotTrans(offset, place, flag);
        puff->place.vx = place->vx;
        puff->place.vy = place->vy;
        puff->place.vz = place->vz;
        puff->valueC = rand() % 0x5000 + 0x3000;
    }
}

/*
 * @routine m_titan 801B37B0 DrawTitanSmokeTask
 * WHAT IT DOES: Draws one puff of the smoke that the falling slab blows out.
 * HOW: An animated sprite that stands along its own direction and is tilted out of the ground, but always shows its face to the camera. The task
 *      ends with the sprite's last frame.
 * Entry: nothing; the running task holds the place, the direction, the size and the tilt. Exit: the packet pointer moves on.
 */
void DrawTitanSmokeTask(void)
{
    MovingEffectTask *puff;

    puff = &effect_tasks[current_effect_task];
    BuildDirectionMatrix(&puff->step, &SMOKE_WORK->matrix);
    titan_smoke_tilt.vx = puff->stepC;
    RotMatrixYXZ(&titan_smoke_tilt, &SMOKE_WORK->tilt);
    MulMatrix(&SMOKE_WORK->matrix, &SMOKE_WORK->tilt);
    SMOKE_WORK->matrix.t[0] = puff->place.vx;
    SMOKE_WORK->matrix.t[1] = puff->place.vy;
    SMOKE_WORK->matrix.t[2] = puff->place.vz;
    CompMatrix(&battle_camera_matrix, &SMOKE_WORK->matrix, &SMOKE_WORK->matrix);
    OrthonormalizeFromSecondColumn(&SMOKE_WORK->matrix);
    SMOKE_WORK->scale.vx = SMOKE_WORK->scale.vy = SMOKE_WORK->scale.vz = puff->valueC;
    ScaleMatrix(&SMOKE_WORK->matrix, &SMOKE_WORK->scale);
    SetRotMatrix(&SMOKE_WORK->matrix);
    SetTransMatrix(&SMOKE_WORK->matrix);
    titan_smoke_request.frame = puff->frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&titan_smoke_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        puff->frame++;
        if (puff->frame >= titan_smoke_animation.frames) {
            puff->state = -1;
        }
    }
}

/*
 * @routine m_titan 801B391C BlowTitanSmokeTask
 * WHAT IT DOES: Blows smoke out from under the slab when it has fallen.
 * HOW: Ten puffs in each of six frames. Each begins near a random corner of the pit, moved by up to 300 along x and z, and points away from the
 *      pit's middle. Its size and its tilt are random.
 * Entry: nothing; the running task holds the slab's place and counts the frames. Exit: nothing.
 */
void BlowTitanSmokeTask(void)
{
    MovingEffectTask *task;
    MovingEffectTask *puff;
    MATRIX *matrix;
    VECTOR *place;
    SVECTOR *offset;
    SVECTOR *corners;
    SVECTOR *corner;
    s32 flag;
    s32 count;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        matrix = (MATRIX *)0x1F800000;
        place = (VECTOR *)(matrix + 1);
        offset = (SVECTOR *)(place + 1);
        corners = titan_pit_corners;
        count = titan_pit_mesh[0] / 8;
        RotMatrixYXZ(&titan_pit_angles, matrix);
        matrix->t[0] = task->place.vx;
        matrix->t[1] = task->place.vy;
        matrix->t[2] = task->place.vz;
        CompMatrix(&titan_scene_matrix, matrix, matrix);
        ScaleMatrix(matrix, &titan_pit_scale);
        SetRotMatrix(matrix);
        SetTransMatrix(matrix);
        for (i = 0; i < 10; i++) {
            puff = &effect_tasks[StartEffectTask(DrawTitanSmokeTask)];
            corner = corners + rand() % count;
            offset->vx = corner->vx - 300 + rand() % 600;
            offset->vy = 0;
            offset->vz = corner->vz - 300 + rand() % 600;
            if (!titan_scene_turn.vy) {
                puff->step.vx = offset->vx;
                puff->step.vy = 0;
                puff->step.vz = -offset->vz;
            } else {
                puff->step.vx = -offset->vx;
                puff->step.vy = 0;
                puff->step.vz = offset->vz;
            }
            RotTrans(offset, place, &flag);
            puff->place.vx = place->vx;
            puff->place.vy = place->vy;
            puff->place.vz = place->vz;
            puff->valueC = rand() % 0x2800 + 0x2800;
            puff->stepC = -(rand() % 512 + 512);
        }
        task->frame++;
        if (task->frame >= 6) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_titan 801B3C2C DrawTitanClodTask
 * WHAT IT DOES: Draws and moves one clod of earth that falls off the slab.
 * HOW: It falls 20 faster in each frame, turns, and bounces off the ground with a quarter of its speed. Solid for ten frames, then half clear and
 *      faded more and more for five.
 * Entry: nothing; the running task is the clod. Exit: the packet pointer moves on.
 */
void DrawTitanClodTask(void)
{
    ClodTask *clod;
    SVECTOR *turn;
    MATRIX *matrix;
    VECTOR *scale;
    s32 frame;

    clod = (ClodTask *)&effect_tasks[current_effect_task];
    turn = (SVECTOR *)0x1F800000;
    matrix = (MATRIX *)(turn + 1);
    scale = (VECTOR *)(matrix + 1);
    if (!battle_paused) {
        clod->turnX += clod->turnStepX;
        clod->turnY += clod->turnStepY;
        clod->turnZ += clod->turnStepZ;
        clod->place.vx += clod->step.vx;
        clod->place.vy += clod->step.vy;
        if (clod->place.vy > 0) {
            clod->place.vy = -clod->place.vy;
            clod->step.vy = -clod->step.vy >> 2;
        }
        clod->step.vy += 20;
    }
    frame = clod->frame;
    if (frame < 10) {
        titan_clod_request.flags = DRAW_OWN_SHADE;
        titan_clod_request.fade = 0;
    } else {
        frame -= 10;
        if (frame < 5) {
            titan_clod_request.flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
            titan_clod_request.fade = frame * 0x800 / 5 + 0x800;
        } else {
            clod->state = -1;
            return;
        }
    }
    turn->vx = clod->turnX * 16;
    turn->vy = clod->turnY * 16;
    turn->vz = clod->turnZ * 16;
    RotMatrixYXZ(turn, matrix);
    scale->vx = scale->vy = scale->vz = clod->size;
    ScaleMatrix(matrix, scale);
    matrix->t[0] = clod->place.vx;
    matrix->t[1] = clod->place.vy;
    matrix->t[2] = clod->place.vz;
    CompMatrix(&battle_camera_matrix, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&titan_clod_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        clod->frame++;
    }
}

/*
 * @routine m_titan 801B40A0 RaiseTitanSlabDustTask
 * WHAT IT DOES: Raises thirty puffs of dust round the slab as it comes loose.
 * HOW: Each begins at a random corner of the pit and has a random size.
 * Entry: nothing; the running task holds the slab's place. It ends at once. Exit: nothing.
 */
void RaiseTitanSlabDustTask(void)
{
    ShownEffectTask *task;
    ShownEffectTask *puff;
    MATRIX *matrix;
    VECTOR *place;
    s32 *flag;
    SVECTOR *corners;
    s32 count;
    s32 i;

    task = RUNNING_TASK;
    matrix = (MATRIX *)0x1F800000;
    place = (VECTOR *)(matrix + 1);
    flag = (s32 *)(place + 1);
    count = titan_pit_mesh[0] / 8;
    corners = (SVECTOR *)&titan_pit_mesh[1];
    titan_slab_dust_matrix.t[0] = task->place.vx;
    titan_slab_dust_matrix.t[1] = task->place.vy;
    titan_slab_dust_matrix.t[2] = task->place.vz;
    CompMatrix(&titan_scene_matrix, &titan_slab_dust_matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    for (i = 0; i < 30; i++) {
        puff = START_TASK(DrawTitanDustTask);
        RotTrans(corners + rand() % count, place, flag);
        puff->place.vx = place->vx;
        puff->place.vy = place->vy;
        puff->place.vz = place->vz;
        puff->valueC = rand() % 0x1000 + 0x2000;
    }
    task->state = -1;
}
