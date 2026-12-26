/* The summon Typhon: the white light when the world has turned over. */
#include "typhon.h"

extern TILE typhon_backdrop_packets[];
extern CVECTOR typhon_backdrop_colour;
extern s32 typhon_backdrop_packet_set;

/*
 * @routine m_tupon 801B5D00 DrawTyphonBackdrop
 * WHAT IT DOES: Lays a cover over the stage that goes over to white in 20 frames. Then the stage is no longer drawn.
 * HOW: A flat packet of the whole picture's size, between two changes of the way of mixing, so that only it is mixed. Two take turns, as one of
 *      them is still being drawn.
 * Entry: nothing; the running task counts the frames. Exit: stage_hide_flags hides the ground in the end.
 */
void DrawTyphonBackdrop(void)
{
    s32 part;
    MovingEffectTask *task;
    s32 frame;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 20) {
        part = (frame << 12) / 20;
        SetFarColor(255, 255, 255);
        DpqColor(&typhon_backdrop_colour, part, (CVECTOR *)&typhon_backdrop_packets[typhon_backdrop_packet_set].r0);
        ChangeTexturePage(&battle_frame->list40A4, 32);
        AddPrim(&battle_frame->list40A4, &typhon_backdrop_packets[typhon_backdrop_packet_set]);
        ChangeTexturePage(&battle_frame->list40A4, 64);
        typhon_backdrop_packet_set ^= 1;
    } else {
        stage_hide_flags |= 4;
        task->state = -1;
        return;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_tupon 801B5E5C FlashTyphonWhite
 * WHAT IT DOES: Lets the screen flash white: four frames to white and four back.
 * HOW: In its frame 0 it has the white come up, in frame 4 it has it go again and ends the task. Nothing happens
 *      while the battle is paused.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void FlashTyphonWhite(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (!task->frame) {
            StartTyphonWhite(4);
        } else if (task->frame == 4) {
            EndTyphonWhite(4);
            task->state = -1;
        }
        task->frame++;
    }
}
