/* The enemy attack that spits refuse: a few lumps fly to the target and splash there. */
#include "../m_gas/attack_calls.h"

extern u8 singleTargetActor;
extern u8 refuse_textures[];
extern s32 refuse_splash_frames;
extern u8 refuse_more_textures[];
extern SpriteFrameRequest refuse_splash_request;
extern SpriteFrameRequest refuse_lump_request;
extern s16 refuse_lump_sizes[];
extern void *refuse_packet_pointer;

extern void RefusePacketBufferTask(void);

/*
 * @routine m_tan 801B006C DrawRefuseSplash
 * WHAT IT DOES: Draws one splash of refuse at the target.
 * HOW: An animated sprite that faces the camera, one picture for each frame.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawRefuseSplash(void)
{
    MovingEffectTask *splash;

    splash = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&splash->place, 0x1C00, 0);
    refuse_splash_request.frame = splash->frame;
    DRAW_SPRITE(&refuse_splash_request, refuse_packet_pointer);
    if (!battle_paused) {
        splash->frame++;
        if (splash->frame == refuse_splash_frames) {
            splash->state = -1;
        }
    }
}

/*
 * @routine m_tan 801B0124 DrawRefuseLump
 * WHAT IT DOES: Draws one lump of refuse on its way and moves it on.
 * HOW: A sprite whose size comes from a table. It ends after 12 frames.
 * Entry: nothing; the running task holds the place, the step and, in valueC, which lump it is. Exit: the packet pointer moves on.
 */
void DrawRefuseLump(void)
{
    MovingEffectTask *lump;

    lump = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&lump->place, refuse_lump_sizes[lump->valueC], 0);
    DRAW_SPRITE(&refuse_lump_request, refuse_packet_pointer);
    if (!battle_paused) {
        lump->place.vx += lump->step.vx;
        lump->place.vy += lump->step.vy;
        lump->place.vz += lump->step.vz;
        lump->frame++;
        if (lump->frame == 12) {
            lump->state = -1;
        }
    }
}

/*
 * @routine m_tan 801B0210 RunRefuseSpit
 * WHAT IT DOES: Runs the refuse against one target.
 * HOW: Each of the first 3 frames starts two lumps, the second half a step behind the first. The hit comes in frame 12. Frames 11 to 19 start one
 *      splash each near the target. The splash asks for a body part by the number the battle keeps for a single target, not by this
 *      task's own target. The task ends after 40 frames.
 * Entry: nothing; the running task holds the start in place, the step, and the target's number in valueD. Exit: nothing.
 */
void RunRefuseSpit(void)
{
    MovingEffectTask *task;
    MovingEffectTask *started;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame < 3) {
            for (i = 0; i < 2; i++) {
                started = &effect_tasks[StartEffectTask(DrawRefuseLump)];
                started->place.vx = task->place.vx - task->step.vx / 2 * i;
                started->place.vy = task->place.vy - task->step.vy / 2 * i;
                started->place.vz = task->place.vz - task->step.vz / 2 * i;
                started->step.vx = task->step.vx;
                started->step.vy = task->step.vy;
                started->step.vz = task->step.vz;
                started->valueC = task->frame * 2 + i;
            }
        }
        if (task->frame == 12) {
            ShowTargetHit(task->valueD);
        }
        if (task->frame > 10 && task->frame < 20) {
            started = &effect_tasks[StartEffectTask(DrawRefuseSplash)];
            GetActorBonePosition(task->valueD, battleModels[singleTargetActor].centerPart, &started->place);
            started->place.vx += rand() % 800 - 400;
            started->place.vy += rand() % 800 - 400;
            started->place.vz += rand() % 800 - 400;
        }
        task->frame++;
        if (task->frame == 40) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_tan 801B04F8 SpitRefuseAtTarget
 * WHAT IT DOES: Starts the refuse against one target.
 * HOW: Starts the task that runs it at the part of the attacker's body the refuse comes from. The step takes a lump to the target's middle in 12
 *      frames.
 * Entry: target, attacker. Exit: nothing.
 */
void SpitRefuseAtTarget(s32 target, s32 attacker)
{
    SVECTOR middle;
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunRefuseSpit)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart8, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &middle);
    task->step.vx = (middle.vx - task->place.vx) / 12;
    task->step.vy = (middle.vy - task->place.vy) / 12;
    task->step.vz = (middle.vz - task->place.vz) / 12;
    task->valueD = target;
}

/*
 * @routine m_tan 801B0634 StartRefuseEffect
 * WHAT IT DOES: Starts the attack.
 * HOW: Starts the task for the packet buffers, sends two sets of pictures to the texture memory, starts the refuse against each target 4 frames
 *      apart and plays the sound. Nothing known in the program calls this routine.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartRefuseEffect(s32 targets, s32 attacker)
{
    StartEffectTask(RefusePacketBufferTask);
    EffectTexturesLoad(refuse_textures, 0, 0, 0);
    EffectTexturesLoad(refuse_more_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, SpitRefuseAtTarget);
    PlayBattleSoundAtActor(102, attacker, 64);
}
