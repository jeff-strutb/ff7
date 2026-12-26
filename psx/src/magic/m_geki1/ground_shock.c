/* The enemy attack Ground Shock: a wave of flares runs over the ground to the target and bursts there. */
#include "../m_gas/attack_calls.h"

#define WAVE_FRAMES 10

extern u8 ground_shock_textures[];
extern TintedSpriteRequest ground_shock_explosion_sprite;
extern SpriteSequence *ground_shock_explosion_animations[];
extern TintedSpriteRequest ground_shock_fragment_sprite;
extern SVECTOR ground_shock_flare_turn;
extern ModelDrawRequest ground_shock_flare_model;
extern void *ground_shock_packets;
extern SVECTOR ground_shock_start_place;

extern void GroundShockPacketBufferTask(void);
extern void DrawGroundShockSmoke(void);

/*
 * @routine m_geki1 801B008C DrawGroundShockExplosion
 * WHAT IT DOES: Draws one explosion.
 * HOW: One of two animated sprites that faces the camera, one picture for each frame.
 * Entry: nothing; the running drawing task holds the place and, in stepC, which sprite. Exit: the packet pointer moves on.
 */
void DrawGroundShockExplosion(void)
{
    MovingEffectTask *explosion;

    explosion = &drawTasks[currentDrawTask];
    PlaceScaledBillboard(&explosion->place, 0x2000, 0);
    ground_shock_explosion_sprite.animation = ground_shock_explosion_animations[explosion->stepC];
    ground_shock_explosion_sprite.frame = explosion->frame;
    DRAW_SPRITE(&ground_shock_explosion_sprite, battle_packet_pointer);
    if (!battle_paused) {
        explosion->frame++;
        if (explosion->frame == ground_shock_explosion_animations[explosion->stepC]->frames) {
            explosion->state = -1;
        }
    }
}

/*
 * @routine m_geki1 801B0238 DrawGroundShockFragment
 * WHAT IT DOES: Draws one glowing piece that is thrown up and moves it on.
 * HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight and made larger. The first four pictures are
 *      smaller. It falls, bounces off the ground and gets darker in its last 8 frames. It ends after 15 frames.
 * Entry: nothing; the running task holds the place, the way, the turn in valueC and the picture in stepC. Exit: the packet pointer moves on.
 */
void DrawGroundShockFragment(void)
{
    MATRIX turned;
    MATRIX size;
    SVECTOR turn;
    s32 flag;
    MovingEffectTask *piece;
    s16 light;
    s16 i;

    piece = &effect_tasks[current_effect_task];
    for (i = 0; i < 3; i++) {
        size.m[0][i] = size.m[1][i] = size.m[2][i] = 0;
    }
    light = piece->frame < 7 ? 8 : 15 - piece->frame;
    turn.vx = turn.vy = 0;
    turn.vz = piece->valueC;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&piece->place, (VECTOR *)size.t, &flag);
    size.m[0][0] = size.m[1][1] = size.m[2][2] = piece->stepC < 4 ? 0x1400 : 0x2000;
    RotMatrixYXZ(&turn, &turned);
    MulMatrix(&size, &turned);
    SetRotMatrix(&size);
    SetTransMatrix(&size);
    ground_shock_fragment_sprite.frame = piece->stepC;
    ground_shock_fragment_sprite.code = light == 8 ? 0x2C : 0x2E;
    ground_shock_fragment_sprite.red = ground_shock_fragment_sprite.green = ground_shock_fragment_sprite.blue = light << 4;
    DRAW_SPRITE(&ground_shock_fragment_sprite, battle_packet_pointer);
    if (!battle_paused) {
        piece->place.vx += piece->step.vx;
        piece->place.vy += piece->step.vy;
        piece->place.vz += piece->step.vz;
        if (piece->place.vy > 0) {
            piece->place.vy = 0;
            piece->step.vy *= -1;
        }
        piece->step.vy += 20;
        piece->valueC += 0x200;
        piece->frame++;
        if (piece->frame == 15) {
            piece->state = -1;
        }
    }
}

/*
 * @routine m_geki1 801B0468 DrawGroundShockFlare
 * WHAT IT DOES: Draws one flare of the wave.
 * HOW: A model that points away from the attacker. The later in the wave, the larger it is. It gets darker for 4 frames and ends.
 * Entry: nothing; the running task holds the place in step and its number in the wave in stepC. Exit: the packet pointer moves on.
 */
void DrawGroundShockFlare(void)
{
    MATRIX direction;
    MATRIX matrix;
    MATRIX view;
    SVECTOR way;
    VECTOR scale;
    MovingEffectTask *flare;

    flare = &effect_tasks[current_effect_task];
    way.vx = flare->step.vx - ground_shock_start_place.vx;
    way.vy = 0;
    way.vz = flare->step.vz - ground_shock_start_place.vz;
    BuildDirectionMatrix(&way, &direction);
    RotMatrixYXZ(&ground_shock_flare_turn, &matrix);
    MulMatrix0(&direction, &matrix, &matrix);
    scale.vx = scale.vy = scale.vz = flare->stepC * 0x180 + 0xE00;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = flare->step.vx;
    matrix.t[1] = 0;
    matrix.t[2] = flare->step.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    ground_shock_flare_model.fade = 96 - flare->frame * 24;
    DRAW_MODEL(&ground_shock_flare_model, ground_shock_packets);
    if (!battle_paused) {
        flare->frame++;
        if (flare->frame == 4) {
            flare->state = -1;
        }
    }
}

