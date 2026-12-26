/* The same code as main/sound_commands.c, with the addresses of m_heart1 (tools/clone.py). */
#include "ff7.h"
void StartHeartCard(void);
void StartHeartCardEffect(void);

/*
 * @routine m_heart1 801B0054 StartHeartCardEffect
 * WHAT IT DOES: Calls StartHeartCard, which gets the attack with a card ready.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartHeartCardEffect(void)
{
    StartHeartCard();
}
