/* The enemy skill in which the user blows itself up: bursts of fire round it, and one hit. */
#include "../effect_more.h"

extern u8 jibaku1_textures[];

extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 side);
extern void ForEachTarget(s32 targets, s32 actor, s32 pause, void (*start)(s32 target, s32 actor));

extern void Jibaku1PacketBufferTask(void);
extern void DrawJibaku1Blast(void);

/*
 * @routine m_jibaku1 801B0128 RunJibaku1
 * WHAT IT DOES: Runs the blast for one target.
 * HOW: The target is hit at once. A burst starts in each of the first 10 frames, up to 500 to each side of the place, and the task ends in frame 20.
 * Entry: nothing; the running task holds the place and the target. Exit: the bursts run as tasks.
 */
void RunJibaku1(void)
{
    ShownEffectTask *burst;
    ShownEffectTask *task;

    task = RUNNING_TASK;
    if (!battle_paused) {
        if (task->frame >= 0 && task->frame < 10) {
            burst = START_TASK(DrawJibaku1Blast);
            burst->place.vx = task->place.vx + rand() % 1000 + -500;
            burst->place.vy = task->place.vy + rand() % 1000 + -500;
            burst->place.vz = task->place.vz + rand() % 1000 + -500;
        }
        if (!task->frame) {
            ShowTargetHit(task->valueC);
        }
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_jibaku1 801B02B0 StartJibaku1OnTarget
 * WHAT IT DOES: Starts the blast for one target.
 * HOW: It lies at the user's middle, not at the target.
 * Entry: the target, the user. Exit: the running task.
 */
void StartJibaku1OnTarget(s32 target, s32 user)
{
    ShownEffectTask *task;

    task = START_TASK(RunJibaku1);
    GetActorBonePosition(user, battleModels[user].centerPart, &task->place);
    task->valueC = target;
}

/*
 * @routine m_jibaku1 801B0338 StartJibaku1Effect
 * WHAT IT DOES: Starts the skill: its packets, its textures, one blast for each target four frames apart, and its sound.
 * HOW: As said.
 * Entry: the targets, one bit for each actor; the user. Exit: the running tasks.
 */
void StartJibaku1Effect(s32 targets, s32 user)
{
    StartEffectTask(Jibaku1PacketBufferTask);
    EffectTexturesLoad(jibaku1_textures, 0, 0, 0);
    ForEachTarget(targets, user, 4, StartJibaku1OnTarget);
    PlayBattleSoundAtActor(124, user, 0);
}
