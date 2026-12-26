/* The Blaster attack: its course from the gathering of the power to the hit, and its start. */
#include "blaster.h"

#define FIRE_FRAME 30
#define ARRIVAL_FRAME 36
#define HIT_FRAME 72
#define SPARK_CIRCLE 800                /* how far from the target the first explosions begin */
#define HIT_SPREAD 1200

extern u8 blaster_textures[];
extern s16 blaster_explosion_angle;

/*
 * @routine m_blaster 801B12C8 RunBlaster
 * WHAT IT DOES: Runs the attack at one target.
 * HOW: Power gathers at the muzzle with a ball and three rings. Frame 30 fires: beam, shot, muzzle flash and a light over the screen. At 36 the
 *      ball of fire stands at the target and the stage goes dark red. In frames 51 to 65 two explosions a frame fly off round the target. A
 *      flash follows at 67, and at 72 the hit with four more explosions. The stage gets light again at 80, where the task ends.
 * Entry: nothing; the running task holds the muzzle in place and the target's middle in step. Exit: nothing.
 */
void RunBlaster(void)
{
    SVECTOR way;
    SVECTOR offset;
    SVECTOR unused;
    MovingEffectTask *task;
    MovingEffectTask *piece;
    s16 distance;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame >= 0 && task->frame <= 10 && !(task->frame % 4)) {
            piece = &effect_tasks[StartEffectTask(DrawBlasterRing)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
        }
        if (task->frame == 0) {
            piece = &effect_tasks[StartEffectTask(DrawBlasterCharge)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            piece->valueD = 0;
        }
        if (task->frame == FIRE_FRAME) {
            piece = &effect_tasks[StartEffectTask(DrawBlasterBeam)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            way.vx = task->step.vx - piece->place.vx;
            way.vy = task->step.vy - piece->place.vy;
            way.vz = task->step.vz - piece->place.vz;
            distance = SquareRoot0(way.vx * way.vx + way.vy * way.vy + way.vz * way.vz);
            piece->valueD = distance * 0x1200 / 3000;
            piece->stepD = 0;
            piece = &effect_tasks[StartEffectTask(DrawBlasterShot)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            piece->valueD = distance;
            piece->stepD = 0;
            piece = &effect_tasks[StartEffectTask(DrawBlasterMuzzleFlash)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            battle_packet_pointer = AddScreenColour(128, 128, 128);
        }
        if (task->frame == ARRIVAL_FRAME) {
            piece = &effect_tasks[StartEffectTask(DrawBlasterFireball)];
            piece->place.vx = task->step.vx;
            piece->place.vy = task->step.vy;
            piece->place.vz = task->step.vz;
            STAGE_COLOUR.b = STAGE_COLOUR.g = 0;
            STAGE_COLOUR.r = 32;
            FadeStageBrightness(0x1000, 10);
        }
        if (task->frame > 50 && task->frame < 66) {
            for (i = 0; i < 2; i++) {
                piece = &effect_tasks[StartEffectTask(DrawBlasterExplosion)];
                blaster_explosion_angle = task->frame << 9;
                offset.vx = rsin(blaster_explosion_angle) * SPARK_CIRCLE >> 12;
                offset.vz = rcos(blaster_explosion_angle) * SPARK_CIRCLE >> 12;
                piece->place.vx = task->step.vx + offset.vx;
                piece->place.vy = task->step.vy + rand() % 800;
                piece->place.vz = task->step.vz + offset.vz;
                piece->step.vx = offset.vx >> 2;
                piece->step.vz = offset.vz >> 2;
                piece->stepC = 0;
            }
        }
        if (task->frame == 67) {
            piece = &effect_tasks[StartEffectTask(DrawBlasterFlash)];
            piece->place.vx = task->step.vx;
            piece->place.vy = task->step.vy;
            piece->place.vz = task->step.vz;
        }
        if (task->frame == HIT_FRAME) {
            ShowTargetHit(task->target);
            for (i = 0; i < 4; i++) {
                piece = &effect_tasks[StartEffectTask(DrawBlasterExplosion)];
                piece->place.vx = task->step.vx;
                piece->place.vy = task->step.vy;
                piece->place.vz = task->step.vz;
                piece->place.vx += rand() % HIT_SPREAD - HIT_SPREAD / 2;
                piece->place.vy += rand() % HIT_SPREAD - HIT_SPREAD / 2;
                piece->place.vz += rand() % HIT_SPREAD - HIT_SPREAD / 2;
                piece->stepC = 1;
            }
            PlayBattleSoundAtActor(250, task->target, 64);
        }
        task->frame++;
        if (task->frame == 80) {
            FadeStageBrightness(0, 10);
            task->state = -1;
        }
    }
}

/*
 * @routine m_blaster 801B18D8 StartBlasterOnTarget
 * WHAT IT DOES: Starts the attack at one target.
 * HOW: The task gets the muzzle as its place and the middle of the target's body in step. The way from one to the other becomes the matrix that
 *      beam, shot and rings are turned with.
 * Entry: the target's number, the attacker's number. Exit: the matrix in blaster_way_matrix.
 */
void StartBlasterOnTarget(s32 target, s32 attacker)
{
    SVECTOR way;
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunBlaster)];
    GetActorBonePosition(attacker, MUZZLE_PART(attacker), &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    way.vx = task->step.vx - task->place.vx;
    way.vy = task->step.vy - task->place.vy;
    way.vz = task->step.vz - task->place.vz;
    BuildDirectionMatrix(&way, &blaster_way_matrix);
    task->target = target;
}

/*
 * @routine m_blaster 801B19DC StartBlaster
 * WHAT IT DOES: Starts the attack.
 * HOW: Starts the task that gives out the packet buffers, loads the textures, has the battle start the attack at every target in turn, four frames
 *      apart, and plays the sound of the gathering power at the attacker.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartBlaster(s32 targets, s32 attacker)
{
    StartEffectTask(SwitchBlasterPacketBuffer);
    EffectTexturesLoad(blaster_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartBlasterOnTarget);
    PlayBattleSoundAtActor(120, attacker, 64);
}
