/* The ways into this effect. */
#include "ff7.h"

extern u8 gatling_gun_model[];
extern u8 *barret_throw_model;
extern s32 barret_throw_motion;
extern void StartBarretWeaponThrow(void);

/*
 * @routine m_wpba 801B0054 StartGatlingGunThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartGatlingGunThrow(void)
{
    barret_throw_model = gatling_gun_model;
    barret_throw_motion = 0;
    StartBarretWeaponThrow();
}
