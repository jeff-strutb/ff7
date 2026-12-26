/* The same code as magic/m_alex/camera_script.c, with the addresses of m_hyper (tools/clone.py). */
#include "ff7.h"
extern u8 hyper_jump_movements[];
extern void StartHyperJump(void);

/*
 * @routine m_hyper 801B0000 StartHyperJumpEffect
 * WHAT IT DOES: Calls StartHyperJump, which starts Hyper Jump.
 * HOW: Hands the movements that the attack brings with it back to the battle.
 * Entry: that of what it calls. Exit: the address of the movements' table.
 */
u8 *StartHyperJumpEffect(void)
{
    StartHyperJump();
    return hyper_jump_movements;
}
