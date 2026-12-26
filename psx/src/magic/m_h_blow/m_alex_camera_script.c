/* The same code as magic/m_alex/camera_script.c, with the addresses of m_h_blow (tools/clone.py). */
#include "ff7.h"
extern u8 hammerblow_movements[];
extern void StartHammerblow(void);

/*
 * @routine m_h_blow 801B0000 StartHammerblowEffect
 * WHAT IT DOES: Calls StartHammerblow, which starts the limit break.
 * HOW: Hands the movements that the attack brings with it back to the battle.
 * Entry: that of what it calls. Exit: the address of the movements' table.
 */
u8 *StartHammerblowEffect(void)
{
    StartHammerblow();
    return hammerblow_movements;
}
