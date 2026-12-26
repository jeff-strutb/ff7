/* The same code as main/sound_commands.c, with the addresses of m_awa (tools/clone.py). */
#include "ff7.h"
void StartFoamJet(void);
void PlayFoamJet(void);

/*
 * @routine m_awa 801B0000 PlayFoamJet
 * WHAT IT DOES: Calls StartFoamJet, which starts the foam.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void PlayFoamJet(void)
{
    StartFoamJet();
}
