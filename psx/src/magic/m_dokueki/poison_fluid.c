/* The enemy attack that spits poison: a jet of drops flies in a bow from the attacker to the target and splashes on it. */
#include "../m_gas/attack_calls.h"

#define JET_FRAMES 24                   /* how long a drop needs to the target */

extern u8 poison_fluid_textures[];
extern SpriteSequence poison_fluid_drop_animation;
extern TintedSpriteRequest poison_fluid_splash_request;
extern SpriteSequence *poison_fluid_splash_animations[];
extern SpriteFrameRequest poison_fluid_drop_request;
extern void *poison_fluid_packet_pointer;

extern s32 ratan2(s32 y, s32 x);
extern s32 SquareRoot0(s32 n);
extern MATRIX *RotMatrixY(s32 angle, MATRIX *m);
extern MATRIX *RotMatrixZYX(SVECTOR *turn, MATRIX *m);
extern void PoisonFluidPacketBufferTask(void);
extern void StartPoisonFluidOnTarget(s32 target, s32 attacker);

/*
 * @routine m_dokueki 801B008C DrawPoisonFluidSplash
 * WHAT IT DOES: Draws one splash on the target.
 * HOW: stepD tells which animated sprite it is; a fifth one would be darker. Ends with the sprite's last picture.
 * Entry: nothing; the running task holds the place and the sprite. Exit: the packet pointer moves on.
 */
void DrawPoisonFluidSplash(void)
{
    MovingEffectTask *splash;

    splash = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&splash->place, 0x2000, 0);
    poison_fluid_splash_request.frame = splash->frame;
    poison_fluid_splash_request.red = poison_fluid_splash_request.green = poison_fluid_splash_request.blue = splash->stepD == 4 ? 64 : 96;
    poison_fluid_splash_request.animation = poison_fluid_splash_animations[splash->stepD];
    DRAW_SPRITE(&poison_fluid_splash_request, poison_fluid_packet_pointer);
    if (!battle_paused) {
        splash->frame++;
        if (splash->frame == poison_fluid_splash_animations[splash->stepD]->frames) {
            splash->state = -1;
        }
    }
}

/*
 * @routine m_dokueki 801B01A8 DrawPoisonFluidDrop
 * WHAT IT DOES: Draws one drop of the jet and moves it on.
 * HOW: stepD holds which picture of the sprite it is. Ends after two frames for each picture.
 * Entry: nothing; the running task holds the place, the step and the picture. Exit: the packet pointer moves on.
 */
void DrawPoisonFluidDrop(void)
{
    MovingEffectTask *drop;
    VECTOR size;                /* set but never used */

    drop = &effect_tasks[current_effect_task];
    size.vx = drop->valueD;
    size.vy = size.vz = 0x4000;
    PlaceScaledBillboard(&drop->place, 0x1800, 0);
    poison_fluid_drop_request.frame = drop->stepD;
    DRAW_SPRITE(&poison_fluid_drop_request, poison_fluid_packet_pointer);
    if (!battle_paused) {
        drop->place.vx += drop->step.vx;
        drop->place.vy += drop->step.vy;
        drop->place.vz += drop->step.vz;
        drop->frame++;
        if (drop->frame >> 1 == poison_fluid_drop_animation.frames) {
            drop->state = -1;
        }
    }
}

/*
 * @routine m_dokueki 801B02A4 RunPoisonFluidJet
 * WHAT IT DOES: Lets the jet give one drop in each frame.
 * HOW: The drop's step points to the target; it swings to the side with a sine wave while the jet lasts. Later drops start with a later picture.
 *      Ends after 32 frames.
 * Entry: nothing; the running task holds the place, the way as an angle (valueC) and the speed (valueD). Exit: one task more.
 */
