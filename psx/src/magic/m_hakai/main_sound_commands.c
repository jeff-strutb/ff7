/* The same code as main/sound_commands.c, with the addresses of m_hakai (tools/clone.py). */
#include "ff7.h"
void StartDestructionCrackle(void);
void PlayDestructionCrackle(void);

/*
 * @routine m_hakai 801B0000 PlayDestructionCrackle
 * WHAT IT DOES: Calls StartDestructionCrackle, which starts the task of every target and the sound of the crackle of destruction.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void PlayDestructionCrackle(void)
{
    StartDestructionCrackle();
}
