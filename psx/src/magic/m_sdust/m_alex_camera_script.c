/* The same code as magic/m_alex/camera_script.c, with the addresses of m_sdust (tools/clone.py). */
#include "ff7.h"
extern u8 stardust_ray_battle_data[];
extern void StartStardustRay(void);

/*
 * @routine m_sdust 801B0054 StartStardustRayAction
 * WHAT IT DOES: Calls StartStardustRay, which starts the limit break Stardust Ray.
 * HOW: Hands the data that belongs to it back to the battle.
 * Entry: that of what it calls. Exit: the address of the data.
 */
u8 *StartStardustRayAction(void)
{
    StartStardustRay();
    return stardust_ray_battle_data;
}
