/* The enemy attack Poison Breath: clouds and puffs of poison come out of the attacker's mouth and drift to the target. */
#include "battle_effect_calls.h"

#define PICTURE_OF_PUFF_CLOUD 0
#define PICTURE_OF_DARK_CLOUD 4

extern u8 poison_breath_textures[];
extern s32 poison_puff_picture_count;
extern s16 poison_breath_part;
extern TintedSpriteRequest poison_cloud_request;
extern LongAnimation *poison_cloud_sprites[];
extern SpriteFrameRequest poison_puff_request;
extern void *poison_breath_packets;

extern void PoisonBreathPacketBufferTask(void);
extern void RunPoisonBreath(void);

/*
 * @routine m_dokufuki 801B006C DrawPoisonBreathCloud
 * WHAT IT DOES: Draws one cloud of the poison breath.
 * HOW: stepD tells which of the animated sprites it is. The first of them is smaller and is drawn with a texture page of its own when it is in
 *      front of the camera; the fifth is darker. The cloud ends with its last picture.
 * Entry: nothing; the running task holds the place and the sprite. Exit: the packet pointer moves on.
 */
void DrawPoisonBreathCloud(void)
{
    ShownEffectTask *cloud;
    MATRIX *view;

    cloud = RUNNING_TASK;
    view = PlaceScaledBillboard(&cloud->place, cloud->stepD == 0 ? 0x2000 : 0x3000, 0);
    poison_cloud_request.frame = cloud->frame;
    poison_cloud_request.colour.r = poison_cloud_request.colour.g = poison_cloud_request.colour.b = cloud->stepD == PICTURE_OF_DARK_CLOUD ? 64 : 96;
    poison_cloud_request.animation = (SpriteAnimation *)poison_cloud_sprites[cloud->stepD];
    if (cloud->stepD == PICTURE_OF_PUFF_CLOUD && view->t[2] > 0) {
        ChangeTexturePage((u32 *)battle_frame->depths[view->t[2] >> 4], 32);
        DRAW_SPRITE(&poison_cloud_request, poison_breath_packets);
    } else {
        DRAW_SPRITE(&poison_cloud_request, poison_breath_packets);
    }
    if (!battle_paused) {
        cloud->frame++;
        if (cloud->frame == poison_cloud_sprites[cloud->stepD]->frames) {
            cloud->state = -1;
        }
    }
}

/*
 * @routine m_dokufuki 801B01E8 DrawPoisonBreathPuff
 * WHAT IT DOES: Draws one puff of the poison breath and moves it on.
 * HOW: It is drawn only while it is in front of the camera. stepD holds which picture it is. It ends after two frames for each picture of the
 *      sprite.
 * Entry: nothing; the running task holds the place, the step and the picture. Exit: the packet pointer moves on.
 */
void DrawPoisonBreathPuff(void)
{
    ShownEffectTask *puff;
    MATRIX *view;
    VECTOR size;                /* set but never used */

    puff = RUNNING_TASK;
    size.vx = puff->valueD;
    size.vy = size.vz = 0x4000;
    view = PlaceScaledBillboard(&puff->place, 0x1800, 0);
    poison_puff_request.frame = puff->stepD;
    if (view->t[2] > 0) {
        ChangeTexturePage((u32 *)battle_frame->depths[view->t[2] >> 4], 32);
        DRAW_SPRITE(&poison_puff_request, poison_breath_packets);
    }
    if (!battle_paused) {
        puff->place.vx += puff->stepX;
        puff->place.vy += puff->stepY;
        puff->place.vz += puff->stepZ;
        puff->frame++;
        if (puff->frame >> 1 == poison_puff_picture_count) {
            puff->state = -1;
        }
    }
}

/*
 * @routine m_dokufuki 801B07F8 StartPoisonBreathOnTarget
 * WHAT IT DOES: Starts the poison breath on one target.
 * HOW: The breath's task gets the place it leaves from, a body part of the attacker that differs between the two forms of the attack, and the
 *      target's middle.
 * Entry: target, attacker. Exit: one task more.
 */
void StartPoisonBreathOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *breath;
    u8 *parts;

    breath = &effect_tasks[StartEffectTask(RunPoisonBreath)];
    parts = &battleModels[attacker].centerPart;
    GetActorBonePosition(attacker, parts[poison_breath_part], &breath->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &breath->step);
    breath->target = target;
}

/*
 * @routine m_dokufuki 801B08C4 StartPoisonBreath
 * WHAT IT DOES: Starts the attack Poison Breath.
 * HOW: Starts the task that changes the packet buffers, loads the textures and lets every target get its breath, 4 frames apart. The attacker
 *      gives one sound, and the sound driver gets one more command. Nothing is known to call it.
 * Entry: targets, attacker. Exit: the tasks run.
 */
void StartPoisonBreath(s32 targets, s32 attacker)
{
    StartEffectTask(PoisonBreathPacketBufferTask);
    EffectTexturesLoad(poison_breath_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartPoisonBreathOnTarget);
    PlayBattleSoundAtActor(107, attacker, 0);
    sound_command = 40;
    sound_first_value = 64;
    sound_second_value = 178;
    RunSoundCommand();
}

/*
 * @routine m_dokufuki 801B096C StartPoisonBreathFromOtherPart
 * WHAT IT DOES: Starts Poison Breath for an attacker whose breath leaves another body part.
 * HOW: Sets which part it is, then does the same as the start above. Nothing is known to call it.
 * Entry: targets, attacker. Exit: the tasks run.
 */
void StartPoisonBreathFromOtherPart(s32 targets, s32 attacker)
{
    poison_breath_part = 8;
    StartEffectTask(PoisonBreathPacketBufferTask);
    EffectTexturesLoad(poison_breath_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartPoisonBreathOnTarget);
    PlayBattleSoundAtActor(107, attacker, 0);
    sound_command = 40;
    sound_first_value = 64;
    sound_second_value = 178;
    RunSoundCommand();
}
