/* The effect with the pink hearts: a stream goes from the caster to the targets, and hearts rise from each of them. */
#include "pink_hearts.h"

/* The number of the caster's part that the stream comes from. */
#define STREAM_PART(actor) battleModels[actor].unk02C[7]

extern s16 pink_hearts_done;
extern s16 pink_screen_light;
extern u8 pink_hearts_textures[];

extern s32 ratan2(s32 y, s32 x);
extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 side);
extern void *AddScreenColour(s32 red, s32 green, s32 blue);

extern void PinkHeartsPacketBufferTask(void);
extern void StartPinkParticles(void);

/*
 * @routine m_pink 801B0C94 RunPinkHeartsEffect
 * WHAT IT DOES: Runs the effect: starts each part at its frame and lights the screen in pink.
 * HOW: The light comes in the first 16 frames and goes in the last ones. The stream of rings and the swirl start at once, turned to the
 *      middle of the targets. At frame 48 a light starts at each target, at frame 80 the targets show that they are hit.
 * Entry: nothing; the running task has the caster's place, and in step the middle of the targets. Exit: nothing; it ends after 110 frames.
 */
void RunPinkHeartsEffect(void)
{
    MovingEffectTask *task;
    MovingEffectTask *made;
    SVECTOR way;
    s16 angle;
    s16 length;
    s16 i;

    task = &effect_tasks[current_effect_task];
    battle_packet_pointer = AddScreenColour(pink_screen_light, 0, pink_screen_light);
    if (!battle_paused) {
        if (task->frame < 16) {
            pink_screen_light += 4;
        }
        if (task->frame > 94) {
            pink_screen_light -= 4;
        }
        if (!task->frame) {
            angle = ratan2(task->step.vx - task->place.vx, task->step.vz - task->place.vz);
            made = &effect_tasks[StartEffectTask(RunPinkRings)];
            made->place.vx = task->place.vx;
            made->place.vy = task->place.vy;
            made->place.vz = task->place.vz;
            made->step.vx = (task->step.vx - task->place.vx) / 20;
            made->step.vy = 0;
            made->step.vz = (task->step.vz - task->place.vz) / 20;
            made->valueC = angle;
            made->stepD = 0;
            made = &effect_tasks[StartEffectTask(DrawPinkSwirl)];
            made->place.vx = task->place.vx;
            made->place.vy = task->place.vy;
            made->place.vz = task->place.vz;
            made->step.vz = 0x400;
            made->step.vy = angle - 0x400;
            way.vx = task->step.vx - task->place.vx;
            way.vz = task->step.vz - task->place.vz;
            length = SquareRoot0(way.vx * way.vx + way.vz * way.vz);
            made->valueD = length * 0x1500 / 0xAF0;
            made->stepD = 0;
        }
        if (task->frame == 48) {
            for (i = 0; i < TARGET_COUNT; i++) {
                if (pink_hearts_targets >> i & 1) {
                    made = &effect_tasks[StartEffectTask(DrawPinkTargetLight)];
                    GetActorBonePosition(i, battleModels[i].centerPart, &made->place);
                }
            }
            PlayBattleSoundAtActor(411, -1, 64);
        }
        if (task->frame == 80) {
            for (i = 0; i < TARGET_COUNT; i++) {
                if (pink_hearts_targets >> i & 1) {
                    ShowTargetHit(i);
                }
            }
        }
        task->frame++;
        if (task->frame == 110) {
            pink_hearts_done = 1;
            task->state = -1;
        }
    }
}

/*
 * @routine m_pink 801B11D4 StartPinkHeartsTask
 * WHAT IT DOES: Starts the effect with the pink hearts.
 * HOW: Starts the task that gives the program its own packet memory, brings in the textures, starts the task that runs the effect with the
 *      caster's place and the middle of the targets, and marks all rings and hearts as free.
 * Entry: a bit for each target, the caster. Exit: nothing.
 */
void StartPinkHeartsTask(s32 targets, s32 actor)
{
    MovingEffectTask *made;
    s16 i;

    StartEffectTask(PinkHeartsPacketBufferTask);
    EffectTexturesLoad(pink_hearts_textures, 0, 0, 0);
    pink_hearts_targets = targets;
    made = &effect_tasks[StartEffectTask(RunPinkHeartsEffect)];
    GetActorBonePosition(actor, STREAM_PART(actor), &made->place);
    GetTargetsCentre(targets, &made->step);
    for (i = 0; i < RING_COUNT; i++) {
        pink_rings[i].used = 0;
    }
    StartPinkParticles();
    PlayBattleSoundAtActor(287, actor, 64);
}
