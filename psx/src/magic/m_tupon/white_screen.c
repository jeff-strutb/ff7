/* The summon Typhon: the screen that goes white and comes back. */
#include "typhon.h"

typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    s32 level;                  /* 04: 0x100 is one step of brightness */
    s32 unk08;                  /* 08 */
    s32 change;                 /* 0C: what is added to the level in each frame */
    s32 unk10[4];               /* 10 */
} WhiteScreenTask;

extern WhiteScreenTask *typhon_white_task;
extern TILE typhon_white_packets[];
extern s32 typhon_white_packet_set;

/*
 * @routine m_tupon 801B20CC DrawTyphonWhite
 * WHAT IT DOES: A task that keeps a grey or white cover on the picture and changes how bright it is.
 * HOW: When the cover is all white its step is taken away and it stays; when it is gone the task ends. While the battle is
 *      halted nothing changes. Two packets take turns, as one of them is still being drawn.
 * Entry: nothing; the running task has the level. Exit: typhon_white_task is 0 once the cover is gone.
 */
void DrawTyphonWhite(void)
{
    WhiteScreenTask *task;
    s32 shade;

    task = (WhiteScreenTask *)&effect_tasks[current_effect_task];
    if (!battle_paused && task->change) {
        task->level += task->change;
        if (task->level <= 0) {
            task->state = -1;
            typhon_white_task = 0;
            return;
        }
        if (task->level > 0xFFFF) {
            task->level = 0xFFFF;
            task->change = 0;
        }
    }
    shade = (u8)(task->level >> 8);
    typhon_white_packets[typhon_white_packet_set].r0 = typhon_white_packets[typhon_white_packet_set].g0 = typhon_white_packets[typhon_white_packet_set].b0 = shade;
    AddPrim(&battle_frame->list4088, &typhon_white_packets[typhon_white_packet_set]);
    typhon_white_packet_set ^= 1;
}

/*
 * @routine m_tupon 801B21C8 StartTyphonWhite
 * WHAT IT DOES: Turns the screen white over some frames.
 * HOW: There is one task for it; while it runs no other is started.
 * Entry: the number of frames. Exit: typhon_white_task, the task.
 */
void StartTyphonWhite(s32 frames)
{
    WhiteScreenTask *task;

    if (!typhon_white_task) {
        task = (WhiteScreenTask *)&effect_tasks[StartEffectTask(DrawTyphonWhite)];
        typhon_white_task = task;
        task->level = 0;
        task->change = 0x10000 / frames;
    }
}
