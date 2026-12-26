/* The same code as magic/m_wpba/start.c, with the addresses of m_wpba (tools/clone.py). */
#include "ff7.h"
extern u8 atomic_scissors_model[];
extern u8 *barret_throw_model;
extern s32 barret_throw_motion;
extern void StartBarretWeaponThrow(void);
extern u8 chainsaw_model[];
extern u8 drill_arm_model[];
extern u8 rocket_punch_model[];
extern u8 pile_banger_model[];

/*
 * @routine m_wpba 801B00C8 StartAtomicScissorsThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartAtomicScissorsThrow(void)
{
    barret_throw_model = atomic_scissors_model;
    barret_throw_motion = 0;
    StartBarretWeaponThrow();
}

/*
 * @routine m_wpba 801B013C StartChainsawThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartChainsawThrow(void)
{
    barret_throw_model = chainsaw_model;
    barret_throw_motion = 0;
    StartBarretWeaponThrow();
}

/*
 * @routine m_wpba 801B0228 StartDrillArmThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartDrillArmThrow(void)
{
    barret_throw_model = drill_arm_model;
    barret_throw_motion = 0;
    StartBarretWeaponThrow();
}

/*
 * @routine m_wpba 801B029C StartRocketPunchThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartRocketPunchThrow(void)
{
    barret_throw_model = rocket_punch_model;
    barret_throw_motion = 0;
    StartBarretWeaponThrow();
}

/*
 * @routine m_wpba 801B0310 StartPileBangerThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartPileBangerThrow(void)
{
    barret_throw_model = pile_banger_model;
    barret_throw_motion = 0;
    StartBarretWeaponThrow();
}
