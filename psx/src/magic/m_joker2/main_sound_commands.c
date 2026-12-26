/* The same code as main/sound_commands.c, with the addresses of m_joker2 (tools/clone.py). */
#include "ff7.h"
void StartJoker2Tasks(void);
void StartJoker2Effect(void);

/*
 * @routine m_joker2 801B0054 StartJoker2Effect
 * WHAT IT DOES: Calls StartJoker2Tasks, which gets the attack with a card ready.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartJoker2Effect(void)
{
    StartJoker2Tasks();
}