/*
 * @routine m_geki1 801B05EC RunGroundShockWave
 * WHAT IT DOES: Moves the wave over the ground to the target.
 * HOW: Each frame leaves a flare at the wave's place, moves the place on, and starts one glowing piece and one burst of dust there. It ends after 12
 *      frames.
 * Entry: nothing; the running task holds the place and the step. Exit: nothing.
 */
void RunGroundShockWave(void)
{
    MovingEffectTask *wave;
    MovingEffectTask *started;
    s16 angle;

    wave = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        started = &effect_tasks[StartEffectTask(DrawGroundShockFlare)];
        started->step.vx = wave->place.vx;
        started->step.vz = wave->place.vz;
        started->step.vy = 0;
        started->stepC = wave->frame;
        wave->place.vx += wave->step.vx;
        wave->place.vz += wave->step.vz;
        started = &effect_tasks[StartEffectTask(DrawGroundShockFragment)];
        started->place.vx = wave->place.vx;
        started->place.vz = wave->place.vz;
        started->place.vy = 0;
        angle = rand() % 0x1000;
        started->step.vx = rcos(angle) * 100 >> 12;
        started->step.vz = rsin(angle) * 100 >> 12;
        started->step.vy = -rand() % 200 - 100;
        started->stepC = rand() % 16 + 4;
        started = &effect_tasks[StartEffectTask(DrawGroundShockSmoke)];
        started->place.vx = wave->place.vx + rand() % 600 - 300;
        started->place.vz = wave->place.vz + rand() % 600 - 300;
        started->place.vy = 0;
        wave->frame++;
        if (wave->frame == 12) {
            wave->state = -1;
        }
    }
}

/*
 * @routine m_geki1 801B0854 RunGroundShock
 * WHAT IT DOES: Runs Ground Shock at one target.
 * HOW: Frame 0 starts the wave, frame 10 eight glowing pieces and a sound, frames 7 to 13 two explosions each while the camera shakes up and down.
 *      The target is hit in frame 12. The task ends after 35 frames. It stands still while the battle is paused.
 * Entry: nothing; the running task holds the target's place in step and the target's number. Exit: nothing.
 */
void RunGroundShock(void)
{
    s32 spare[12];              /* never used; the original keeps room for it */
    MovingEffectTask *task;
    MovingEffectTask *started;
    s16 i;
    s16 angle;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            started = &effect_tasks[StartEffectTask(RunGroundShockWave)];
            started->place.vx = ground_shock_start_place.vx;
            started->place.vy = 0;
            started->place.vz = ground_shock_start_place.vz;
            started->step.vx = (task->step.vx - ground_shock_start_place.vx) / WAVE_FRAMES;
            started->step.vz = (task->step.vz - ground_shock_start_place.vz) / WAVE_FRAMES;
            started->step.vy = 0;
        }
        if (task->frame == WAVE_FRAMES) {
            for (i = 0; i < 8; i++) {
                started = &effect_tasks[StartEffectTask(DrawGroundShockFragment)];
                started->place.vx = task->step.vx + rand() % 400 - 200;
                started->place.vz = task->step.vz + rand() % 400 - 200;
                started->place.vy = 0;
                angle = rand() % 0x1000;
                started->step.vx = rcos(angle) * 100 >> 12;
                started->step.vz = rsin(angle) * 100 >> 12;
                started->step.vy = -rand() % 200 - 100;
                started->stepC = rand() % 20;
            }
            sound_command = 41;
            sound_first_value = SOUND_IN_THE_MIDDLE;
            sound_second_value = 20;
            RunSoundCommand();
        }
        if (task->frame > 6 && task->frame < 14) {
            started = &drawTasks[StartDrawTask(DrawGroundShockExplosion)];
            started->place.vx = task->step.vx + rand() % 1200 - 600;
            started->place.vy = task->step.vy + rand() % 1200 - 600;
            started->place.vz = task->step.vz + rand() % 1200 - 600;
            started->stepC = 0;
            started = &drawTasks[StartDrawTask(DrawGroundShockExplosion)];
            started->place.vx = task->step.vx + rand() % 1600 - 800;
            started->place.vy = task->step.vy + rand() % 1600 - 800;
            started->place.vz = task->step.vz + rand() % 1600 - 800;
            started->stepC = 1;
            camera_target.vy += 32 - task->frame % 2 * 64;
        }
        if (task->frame == 12) {
            ShowTargetHit(task->target);
        }
        task->frame++;
        if (task->frame == 35) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_geki1 801B0D98 StartGroundShockOnTarget
 * WHAT IT DOES: Starts Ground Shock at one target.
 * HOW: Starts the task that runs it, with the middle of the target. The attacker's middle, where the wave starts, goes into a global.
 * Entry: target, attacker. Exit: nothing.
 */
void StartGroundShockOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunGroundShock)];
    GetActorBonePosition(attacker, battleModels[attacker].centerPart, &ground_shock_start_place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
}

/*
 * @routine m_geki1 801B0E5C StartGroundShock
 * WHAT IT DOES: Starts the attack Ground Shock.
 * HOW: Starts the task for the packet buffers, sends the textures to video RAM, lets the attack start at each target 4 frames apart, and plays its
 *      sound.
 * Entry: targets as bits, attacker. Exit: nothing.
 */
void StartGroundShock(s32 targets, s32 attacker)
{
    StartEffectTask(GroundShockPacketBufferTask);
    EffectTexturesLoad(ground_shock_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartGroundShockOnTarget);
    sound_command = 40;
    sound_first_value = SOUND_IN_THE_MIDDLE;
    sound_second_value = 371;
    RunSoundCommand();
}
