/* The same code as magic/m_wpba/start.c, with the addresses of m_wpsi (tools/clone.py). */
#include "ff7.h"
extern u8 spear_model[];
extern u8 *cid_throw_model;
extern s32 cid_throw_motion;
extern void StartCidWeaponThrow(void);
extern u8 slash_lance_model[];
extern u8 trident_model[];
extern u8 partisan_model[];
extern u8 javelin_model[];
extern u8 grow_lance_model[];
extern u8 mop_model[];
extern u8 dragoon_lance_model[];
extern u8 flayer_model[];
extern u8 venus_gospel_model[];

/*
 * @routine m_wpsi 801B0054 StartSpearThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartSpearThrow(void)
{
    cid_throw_model = spear_model;
    cid_throw_motion = 0;
    StartCidWeaponThrow();
}

/*
 * @routine m_wpsi 801B008C StartSlashLanceThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartSlashLanceThrow(void)
{
    cid_throw_model = slash_lance_model;
    cid_throw_motion = 0;
    StartCidWeaponThrow();
}

/*
 * @routine m_wpsi 801B00C4 StartTridentThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartTridentThrow(void)
{
    cid_throw_model = trident_model;
    cid_throw_motion = 0;
    StartCidWeaponThrow();
}

/*
 * @routine m_wpsi 801B0138 StartPartisanThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartPartisanThrow(void)
{
    cid_throw_model = partisan_model;
    cid_throw_motion = 0;
    StartCidWeaponThrow();
}

/*
 * @routine m_wpsi 801B01AC StartJavelinThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartJavelinThrow(void)
{
    cid_throw_model = javelin_model;
    cid_throw_motion = 0;
    StartCidWeaponThrow();
}

/*
 * @routine m_wpsi 801B01E4 StartGrowLanceThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartGrowLanceThrow(void)
{
    cid_throw_model = grow_lance_model;
    cid_throw_motion = 0;
    StartCidWeaponThrow();
}

/*
 * @routine m_wpsi 801B021C StartMopThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartMopThrow(void)
{
    cid_throw_model = mop_model;
    cid_throw_motion = 0;
    StartCidWeaponThrow();
}

/*
 * @routine m_wpsi 801B0254 StartDragoonLanceThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartDragoonLanceThrow(void)
{
    cid_throw_model = dragoon_lance_model;
    cid_throw_motion = 0;
    StartCidWeaponThrow();
}

/*
 * @routine m_wpsi 801B02C8 StartFlayerThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartFlayerThrow(void)
{
    cid_throw_model = flayer_model;
    cid_throw_motion = 0;
    StartCidWeaponThrow();
}

/*
 * @routine m_wpsi 801B033C StartVenusGospelThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartVenusGospelThrow(void)
{
    cid_throw_model = venus_gospel_model;
    cid_throw_motion = 0;
    StartCidWeaponThrow();
}
