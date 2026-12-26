/* The same code as magic/m_alex/camera_script.c, with the addresses of m_gaisei (tools/clone.py). */
#include "ff7.h"
extern u8 landscaper_movements[];
extern void StartLandscaperTasks(void);

/*
 * @routine m_gaisei 801B0000 StartLandscaperEffect
 * WHAT IT DOES: Calls StartLandscaperTasks, which starts the whole limit break.
 * HOW: Hands the movements that the attack brings with it back to the battle.
 * Entry: that of what it calls. Exit: the address of the movements' table.
 */
u8 *StartLandscaperEffect(void)
{
    StartLandscaperTasks();
    return landscaper_movements;
}