void RunPoisonFluidJet(void)
{
    SVECTOR turn;
    SVECTOR way;
    MATRIX matrix;
    MovingEffectTask *jet;
    MovingEffectTask *drop;

    jet = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        drop = &effect_tasks[StartEffectTask(DrawPoisonFluidDrop)];
        drop->place.vx = jet->place.vx;
        drop->place.vy = jet->place.vy;
        drop->place.vz = jet->place.vz;
        drop->stepD = jet->frame >> 1;
        way.vx = 0;
        way.vy = 0;
        way.vz = jet->valueD;
        turn.vx = 0;
        turn.vy = -rsin(jet->frame * 136) / 16;
        turn.vz = 512;
        RotMatrixZYX(&turn, &matrix);
        RotMatrixY(jet->valueC, &matrix);
        ApplyMatrixSV(&matrix, &way, &drop->step);
        jet->frame++;
        if (jet->frame == 32) {
            jet->state = -1;
        }
    }
}

/*
 * @routine m_dokueki 801B03DC RunPoisonFluid
 * WHAT IT DOES: Runs the attack on one target.
 * HOW: The jet starts in frame 0, its speed so that a drop is at the target in 24 frames. From 41 to 47 two splashes start in each frame, one on a
 *      circle round the target's middle and one at a chance place. The hit and its sound come in 50; the task ends in 60.
 * Entry: nothing; the running task holds the source (place), the target's middle (step) and the target. Exit: nothing.
 */
void RunPoisonFluid(void)
{
    SVECTOR turn;               /* never used */
    SVECTOR way;
    MATRIX matrix;              /* never used */
    MovingEffectTask *task;
    MovingEffectTask *piece;
    s16 angle;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            piece = &effect_tasks[StartEffectTask(RunPoisonFluidJet)];
            piece->valueC = ratan2(task->step.vx - task->place.vx, task->step.vz - task->place.vz);
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            way.vx = task->step.vx - piece->place.vx;
            way.vz = task->step.vz - piece->place.vz;
            piece->valueD = SquareRoot0(way.vx * way.vx + way.vz * way.vz) / JET_FRAMES;
        }
        if (task->frame == 50) {
            ShowTargetHit(task->target);
            sound_command = 41;
            sound_first_value = SOUND_IN_THE_MIDDLE;
            sound_second_value = 149;
            RunSoundCommand();
        }
        if (task->frame > 40 && task->frame < 48) {
            angle = (task->frame - 40) * 512 - 0x400;
            piece = &effect_tasks[StartEffectTask(DrawPoisonFluidSplash)];
            GetActorBonePosition(task->target, battleModels[task->target].centerPart, &piece->place);
            piece->place.vx += rcos(angle) * 800 >> 12;
            piece->place.vy += rsin(angle) * 800 >> 12;
            piece->stepD = 1;
            piece = &effect_tasks[StartEffectTask(DrawPoisonFluidSplash)];
            GetActorBonePosition(task->target, battleModels[task->target].centerPart, &piece->place);
            piece->place.vx += rand() % 600 - 300;
            piece->place.vy += rand() % 600 - 300;
            piece->place.vz += rand() % 600 - 300;
            piece->stepD = 0;
        }
        task->frame++;
        if (task->frame == 60) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_dokueki 801B0780 StartPoisonFluidOnTarget
 * WHAT IT DOES: Starts the poison at one target.
 * HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number.
 * Entry: the target's number, the attacker's number. Exit: nothing.
 */
void StartPoisonFluidOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunPoisonFluid)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart8, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
}

/*
 * @routine m_dokueki 801B0840 PlayPoisonFluid
 * WHAT IT DOES: Starts the attack.
 * HOW: Loads the textures, lets every target get its jet, 4 frames apart, and gives the attack's sound.
 * Entry: targets, attacker. Exit: the tasks run.
 */
void PlayPoisonFluid(s32 targets, s32 attacker)
{
    EffectTexturesLoad(poison_fluid_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartPoisonFluidOnTarget);
    sound_command = 40;
    sound_first_value = SOUND_IN_THE_MIDDLE;
    sound_second_value = 178;
    RunSoundCommand();
    StartEffectTask(PoisonFluidPacketBufferTask);
}
