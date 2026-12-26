/* The ways into the throw for the weapons of Aerith. */
#include "../effect.h"

extern s32 guard_stick_model[];
extern s32 *aerith_throw_model;
extern s32 aerith_throw_motion;
extern void StartAerithWeaponThrow(s32 targets, s32 thrower);

/*
 * @routine m_wpea 801B0054 StartGuardStickThrow
 * WHAT IT DOES: Starts the effect of throwing one kind of weapon.
 * HOW: Sets the weapon's model, picks one of the two motions at random and starts the common part.
 * Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
 */
void StartGuardStickThrow(s32 targets, s32 thrower)
{
    aerith_throw_model = guard_stick_model;
    aerith_throw_motion = rand() % 2;
    StartAerithWeaponThrow(targets, thrower);
}
