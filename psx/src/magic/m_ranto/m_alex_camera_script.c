/* The same code as magic/m_alex/camera_script.c, with the addresses of m_ranto (tools/clone.py). */
#include "ff7.h"
extern u8 big_brawl_movements[];
extern void StartBigBrawl(void);

/*
 * @routine m_ranto 801B0000 StartBigBrawlEffect
 * WHAT IT DOES: Calls StartBigBrawl, which starts the whole effect.
 * HOW: The same few steps as AlexanderEntry of m_alex.
 * Entry and exit: those of what it calls.
 */
u8 *StartBigBrawlEffect(void)
{
    StartBigBrawl();
    return big_brawl_movements;
}
