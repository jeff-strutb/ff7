/* The same code as magic/m_alex/camera_script.c, with the addresses of m_cosmo (tools/clone.py). */
#include "ff7.h"
extern u8 cosmo_battle_data[];
extern void StartCosmoMemory(void);

/*
 * @routine m_cosmo 801B0000 CosmoMemoryEntry
 * WHAT IT DOES: Calls StartCosmoMemory, which starts Cosmo Memory.
 * HOW: The same few steps as AlexanderEntry of m_alex.
 * Entry and exit: those of what it calls.
 */
u8 *CosmoMemoryEntry(void)
{
    StartCosmoMemory();
    return cosmo_battle_data;
}
