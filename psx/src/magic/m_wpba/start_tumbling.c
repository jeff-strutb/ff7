/* The ways into the throw for the guns of Barret that tumble. */
#include "../effect.h"

extern s32 assault_gun_model[];
extern s32 *barret_throw_model;
extern s32 barret_throw_motion;
extern void StartBarretWeaponThrow(s32 targets, s32 thrower);

/*
 * @routine m_wpba 801B008C StartAssaultGunThrow
 * WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that tumbles.
 * HOW: Sets the weapon's model and motion 1 and starts the common part.
 * Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
 */
void StartAssaultGunThrow(s32 targets, s32 thrower)
{
    barret_throw_model = assault_gun_model;
    barret_throw_motion = 1;
    StartBarretWeaponThrow(targets, thrower);
}
