/* The attack's timetable and how it is started. */
#include "time_damage.h"

/*
 * @routine m_timedmg 801B1504 RunTimeDamage
 * WHAT IT DOES: Leads the attack.
 * HOW: The stage goes dark at once. In frame 4 the disc, four rings of lights that stand at different angles, and the clock's hands
 *      begin with their sound. In frame 39 the target is shown as hit.
 * Entry: nothing; the running task holds the target and its place. Exit: nothing.
 */
void RunTimeDamage(void)
{
    MovingEffectTask *task;
    MovingEffectTask *part;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (!task->frame) {
            FadeStageBrightness(0x400, 4);
            stage_colour_red = stage_colour_green = stage_colour_blue = 0;
        }
        if (task->frame == 4) {
            part = &effect_tasks[StartEffectTask(RunTimeDamageDisc)];
            part->place = task->place;
            for (i = 0; i < 4; i++) {
                part = &effect_tasks[StartEffectTask(DrawTimeDamageLightRing)];
                part->state = 0;
                part->step.vx = part->step.vy = 0;
                part->step.vz = i * 0x800 / 4;
                part->place = task->place;
            }
            part = &effect_tasks[StartEffectTask(DrawTimeDamageClockHands)];
            PlayEffectSound(32, GetSoundPan(&task->place), 385);
        }
        if (task->frame == 39) {
            ShowTargetHit(task->state);
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_timedmg 801B1688 FollowTimeDamageTarget
 * WHAT IT DOES: Follows the target on the screen, and gives the effect its packets, while anything else of it runs.
 * HOW: There is a buffer for each of the two pictures. When it is the only task left the stage gets its light back and the task ends.
 * Entry: nothing; the running task holds the target's place and says whose turn it is. Exit: the disc's middle, the packet pointer.
 */
void FollowTimeDamageTarget(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    ProjectTimeDamageCentre(&task->place, &time_damage_centre);
    time_damage_packet = time_damage_packets[task->frame];
    task->frame ^= 1;
    if (effect_task_count < 2) {
        FadeStageBrightness(0, 4);
        task->state = -1;
    }
}

/*
 * @routine m_timedmg 801B171C StartTimeDamageOnTarget
 * WHAT IT DOES: Starts the attack on the first of its targets.
 * HOW: Loads the textures, takes the place of the middle of the target's body, builds the disc and starts the two tasks that lead the rest.
 * Entry: the targets as bits. Exit: nothing.
 */
void StartTimeDamageOnTarget(s32 targets)
{
    SVECTOR place;
    MovingEffectTask *task;
    s32 i;

    EffectTexturesLoad(time_damage_textures, 0, 0, 0);
    time_damage_targets = targets;
    for (i = 0; i < 10; i++) {
        if (targets & 1 << i) {
            GetActorBonePosition(i, battleModels[i].centerPart, &place);
            break;
        }
    }
    BuildTimeDamageDisc();
    task = &effect_tasks[StartEffectTask(FollowTimeDamageTarget)];
    task->place = place;
    task = &effect_tasks[StartEffectTask(RunTimeDamage)];
    task->state = i;
    task->place = place;
}
