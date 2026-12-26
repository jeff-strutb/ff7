/* The same code as main/sound_commands.c, with the addresses of m_bioga2 (tools/clone.py). */
#include "ff7.h"
void StartBio3AllEffect(void);
void PlayBio3All(void);

/*
 * @routine m_bioga2 801B0000 PlayBio3All
 * WHAT IT DOES: Calls StartBio3AllEffect, which starts Bio3 on all targets.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void PlayBio3All(void)
{
    StartBio3AllEffect();
}
