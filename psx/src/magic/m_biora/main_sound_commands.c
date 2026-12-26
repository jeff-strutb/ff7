/* The same code as main/sound_commands.c, with the addresses of m_biora (tools/clone.py). */
#include "ff7.h"
void StartBio2(void);
void PlayBio2(void);

/*
 * @routine m_biora 801B0000 PlayBio2
 * WHAT IT DOES: Calls StartBio2, which starts the spell.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void PlayBio2(void)
{
    StartBio2();
}
