/* The same code as main/sound_commands.c, with the addresses of m_frog (tools/clone.py). */
#include "ff7.h"
void StartFrogRay(void);
void PlayFrogRay(void);

/*
 * @routine m_frog 801B0008 PlayFrogRay
 * WHAT IT DOES: Calls StartFrogRay, which starts the whole effect.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void PlayFrogRay(void)
{
    StartFrogRay();
}
