/* The spell Toad: puffs of smoke hide the target while it changes. */
#include "../m_raise/spell_calls.h"

#define PUFFS 444                       /* four for each of the frames, for all the targets there can be */
#define PUFFS_A_FRAME 4
#define PUFF_FRAMES 11
#define LARGEST_CLOUD 1266

/* One puff. */
typedef struct {
    SVECTOR place;              /* 00: the fourth number is its size */
} ToadPuff;

extern SpriteFrameRequest toad_puff_request;
extern void *toad_packet;
extern s32 toad_next_puff;
extern ToadPuff toad_puffs[PUFFS];

extern void DrawToadPuffs(void);
extern void RunToad(void);

/*
 * @routine m_todo 801B0074 DrawToadPuffs
 * WHAT IT DOES: Draws the four puffs of one frame's making.
 * HOW: Animated sprites that face the camera, each drawn nearer by a quarter of its size. They stand next to each other in the ring of puffs.
 * Entry: nothing; the running task says which is the first. Exit: the packet pointer moves on.
 */
void DrawToadPuffs(void)
{
    MovingEffectTask *task;
    s32 puff;
    s32 i;

    task = &effect_tasks[current_effect_task];
    toad_puff_request.frame = task->frame;
    puff = task->valueD;
    for (i = 0; i < PUFFS_A_FRAME; i++) {
        PlaceScaledBillboard(&toad_puffs[puff].place, toad_puffs[puff].place.pad, -(toad_puffs[puff].place.pad >> 2));
        DRAW_SPRITE(&toad_puff_request, toad_packet);
        puff++;
        if (puff >= PUFFS) {
            puff = 0;
        }
    }
    if (task->frame >= PUFF_FRAMES) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_todo 801B0190 RunToad
 * WHAT IT DOES: Runs the spell on one target.
 * HOW: In frames 2 to 27 it makes four puffs at random places in a box round the target, with random sizes. In frame 12 the target is shown
 *      as hit. The task ends in frame 40.
 * Entry: nothing; the running task holds the middle of the target, half the box's width, its width, its height, the sprite's size and the target.
 * Exit: nothing.
 */
void RunToad(void)
{
    ShownEffectTask *task;
    ShownEffectTask *cloud;
    s32 puff;
    s32 part;
    s32 i;

    if (!battle_paused) {
        task = RUNNING_TASK;
        if (task->frame >= 2 && task->frame < 28) {
            puff = toad_next_puff;
            cloud = START_TASK(DrawToadPuffs);
            cloud->valueD = puff;
            for (i = 0; i < PUFFS_A_FRAME; i++) {
                part = rand() % 0x1000 + 0x800;
                toad_puffs[puff].place.vx = task->place.vx + rand() % task->stepY - task->stepX;
                toad_puffs[puff].place.vy = -(rand() % task->stepZ);
                toad_puffs[puff].place.vz = task->place.vz + rand() % task->stepY - task->stepX;
                toad_puffs[puff].place.pad = task->valueC * part >> 12;
                puff++;
                if (puff >= PUFFS) {
                    puff = 0;
                }
            }
            toad_next_puff = puff;
        }
        if (task->frame == 12) {
            ShowTargetHit(task->valueD);
        }
        if (task->frame >= 40) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_todo 801B03F4 StartToadOnTarget
 * WHAT IT DOES: Starts the spell on one target.
 * HOW: The puffs go into a box round it: 224 wider on each side than its body, but not more than 1266, and twice as high as its middle.
 * Entry: the target. Exit: nothing.
 */
void StartToadOnTarget(s32 target)
{
    ShownEffectTask *task;
    s32 size;

    task = START_TASK(RunToad);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->place);
    size = battleModels[target].bodyRadius + 224;
    if (size > LARGEST_CLOUD) {
        size = LARGEST_CLOUD;
    }
    task->stepX = size;
    task->stepY = size * 2;
    task->stepZ = -(task->place.vy << 1);
    task->valueC = (size << 12) / 450;
    task->valueD = target;
}
