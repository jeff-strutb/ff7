/* The same code as magic/m_alex/camera_script.c, with the addresses of m_hiwind (tools/clone.py). */
#include "ff7.h"
extern u8 highwind_limit_movements[];
extern void StartHighwindLimit(void);

/*
 * @routine m_hiwind 801B0000 StartHighwindLimitEffect
 * WHAT IT DOES: Calls StartHighwindLimit, which loads the textures and starts Highwind.
 * HOW: Hands the movements that the attack brings with it back to the battle.
 * Entry: that of what it calls. Exit: the address of the movements' table.
 */
u8 *StartHighwindLimitEffect(void)
{
    StartHighwindLimit();
    return highwind_limit_movements;
}
