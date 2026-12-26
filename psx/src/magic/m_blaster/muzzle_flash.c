/* The flash at the muzzle of a shot. */
#include "../m_hado/attack_effects.h"

extern SVECTOR blaster_muzzle_flash_turn;
extern ModelDrawRequest blaster_muzzle_flash_request;
extern MATRIX blaster_way_matrix;
extern void *blaster_next_packet;

/*
 * @routine m_blaster 801B116C DrawBlasterMuzzleFlash
 * WHAT IT DOES: Draws the flash at the muzzle as the shot leaves it.
 * HOW: A model turned the way the shot goes. Grows by 1500 a frame and fades. Ends at 20.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawBlasterMuzzleFlash(void)
{
    MATRIX world;
    MATRIX screen;
    VECTOR scale;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    RotMatrixYXZ(&blaster_muzzle_flash_turn, &world);
    MulMatrix0(&blaster_way_matrix, &world, &world);
    scale.vx = scale.vy = scale.vz = task->frame * 1500;
    ScaleMatrix(&world, &scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    SetFarColor(0, 0, 0);
    blaster_muzzle_flash_request.fade = task->frame * 256;
    blaster_next_packet = DrawEffectModel(&blaster_muzzle_flash_request, battle_frame->depths, 12, blaster_next_packet);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}
