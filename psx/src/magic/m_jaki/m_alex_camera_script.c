/* The same code as magic/m_alex/camera_script.c, with the addresses of m_jaki (tools/clone.py). */
#include "ff7.h"
extern u8 seal_evil_movements[];
extern void StartSealEvil(void);

/*
 * @routine m_jaki 801B0000 PlaySealEvil
 * WHAT IT DOES: Calls StartSealEvil, which starts Seal Evil: its textures, its packets, its lists and one task for each target.
 * HOW: Hands the movements that the attack brings with it back to the battle.
 * Entry: that of what it calls. Exit: the address of the movements' table.
 */
u8 *PlaySealEvil(void)
{
    StartSealEvil();
    return seal_evil_movements;
}
