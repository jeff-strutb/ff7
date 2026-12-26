/* The same code as main/sound_commands.c, with the addresses of m_spade1 (tools/clone.py). */
#include "ff7.h"
void StartSpadeStrike(void);
void StartSpadeStrikeEffect(void);

/*
 * @routine m_spade1 801B0054 StartSpadeStrikeEffect
 * WHAT IT DOES: Calls StartSpadeStrike, which gets the attack with a card ready.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartSpadeStrikeEffect(void)
{
    StartSpadeStrike();
}
