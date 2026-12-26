/* The same code as main/sound_commands.c, with the addresses of m_blaster (tools/clone.py). */
#include "ff7.h"
void StartBlaster(void);
void PlayBlaster(void);

/*
 * @routine m_blaster 801B0000 PlayBlaster
 * WHAT IT DOES: Calls StartBlaster, which starts the attack.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void PlayBlaster(void)
{
    StartBlaster();
}
