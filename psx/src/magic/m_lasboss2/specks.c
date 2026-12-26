/* The specks of an attack of the last battle, which fly at the camera from far away. */
#include "super_nova.h"

/*
 * @routine m_lasboss2 801B0C28 AddSuperNovaSpeck
 * WHAT IT DOES: Puts one more speck far before the camera.
 * HOW: Takes the first free place in the list. How far it is from the middle is left to chance. An angle is worked out and not used.
 * Entry: nothing. Exit: one more speck in use, if one was free.
 */
void AddSuperNovaSpeck(void)
{
    s16 i;
    s16 angle;

    for (i = 0; i < SPECKS; i++) {
        if (!super_nova_specks[i].inUse) {
            angle = rand() % 0x1000;
            super_nova_specks[i].inUse = 1;
            super_nova_specks[i].age = 0;
            super_nova_specks[i].place.vx = rand() % 3000 - 1500;
            super_nova_specks[i].place.vy = rand() % 3000 - 1500;
            super_nova_specks[i].place.vz = 12000;
            break;
        }
    }
}

/*
 * @routine m_lasboss2 801B0D8C RunSuperNovaSpecks
 * WHAT IT DOES: A task that draws all specks and moves them on, for 120 frames.
 * HOW: Each is one half clear dot. While they are drawn, the middle of the picture lies at 160, 90. Four new ones come in each frame, and one lasts
 *      30 frames. From frame 88 on they get darker.
 * Entry: nothing; the running task has the light. Exit: nothing.
 */
void RunSuperNovaSpecks(void)
{
    s32 middleX;
    s32 middleY;
    s32 cue;
    s32 flag;
    ShownEffectTask *task;
    TILE_1 *dot;
    s32 depth;
    s16 i;

    task = RUNNING_TASK;
    ReadGeomOffset(&middleX, &middleY);
    SetGeomOffset(160, 90);
    SetRotMatrix(&super_nova_speck_matrix);
    SetTransMatrix(&super_nova_speck_matrix);
    for (i = 0; i < SPECKS; i++) {
        if (super_nova_specks[i].inUse == 1) {
            dot = super_nova_next_packet;
            depth = RotTransPers(&super_nova_specks[i].place, (u32 *)&dot->x0, &cue, &flag);
            if (depth > 0) {
                SetTile1(dot);
                SetSemiTrans(dot, 1);
                dot->r0 = dot->g0 = dot->b0 = task->stepD;
                AddPrim(battle_frame->depths + (depth >> 2), dot);
                super_nova_next_packet = dot + 1;
            }
        }
    }
    SetGeomOffset(middleX, middleY);
    if (!battle_paused) {
        for (i = 0; i < 4; i++) {
            AddSuperNovaSpeck();
        }
        for (i = 0; i < SPECKS; i++) {
            if (super_nova_specks[i].inUse) {
                super_nova_specks[i].place.vz -= 400;
                if (++super_nova_specks[i].age == SPECK_FRAMES) {
                    super_nova_specks[i].inUse = 0;
                }
            }
        }
        if (task->frame >= 88) {
            task->stepD -= 4;
        }
        task->frame++;
        if (task->frame == 120) {
            task->state = -1;
        }
    }
}
