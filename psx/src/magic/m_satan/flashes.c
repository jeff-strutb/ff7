/* The two flashes that go before the ground of Satan Slam changes. */
#include "satan_slam.h"

extern s32 satan_flash_model[];

/*
 * @routine m_satan 801B4F68 UpdateSatanSlamFlashes
 * WHAT IT DOES: Shows two flashes at the raised part of the ground, one to each side.
 * HOW: Their places go through the ground's matrix and the camera's, and then a little towards the camera, the more the bigger they
 *      are. The model always faces the camera. It grows for four frames and then halves its size in each. A place is copied with its
 *      fourth word, which lands in the size behind the matrix; that is not needed any more.
 * Entry: nothing; the running task holds the size and how fast it grows. Exit: the packet pointer moves on.
 */
void UpdateSatanSlamFlashes(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    VECTOR left;
    VECTOR right;
    VECTOR way;
    ShownEffectTask *task;
    ModelDrawRequest *request;
    s32 nearer;

    task = RUNNING_TASK;
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    left.vx = -870;
    left.vy = -1370;
    left.vz = -970;
    right.vx = 870;
    right.vy = -1370;
    right.vz = -970;
    scale.vx = scale.vy = scale.vz = task->stepX;
    ScaleMatrix(&matrix, &scale);
    ApplyMatrixLV(&satan_ground_space, &left, &left);
    ApplyMatrixLV(&satan_ground_space, &right, &right);
    left.vx += satan_ground_space.t[0];
    left.vy += satan_ground_space.t[1];
    left.vz += satan_ground_space.t[2];
    right.vx += satan_ground_space.t[0];
    right.vy += satan_ground_space.t[1];
    right.vz += satan_ground_space.t[2];
    ApplyMatrixLV(&battle_camera_matrix, &left, &left);
    ApplyMatrixLV(&battle_camera_matrix, &right, &right);
    left.vx += battle_camera_matrix.t[0];
    left.vy += battle_camera_matrix.t[1];
    left.vz += battle_camera_matrix.t[2];
    right.vx += battle_camera_matrix.t[0];
    right.vy += battle_camera_matrix.t[1];
    right.vz += battle_camera_matrix.t[2];
    nearer = -(task->stepX >> 3);
    VectorNormal(&left, &way);
    left.vx += nearer * way.vx >> 12;
    left.vy += nearer * way.vy >> 12;
    left.vz += nearer * way.vz >> 12;
    VectorNormal(&right, &way);
    right.vx += nearer * way.vx >> 12;
    right.vy += nearer * way.vy >> 12;
    right.vz += nearer * way.vz >> 12;
    SetRotMatrix(&matrix);
    request = FAST_REQUEST;
    request->model = satan_flash_model;
    request->flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    SetFarColor(0, 0, 0);
    *(VECTOR *)matrix.t = left;
    SetTransMatrix(&matrix);
    satan_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, satan_packet_pointer);
    *(VECTOR *)matrix.t = right;
    SetTransMatrix(&matrix);
    satan_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, satan_packet_pointer);
    if (task->frame >= 12) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame < 4) {
            task->stepX += task->stepY;
        } else {
            task->stepX >>= 1;
        }
        task->frame++;
    }
}
