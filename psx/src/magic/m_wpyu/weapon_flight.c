/* What runs the throw of a weapon of Yuffie: the start, the weapon or its blades, the hit. */
#include "yuffie_throw.h"

/*
 * @routine m_wpyu 801B14A4 RunYuffieThroughFlight
 * WHAT IT DOES: Runs the throw of a weapon of Yuffie that flies through the target.
 * HOW: On the first frame it works out direction and speed and starts the weapon, which covers a sixth of the way in a frame and spins. The hit shows
 *      with its sound on frame 7, and the task ends on frame 30. It halts while the battle is paused.
 * Entry: nothing; the running task counts the frames. Exit: the direction of the throw.
 */
void RunYuffieThroughFlight(void)
{
    VECTOR spare;               /* never used; the original keeps room for it */
    MovingEffectTask *throw;
    MovingEffectTask *weapon;
    s32 speed;
    s32 distance;

    throw = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (throw->frame == 0) {
            yuffie_throw_direction.vx = yuffie_throw_target_place.vx - yuffie_throw_start_place.vx;
            yuffie_throw_direction.vy = yuffie_throw_target_place.vy - yuffie_throw_start_place.vy;
            yuffie_throw_direction.vz = yuffie_throw_target_place.vz - yuffie_throw_start_place.vz;
            distance = VectorNormal(&yuffie_throw_direction, &yuffie_throw_direction);
            speed = SquareRoot0(distance) * 2 / 12;
            weapon = &effect_tasks[StartEffectTask(DrawYuffieThroughWeapon)];
            weapon->place = yuffie_throw_start_place;
            weapon->step.vx = speed * yuffie_throw_direction.vx >> 12;
            weapon->step.vy = speed * yuffie_throw_direction.vy >> 12;
            weapon->step.vz = speed * yuffie_throw_direction.vz >> 12;
            weapon->valueC = 0;
            weapon->stepC = 700;
        }
        if (throw->frame == 7) {
            ShowTargetHit(yuffie_throw_target);
            PlayEffectSound(EFFECT_SOUND, GetSoundPan(&yuffie_throw_target_place), 345);
        }
        if (throw->frame >= END_FRAME) {
            throw->state = -1;
        }
        throw->frame++;
    }
}

/*
 * @routine m_wpyu 801B169C RunYuffieReturnFlight
 * WHAT IT DOES: Runs the throw of a weapon of Yuffie that comes back.
 * HOW: On the first frame it works out direction and speed and starts the weapon, which covers a quarter of the way in a frame and spins. The hit
 *      shows with its sound on frame 20, when the weapon passes the target on its way back. The task ends on frame 30. It halts while the battle is
 *      paused.
 * Entry: nothing; the running task counts the frames. Exit: the direction of the throw.
 */
void RunYuffieReturnFlight(void)
{
    VECTOR spare;               /* never used; the original keeps room for it */
    MovingEffectTask *throw;
    MovingEffectTask *weapon;
    s32 speed;
    s32 distance;

    throw = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (throw->frame == 0) {
            yuffie_throw_direction.vx = yuffie_throw_target_place.vx - yuffie_throw_start_place.vx;
            yuffie_throw_direction.vy = yuffie_throw_target_place.vy - yuffie_throw_start_place.vy;
            yuffie_throw_direction.vz = yuffie_throw_target_place.vz - yuffie_throw_start_place.vz;
            distance = VectorNormal(&yuffie_throw_direction, &yuffie_throw_direction);
            speed = SquareRoot0(distance) * 3 / 12;
            weapon = &effect_tasks[StartEffectTask(DrawYuffieReturnWeapon)];
            weapon->place = yuffie_throw_start_place;
            weapon->step.vx = speed * yuffie_throw_direction.vx >> 12;
            weapon->step.vy = speed * yuffie_throw_direction.vy >> 12;
            weapon->step.vz = speed * yuffie_throw_direction.vz >> 12;
            weapon->valueC = 0;
            weapon->stepC = 700;
        }
        if (throw->frame == 20) {
            ShowTargetHit(yuffie_throw_target);
            PlayEffectSound(EFFECT_SOUND, GetSoundPan(&yuffie_throw_target_place), 345);
        }
        if (throw->frame >= END_FRAME) {
            throw->state = -1;
        }
        throw->frame++;
    }
}

/*
 * @routine m_wpyu 801B1878 RunYuffieSwarmFlight
 * WHAT IT DOES: Runs the throw of the Spiral Shuriken and the Magic Shuriken: the weapon vanishes and comes back as seven blades.
 * HOW: On the first frame it starts the weapon with a speed of 300. On each of the frames 7 to 13 it starts one blade that ends at a random point of
 *      the target's body: the blade begins four steps before that point, with a random speed and spin, and lives so long that all vanish together.
 *      The hit shows with its sound on frame 26, and the task ends on frame 30. It halts while the battle is paused.
 * Entry: nothing; the running task counts the frames. Exit: the direction of the throw.
 */
