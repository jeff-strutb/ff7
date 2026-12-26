/* The course of Cloud's limit break Finishing Touch: how it starts, when each part of it comes, and how the battle waits for it. */
#include "finishing_touch.h"

#define SWORD_TIP (-555)
#define GLINT_SIZE 0x1333
#define FLASH_SIZE 0x1CCC

extern u8 finishing_touch_textures[];

/*
 * @routine m_garyu 801B0000 FinishingTouchPacketsUnused
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame. Nothing is known to start it.
 * HOW: Follows the battle's own change of pictures. It ends its task when fewer than two effect tasks are left.
 * Entry: nothing. Exit: the packet pointer.
 */
void FinishingTouchPacketsUnused(void)
{
    u8 *packets;

    if (battle_frame_side) {
        packets = finishing_touch_packet_buffers + PACKET_BYTES;
    } else {
        packets = finishing_touch_packet_buffers;
    }
    finishing_touch_packets = packets;
    if (effect_task_count < 2) {
        *finishing_touch_packet_task = -1;
    }
}

/*
 * @routine m_garyu 801B2D34 RunFinishingTouch
 * WHAT IT DOES: Runs Finishing Touch.
 * HOW: Frame 24 starts the glint at the sword, frame 30 the flash, frame 37 the wind and its dust. Frame 60 starts a task for each target that lifts
 *      it; targets that stand at one place go up together. In frame 95 the targets are hit for the first time and the effect waits until the battle
 *      calls it again; in frame 110 they are hit once more. It ends in frame 120, or at once when the attacker is its own only target.
 * Entry: nothing; the running drawing task holds the middle of the targets. Exit: nothing.
 */
void RunFinishingTouch(void)
{
    SVECTOR offset;
    s32 others[ACTORS];
    MovingEffectTask *task;
    StartedTask *started;
    MovingEffectTask *wind;
    s32 otherCount;
    s32 n;
    s32 j;
    s32 i;

    if (finishing_touch_state & WAITS_FOR_SECOND_PART) {
        return;
    }
    if (battle_paused) {
        return;
    }
    task = &drawTasks[currentDrawTask];
    if (task->frame == 24) {
        started = (StartedTask *)&effect_tasks[StartEffectTask(UpdateFinishingTouchGlint)];
        started->effect.place = finishing_touch_sword_place;
        started->effect.step.vx = 0;
        started->effect.step.vy = 300;
        started->effect.valueC = started->effect.stepC = GLINT_SIZE / 5;
        started->effect.stepD = GLINT_SIZE / 6;
        PlayEffectSound(32, GetSoundPan(&task->place), 304);
    }
    if (task->frame == 30) {
        started = (StartedTask *)&effect_tasks[StartEffectTask(UpdateFinishingTouchFlash)];
        offset.vx = 0;
        offset.vy = 0;
        offset.vz = SWORD_TIP;
        GetPointOnBone(&actor_weapons[finishing_touch_attacker].matrix, &offset, &started->effect.place);
        started->effect.valueC = FLASH_SIZE;
    }
    if (task->frame == 37) {
        wind = &drawTasks[StartDrawTask(UpdateFinishingTouchWind)];
        offset.vx = 0;
        offset.vy = 0;
        offset.vz = 0;
        GetPointOnBone(&actor_weapons[finishing_touch_attacker].matrix, &offset, &finishing_touch_sword_place);
        wind->place = finishing_touch_sword_place;
        wind->step.vx = (task->place.vx - finishing_touch_sword_place.vx) / 10 * 2;
        wind->step.vz = (task->place.vz - finishing_touch_sword_place.vz) / 10 * 2;
    }
    if (task->frame == 53) {
        PlayEffectSound(32, SOUND_IN_THE_MIDDLE, 386);
    } else if (task->frame == 105 || finishing_touch_state & KILLS_ITSELF) {
        PlayEffectSound(32, SOUND_IN_THE_MIDDLE, 0);
    }
    if (task->frame == 37) {
        StartDrawTask(UpdateFinishingTouchDust);
        finishing_touch_wind_place = finishing_touch_sword_place;
        finishing_touch_wind_place.pad = 600;
    }
    if (task->frame == 60) {
        for (i = 0; i < ACTORS; i++) {
            if (finishing_touch_targets & 1 << i) {
                otherCount = 0;
                for (j = 0; j < ACTORS; j++) {
                    if (i == j) {
                        continue;
                    }
                    if (battleModels[i].place.vx != battleModels[j].place.vx) {
                        continue;
                    }
                    if (battleModels[i].place.vz != battleModels[j].place.vz) {
                        continue;
                    }
                    others[otherCount] = j;
                    otherCount++;
                }
                started = (StartedTask *)&drawTasks[StartDrawTask(LiftFinishingTouchTarget)];
                started->lift.actor = i;
                started->lift.dies = deathTargets & 1 << i;
                for (j = 0; j < otherCount; j++) {
                    n = others[j];
                    if (finishing_touch_lifted[n].wait < 0) {
                        continue;
                    }
                    started->lift.wait = finishing_touch_lifted[n].wait;
                    break;
                }
                if (j >= otherCount) {
                    started->lift.speed = -(rand() % 30 + 40);
                    started->lift.turnSpeed = 0;
                    started->lift.turnStep = rand() % 34 + 28;
                    if (started->lift.speed & 1) {
                        started->lift.turnStep = -started->lift.turnStep;
                    }
                    started->lift.wait = rand() % 7 + 1;
                    started->lift.waited = 0;
                    GetActorBonePosition(i, battleModels[i].attachPart10, &offset);
                    started->lift.headHeight = offset.vy;
                    finishing_touch_lifted[i].wait = started->lift.wait;
                    finishing_touch_lifted[i].followerCount = otherCount;
                    for (n = 0; n < otherCount; n++) {
                        finishing_touch_lifted[i].followers[n] = others[n];
                    }
                }
            }
        }
    }
    if (task->frame == 95) {
        for (i = 0; i < ACTORS; i++) {
            if (finishing_touch_targets & 1 << i) {
                ShowTargetHit(i);
            }
        }
        finishing_touch_state = WAITS_FOR_SECOND_PART | FIRST_PART_OVER;
    }
    if (task->frame == 110 && !(finishing_touch_state & KILLS_ITSELF)) {
        for (i = 0; i < ACTORS; i++) {
            if (finishing_touch_targets & 1 << i) {
                ShowTargetHit(i);
            }
        }
    }
    if (task->frame >= 120 || finishing_touch_state & KILLS_ITSELF) {
        finishing_touch_state |= EFFECT_OVER | SECOND_PART_OVER | FIRST_PART_OVER;
        task->state = -1;
    }
    task->frame++;
}

