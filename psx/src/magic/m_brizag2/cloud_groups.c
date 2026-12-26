/* Two kinds of clouds that are run in groups from one table. Nothing in this program starts them or fills the table. */
#include "ice3_all.h"

#define CLOUDS 222                      /* the table's end, where the groups go on from its start */

typedef struct {
    SVECTOR place;              /* 00: the last number is the size */
    s16 stepX, stepY, stepZ;    /* 08 */
    s16 sink;                   /* 0E: added to the height, less with each frame */
} Cloud;

extern SpriteFrameRequest ice3_all_sinking_cloud_request;
extern SpriteFrameRequest ice3_all_spreading_cloud_request;
extern Cloud ice3_all_clouds[CLOUDS];

/*
 * @routine m_brizag2 801B3D94 DrawIce3AllSinkingClouds
 * WHAT IT DOES: Draws and moves a group of eight clouds that sink. Nothing is known to call it.
 * HOW: The task has the number of its first cloud. The way down gets less by a sixteenth in each frame. All show the picture of the task's frame.
 *      Ends at 7.
 * Entry: nothing. Exit: the packet pointer moves on.
 */
void DrawIce3AllSinkingClouds(void)
{
    Ice3Task *task;
    s32 cloud;
    s32 i;
    s32 value;                  /* the size, then the way down */

    task = RUNNING(Ice3Task);
    ice3_all_sinking_cloud_request.frame = task->frame;
    cloud = task->volley;
    for (i = 0; i < 8; i++) {
        value = ice3_all_clouds[cloud].place.pad;
        PlaceScaledBillboard(&ice3_all_clouds[cloud].place, value, -(value >> 3));
        ice3_all_next_packet = DrawEffectSpriteFrame(&ice3_all_sinking_cloud_request, battle_frame->depths, 12, ice3_all_next_packet);
        if (!battle_paused) {
            value = ice3_all_clouds[cloud].sink;
            ice3_all_clouds[cloud].place.vy += value;
            ice3_all_clouds[cloud].sink = value - (value >> 4);
        }
        cloud++;
        if (cloud >= CLOUDS) {
            cloud = 0;
        }
    }
    if (task->frame >= 7) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_brizag2 801B4124 DrawIce3AllSpreadingClouds
 * WHAT IT DOES: Draws and moves a group of twenty clouds that fly apart. Nothing is known to call it.
 * HOW: As the other group, but a cloud moves along all three axes: faster by an eighth each frame along x and z, slower by a sixteenth up or down. A
 *      picture stays for two frames. Ends at 13.
 * Entry: nothing. Exit: the packet pointer moves on.
 */
void DrawIce3AllSpreadingClouds(void)
{
    Ice3Task *task;
    s32 cloud;
    s32 i;
    s16 size;

    task = RUNNING(Ice3Task);
    ice3_all_spreading_cloud_request.frame = task->frame >> 1;
    cloud = task->volley;
    for (i = 0; i < 20; i++) {
        size = ice3_all_clouds[cloud].place.pad;
        PlaceScaledBillboard(&ice3_all_clouds[cloud].place, size, -(size >> 4));
        ice3_all_next_packet = DrawEffectSpriteFrame(&ice3_all_spreading_cloud_request, battle_frame->depths, 12, ice3_all_next_packet);
        if (!battle_paused) {
            ice3_all_clouds[cloud].place.vx += ice3_all_clouds[cloud].stepX;
            ice3_all_clouds[cloud].place.vy += ice3_all_clouds[cloud].stepY;
            ice3_all_clouds[cloud].place.vz += ice3_all_clouds[cloud].stepZ;
            ice3_all_clouds[cloud].stepX += ice3_all_clouds[cloud].stepX >> 3;
            ice3_all_clouds[cloud].stepY -= ice3_all_clouds[cloud].stepY >> 4;
            ice3_all_clouds[cloud].stepZ += ice3_all_clouds[cloud].stepZ >> 3;
        }
        cloud++;
        if (cloud >= CLOUDS) {
            cloud = 0;
        }
    }
    if (task->frame >= 13) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}
