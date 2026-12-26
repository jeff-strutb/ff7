/* The same code as magic/m_wpsi/start_spirit_lance.c, with the addresses of m_wpyu (tools/clone.py). */
#include "ff7.h"
extern s32 spiral_shuriken_model[];
extern s32 *yuffie_throw_model;
extern s32 yuffie_throw_motion;
extern void StartYuffieWeaponThrow(s32 targets, s32 thrower);
extern s32 magic_shuriken_model[];

/*
 * @routine m_wpyu 801B021C StartSpiralShurikenThrow
 * WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that comes again as seven blades.
 * HOW: Sets the weapon's model and motion 2 and starts the common part.
 * Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
 */
void StartSpiralShurikenThrow(s32 targets, s32 thrower)
{
    yuffie_throw_model = spiral_shuriken_model;
    yuffie_throw_motion = 2;
    StartYuffieWeaponThrow(targets, thrower);
}

/*
 * @routine m_wpyu 801B0294 StartMagicShurikenThrow
 * WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that comes again as seven blades.
 * HOW: Sets the weapon's model and motion 2 and starts the common part.
 * Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
 */
void StartMagicShurikenThrow(s32 targets, s32 thrower)
{
    yuffie_throw_model = magic_shuriken_model;
    yuffie_throw_motion = 2;
    StartYuffieWeaponThrow(targets, thrower);
}
