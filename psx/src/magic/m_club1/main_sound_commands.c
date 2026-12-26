/* The same code as main/sound_commands.c, with the addresses of m_club1 (tools/clone.py). */
#include "ff7.h"
void StartClubQuake(void);
void PlayClubQuake(void);

/*
 * @routine m_club1 801B0054 PlayClubQuake
 * WHAT IT DOES: Calls StartClubQuake, which gets the attack with a card ready.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void PlayClubQuake(void)
{
    StartClubQuake();
}
