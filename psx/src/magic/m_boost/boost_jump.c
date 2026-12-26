/* Cid's limit break Boost Jump: the dust where he lands on the target and the explosion after it. */
#include "../m_hado/attack_effects.h"

#define PUFFS 16
#define JUMP_FRAME 32
#define LANDING_FRAME 58
#define HIT_FRAME 68

extern u8 boost_jump_textures[];
extern LongAnimation boost_jump_dust_animation;
extern s32 boost_jump_explosion_pictures;                  /* how many pictures the explosion has */
extern SpriteFrameRequest boost_jump_explosion_request;
extern SpriteFrameRequest boost_jump_dust_request;

extern void StartHitMarkScaled(s32 actor, s32 mark, s32 size);

/*
 * @routine m_boost 801B0028 DrawBoostJumpExplosion
 * WHAT IT DOES: Draws the explosion at the target.
 * HOW: A sprite twice as large as life. Ends after its last picture.
 * Entry: nothing; the running task holds the place. Exit: the battle's packet pointer moves on.
 */
void DrawBoostJumpExplosion(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, 0x2000, 0);
    boost_jump_explosion_request.frame = task->frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&boost_jump_explosion_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == boost_jump_explosion_pictures) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_boost 801B00E0 DrawBoostJumpDust
 * WHAT IT DOES: Draws one puff of dust and moves it on.
 * HOW: A sprite twice as large as life. Ends after its last picture.
 * Entry: nothing; the running task holds place and step. Exit: the battle's packet pointer moves on.
 */
void DrawBoostJumpDust(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, 0x2000, 0);
    boost_jump_dust_request.frame = task->frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&boost_jump_dust_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->frame++;
        if (task->frame == boost_jump_dust_animation.frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_boost 801B01C8 DirectBoostJumpTask
 * WHAT IT DOES: Runs the limit break at one target.
 * HOW: Frame 32 plays the sound of the jump. At 58 he lands: a hit mark, and sixteen puffs of dust that fly off in a circle and upwards. At 68
 *      the explosion and the hit. Ends at 100.
 * Entry: nothing; the running task holds the target's middle in step, and both actors. Exit: nothing.
 */
void DirectBoostJumpTask(void)
{
    MovingEffectTask *task;
    MovingEffectTask *piece;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == JUMP_FRAME) {
            PlayBattleSoundAtActor(48, task->otherActor, 0);
        }
        if (task->frame == LANDING_FRAME) {
            for (i = 0; i < PUFFS; i++) {
                piece = &effect_tasks[StartEffectTask(DrawBoostJumpDust)];
                piece->place.vx = task->step.vx;
                piece->place.vy = 0;
                piece->place.vz = task->step.vz;
                piece->step.vx = rsin(i * 256) * 200 >> 12;
                piece->step.vz = rcos(i * 256) * 200 >> 12;
                piece->step.vy = -rand() % 200;
            }
            StartHitMarkScaled(task->target, 33, 0x1000);
            PlayBattleSoundAtActor(346, task->otherActor, 0);
        }
        if (task->frame == HIT_FRAME) {
            piece = &effect_tasks[StartEffectTask(DrawBoostJumpExplosion)];
            piece->place.vx = task->step.vx;
            piece->place.vy = task->step.vy;
            piece->place.vz = task->step.vz;
            ShowTargetHit(task->target);
            PlayBattleSoundAtActor(321, task->otherActor, 0);
        }
        task->frame++;
        if (task->frame == 100) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_boost 801B03D8 StartBoostJumpOnTarget
 * WHAT IT DOES: Starts the limit break at one target.
 * HOW: The task gets the middle of the target's body in step, and the numbers of both actors.
 * Entry: the target's number, the attacker's number. Exit: nothing.
 */
void StartBoostJumpOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(DirectBoostJumpTask)];
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
    task->otherActor = attacker;
}

/*
 * @routine m_boost 801B046C StartBoostJump
 * WHAT IT DOES: Starts the limit break.
 * HOW: Loads the textures and has the battle start it at every target in turn, four frames apart.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartBoostJump(s32 targets, s32 attacker)
{
    EffectTexturesLoad(boost_jump_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartBoostJumpOnTarget);
}
