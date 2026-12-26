/* What is seen round the edge of the piece of ground when the summon Neo Bahamut tears it out: lightning and dust. */
#include "neo_bahamut.h"

#define DUST_RATE 0x400                 /* clouds in each frame, in 256ths */
#define RIM_POINTS 24
#define FIRST_RIM_POINT 49              /* the rim's points among those of the ground's mesh */

extern u8 ground_block_points[];
extern SpriteAnimation lightning_animation;
extern SpriteAnimation dust_animation;
extern SpriteFrameRequest lightning_request;
extern SpriteFrameRequest dust_request;

/*
 * @routine m_vahamut2 801B33C0 RunNeoBahamutLightning
 * WHAT IT DOES: Draws one flash of lightning at the edge of the piece of ground.
 * HOW: Runs its animation once, a little nearer to the camera than its place, and is gone at the latest when the piece of ground begins to climb.
 *      Before the sprite the battle is asked for another way to blend; what it gets as the place in the order table is the order's
 *      entry itself, not its address.
 * Entry: nothing; the running task holds the place, the size (valueD) and the frame of the timetable it began in (state).
 * Exit: the packet pointer moves on.
 */
void RunNeoBahamutLightning(void)
{
    MovingEffectTask *task;
    MATRIX *matrix;

    task = &effect_tasks[current_effect_task];
    matrix = PlaceNeoBahamutBillboard(&task->place, task->valueD, -1000);
    if (matrix->t[2] > 0) {
        ChangeTexturePage((u32 *)battle_frame->depths[matrix->t[2] >> 4], 0x20);
        lightning_request.frame = task->frame;
        battle_packet_pointer = DrawEffectSpriteFrame(&lightning_request, battle_frame->depths, 12, battle_packet_pointer);
    }
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= lightning_animation.frames || task->frame + task->state >= 45) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_vahamut2 801B34C8 PickNeoBahamutEdgePlace
 * WHAT IT DOES: Finds a random place on the edge of the piece of ground.
 * HOW: Takes one of the 24 points of its rim and the one after it, and a random part of the way between them.
 * Entry: where the place goes. Exit: the place.
 */
void PickNeoBahamutEdgePlace(SVECTOR *place)
{
    SVECTOR *points;
    SVECTOR *point;
    SVECTOR *next;
    s32 n;

    points = (SVECTOR *)ground_block_points;
    n = rand() % RIM_POINTS;
    point = &points[n + FIRST_RIM_POINT];
    next = &points[(n + 1) % RIM_POINTS + FIRST_RIM_POINT];
    n = rand() & 0xFFF;
    place->vx = point->vx * n + next->vx * (0x1000 - n) >> 12;
    place->vy = point->vy * n + next->vy * (0x1000 - n) >> 12;
    place->vz = point->vz * n + next->vz * (0x1000 - n) >> 12;
}

/*
 * @routine m_vahamut2 801B3600 StartNeoBahamutLightning
 * WHAT IT DOES: Lets lightning flash round the edge of the piece of ground for 45 frames.
 * HOW: The rate grows for 20 frames from one flash in two frames to one in each.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void StartNeoBahamutLightning(void)
{
    MovingEffectTask *task;
    MovingEffectTask *flash;
    s32 frame;
    s32 done;
    s32 due;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        frame = task->frame;
        if (frame < 20) {
            done = (frame << 12) / 20;
            due = (done * 128 >> 12) + 128;
        } else {
            frame -= 20;
            if (frame < 25) {
                due = 256;
            } else {
                task->state = -1;
                return;
            }
        }
        due = (due * task->frame & 0xFF) + due;
        while (due >= 256) {
            flash = &effect_tasks[StartEffectTask(RunNeoBahamutLightning)];
            flash->state = task->frame;
            PickNeoBahamutEdgePlace(&flash->place);
            flash->valueD = rand() % 0x1000 + 0x3000;
            due -= 256;
        }
        task->frame++;
    }
}

/*
 * @routine m_vahamut2 801B3754 RunNeoBahamutDust
 * WHAT IT DOES: Draws one cloud of dust at the edge of the piece of ground.
 * HOW: Runs its animation once, with a palette of its own. It goes on while the battle halts.
 * Entry: nothing; the running task holds the place and the size (valueD). Exit: the packet pointer moves on.
 */
void RunNeoBahamutDust(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceNeoBahamutBillboard(&task->place, task->valueD, 0);
    dust_request.frame = task->frame | 0x8000;
    battle_packet_pointer = DrawEffectSpriteFrame(&dust_request, battle_frame->depths, 12, battle_packet_pointer);
    task->frame++;
    if (task->frame >= dust_animation.frames) {
        task->state = -1;
    }
}

/*
 * @routine m_vahamut2 801B3804 StartNeoBahamutDust
 * WHAT IT DOES: Throws up dust round the edge of the piece of ground for four frames.
 * HOW: Four clouds in each frame, at random places and of random sizes.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void StartNeoBahamutDust(void)
{
    MovingEffectTask *task;
    MovingEffectTask *cloud;
    s32 due;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        due = (task->frame * DUST_RATE & 0xFF) + DUST_RATE;
        while (due >= 256) {
            cloud = &effect_tasks[StartEffectTask(RunNeoBahamutDust)];
            PickNeoBahamutEdgePlace(&cloud->place);
            cloud->valueD = rand() % 0x3000 + 0x5000;
            due -= 256;
        }
        task->frame++;
        if (task->frame >= 4) {
            task->state = -1;
        }
    }
}
