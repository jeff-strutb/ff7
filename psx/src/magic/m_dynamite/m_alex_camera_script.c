/* The same code as magic/m_alex/camera_script.c, with the addresses of m_dynamite (tools/clone.py). */
#include "ff7.h"
extern u8 dynamite_movements[];
extern void StartDynamite(void);

/*
 * @routine m_dynamite 801B0000 StartDynamiteEffect
 * WHAT IT DOES: Calls StartDynamite, which starts the limit break Dynamite.
 * HOW: Hands the movements that the attack brings with it back to the battle.
 * Entry: that of what it calls. Exit: the address of the movements' table.
 */
u8 *StartDynamiteEffect(void)
{
    StartDynamite();
    return dynamite_movements;
}
