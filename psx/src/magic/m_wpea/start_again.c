/* The same code as magic/m_wpea/start.c, with the addresses of m_wpea (tools/clone.py). */
#include "ff7.h"
extern s32 rand(void);
extern s32 mythril_rod_model[];
extern s32 *aerith_throw_model;
extern s32 aerith_throw_motion;
extern void StartAerithWeaponThrow(s32 targets, s32 thrower);
extern s32 full_metal_staff_model[];
extern s32 striking_staff_model[];
extern s32 prism_staff_model[];
extern s32 aurora_rod_model[];
extern s32 wizard_staff_model[];
extern s32 wizer_staff_model[];
extern s32 fairy_tale_model[];
extern s32 umbrella_model[];
extern s32 princess_guard_model[];

/*
 * @routine m_wpea 801B00C0 StartMythrilRodThrow
 * WHAT IT DOES: Starts the effect of throwing one kind of weapon.
 * HOW: Sets the weapon's model, picks one of the two motions at random and starts the common part.
 * Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
 */
void StartMythrilRodThrow(s32 targets, s32 thrower)
{
    aerith_throw_model = mythril_rod_model;
    aerith_throw_motion = rand() % 2;
    StartAerithWeaponThrow(targets, thrower);
}

/*
 * @routine m_wpea 801B012C StartFullMetalStaffThrow
 * WHAT IT DOES: Starts the effect of throwing one kind of weapon.
 * HOW: Sets the weapon's model, picks one of the two motions at random and starts the common part.
 * Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
 */
void StartFullMetalStaffThrow(s32 targets, s32 thrower)
{
    aerith_throw_model = full_metal_staff_model;
    aerith_throw_motion = rand() % 2;
    StartAerithWeaponThrow(targets, thrower);
}

/*
 * @routine m_wpea 801B0198 StartStrikingStaffThrow
 * WHAT IT DOES: Starts the effect of throwing one kind of weapon.
 * HOW: Sets the weapon's model, picks one of the two motions at random and starts the common part.
 * Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
 */
void StartStrikingStaffThrow(s32 targets, s32 thrower)
{
    aerith_throw_model = striking_staff_model;
    aerith_throw_motion = rand() % 2;
    StartAerithWeaponThrow(targets, thrower);
}

/*
 * @routine m_wpea 801B0204 StartPrismStaffThrow
 * WHAT IT DOES: Starts the effect of throwing one kind of weapon.
 * HOW: Sets the weapon's model, picks one of the two motions at random and starts the common part.
 * Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
 */
void StartPrismStaffThrow(s32 targets, s32 thrower)
{
    aerith_throw_model = prism_staff_model;
    aerith_throw_motion = rand() % 2;
    StartAerithWeaponThrow(targets, thrower);
}

/*
 * @routine m_wpea 801B0270 StartAuroraRodThrow
 * WHAT IT DOES: Starts the effect of throwing one kind of weapon.
 * HOW: Sets the weapon's model, picks one of the two motions at random and starts the common part.
 * Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
 */
void StartAuroraRodThrow(s32 targets, s32 thrower)
{
    aerith_throw_model = aurora_rod_model;
    aerith_throw_motion = rand() % 2;
    StartAerithWeaponThrow(targets, thrower);
}

/*
 * @routine m_wpea 801B02DC StartWizardStaffThrow
 * WHAT IT DOES: Starts the effect of throwing one kind of weapon.
 * HOW: Sets the weapon's model, picks one of the two motions at random and starts the common part.
 * Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
 */
void StartWizardStaffThrow(s32 targets, s32 thrower)
{
    aerith_throw_model = wizard_staff_model;
    aerith_throw_motion = rand() % 2;
    StartAerithWeaponThrow(targets, thrower);
}

/*
 * @routine m_wpea 801B0348 StartWizerStaffThrow
 * WHAT IT DOES: Starts the effect of throwing one kind of weapon.
 * HOW: Sets the weapon's model, picks one of the two motions at random and starts the common part.
 * Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
 */
void StartWizerStaffThrow(s32 targets, s32 thrower)
{
    aerith_throw_model = wizer_staff_model;
    aerith_throw_motion = rand() % 2;
    StartAerithWeaponThrow(targets, thrower);
}

/*
 * @routine m_wpea 801B03B4 StartFairyTaleThrow
 * WHAT IT DOES: Starts the effect of throwing one kind of weapon.
 * HOW: Sets the weapon's model, picks one of the two motions at random and starts the common part.
 * Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
 */
void StartFairyTaleThrow(s32 targets, s32 thrower)
{
    aerith_throw_model = fairy_tale_model;
    aerith_throw_motion = rand() % 2;
    StartAerithWeaponThrow(targets, thrower);
}

/*
 * @routine m_wpea 801B0420 StartUmbrellaThrow
 * WHAT IT DOES: Starts the effect of throwing one kind of weapon.
 * HOW: Sets the weapon's model, picks one of the two motions at random and starts the common part.
 * Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
 */
void StartUmbrellaThrow(s32 targets, s32 thrower)
{
    aerith_throw_model = umbrella_model;
    aerith_throw_motion = rand() % 2;
    StartAerithWeaponThrow(targets, thrower);
}

/*
 * @routine m_wpea 801B048C StartPrincessGuardThrow
 * WHAT IT DOES: Starts the effect of throwing one kind of weapon.
 * HOW: Sets the weapon's model, picks one of the two motions at random and starts the common part.
 * Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
 */
void StartPrincessGuardThrow(s32 targets, s32 thrower)
{
    aerith_throw_model = princess_guard_model;
    aerith_throw_motion = rand() % 2;
    StartAerithWeaponThrow(targets, thrower);
}
