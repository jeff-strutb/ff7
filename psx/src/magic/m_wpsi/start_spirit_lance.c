/* The way into the throw for the Spirit Lance. */
#include "spirit_lance.h"

/*
 * @routine m_wpsi 801B0300 StartSpiritLanceThrow
 * WHAT IT DOES: Starts the effect of throwing the Spirit Lance.
 * HOW: Sets the lance's model and motion 2, the flight with two bands of light, and starts the common part.
 * Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
 */
void StartSpiritLanceThrow(s32 targets, s32 thrower)
{
    cid_throw_model = spirit_lance_model;
    cid_throw_motion = 2;
    StartCidWeaponThrow(targets, thrower);
}
