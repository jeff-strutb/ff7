/* The same code as magic/m_alex/camera_script.c, with the addresses of m_bushin2 (tools/clone.py). */
#include "ff7.h"
extern u8 omnislash_battle_data[];
extern void StartOmnislash(void);

/*
 * @routine m_bushin2 801B0008 OmnislashEntry
 * WHAT IT DOES: Calls StartOmnislash, which starts Omnislash and gives the stage a dark red light.
 * HOW: The same few steps as AlexanderEntry of m_alex.
 * Entry and exit: those of what it calls.
 */
u8 *OmnislashEntry(void)
{
    StartOmnislash();
    return omnislash_battle_data;
}
