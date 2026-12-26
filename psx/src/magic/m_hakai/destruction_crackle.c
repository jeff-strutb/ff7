/* The crackle of destruction, an attack of an enemy: electricity crackles all over the target while the screen flickers blue. */
#include "../m_hado/attack_effects.h"

#define LARGEST_BODY 2730

extern u8 crackle_textures[];
extern SpriteFrameRequest crackle_spark_request;
extern LongAnimation *crackle_spark_animations[];
extern void *crackle_packet_pointer;

extern void DestructionCracklePacketBufferTask(void);

/*
 * @routine m_hakai 801B008C DrawDestructionCrackleSpark
 * WHAT IT DOES: Draws one spark of electricity on the target.
 * HOW: One of two entries in a table of sprites. Ends after the last picture of the sprite.
 * Entry: nothing; in the running task valueD is the size, valueC how much nearer to the camera it is drawn, stepC the sprite.
 * Exit: the packet pointer moves on.
 */
void DrawDestructionCrackleSpark(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, task->valueD, task->valueC);
    crackle_spark_request.animation = (SpriteAnimation *)crackle_spark_animations[task->stepC];
    crackle_spark_request.frame = task->frame;
    crackle_packet_pointer = DrawEffectSpriteFrame(&crackle_spark_request, battle_frame->depths, 12, crackle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == crackle_spark_animations[task->stepC]->frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hakai 801B0180 RunDestructionCrackle
 * WHAT IT DOES: Runs the crackle of destruction on one target frame by frame.
 * HOW: Brightens the screen with blue, 32 and 64 in turn, also while the battle is paused. In each of the first 22 frames a spark starts
 *      at a random body part of the target. Its size goes with the target's body, up to a limit, and is up to twice as large by chance.
 *      Frame 30 tells the battle of the hit and ends the task.
 * Entry: nothing; the running task knows the target. Exit: the battle's packet pointer moves on.
 */
void RunDestructionCrackle(void)
{
    MovingEffectTask *task;
    MovingEffectTask *spark;
    s16 blue;
    s16 size;

    task = &effect_tasks[current_effect_task];
    blue = task->frame % 2 * 32 + 32;
    battle_packet_pointer = AddScreenColour(0, 0, blue);
    if (!battle_paused) {
        if (task->frame < 22) {
            spark = &effect_tasks[StartEffectTask(DrawDestructionCrackleSpark)];
            GetActorBonePosition(task->target, rand() % battleModels[task->target].partCount, &spark->place);
            spark->valueC = -battleModels[task->target].bodyRadius;
            size = battleModels[task->target].bodyRadius;
            if (battleModels[task->target].bodyRadius > LARGEST_BODY) {
                size = LARGEST_BODY;
            }
            spark->valueD = size * 6 + rand() % (size * 6);
            spark->stepC = rand() % 2;
        }
        task->frame++;
        if (task->frame == 30) {
            ShowTargetHit(task->target);
            task->state = -1;
        }
    }
}

/*
 * @routine m_hakai 801B03F4 StartDestructionCrackleOnTarget
 * WHAT IT DOES: Starts the task of the crackle of destruction for one target.
 * HOW: The task keeps the target and the attacker.
 * Entry: the target, the attacker. Exit: nothing.
 */
void StartDestructionCrackleOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunDestructionCrackle)];
    task->target = target;
    task->otherActor = attacker;
}

/*
 * @routine m_hakai 801B0448 StartDestructionCrackle
 * WHAT IT DOES: Starts the task of every target and the sound of the crackle of destruction.
 * HOW: Loads the textures and starts the task that changes the packet buffer. The targets follow each other with a pause of 4.
 * Entry: the mask of the targets, the attacker. Exit: nothing.
 */
void StartDestructionCrackle(s32 targets, s32 attacker)
{
    StartEffectTask(DestructionCracklePacketBufferTask);
    EffectTexturesLoad(crackle_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartDestructionCrackleOnTarget);
    PlayBattleSoundAtActor(390, attacker, 0);
}
