/* The enemy attack Ink: lumps of ink fly to the target and burst there. */
#include "../m_gas/attack_calls.h"

/* The order the lumps fly in: with gaps and slower, or all at once and faster. */
#define INK_WITH_GAPS 0
#define INK_AT_ONCE 1

#define SPLASH_FRAMES 30

extern u8 ink_textures[];
extern s16 ink_way;
extern SpriteFrameRequest ink_drop_request;
extern SpriteSequence *ink_drop_animations[];
extern SpriteFrameRequest ink_splash_request;
extern SpriteFrameRequest ink_lump_request;
extern s16 ink_lump_sizes[];
extern void *ink_packet_pointer;

extern void ChangeTexturePage(u32 *order, s32 texturePage);

extern void InkPacketBufferTask(void);

/*
 * @routine m_sumi 801B006C InkDropTask
 * WHAT IT DOES: Draws one drop that comes off the splash of ink.
 * HOW: One of four animated sprites that faces the camera, one picture for each frame.
 * Entry: nothing; the running task holds the place, the size in valueC and, in stepC, which sprite. Exit: the packet pointer moves on.
 */
void InkDropTask(void)
{
    MovingEffectTask *drop;

    drop = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&drop->place, (s16)(drop->valueC * 200), 0);
    ink_drop_request.frame = drop->frame;
    ink_drop_request.animation = (SpriteAnimation *)ink_drop_animations[drop->stepC];
    DRAW_SPRITE(&ink_drop_request, ink_packet_pointer);
    if (!battle_paused) {
        drop->frame++;
        if (drop->frame == ink_drop_animations[drop->stepC]->frames) {
            drop->state = -1;
        }
    }
}

/*
 * @routine m_sumi 801B0174 DrawInkSplash
 * WHAT IT DOES: Draws the splash of ink at the target and lets drops come off it.
 * HOW: The size follows half a sine wave over 30 frames. The splash is drawn only in front of the camera; the drawing mode for its depth goes in
 *      first. Each frame starts one drop on the splash's edge: a point at a random angle, turned by a random angle about the upright axis.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawInkSplash(void)
{
    MATRIX matrix;
    SVECTOR way;
    SVECTOR turn;
    s32 flag;
    MovingEffectTask *splash;
    MovingEffectTask *drop;
    MATRIX *view;
    s16 angle;

    splash = &effect_tasks[current_effect_task];
    ink_splash_request.frame = 0;
    splash->valueC = rsin(splash->frame * 68) * 40 >> 12;
    view = PlaceScaledBillboard(&splash->place, (s16)(splash->valueC * 400), 0);
    if (view->t[2] > 0) {
        ChangeTexturePage((u32 *)battle_frame->depths[view->t[2] >> 4], 32);
        DRAW_SPRITE(&ink_splash_request, ink_packet_pointer);
    }
    if (!battle_paused) {
        if (splash->frame < 10) {
            splash->valueC += 4;
        } else {
            splash->valueC--;
        }
        drop = &effect_tasks[StartEffectTask(InkDropTask)];
        angle = rand() & 0xFFF;
        way.vx = rcos(angle) * splash->valueC * 10 >> 12;
        way.vy = rsin(angle) * splash->valueC * 10 >> 12;
        way.vz = 0;
        turn.vx = turn.vz = 0;
        turn.vy = rand() & 0xFFF;
        RotMatrixYXZ(&turn, &matrix);
        matrix.t[0] = splash->place.vx;
        matrix.t[1] = splash->place.vy;
        matrix.t[2] = splash->place.vz;
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        RotTransSV(&way, &drop->place, &flag);
        drop->stepC = rand() % 4;
        drop->valueC = splash->valueC;
        splash->frame++;
        if (splash->frame == SPLASH_FRAMES) {
            splash->state = -1;
        }
    }
}

/*
 * @routine m_sumi 801B03E8 InkLumpTask
 * WHAT IT DOES: Draws one lump of ink on its way and moves it on.
 * HOW: A sprite whose size comes from a table. It is drawn only in front of the camera; the drawing mode for its depth goes in first. It ends
 *      after 12 frames.
 * Entry: nothing; the running task holds the place, the step and, in valueC, which lump it is. Exit: the packet pointer moves on.
 */
