/* The same code as main/sound_commands.c, with the addresses of m_dia2 (tools/clone.py). */
#include "ff7.h"
void StartDiamondSilence(void);
void PlayDiamondSilence(void);

/*
 * @routine m_dia2 801B0054 PlayDiamondSilence
 * WHAT IT DOES: Calls StartDiamondSilence, which gets the attack with a card ready.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void PlayDiamondSilence(void)
{
    StartDiamondSilence();
}
