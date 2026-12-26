/* The same code as magic/m_alex/camera_script.c, with the addresses of m_tsol (tools/clone.py). */
#include "ff7.h"
extern u8 toy_soldiers_battle_data[];
extern void StartToySoldierTasks(void);

/*
 * @routine m_tsol 801B0054 StartToySoldiersEffect
 * WHAT IT DOES: Calls StartToySoldierTasks, which begins Toy Soldiers.
 * HOW: The same few steps as AlexanderEntry of m_alex.
 * Entry and exit: those of what it calls.
 */
u8 *StartToySoldiersEffect(void)
{
    StartToySoldierTasks();
    return toy_soldiers_battle_data;
}
