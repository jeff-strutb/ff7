/* The same code as magic/m_wpba/start.c, with the addresses of m_wpke (tools/clone.py). */
#include "ff7.h"
extern u8 yellow_m_phone_model[];
extern u8 *cait_sith_throw_model;
extern s32 cait_sith_throw_motion;
extern void StartCaitSithWeaponThrow(void);
extern u8 green_m_phone_model[];
extern u8 blue_m_phone_model[];
extern u8 red_m_phone_model[];
extern u8 crystal_m_phone_model[];
extern u8 white_m_phone_model[];
extern u8 black_m_phone_model[];
extern u8 silver_m_phone_model[];
extern u8 trumpet_shell_model[];
extern u8 gold_m_phone_model[];
extern u8 battle_trumpet_model[];
extern u8 starlight_phone_model[];
extern u8 hp_shout_model[];

/*
 * @routine m_wpke 801B0054 StartYellowMPhoneThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartYellowMPhoneThrow(void)
{
    cait_sith_throw_model = yellow_m_phone_model;
    cait_sith_throw_motion = 0;
    StartCaitSithWeaponThrow();
}

/*
 * @routine m_wpke 801B008C StartGreenMPhoneThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartGreenMPhoneThrow(void)
{
    cait_sith_throw_model = green_m_phone_model;
    cait_sith_throw_motion = 0;
    StartCaitSithWeaponThrow();
}

/*
 * @routine m_wpke 801B00C4 StartBlueMPhoneThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartBlueMPhoneThrow(void)
{
    cait_sith_throw_model = blue_m_phone_model;
    cait_sith_throw_motion = 0;
    StartCaitSithWeaponThrow();
}

/*
 * @routine m_wpke 801B00FC StartRedMPhoneThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartRedMPhoneThrow(void)
{
    cait_sith_throw_model = red_m_phone_model;
    cait_sith_throw_motion = 0;
    StartCaitSithWeaponThrow();
}

/*
 * @routine m_wpke 801B0134 StartCrystalMPhoneThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartCrystalMPhoneThrow(void)
{
    cait_sith_throw_model = crystal_m_phone_model;
    cait_sith_throw_motion = 0;
    StartCaitSithWeaponThrow();
}

/*
 * @routine m_wpke 801B016C StartWhiteMPhoneThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartWhiteMPhoneThrow(void)
{
    cait_sith_throw_model = white_m_phone_model;
    cait_sith_throw_motion = 0;
    StartCaitSithWeaponThrow();
}

/*
 * @routine m_wpke 801B01A4 StartBlackMPhoneThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartBlackMPhoneThrow(void)
{
    cait_sith_throw_model = black_m_phone_model;
    cait_sith_throw_motion = 0;
    StartCaitSithWeaponThrow();
}

/*
 * @routine m_wpke 801B01DC StartSilverMPhoneThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartSilverMPhoneThrow(void)
{
    cait_sith_throw_model = silver_m_phone_model;
    cait_sith_throw_motion = 0;
    StartCaitSithWeaponThrow();
}

/*
 * @routine m_wpke 801B0214 StartTrumpetShellThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartTrumpetShellThrow(void)
{
    cait_sith_throw_model = trumpet_shell_model;
    cait_sith_throw_motion = 0;
    StartCaitSithWeaponThrow();
}

/*
 * @routine m_wpke 801B024C StartGoldMPhoneThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartGoldMPhoneThrow(void)
{
    cait_sith_throw_model = gold_m_phone_model;
    cait_sith_throw_motion = 0;
    StartCaitSithWeaponThrow();
}

/*
 * @routine m_wpke 801B0284 StartBattleTrumpetThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartBattleTrumpetThrow(void)
{
    cait_sith_throw_model = battle_trumpet_model;
    cait_sith_throw_motion = 0;
    StartCaitSithWeaponThrow();
}

/*
 * @routine m_wpke 801B02BC StartStarlightPhoneThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartStarlightPhoneThrow(void)
{
    cait_sith_throw_model = starlight_phone_model;
    cait_sith_throw_motion = 0;
    StartCaitSithWeaponThrow();
}

/*
 * @routine m_wpke 801B02F4 StartHPShoutThrow
 * WHAT IT DOES: Starts one of the effect's kinds.
 * HOW: Sets which data to use and its number, and starts the common part.
 * Entry: nothing. Exit: nothing.
 */
void StartHPShoutThrow(void)
{
    cait_sith_throw_model = hp_shout_model;
    cait_sith_throw_motion = 0;
    StartCaitSithWeaponThrow();
}
