/* The same code as magic/m_wpba/start.c, with the addresses of m_wpbi (tools/clone.py). */
#include "ff7.h"
extern u8 quicksilver_model[];
extern u8 *vincent_throw_model;
extern s32 vincent_throw_motion;
extern void StartVincentWeaponThrow(void);
extern u8 shotgun_model[];
extern u8 shortbarrel_model[];
extern u8 lariat_model[];
extern u8 winchester_model[];
extern u8 peacemaker_model[];
extern u8 buntline_model[];
extern u8 long_barrel_r_model[];
extern u8 silver_rifle_model[];
extern u8 sniper_cr_model[];
extern u8 supershot_st_model[];
extern u8 outsider_model[];
extern u8 death_penalty_model[];

/*
 * @routine m_wpbi 801B0054 StartQuicksilverThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartQuicksilverThrow(void)
{
    vincent_throw_model = quicksilver_model;
    vincent_throw_motion = 0;
    StartVincentWeaponThrow();
}

/*
 * @routine m_wpbi 801B008C StartShotgunThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartShotgunThrow(void)
{
    vincent_throw_model = shotgun_model;
    vincent_throw_motion = 0;
    StartVincentWeaponThrow();
}

/*
 * @routine m_wpbi 801B00C4 StartShortbarrelThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartShortbarrelThrow(void)
{
    vincent_throw_model = shortbarrel_model;
    vincent_throw_motion = 0;
    StartVincentWeaponThrow();
}

/*
 * @routine m_wpbi 801B00FC StartLariatThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartLariatThrow(void)
{
    vincent_throw_model = lariat_model;
    vincent_throw_motion = 0;
    StartVincentWeaponThrow();
}

/*
 * @routine m_wpbi 801B0134 StartWinchesterThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartWinchesterThrow(void)
{
    vincent_throw_model = winchester_model;
    vincent_throw_motion = 0;
    StartVincentWeaponThrow();
}

/*
 * @routine m_wpbi 801B016C StartPeacemakerThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartPeacemakerThrow(void)
{
    vincent_throw_model = peacemaker_model;
    vincent_throw_motion = 0;
    StartVincentWeaponThrow();
}

/*
 * @routine m_wpbi 801B01A4 StartBuntlineThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartBuntlineThrow(void)
{
    vincent_throw_model = buntline_model;
    vincent_throw_motion = 0;
    StartVincentWeaponThrow();
}

/*
 * @routine m_wpbi 801B01DC StartLongBarrelRThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartLongBarrelRThrow(void)
{
    vincent_throw_model = long_barrel_r_model;
    vincent_throw_motion = 0;
    StartVincentWeaponThrow();
}

/*
 * @routine m_wpbi 801B0214 StartSilverRifleThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartSilverRifleThrow(void)
{
    vincent_throw_model = silver_rifle_model;
    vincent_throw_motion = 0;
    StartVincentWeaponThrow();
}

/*
 * @routine m_wpbi 801B024C StartSniperCRThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartSniperCRThrow(void)
{
    vincent_throw_model = sniper_cr_model;
    vincent_throw_motion = 0;
    StartVincentWeaponThrow();
}

/*
 * @routine m_wpbi 801B0284 StartSupershotSTThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartSupershotSTThrow(void)
{
    vincent_throw_model = supershot_st_model;
    vincent_throw_motion = 0;
    StartVincentWeaponThrow();
}

/*
 * @routine m_wpbi 801B02BC StartOutsiderThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartOutsiderThrow(void)
{
    vincent_throw_model = outsider_model;
    vincent_throw_motion = 0;
    StartVincentWeaponThrow();
}

/*
 * @routine m_wpbi 801B02F4 StartDeathPenaltyThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartDeathPenaltyThrow(void)
{
    vincent_throw_model = death_penalty_model;
    vincent_throw_motion = 0;
    StartVincentWeaponThrow();
}
