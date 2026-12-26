/* The same code as magic/m_alex/camera_script.c, with the addresses of m_boost (tools/clone.py). */
#include "ff7.h"
extern u8 boost_jump_battle_data[];
extern void StartBoostJump(void);

/*
 * @routine m_boost 801B0000 BoostJumpEntry
 * WHAT IT DOES: Calls StartBoostJump, which starts the limit break.
 * HOW: The same few steps as AlexanderEntry of m_alex.
 * Entry and exit: those of what it calls.
 */
u8 *BoostJumpEntry(void)
{
    StartBoostJump();
    return boost_jump_battle_data;
}
