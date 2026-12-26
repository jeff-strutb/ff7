/* The same code as magic/m_alex/camera_script.c, with the addresses of m_gaishu (tools/clone.py). */
#include "ff7.h"
extern u8 gauntlet_movements[];
extern void StartGauntletTasks(void);

/*
 * @routine m_gaishu 801B0000 StartGauntletEffect
 * WHAT IT DOES: Calls StartGauntletTasks, which starts the whole effect.
 * HOW: Hands the movements that the attack brings with it back to the battle.
 * Entry: that of what it calls. Exit: the address of the movements' table.
 */
u8 *StartGauntletEffect(void)
{
    StartGauntletTasks();
    return gauntlet_movements;
}
