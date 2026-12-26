/* The same code as magic/m_wpba/start.c, with the addresses of m_wpyu (tools/clone.py). */
#include "ff7.h"
extern u8 four_point_shuriken_model[];
extern u8 *yuffie_throw_model;
extern s32 yuffie_throw_motion;
extern void StartYuffieWeaponThrow(void);
extern u8 pinwheel_model[];
extern u8 hawkeye_model[];
extern u8 crystal_cross_model[];
extern u8 wind_slash_model[];
extern u8 twin_viper_model[];
extern u8 oritsuru_model[];
extern u8 conformer_model[];

/*
 * @routine m_wpyu 801B0054 StartFourPointShurikenThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartFourPointShurikenThrow(void)
{
    yuffie_throw_model = four_point_shuriken_model;
    yuffie_throw_motion = 0;
    StartYuffieWeaponThrow();
}

/*
 * @routine m_wpyu 801B00C8 StartPinwheelThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartPinwheelThrow(void)
{
    yuffie_throw_model = pinwheel_model;
    yuffie_throw_motion = 0;
    StartYuffieWeaponThrow();
}

/*
 * @routine m_wpyu 801B013C StartHawkeyeThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartHawkeyeThrow(void)
{
    yuffie_throw_model = hawkeye_model;
    yuffie_throw_motion = 0;
    StartYuffieWeaponThrow();
}

/*
 * @routine m_wpyu 801B0174 StartCrystalCrossThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartCrystalCrossThrow(void)
{
    yuffie_throw_model = crystal_cross_model;
    yuffie_throw_motion = 0;
    StartYuffieWeaponThrow();
}

/*
 * @routine m_wpyu 801B01AC StartWindSlashThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartWindSlashThrow(void)
{
    yuffie_throw_model = wind_slash_model;
    yuffie_throw_motion = 0;
    StartYuffieWeaponThrow();
}

/*
 * @routine m_wpyu 801B01E4 StartTwinViperThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartTwinViperThrow(void)
{
    yuffie_throw_model = twin_viper_model;
    yuffie_throw_motion = 0;
    StartYuffieWeaponThrow();
}

/*
 * @routine m_wpyu 801B030C StartOritsuruThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartOritsuruThrow(void)
{
    yuffie_throw_model = oritsuru_model;
    yuffie_throw_motion = 0;
    StartYuffieWeaponThrow();
}

/*
 * @routine m_wpyu 801B0344 StartConformerThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartConformerThrow(void)
{
    yuffie_throw_model = conformer_model;
    yuffie_throw_motion = 0;
    StartYuffieWeaponThrow();
}
