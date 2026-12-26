/* The same code as magic/m_wpba/start_tumbling.c, with the addresses of m_wpyu (tools/clone.py). */
#include "ff7.h"
extern s32 boomerang_model[];
extern s32 *yuffie_throw_model;
extern s32 yuffie_throw_motion;
extern void StartYuffieWeaponThrow(s32 targets, s32 thrower);
extern s32 razor_ring_model[];
extern s32 superball_model[];
extern s32 rising_sun_model[];

/*
 * @routine m_wpyu 801B008C StartBoomerangThrow
 * WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that flies out and back.
 * HOW: Sets the weapon's model and motion 1 and starts the common part.
 * Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
 */
void StartBoomerangThrow(s32 targets, s32 thrower)
{
    yuffie_throw_model = boomerang_model;
    yuffie_throw_motion = 1;
    StartYuffieWeaponThrow(targets, thrower);
}

/*
 * @routine m_wpyu 801B0100 StartRazorRingThrow
 * WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that flies out and back.
 * HOW: Sets the weapon's model and motion 1 and starts the common part.
 * Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
 */
void StartRazorRingThrow(s32 targets, s32 thrower)
{
    yuffie_throw_model = razor_ring_model;
    yuffie_throw_motion = 1;
    StartYuffieWeaponThrow(targets, thrower);
}

/*
 * @routine m_wpyu 801B0258 StartSuperballThrow
 * WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that flies out and back.
 * HOW: Sets the weapon's model and motion 1 and starts the common part.
 * Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
 */
void StartSuperballThrow(s32 targets, s32 thrower)
{
    yuffie_throw_model = superball_model;
    yuffie_throw_motion = 1;
    StartYuffieWeaponThrow(targets, thrower);
}

/*
 * @routine m_wpyu 801B02D0 StartRisingSunThrow
 * WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that flies out and back.
 * HOW: Sets the weapon's model and motion 1 and starts the common part.
 * Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
 */
void StartRisingSunThrow(s32 targets, s32 thrower)
{
    yuffie_throw_model = rising_sun_model;
    yuffie_throw_motion = 1;
    StartYuffieWeaponThrow(targets, thrower);
}
