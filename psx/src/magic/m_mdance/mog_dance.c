/* Mog Dance of the slots of Cait Sith: a moogle is put on the stage, dances, and heals the targets. */
#include "../m_raise/spell_calls.h"

/* The place among the actors that the battle gives a creature of an effect. */
#define EFFECT_CREATURE 3

/* What a message to the battle asks for. */
#define MESSAGE_SHOW_CREATURE 1
#define MESSAGE_REMOVE_CREATURE 2

extern s32 *mog_dance_packet_task;
extern s32 mog_dance_targets;
extern s32 mog_dance_attacker;

extern void MogDancePacketBufferTask(void);
extern void StartMogDanceSparkles(s16 target);

/*
 * @routine m_mdance 801B04B4 StartMogDanceHealing
 * WHAT IT DOES: Starts the healing on every target.
 * HOW: One target after the other, 10 frames apart, when there are five or more; otherwise all at once. The sound plays.
 * Entry: the targets as bits, the attacker. Exit: nothing.
 */
void StartMogDanceHealing(s32 targets, s32 attacker)
{
    ForEachTarget(targets, attacker, CountTargets(targets) < 5 ? 0 : 10, StartMogDanceSparkles);
    PlayEffectSound(41, GetTargetsSoundPan(targets), 8);
}

/*
 * @routine m_mdance 801B0524 RunMogDance
 * WHAT IT DOES: The timetable of the dance.
 * HOW: Frame 6 has the battle show the moogle, with its face to the party. The step's sound plays in the frames 21, 29, 37, 44 and 50. Frame 36 turns
 *      the moogle round, frame 48 starts the healing, and frame 50 takes the moogle away and ends the task. Nothing happens while the battle is
 *      paused.
 * Entry: nothing; the running task holds the moogle's place and in step.vx the attacker's turn. Exit: nothing.
 */
void RunMogDance(void)
{
    MovingEffectTask *task;
    EffectMessage *message;

    if (!battle_paused) {
        task = &effect_tasks[current_effect_task];
        if (task->frame == 6) {
            message = NewEffectMessage(MESSAGE_SHOW_CREATURE);
            *(SVECTOR *)&message->x = task->place;
            message->angle = task->step.vx + 0x800;
        }
        if (task->frame == 21 || task->frame == 29 || task->frame == 37 || task->frame == 44 || task->frame == 50) {
            PlayEffectSound(32, GetSoundPan(&task->place), 611);
        }
        if (task->frame == 36) {
            battleModels[EFFECT_CREATURE].turn.vy += 0x800;
        }
        if (task->frame == 50) {
            NewEffectMessage(MESSAGE_REMOVE_CREATURE);
            task->state = -1;
        }
        if (task->frame == 48) {
            StartMogDanceHealing(mog_dance_targets, mog_dance_attacker);
        }
        task->frame++;
    }
}

/*
 * @routine m_mdance 801B0678 PlaceMogDance
 * WHAT IT DOES: Finds where the moogle dances and starts the dance.
 * HOW: 900 in front of the middle of the targets, on the side the attacker looks away from. The task ends at once.
 * Entry: nothing; targets and attacker are in globals. Exit: nothing.
 */
void PlaceMogDance(void)
{
    MovingEffectTask *tasks;
    MovingEffectTask *task;
    s32 number;

    effect_tasks[current_effect_task].state = -1;
    number = StartEffectTask(RunMogDance);
    tasks = effect_tasks;
    task = &tasks[number];
    GetTargetsCentre(mog_dance_targets, &task->place);
    task->step.vx = battleModels[mog_dance_attacker].turn.vy;
    if (task->step.vx == 0x800) {
        task->place.vz += 900;
    } else {
        task->place.vz -= 900;
    }
}

/*
 * @routine m_mdance 801B0754 BeginMogDance
 * WHAT IT DOES: Begins Mog Dance.
 * HOW: Starts the task that changes the packet buffer and the one that finds the moogle's place.
 * Entry: the targets as bits, the attacker. Exit: both in globals.
 */
void BeginMogDance(s32 targets, s32 attacker)
{
    mog_dance_packet_task = (s32 *)&effect_tasks[StartEffectTask(MogDancePacketBufferTask)];
    StartEffectTask(PlaceMogDance);
    mog_dance_targets = targets;
    mog_dance_attacker = attacker;
}
