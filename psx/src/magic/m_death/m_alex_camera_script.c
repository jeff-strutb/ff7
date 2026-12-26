/* The same code as magic/m_alex/camera_script.c, with the addresses of m_death (tools/clone.py). */
#include "ff7.h"
extern u8 death_battle_data[];
extern void StartDeathOnTargets(void);

/*
 * @routine m_death 801B0054 DeathEntry
 * WHAT IT DOES: Calls StartDeathOnTargets, which starts the magic Death.
 * HOW: The same few steps as AlexanderEntry of m_alex.
 * Entry and exit: those of what it calls.
 */
u8 *DeathEntry(void)
{
    StartDeathOnTargets();
    return death_battle_data;
}
