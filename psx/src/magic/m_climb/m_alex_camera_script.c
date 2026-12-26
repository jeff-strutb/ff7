/* The same code as magic/m_alex/camera_script.c, with the addresses of m_climb (tools/clone.py). */
#include "ff7.h"
extern u8 climhazzard_battle_data[];
extern void StartClimhazzard(void);

/*
 * @routine m_climb 801B0000 ClimhazzardEntry
 * WHAT IT DOES: Calls StartClimhazzard, which starts Climhazzard.
 * HOW: The same few steps as AlexanderEntry of m_alex.
 * Entry and exit: those of what it calls.
 */
u8 *ClimhazzardEntry(void)
{
    StartClimhazzard();
    return climhazzard_battle_data;
}
