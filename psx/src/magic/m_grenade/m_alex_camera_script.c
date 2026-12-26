/* The same code as magic/m_alex/camera_script.c, with the addresses of m_grenade (tools/clone.py). */
#include "ff7.h"
extern u8 grenade_movements[];
extern void StartGrenadeBomb(void);

/*
 * @routine m_grenade 801B0000 PlayGrenadeBomb
 * WHAT IT DOES: Calls StartGrenadeBomb, which starts Grenade Bomb.
 * HOW: Hands the movements that the attack brings with it back to the battle.
 * Entry: that of what it calls. Exit: the address of the movements' table.
 */
u8 *PlayGrenadeBomb(void)
{
    StartGrenadeBomb();
    return grenade_movements;
}
