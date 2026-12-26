/* The same code as magic/m_alex/camera_script.c, with the addresses of m_blaver (tools/clone.py). */
#include "ff7.h"
extern u8 braver_battle_data[];
extern void StartBraver(void);

/*
 * @routine m_blaver 801B0000 BraverEntry
 * WHAT IT DOES: Calls StartBraver, which starts the limit break.
 * HOW: The same few steps as AlexanderEntry of m_alex.
 * Entry and exit: those of what it calls.
 */
u8 *BraverEntry(void)
{
    StartBraver();
    return braver_battle_data;
}
