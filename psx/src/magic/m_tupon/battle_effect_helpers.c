/* The same code as battle/effect_helpers.c, with the addresses of m_tupon (tools/clone.py). */
#include "ff7.h"
typedef struct {
    s16 state;                          /* 0x00  -1 ends the task */
    s16 frame;                          /* 0x02 */
    s32 level;                          /* 0x04  the screen: 0x100 is one step; the stage: 0x10000 */
    s32 step;                           /* 0x08 */
    s32 change;                         /* 0x0C  the screen: its step; the stage: the pictures left */
    s32 unk10[4];                       /* 0x10 */
} FadeTask;
extern FadeTask *typhon_white_task;

/*
 * @routine m_tupon 801B2258 EndTyphonWhite
 * WHAT IT DOES: Takes the white cover off the screen over some pictures.
 * HOW: Does nothing when there is no cover.
 * Entry: the number of pictures. Exit: nothing.
 */
void EndTyphonWhite(s32 frames)
{
    if (typhon_white_task != NULL) {
        typhon_white_task->change = -typhon_white_task->level / frames;
    }
}
