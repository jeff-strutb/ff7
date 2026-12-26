/* The start of the coloured trail that a swung weapon or limb leaves behind. */
#include "actor_effects.h"

/*
 * @routine battle 800D61AC StartWeaponTrail
 * WHAT IT DOES: Starts the coloured trail behind a bone or a weapon of a unit.
 * HOW: The task LeaveWeaponTrailTask makes a new piece of the trail in every picture. The colour is given its drawing command and
 *      a step that takes it to nothing over some frames.
 * Entry: the bone, the length of the trail's edge along it, the colour with a kind in its top byte, the frames in which
 *        a piece fades, the frames the trail grows. Exit: nothing.
 */
void StartWeaponTrail(Node *bone, s32 length, s32 colour, s32 fadeFrames, s32 frames)
{
    TrailTask *task;

    task = &TRAIL_TASKS[StartDrawTask(LeaveWeaponTrailTask)];
    task->state = (u32)colour >> 24;
    task->bone = bone;
    task->length = -length;
    task->lastPiece = 0;
    task->colour = (colour & 0xFFFFFF) | 0x3A000000;
    task->colourStep = DivideColourChannels(colour, fadeFrames);
    task->frames = frames;
}
