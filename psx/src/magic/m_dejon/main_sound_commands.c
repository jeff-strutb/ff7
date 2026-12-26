/* The same code as main/sound_commands.c, with the addresses of m_dejon (tools/clone.py). */
#include "ff7.h"
void StartRemove(void);
void PlayRemove(void);

/*
 * @routine m_dejon 801B0000 PlayRemove
 * WHAT IT DOES: Calls StartRemove, which starts the spell Remove.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void PlayRemove(void)
{
    StartRemove();
}
