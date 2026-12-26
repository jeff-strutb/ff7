/* The same code as main/sound_commands.c, with the addresses of m_spade2 (tools/clone.py). */
#include "ff7.h"
void StartSpadeHealCard(void);
void StartSpadeHealEffect(void);

/*
 * @routine m_spade2 801B0054 StartSpadeHealEffect
 * WHAT IT DOES: Calls StartSpadeHealCard, which gets the card that heals ready.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartSpadeHealEffect(void)
{
    StartSpadeHealCard();
}