void RunYuffieSwarmFlight(void)
{
    VECTOR spare;               /* never used; the original keeps room for it */
    MovingEffectTask *throw;
    MovingEffectTask *blade;
    s32 speed;
    s32 step;

    throw = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (throw->frame == 0) {
            yuffie_throw_direction.vx = yuffie_throw_target_place.vx - yuffie_throw_start_place.vx;
            yuffie_throw_direction.vy = yuffie_throw_target_place.vy - yuffie_throw_start_place.vy;
            yuffie_throw_direction.vz = yuffie_throw_target_place.vz - yuffie_throw_start_place.vz;
            VectorNormal(&yuffie_throw_direction, &yuffie_throw_direction);
            blade = &effect_tasks[StartEffectTask(DrawYuffieSwarmWeapon)];
            blade->place = yuffie_throw_start_place;
            blade->step.vx = yuffie_throw_direction.vx * 300 >> 12;
            blade->step.vy = yuffie_throw_direction.vy * 300 >> 12;
            blade->step.vz = yuffie_throw_direction.vz * 300 >> 12;
            blade->valueC = 0;
            blade->stepC = 700;
        }
        if (throw->frame >= 7 && throw->frame <= 13) {
            blade = &effect_tasks[StartEffectTask(DrawYuffieSwarmBlade)];
            blade->place = yuffie_throw_target_place;
            step = battleModels[yuffie_throw_target].bodyRadius;
            blade->place.vx += rand() % (step * 2) - step;
            blade->place.vy += rand() % (step * 2) - step;
            blade->place.vz += rand() % (step * 2) - step;
            speed = rand() % 150 + 300;
            step = speed * yuffie_throw_direction.vx >> 12;
            blade->place.vx -= step * 4;
            blade->step.vx = step;
            step = speed * yuffie_throw_direction.vy >> 12;
            blade->place.vy -= step * 4;
            blade->step.vy = step;
            step = speed * yuffie_throw_direction.vz >> 12;
            blade->place.vz -= step * 4;
            blade->step.vz = step;
            blade->valueC = rand() % 200 + 300;
            blade->stepC = rand() % 300 + 400;
            LIFE(blade) = 16 - (throw->frame - 13);
        }
        if (throw->frame == 26) {
            ShowTargetHit(yuffie_throw_target);
            PlayEffectSound(EFFECT_SOUND, GetSoundPan(&yuffie_throw_target_place), 341);
        }
        if (throw->frame >= END_FRAME) {
            throw->state = -1;
        }
        throw->frame++;
    }
}

/*
 * @routine m_wpyu 801B23C8 BeginYuffieWeaponFlight
 * WHAT IT DOES: First step of the throw: takes the places of thrower and target and starts the task for the way the weapon flies.
 * HOW: Both places are the body parts that effects are aimed at. The turn of the thrower is kept beside its place and gives the direction it faces.
 *      Nothing here uses that direction. Motion 0 goes through the target, 1 comes back, 2 comes again as seven blades, 3 throws coins. It runs once.
 * Entry: nothing. Exit: the places, the direction the thrower faces.
 */
void BeginYuffieWeaponFlight(void)
{
    SVECTOR turn;
    MATRIX matrix;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    task->state = -1;
    GetActorBonePosition(yuffie_throw_target, battleModels[yuffie_throw_target].centerPart, &yuffie_throw_target_place);
    GetActorBonePosition(yuffie_throw_thrower, battleModels[yuffie_throw_thrower].centerPart, &yuffie_throw_start_place);
    yuffie_throw_start_place.pad = battleModels[yuffie_throw_thrower].turn.vy;
    turn.vx = 0;
    turn.vy = yuffie_throw_start_place.pad;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    ApplyMatrixLV(&matrix, &yuffie_throw_model_axis, &yuffie_throw_facing);
    switch (yuffie_throw_motion) {
    case 0:
        task = &effect_tasks[StartEffectTask(RunYuffieThroughFlight)];
        break;
    case 1:
        task = &effect_tasks[StartEffectTask(RunYuffieReturnFlight)];
        break;
    case 2:
        task = &effect_tasks[StartEffectTask(RunYuffieSwarmFlight)];
        break;
    case 3:
        task = &effect_tasks[StartEffectTask(RunCoinThrow)];
        break;
    }
    task->target = 0;
}
