/* The same code as main/sound_commands.c, with the addresses of m_bioga1 (tools/clone.py). */
#include "ff7.h"
void StartBio3Effect(void);
void PlayBio3(void);

/*
 * @routine m_bioga1 801B0000 PlayBio3
 * WHAT IT DOES: Calls StartBio3Effect, which starts Bio3 on its targets.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void PlayBio3(void)
{
    StartBio3Effect();
}
