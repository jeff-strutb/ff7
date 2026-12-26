/* The same code as magic/m_wpba/start_tumbling.c, with the addresses of m_wpsi (tools/clone.py). */
#include "ff7.h"
extern s32 mast_ax_model[];
extern s32 *cid_throw_model;
extern s32 cid_throw_motion;
extern void StartCidWeaponThrow(s32 targets, s32 thrower);
extern s32 viper_halberd_model[];
extern s32 scimitar_model[];

/*
 * @routine m_wpsi 801B00FC StartMastAxThrow
 * WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that flies straight.
 * HOW: Sets the weapon's model and motion 1 and starts the common part.
 * Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
 */
void StartMastAxThrow(s32 targets, s32 thrower)
{
    cid_throw_model = mast_ax_model;
    cid_throw_motion = 1;
    StartCidWeaponThrow(targets, thrower);
}

/*
 * @routine m_wpsi 801B0170 StartViperHalberdThrow
 * WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that flies straight.
 * HOW: Sets the weapon's model and motion 1 and starts the common part.
 * Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
 */
void StartViperHalberdThrow(s32 targets, s32 thrower)
{
    cid_throw_model = viper_halberd_model;
    cid_throw_motion = 1;
    StartCidWeaponThrow(targets, thrower);
}

/*
 * @routine m_wpsi 801B028C StartScimitarThrow
 * WHAT IT DOES: Starts the effect of throwing one kind of weapon, one that flies straight.
 * HOW: Sets the weapon's model and motion 1 and starts the common part.
 * Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
 */
void StartScimitarThrow(s32 targets, s32 thrower)
{
    cid_throw_model = scimitar_model;
    cid_throw_motion = 1;
    StartCidWeaponThrow(targets, thrower);
}
