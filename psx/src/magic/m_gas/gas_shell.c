/* The enemy attack Gas Shell: a shell flies to the target and bursts; clouds of gas and glowing pieces come out of it. */
#include "attack_calls.h"

#define FLIGHT_FRAMES 8

/* The clouds' pictures, by the number in stepC. */
#define CLOUD_OF_BURST 0
#define CLOUD_OF_GAS 1
#define CLOUD_OF_SHOT 2

extern TintedSpriteRequest gas_shell_cloud_sprite;
extern SpriteSequence *gas_shell_cloud_animations[];
extern TintedSpriteRequest gas_shell_fragment_sprite;
extern SVECTOR gas_shell_model_turn;
extern ModelDrawRequest gas_shell_model_request;
extern TintedSpriteRequest gas_shell_glow_sprite;
extern s32 *gas_shell_models[];
extern void *gas_shell_packets;

extern void RandomPointOnSphere(s32 height, s32 speed, SVECTOR *way);

/*
 * @routine m_gas 801B04D8 DrawGasShellCloud
 * WHAT IT DOES: Draws one cloud of gas.
 * HOW: One of three animated sprites that faces the camera, one picture for each frame. The cloud of the shot is smaller than the others.
 * Entry: nothing; the running drawing task holds the place and, in stepC, which sprite. Exit: the packet pointer moves on.
 */
void DrawGasShellCloud(void)
{
    MovingEffectTask *cloud;

    cloud = &drawTasks[currentDrawTask];
    PlaceScaledBillboard(&cloud->place, cloud->stepC == CLOUD_OF_SHOT ? 0x2000 : 0x3000, 0);
    gas_shell_cloud_sprite.animation = gas_shell_cloud_animations[cloud->stepC];
    gas_shell_cloud_sprite.frame = cloud->frame;
    DRAW_SPRITE(&gas_shell_cloud_sprite, battle_packet_pointer);
    if (!battle_paused) {
        cloud->frame++;
        if (cloud->frame == gas_shell_cloud_animations[cloud->stepC]->frames) {
            cloud->state = -1;
        }
    }
}

/*
 * @routine m_gas 801B05DC DrawGasShellFragment
 * WHAT IT DOES: Draws one glowing piece of the burst shell and moves it on.
 * HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight and made larger. The first four pictures are
 *      smaller. It falls, bounces off the ground and gets darker in its last 8 frames. It ends after 20 frames.
 * Entry: nothing; the running task holds the place, the way, the turn in valueC and the picture in stepC. Exit: the packet pointer moves on.
 */
void DrawGasShellFragment(void)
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
    light = piece->frame < 12 ? 8 : 20 - piece->frame;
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
    gas_shell_fragment_sprite.frame = piece->stepC;
    gas_shell_fragment_sprite.code = light == 8 ? 0x2C : 0x2E;
    gas_shell_fragment_sprite.red = gas_shell_fragment_sprite.green = gas_shell_fragment_sprite.blue = light << 4;
    DRAW_SPRITE(&gas_shell_fragment_sprite, battle_packet_pointer);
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
        if (piece->frame == 20) {
            piece->state = -1;
        }
    }
}

/*
 * @routine m_gas 801B080C DrawGasShell
 * WHAT IT DOES: Draws the shell on its flight and moves it on.
 * HOW: The model points the way the shell flies; eight models follow each other. A sprite lies over it. After 8 frames the shell ends and leaves a
 *      cloud near its place.
 * Entry: nothing; the running task holds the place and the step. Exit: both packet pointers move on.
 */
