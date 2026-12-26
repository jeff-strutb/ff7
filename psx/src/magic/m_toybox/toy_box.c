/* How Toy Box is started. */
#include "toy_box.h"

/*
 * @routine m_toybox 801B0054 StartToyBoxHammerAction
 * WHAT IT DOES: Starts Toy Box with the hammer.
 * HOW: Hands both values on to the routine that starts any of the four things, with the hammer's number.
 * Entry: the targets as bits, the attacker. Exit: nothing.
 */
void StartToyBoxHammerAction(s32 targets, s32 attacker)
{
    StartToyBox(targets, attacker, TOY_HAMMER);
}

/*
 * @routine m_toybox 801B1530 StartToyBox
 * WHAT IT DOES: Starts Toy Box with one of its four things.
 * HOW: Starts the task that changes the packet buffer, loads the textures, keeps the targets and the attacker and starts the task that sets the
 *      thing up.
 * Entry: the targets as bits, the attacker, which thing. Exit: nothing.
 */
void StartToyBox(s32 targets, s32 attacker, s32 toy)
{
    toy_box_buffer_task = &effect_tasks[StartEffectTask(ToyBoxPacketBufferTask)];
    EffectTexturesLoad(toy_box_textures, 0, 0, 0);
    toy_box_targets = targets;
    toy_box_attacker = attacker;
    switch (toy) {
    case TOY_HAMMER:
        StartEffectTask(SetUpToyBoxHammerTask);
        break;
    case TOY_QUESTION_MARK:
        StartEffectTask(SetUpToyBoxQuestionTask);
        break;
    case TOY_FAT_CHOCOBO:
        StartEffectTask(SetUpToyBoxFatChocoboTask);
        break;
    case TOY_HELL_HOUSE:
        StartEffectTask(SetUpToyBoxHellHouseTask);
        break;
    }
}