void InkLumpTask(void)
{
    MovingEffectTask *lump;
    MATRIX *view;

    lump = &effect_tasks[current_effect_task];
    view = PlaceScaledBillboard(&lump->place, (s16)(ink_lump_sizes[lump->valueC] * 6 >> 2), 0);
    if (view->t[2] > 0) {
        ChangeTexturePage((u32 *)battle_frame->depths[view->t[2] >> 4], 32);
        DRAW_SPRITE(&ink_lump_request, ink_packet_pointer);
    }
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
 * @routine m_sumi 801B0514 RunInkEffect
 * WHAT IT DOES: Runs the ink against one target.
 * HOW: Each frame starts two lumps, the second half a step behind the first. With gaps, three frames of every four do so for 12 frames, and hit
 *      and splash come in frame 12. At once, only the first 3 frames do so, the splash comes in frame 8 and the hit in frame 10. The task ends
 *      after 40 frames.
 * Entry: nothing; the running task holds the start in place, the step, and the target's number in valueD. Exit: nothing.
 */
void RunInkEffect(void)
{
    MovingEffectTask *task;
    MovingEffectTask *started;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        switch (ink_way) {
        case INK_WITH_GAPS:
            if (task->frame < 12 && task->frame % 4 != 3) {
                for (i = 0; i < 2; i++) {
                    started = &effect_tasks[StartEffectTask(InkLumpTask)];
                    started->place.vx = task->place.vx - task->step.vx / 2 * i;
                    started->place.vy = task->place.vy - task->step.vy / 2 * i;
                    started->place.vz = task->place.vz - task->step.vz / 2 * i;
                    started->step.vx = task->step.vx;
                    started->step.vy = task->step.vy;
                    started->step.vz = task->step.vz;
                    started->valueC = task->frame % 4 * 2 + i;
                }
            }
            if (task->frame == 12) {
                ShowTargetHit(task->valueD);
            }
            if (task->frame == 12) {
                started = &effect_tasks[StartEffectTask(DrawInkSplash)];
                GetActorBonePosition(task->valueD, battleModels[task->valueD].centerPart, &started->place);
                started->valueC = 0;
            }
            task->frame++;
            if (task->frame == 40) {
                task->state = -1;
            }
            break;
        case INK_AT_ONCE:
            if (task->frame < 3) {
                for (i = 0; i < 2; i++) {
                    started = &effect_tasks[StartEffectTask(InkLumpTask)];
                    started->place.vx = task->place.vx - task->step.vx / 2 * i;
                    started->place.vy = task->place.vy - task->step.vy / 2 * i;
                    started->place.vz = task->place.vz - task->step.vz / 2 * i;
                    started->step.vx = task->step.vx;
                    started->step.vy = task->step.vy;
                    started->step.vz = task->step.vz;
                    started->valueC = task->frame % 3 * 2 + i;
                }
            }
            if (task->frame == 10) {
                ShowTargetHit(task->valueD);
            }
            if (task->frame == 8) {
                started = &effect_tasks[StartEffectTask(DrawInkSplash)];
                GetActorBonePosition(task->valueD, battleModels[task->valueD].centerPart, &started->place);
            }
            task->frame++;
            if (task->frame == 40) {
                task->state = -1;
            }
            break;
        }
    }
}

/*
 * @routine m_sumi 801B0964 InkTargetStart
 * WHAT IT DOES: Starts the ink against one target.
 * HOW: Starts the task that runs it at the part of the attacker's body the ink comes from. The step takes a lump to the target's middle in 12
 *      frames, or in 10 when all fly at once.
 * Entry: target, attacker. Exit: nothing.
 */
void InkTargetStart(s32 target, s32 attacker)
{
    SVECTOR middle;
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunInkEffect)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart9, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &middle);
    switch (ink_way) {
    case INK_WITH_GAPS:
        task->step.vx = (middle.vx - task->place.vx) / 12;
        task->step.vy = (middle.vy - task->place.vy) / 12;
        task->step.vz = (middle.vz - task->place.vz) / 12;
        break;
    case INK_AT_ONCE:
        task->step.vx = (middle.vx - task->place.vx) / 10;
        task->step.vy = (middle.vy - task->place.vy) / 10;
        task->step.vz = (middle.vz - task->place.vz) / 10;
        break;
    }
    task->valueD = target;
}

/*
 * @routine m_sumi 801B0BB4 InkStart
 * WHAT IT DOES: Starts the attack Ink with all lumps at once.
 * HOW: Starts the task for the packet buffers, sends the pictures to the texture memory, starts the ink against each target 4 frames apart and
 *      plays the sound. The way the lumps fly is chosen last. Nothing known in the program calls this routine.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void InkStart(s32 targets, s32 attacker)
{
    StartEffectTask(InkPacketBufferTask);
    EffectTexturesLoad(ink_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, InkTargetStart);
    PlayBattleSoundAtActor(138, attacker, 64);
    ink_way = INK_AT_ONCE;
}
