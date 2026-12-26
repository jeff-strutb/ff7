/* The limit break that turns the hero into a monster: what is seen as it begins. */
#include "../m_gas/attack_calls.h"

#define REQUEST_FADE 0x02       /* AttackActor.requestFlags */

extern u8 actorFadeFrames;

extern void ScaleActorDrawTask(void);

/*
 * @routine m_gattai 801B0000 TransformWaitFrames
 * WHAT IT DOES: Waits some frames and ends.
 * HOW: Its only use is that a task of the effect is running, so the battle waits for it.
 * Entry: nothing; the running task's place.vx holds the frames left. Exit: nothing.
 */
void TransformWaitFrames(void)
{
    if (effect_tasks[current_effect_task].place.vx == 0) {
        effect_tasks[current_effect_task].state = -1;
    }
    effect_tasks[current_effect_task].place.vx--;
}

/*
 * @routine m_gattai 801B007C StartTransformLimitEffect
 * WHAT IT DOES: Starts what is seen as a hero turns into a monster.
 * HOW: A task holds the battle for 30 frames, a drawing task of the battle changes the hero's size for the 16 frames in
 *      its place.vx (place.vy is the hero, frame the size's start), a sound plays, and the two others of the party are asked to
 *      fade.
 * Entry: targets (not used), the hero's number. Exit: 0.
 */
s32 StartTransformLimitEffect(s32 targets, s32 actor)
{
    s32 task;

    task = StartEffectTask(TransformWaitFrames);
    effect_tasks[task].place.vx = 30;
    task = StartDrawTask(ScaleActorDrawTask);
    drawTasks[task].place.vx = 16;
    drawTasks[task].place.vy = actor;
    drawTasks[task].frame = 0x100;
    actorFadeFrames = 14;
    PlayBattleSoundCentred(41);
    if (actor == 0) {
        battleModels[1].requestFlags |= REQUEST_FADE;
        battleModels[2].requestFlags |= REQUEST_FADE;
    }
    if (actor == 1) {
        battleModels[0].requestFlags |= REQUEST_FADE;
        battleModels[2].requestFlags |= REQUEST_FADE;
    }
    if (actor == 2) {
        battleModels[0].requestFlags |= REQUEST_FADE;
        battleModels[1].requestFlags |= REQUEST_FADE;
    }
    return 0;
}
