/* The same code as main/sound_commands.c, with the addresses of m_dia (tools/clone.py). */
#include "ff7.h"
void StartDiamondFlash(void);
void PlayDiamondFlash(void);

/*
 * @routine m_dia 801B0000 PlayDiamondFlash
 * WHAT IT DOES: Calls StartDiamondFlash, which starts Diamond Flash.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void PlayDiamondFlash(void)
{
    StartDiamondFlash();
}
