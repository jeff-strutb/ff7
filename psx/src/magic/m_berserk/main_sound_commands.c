/* The same code as main/sound_commands.c, with the addresses of m_berserk (tools/clone.py). */
#include "ff7.h"
void StartBerserkEffect(void);
void PlayBerserk(void);

/*
 * @routine m_berserk 801B0018 PlayBerserk
 * WHAT IT DOES: Calls StartBerserkEffect, which starts Berserk.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void PlayBerserk(void)
{
    StartBerserkEffect();
}