/*
 * @routine m_garyu 801B3434 SetUpFinishingTouch
 * WHAT IT DOES: Sets up Finishing Touch and ends its own task.
 * HOW: Keeps the attacker's middle and size, starts the task that runs the limit break with the middle of the targets, and keeps each actor's place,
 *      turn and display flags. No target is lifted yet.
 * Entry: nothing; attacker and targets are in globals. Exit: what is kept, in globals.
 */
void SetUpFinishingTouch(void)
{
    MovingEffectTask *task;
    s32 i;

    effect_tasks[current_effect_task].state = -1;
    GetActorBonePosition(finishing_touch_attacker, battleModels[finishing_touch_attacker].centerPart, &finishing_touch_sword_place);
    finishing_touch_sword_place.pad = battleModels[finishing_touch_attacker].bodyRadius;
    task = &drawTasks[StartDrawTask(RunFinishingTouch)];
    GetTargetsCentre(finishing_touch_targets, &task->place);
    for (i = 0; i < ACTORS; i++) {
        finishing_touch_home_places[i] = battleModels[i].place;
        finishing_touch_home_turns[i] = battleModels[i].turn;
        finishing_touch_home_flags[i] = battleModels[i].displayFlags;
        finishing_touch_lifted[i].wait = -1;
        finishing_touch_lifted[i].followerCount = 0;
    }
}

/*
 * @routine m_garyu 801B35F0 WaitForFinishingTouch
 * WHAT IT DOES: Keeps the battle waiting for one part of the limit break.
 * HOW: An effect task that ends five frames after its part's bit is set in the state.
 * Entry: nothing; the running task holds the bit in target. Exit: nothing.
 */
void WaitForFinishingTouch(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (finishing_touch_state & task->target) {
        task->frame++;
        if (task->frame > 5) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_garyu 801B3654 ChooseFinishingTouchPackets
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: Follows the battle's own change of pictures. It ends its task when the limit break is over.
 * Entry: nothing. Exit: the packet pointer.
 */
void ChooseFinishingTouchPackets(void)
{
    u8 *packets;

    if (battle_frame_side) {
        packets = finishing_touch_packet_buffers + PACKET_BYTES;
    } else {
        packets = finishing_touch_packet_buffers;
    }
    finishing_touch_packets = packets;
    if (finishing_touch_state < 0) {
        *finishing_touch_packet_task = -1;
    }
}

/*
 * @routine m_garyu 801B36B0 StartFinishingTouchTasks
 * WHAT IT DOES: Starts the first part of Finishing Touch.
 * HOW: Starts the task that chooses the packet buffer, sends the textures to video RAM and uses their place as the buffer from then on, and starts
 *      the tasks that wait for the first part and that set the limit break up.
 * Entry: targets as bits, attacker. Exit: both are kept in globals; the state is empty.
 */
void StartFinishingTouchTasks(s32 targets, s32 attacker)
{
    finishing_touch_packet_buffers = finishing_touch_textures;
    finishing_touch_packet_task = (s32 *)&drawTasks[StartDrawTask(ChooseFinishingTouchPackets)];
    EffectTexturesLoad(finishing_touch_textures, 0, 0, 0);
    effect_tasks[StartEffectTask(WaitForFinishingTouch)].target = FIRST_PART_OVER;
    StartEffectTask(SetUpFinishingTouch);
    finishing_touch_targets = targets;
    finishing_touch_attacker = attacker;
    finishing_touch_state = 0;
}

/*
 * @routine m_garyu 801B3780 ResumeFinishingTouch
 * WHAT IT DOES: Lets the second part of Finishing Touch run.
 * HOW: Starts the task that waits for it and takes the bit away that holds the effect. If the attacker is the only target, the effect is told to end
 *      at once.
 * Entry: targets as bits, attacker. Exit: both are kept in globals.
 */
void ResumeFinishingTouch(s32 targets, s32 attacker)
{
    effect_tasks[StartEffectTask(WaitForFinishingTouch)].target = SECOND_PART_OVER;
    finishing_touch_state &= ~WAITS_FOR_SECOND_PART;
    if (targets == 1 << attacker) {
        finishing_touch_state |= KILLS_ITSELF;
    }
    finishing_touch_targets = targets;
    finishing_touch_attacker = attacker;
}
