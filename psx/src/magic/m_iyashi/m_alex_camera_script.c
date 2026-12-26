/* The same code as magic/m_alex/camera_script.c, with the addresses of m_iyashi (tools/clone.py). */
#include "ff7.h"
extern u8 healing_wind_movements[];
extern void StartHealingWind(void);

/*
 * @routine m_iyashi 801B0000 StartHealingWindEffect
 * WHAT IT DOES: Calls StartHealingWind, which starts Healing Wind: its textures, its packets, its timetable and its lists.
 * HOW: Hands the movements that the attack brings with it back to the battle.
 * Entry: that of what it calls. Exit: the address of the movements' table.
 */
u8 *StartHealingWindEffect(void)
{
    StartHealingWind();
    return healing_wind_movements;
}
