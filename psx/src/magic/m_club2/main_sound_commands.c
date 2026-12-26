/* The same code as main/sound_commands.c, with the addresses of m_club2 (tools/clone.py). */
#include "ff7.h"
void StartClubBeam(void);
void PlayClubBeam(void);

/*
 * @routine m_club2 801B0054 PlayClubBeam
 * WHAT IT DOES: Calls StartClubBeam, which gets the attack with a card ready.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void PlayClubBeam(void)
{
    StartClubBeam();
}
