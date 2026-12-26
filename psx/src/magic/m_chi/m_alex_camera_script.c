/* The same code as magic/m_alex/camera_script.c, with the addresses of m_chi (tools/clone.py). */
#include "ff7.h"
extern u8 bloodfest_battle_data[];
extern void StartBloodfestTask(void);

/*
 * @routine m_chi 801B0000 BloodfestEntry
 * WHAT IT DOES: Calls StartBloodfestTask, which starts Bloodfest.
 * HOW: The same few steps as AlexanderEntry of m_alex.
 * Entry and exit: those of what it calls.
 */
u8 *BloodfestEntry(void)
{
    StartBloodfestTask();
    return bloodfest_battle_data;
}
