/* The spell Mini: small stars sparkle around every target until it shrinks. */
#include "../m_raise/spell_calls.h"

#define STARS 444

/* The stars that come in one frame and are drawn by one task. */
#define STARS_AT_ONCE 3

extern u8 mini_textures[];
extern SpriteFrameRequest mini_star_request;
extern void *mini_packet_pointer;
extern s32 *mini_packet_task;
extern s32 mini_next_star;
extern SVECTOR mini_stars[];

extern void MiniPacketBufferTask(void);

/*
 * @routine m_minimam 801B0074 DrawMiniStars
 * WHAT IT DOES: Draws three stars.
 * HOW: One picture for each frame, up to frame 7. While the battle is paused they are drawn but do not go on.
 * Entry: nothing; the running task holds the number of the first star in valueD. Exit: the packet pointer moves on.
 */
void DrawMiniStars(void)
{
    MovingEffectTask *task;
    s32 star;
    s32 i;

    task = &effect_tasks[current_effect_task];
    mini_star_request.frame = task->frame;
    star = task->valueD;
    for (i = 0; i < STARS_AT_ONCE; i++) {
        PlaceScaledBillboard(&mini_stars[star], mini_stars[star].pad, -(mini_stars[star].pad >> 2));
        DRAW_SPRITE(&mini_star_request, mini_packet_pointer);
        star++;
        if (star >= STARS) {
            star = 0;
        }
    }
    if (task->frame >= 7) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_minimam 801B0190 RunMini
 * WHAT IT DOES: Runs the spell on one target.
 * HOW: Three stars come in each of the frames 2 to 27, at random places around and over the target and of random size. All targets share one ring of
 *      stars. Frame 28 shows what the spell does, with a sound, and the task ends after frame 35. Nothing happens while the battle is paused.
 * Entry: nothing; the running task holds the place, half the width of the stars' space in step.vx and the whole in step.vy, its height in step.vz and
 *        step.pad, the size in valueC and the target in valueD. Exit: the number of the next star.
 */
void RunMini(void)
{
    MovingEffectTask *task;
    MovingEffectTask *started;
    s32 part;
    s32 star;
    s32 i;

    if (!battle_paused) {
        task = &effect_tasks[current_effect_task];
        if (task->frame > 1 && task->frame < 28) {
            star = mini_next_star;
            started = &effect_tasks[StartEffectTask(DrawMiniStars)];
            started->valueD = star;
            for (i = 0; i < STARS_AT_ONCE; i++) {
                part = rand() % 0x1000 + 0x800;
                mini_stars[star].vx = task->place.vx + rand() % task->step.vy - task->step.vx;
                mini_stars[star].vy = task->place.vy - rand() % task->step.pad + task->step.vz;
                mini_stars[star].vz = task->place.vz + rand() % task->step.vy - task->step.vx;
                mini_stars[star].pad = task->valueC * part >> 12;
                star++;
                if (star >= STARS) {
                    star = 0;
                }
            }
            mini_next_star = star;
        }
        if (task->frame == 28) {
            ShowTargetHit(task->valueD);
            PlayEffectSound(32, GetSoundPan(&task->place), 177);
        }
        if (task->frame >= 35) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_minimam 801B0414 StartMiniOnTarget
 * WHAT IT DOES: Starts the spell on one target.
 * HOW: The stars' space is as wide as the target and a little more, up to a limit, and goes from the ground to twice the height of the target's
 *      middle.
 * Entry: the target. Exit: nothing.
 */
void StartMiniOnTarget(s32 target)
{
    MovingEffectTask *task;
    s32 radius;

    task = &effect_tasks[StartEffectTask(RunMini)];
    GetActorBonePosition(target, battleModels[target].centerPart, &task->place);
    radius = battleModels[target].bodyRadius + 224;
    if (radius > 1266) {
        radius = 1266;
    }
    task->step.vx = radius;
    task->step.vy = radius * 2;
    task->step.vz = -(task->place.vy >> 1);
    task->step.pad = task->step.vz * 4;
    task->valueC = (radius << 12) / 540;
    task->valueD = target;
}

/*
 * @routine m_minimam 801B0514 StartMiniOnTargets
 * WHAT IT DOES: Begins Mini.
 * HOW: Starts the task that changes the packet buffer, loads the textures, starts the spell on every target, one frame apart, and plays the sound.
 * Entry: the targets as bits, the attacker. Exit: the ring of stars begins at its first place.
 */
void StartMiniOnTargets(s32 targets, s32 attacker)
{
    mini_packet_task = (s32 *)&effect_tasks[StartEffectTask(MiniPacketBufferTask)];
    EffectTexturesLoad(mini_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 1, StartMiniOnTarget);
    mini_next_star = 0;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 308);
}