void DrawGasShell(void)
{
    MATRIX direction;
    MATRIX matrix;
    MATRIX view;
    SVECTOR spare;              /* never used; the original keeps room for it */
    VECTOR scale = { 0x800, 0x1200, 0x800 };
    MovingEffectTask *shell;
    MovingEffectTask *cloud;

    shell = &effect_tasks[current_effect_task];
    BuildDirectionMatrix(&shell->step, &direction);
    RotMatrixYXZ(&gas_shell_model_turn, &matrix);
    MulMatrix0(&direction, &matrix, &matrix);
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = shell->place.vx;
    matrix.t[1] = shell->place.vy;
    matrix.t[2] = shell->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    gas_shell_model_request.model = gas_shell_models[shell->frame % 8];
    DRAW_MODEL(&gas_shell_model_request, gas_shell_packets);
    PlaceScaledBillboard(&shell->place, 0x1000, 0);
    DRAW_SPRITE(&gas_shell_glow_sprite, battle_packet_pointer);
    if (!battle_paused) {
        shell->place.vx += shell->step.vx;
        shell->place.vy += shell->step.vy;
        shell->place.vz += shell->step.vz;
        shell->frame++;
        if (shell->frame == FLIGHT_FRAMES) {
            cloud = &drawTasks[StartDrawTask(DrawGasShellCloud)];
            cloud->place.vx = shell->place.vx + rand() % 800 - 400;
            cloud->place.vy = shell->place.vy + rand() % 800 - 400;
            cloud->place.vz = shell->place.vz + rand() % 800 - 400;
            cloud->stepC = CLOUD_OF_BURST;
            shell->state = -1;
        }
    }
}

/*
 * @routine m_gas 801B0AEC RunGasShell
 * WHAT IT DOES: Runs Gas Shell at one target.
 * HOW: Frame 0 starts the shell and the cloud of the shot, frame 8 the twelve glowing pieces and the sound of the burst, frames 12 to 18 one cloud of
 *      gas each. The target is hit in frame 15. The task ends after 45 frames. It stands still while the battle is paused.
 * Entry: nothing; the running task holds the shooter's place, the target's place (step) and the target's number. Exit: nothing.
 */
void RunGasShell(void)
{
    s32 spare[12];              /* never used; the original keeps room for it */
    MovingEffectTask *task;
    MovingEffectTask *started;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            started = &drawTasks[StartDrawTask(DrawGasShellCloud)];
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
            started->stepC = CLOUD_OF_SHOT;
            started = &effect_tasks[StartEffectTask(DrawGasShell)];
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
            started->step.vx = (task->step.vx - task->place.vx) / FLIGHT_FRAMES;
            started->step.vy = (task->step.vy - task->place.vy) / FLIGHT_FRAMES;
            started->step.vz = (task->step.vz - task->place.vz) / FLIGHT_FRAMES;
        }
        if (task->frame == FLIGHT_FRAMES) {
            for (i = 0; i < 12; i++) {
                started = &effect_tasks[StartEffectTask(DrawGasShellFragment)];
                started->place.vx = task->step.vx + rand() % 400 - 200;
                started->place.vz = task->step.vz + rand() % 400 - 200;
                started->place.vy = 0;
                RandomPointOnSphere(-250, 100, &started->step);
                started->stepC = rand() % 20;
            }
            PlayBattleSoundAtActor(250, task->target, 0);
        }
        if (task->frame > 11 && task->frame < 19) {
            started = &drawTasks[StartDrawTask(DrawGasShellCloud)];
            started->place.vx = task->step.vx + rand() % 1200 - 600;
            started->place.vy = task->step.vy + rand() % 1200 - 600;
            started->place.vz = task->step.vz + rand() % 1200 - 600;
            started->stepC = CLOUD_OF_GAS;
        }
        if (task->frame == 15) {
            ShowTargetHit(task->target);
        }
        task->frame++;
        if (task->frame == 45) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_gas 801B0EAC StartGasShellOnTarget
 * WHAT IT DOES: Starts Gas Shell at one target.
 * HOW: Starts the task that runs it, with the place the shell comes from and the middle of the target, and plays the shot's sound.
 * Entry: target, attacker. Exit: nothing.
 */
void StartGasShellOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunGasShell)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart8, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
    PlayBattleSoundAtActor(355, attacker, 0);
}
