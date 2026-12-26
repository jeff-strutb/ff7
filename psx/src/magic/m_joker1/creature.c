/* The creature that comes out in the first Joker of Cait Sith's slots: it is a summon of the battle's own, started by a message. */
#include "../m_jibaku2/attack_calls.h"

extern s32 joker1_target;

/*
 * @routine m_joker1 801B0FA4 RunJoker1Creature
 * WHAT IT DOES: Runs the creature at the target.
 * HOW: Message 1 to the battle in frame 1 puts it at its place with the target's turn, message 2 in frame 32 lets it go on. A sound comes in frame
 *      17, the hit in frame 36, the end in frame 50.
 * Entry: nothing; the running task holds the place and, in stepX, the turn. Exit: nothing.
 */
void RunJoker1Creature(void)
{
    ShownEffectTask *task;
    EffectMessage *message;

    task = RUNNING_TASK;
    if (task->frame == 1) {
        message = NewEffectMessage(1);
        *(SVECTOR *)&message->x = task->place;
        message->angle = task->stepX;
    } else if (task->frame == 17) {
        PlayEffectSound(32, GetSoundPan(&task->place), 420);
    } else if (task->frame == 32) {
        NewEffectMessage(2);
    }
    if (task->frame >= 50) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame == 36) {
            ShowTargetHit(joker1_target);
        }
        task->frame++;
    }
}

/*
 * @routine m_joker1 801B10B4 PlaceJoker1Creature
 * WHAT IT DOES: Puts the creature at the target and starts it.
 * HOW: Ends the task it runs in. The place is that of one of the target's parts, the eleventh in the list of its record.
 * Entry: nothing; the target's number is set. Exit: nothing.
 */
void PlaceJoker1Creature(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    task->state = -1;
    task = START_TASK(RunJoker1Creature);
    GetActorBonePosition(joker1_target, actor_part_numbers[joker1_target].parts[10], &task->place);
    task->stepX = ACTOR_BODIES[joker1_target].turn.vy;
}
