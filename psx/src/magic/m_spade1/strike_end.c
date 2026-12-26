/* The end of the attack with a card of spades: the mark of the blow and the hit. */
#include "../effect_more.h"

#define CARD_LANDS_FRAME 90

extern s32 spade_strike_target;
extern SVECTOR spade_strike_card_place;

extern void StartHitMark(s32 unit, s32 mark);

/*
 * @routine m_spade1 801B0F9C AwaitSpadeStrikeEnd
 * WHAT IT DOES: Shows the hit when the card of spades has reached the target.
 * HOW: Waits until frame 90, then starts the mark of the blow and its sound. There are two marks; the attacker's turn, kept behind the place where
 *      he draws the card, tells which one. The target is hit one frame later, and the task ends after frame 96.
 * Entry: nothing; the running task has the target's place. Exit: nothing.
 */
void AwaitSpadeStrikeEnd(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    if (!battle_paused) {
        if (task->frame == CARD_LANDS_FRAME) {
            if (spade_strike_card_place.pad >= 0x400 && spade_strike_card_place.pad < 0xC00) {
                StartHitMark(spade_strike_target, 277);
            } else {
                StartHitMark(spade_strike_target, 21);
            }
            PlayEffectSound(32, GetSoundPan(&task->place), 227);
        }
        if (task->frame == CARD_LANDS_FRAME + 1) {
            ShowTargetHit(spade_strike_target);
        }
        if (task->frame >= 96) {
            task->state = -1;
        }
        task->frame++;
    }
}
