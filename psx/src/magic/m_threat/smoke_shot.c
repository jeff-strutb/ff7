/* An attack that sends a trail of smoke from the attacker to the target. */
#include "../m_raise/spell_calls.h"

#define FLIGHT_FRAMES 16
#define HIT_MARK 50

extern u8 smoke_shot_textures[];
extern LongAnimation smoke_shot_puff_animation;
extern SpriteFrameRequest smoke_shot_puff_request;
extern void *smoke_shot_packet_pointer;

extern void StartHitMark(s32 unit, s32 mark);
extern void SmokeShotPacketBufferTask(void);

/*
 * @routine m_threat 801B0020 DrawKemu1Puff
 * WHAT IT DOES: Draws one puff of smoke until its animation ends.
 * HOW: It does not move and shows a new picture in each frame.
 * Entry: nothing; the running task holds the place and the size in valueC. Exit: the packet pointer moves on.
 */
void DrawKemu1Puff(void)
{
    MovingEffectTask *puff;
    s32 frames;

    puff = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&puff->place, puff->valueC, 0);
    smoke_shot_puff_request.frame = puff->frame;
    DRAW_SPRITE(&smoke_shot_puff_request, smoke_shot_packet_pointer);
    if (!battle_paused) {
        frames = smoke_shot_puff_animation.frames;
        puff->frame++;
        if (puff->frame >= frames) {
            puff->state = -1;
        }
    }
}

/*
 * @routine m_threat 801B00DC RunKemu1
 * WHAT IT DOES: Moves the smoke from the attacker to the target.
 * HOW: Leaves a puff at each place it comes to. After 16 frames it is at the target, starts a mark on it, tells the battle of the hit and ends.
 * Entry: nothing; the running task holds the place, the step and the target's number in stepC. Exit: the tasks it starts.
 */
void RunKemu1(void)
{
    MovingEffectTask *task;
    MovingEffectTask *puff;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        puff = &effect_tasks[StartEffectTask(DrawKemu1Puff)];
        puff->place = task->place;
        puff->valueC = 0x2000;
        task->frame++;
        if (task->frame >= FLIGHT_FRAMES) {
            StartHitMark(task->stepC, HIT_MARK);
            ShowTargetHit(task->stepC);
            task->state = -1;
        }
    }
}

/*
 * @routine m_threat 801B01D8 StartKemu1OnTarget
 * WHAT IT DOES: Starts the smoke that goes to one target.
 * HOW: It begins at a part of the attacker. The way to the target's middle is divided among 16 frames.
 * Entry: the target's number, the attacker's number. Exit: nothing.
 */
void StartKemu1OnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;
    SVECTOR goal;

    task = &effect_tasks[StartEffectTask(RunKemu1)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart8, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &goal);
    task->step.vx = (goal.vx - task->place.vx) / FLIGHT_FRAMES;
    task->step.vy = (goal.vy - task->place.vy) / FLIGHT_FRAMES;
    task->step.vz = (goal.vz - task->place.vz) / FLIGHT_FRAMES;
    task->stepC = target;
}

/*
 * @routine m_threat 801B0364 StartKemu1Effect
 * WHAT IT DOES: Starts the attack.
 * HOW: Loads the textures, starts the task that changes the packet buffers, has the battle start the smoke to each target 4 frames apart, and plays
 *      the sound from the attacker's direction.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartKemu1Effect(s32 targets, s32 attacker)
{
    EffectTexturesLoad(smoke_shot_textures, 0, 0, 0);
    StartEffectTask(SmokeShotPacketBufferTask);
    ForEachTarget(targets, attacker, 4, StartKemu1OnTarget);
    PlayEffectSound(32, GetSoundPan(&battleModels[attacker].place), 49);
}
