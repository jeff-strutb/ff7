/* The same code as magic/m_wpba/start_tumbling.c, with the addresses of m_wpba (tools/clone.py). */
#include "ff7.h"
extern s32 heavy_vulcan_model[];
extern s32 *barret_throw_model;
extern s32 barret_throw_motion;
extern void StartBarretWeaponThrow(s32 targets, s32 thrower);
extern s32 microlaser_model[];
extern s32 am_cannon_model[];
extern s32 w_machine_gun_model[];
extern s32 solid_bazooka_model[];
extern s32 enemy_launcher_model[];
extern s32 max_ray_model[];
extern s32 missing_score_model[];

/*
 * @routine m_wpba 801B0100 StartHeavyVulcanThrow
 * WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that tumbles.
 * HOW: Sets the weapon's model and motion 1 and starts the common part.
 * Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
 */
void StartHeavyVulcanThrow(s32 targets, s32 thrower)
{
    barret_throw_model = heavy_vulcan_model;
    barret_throw_motion = 1;
    StartBarretWeaponThrow(targets, thrower);
}

/*
 * @routine m_wpba 801B0174 StartMicrolaserThrow
 * WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that tumbles.
 * HOW: Sets the weapon's model and motion 1 and starts the common part.
 * Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
 */
void StartMicrolaserThrow(s32 targets, s32 thrower)
{
    barret_throw_model = microlaser_model;
    barret_throw_motion = 1;
    StartBarretWeaponThrow(targets, thrower);
}

/*
 * @routine m_wpba 801B01B0 StartAMCannonThrow
 * WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that tumbles.
 * HOW: Sets the weapon's model and motion 1 and starts the common part.
 * Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
 */
void StartAMCannonThrow(s32 targets, s32 thrower)
{
    barret_throw_model = am_cannon_model;
    barret_throw_motion = 1;
    StartBarretWeaponThrow(targets, thrower);
}

/*
 * @routine m_wpba 801B01EC StartWMachineGunThrow
 * WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that tumbles.
 * HOW: Sets the weapon's model and motion 1 and starts the common part.
 * Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
 */
void StartWMachineGunThrow(s32 targets, s32 thrower)
{
    barret_throw_model = w_machine_gun_model;
    barret_throw_motion = 1;
    StartBarretWeaponThrow(targets, thrower);
}

/*
 * @routine m_wpba 801B0260 StartSolidBazookaThrow
 * WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that tumbles.
 * HOW: Sets the weapon's model and motion 1 and starts the common part.
 * Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
 */
void StartSolidBazookaThrow(s32 targets, s32 thrower)
{
    barret_throw_model = solid_bazooka_model;
    barret_throw_motion = 1;
    StartBarretWeaponThrow(targets, thrower);
}

/*
 * @routine m_wpba 801B02D4 StartEnemyLauncherThrow
 * WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that tumbles.
 * HOW: Sets the weapon's model and motion 1 and starts the common part.
 * Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
 */
void StartEnemyLauncherThrow(s32 targets, s32 thrower)
{
    barret_throw_model = enemy_launcher_model;
    barret_throw_motion = 1;
    StartBarretWeaponThrow(targets, thrower);
}

/*
 * @routine m_wpba 801B0348 StartMaxRayThrow
 * WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that tumbles.
 * HOW: Sets the weapon's model and motion 1 and starts the common part.
 * Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
 */
void StartMaxRayThrow(s32 targets, s32 thrower)
{
    barret_throw_model = max_ray_model;
    barret_throw_motion = 1;
    StartBarretWeaponThrow(targets, thrower);
}

/*
 * @routine m_wpba 801B0384 StartMissingScoreThrow
 * WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that tumbles.
 * HOW: Sets the weapon's model and motion 1 and starts the common part.
 * Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
 */
void StartMissingScoreThrow(s32 targets, s32 thrower)
{
    barret_throw_model = missing_score_model;
    barret_throw_motion = 1;
    StartBarretWeaponThrow(targets, thrower);
}
