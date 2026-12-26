/* The same code as main/sound_commands.c, with the addresses of m_dia1 (tools/clone.py). */
#include "ff7.h"
void StartDiamondCoin(void);
void PlayDiamondCoin(void);

/*
 * @routine m_dia1 801B0054 PlayDiamondCoin
 * WHAT IT DOES: Calls StartDiamondCoin, which gets the attack with a card ready.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void PlayDiamondCoin(void)
{
    StartDiamondCoin();
}
