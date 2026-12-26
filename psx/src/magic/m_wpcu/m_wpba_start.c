/* The same code as magic/m_wpba/start.c, with the addresses of m_wpcu (tools/clone.py). */
#include "ff7.h"
extern u8 buster_sword_model[];
extern u8 *cloud_throw_model;
extern s32 cloud_throw_motion;
extern void StartCloudWeaponThrow(void);
extern u8 hardedge_model[];
extern u8 butterfly_edge_model[];
extern u8 enhance_sword_model[];
extern u8 organics_model[];
extern u8 crystal_sword_model[];
extern u8 force_stealer_model[];
extern u8 rune_blade_model[];
extern u8 murasame_model[];
extern u8 nail_bat_model[];
extern u8 yoshiyuki_model[];
extern u8 apocalypse_model[];
extern u8 heavens_cloud_model[];
extern u8 ragnarok_model[];
extern u8 ultima_weapon_model[];

/*
 * @routine m_wpcu 801B0054 StartBusterSwordThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartBusterSwordThrow(void)
{
    cloud_throw_model = buster_sword_model;
    cloud_throw_motion = 0;
    StartCloudWeaponThrow();
}

/*
 * @routine m_wpcu 801B008C StartHardedgeThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartHardedgeThrow(void)
{
    cloud_throw_model = hardedge_model;
    cloud_throw_motion = 0;
    StartCloudWeaponThrow();
}

/*
 * @routine m_wpcu 801B00C4 StartButterflyEdgeThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartButterflyEdgeThrow(void)
{
    cloud_throw_model = butterfly_edge_model;
    cloud_throw_motion = 0;
    StartCloudWeaponThrow();
}

/*
 * @routine m_wpcu 801B00FC StartEnhanceSwordThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartEnhanceSwordThrow(void)
{
    cloud_throw_model = enhance_sword_model;
    cloud_throw_motion = 0;
    StartCloudWeaponThrow();
}

/*
 * @routine m_wpcu 801B0134 StartOrganicsThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartOrganicsThrow(void)
{
    cloud_throw_model = organics_model;
    cloud_throw_motion = 0;
    StartCloudWeaponThrow();
}

/*
 * @routine m_wpcu 801B016C StartCrystalSwordThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartCrystalSwordThrow(void)
{
    cloud_throw_model = crystal_sword_model;
    cloud_throw_motion = 0;
    StartCloudWeaponThrow();
}

/*
 * @routine m_wpcu 801B01A4 StartForceStealerThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartForceStealerThrow(void)
{
    cloud_throw_model = force_stealer_model;
    cloud_throw_motion = 0;
    StartCloudWeaponThrow();
}

/*
 * @routine m_wpcu 801B01DC StartRuneBladeThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartRuneBladeThrow(void)
{
    cloud_throw_model = rune_blade_model;
    cloud_throw_motion = 0;
    StartCloudWeaponThrow();
}

/*
 * @routine m_wpcu 801B0214 StartMurasameThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartMurasameThrow(void)
{
    cloud_throw_model = murasame_model;
    cloud_throw_motion = 0;
    StartCloudWeaponThrow();
}

/*
 * @routine m_wpcu 801B024C StartNailBatThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartNailBatThrow(void)
{
    cloud_throw_model = nail_bat_model;
    cloud_throw_motion = 0;
    StartCloudWeaponThrow();
}

/*
 * @routine m_wpcu 801B0284 StartYoshiyukiThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartYoshiyukiThrow(void)
{
    cloud_throw_model = yoshiyuki_model;
    cloud_throw_motion = 0;
    StartCloudWeaponThrow();
}

/*
 * @routine m_wpcu 801B02BC StartApocalypseThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartApocalypseThrow(void)
{
    cloud_throw_model = apocalypse_model;
    cloud_throw_motion = 0;
    StartCloudWeaponThrow();
}

/*
 * @routine m_wpcu 801B02F4 StartHeavensCloudThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartHeavensCloudThrow(void)
{
    cloud_throw_model = heavens_cloud_model;
    cloud_throw_motion = 0;
    StartCloudWeaponThrow();
}

/*
 * @routine m_wpcu 801B032C StartRagnarokThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartRagnarokThrow(void)
{
    cloud_throw_model = ragnarok_model;
    cloud_throw_motion = 0;
    StartCloudWeaponThrow();
}

/*
 * @routine m_wpcu 801B0364 StartUltimaWeaponThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartUltimaWeaponThrow(void)
{
    cloud_throw_model = ultima_weapon_model;
    cloud_throw_motion = 0;
    StartCloudWeaponThrow();
}
