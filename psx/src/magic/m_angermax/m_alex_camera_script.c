/* The same code as magic/m_alex/camera_script.c, with the addresses of m_angermax (tools/clone.py). */
#include "ff7.h"
extern u8 angermax_battle_data[];
extern void StartAngermax(void);

/*
 * @routine m_angermax 801B0000 AngermaxEntry
 * WHAT IT DOES: Calls StartAngermax, which starts the limit break Angermax.
 * HOW: The same few steps as AlexanderEntry of m_alex.
 * Entry and exit: those of what it calls.
 */
u8 *AngermaxEntry(void)
{
    StartAngermax();
    return angermax_battle_data;
}
