/* The same code as magic/m_alex/camera_script.c, with the addresses of m_dive (tools/clone.py). */
#include "ff7.h"
extern u8 dragon_dive_battle_data[];
extern void StartDragonDive(void);

/*
 * @routine m_dive 801B0000 DragonDiveEntry
 * WHAT IT DOES: Calls StartDragonDive, which starts the limit break.
 * HOW: The same few steps as AlexanderEntry of m_alex.
 * Entry and exit: those of what it calls.
 */
u8 *DragonDiveEntry(void)
{
    StartDragonDive();
    return dragon_dive_battle_data;
}
