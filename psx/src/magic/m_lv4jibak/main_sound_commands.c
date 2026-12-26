/* The same code as main/sound_commands.c, with the addresses of m_lv4jibak (tools/clone.py). */
#include "ff7.h"
void BeginLevel4Suicide(void);
void StartLevel4SuicideEffect(void);

/*
 * @routine m_lv4jibak 801B0070 StartLevel4SuicideEffect
 * WHAT IT DOES: Calls BeginLevel4Suicide, which begins the enemy skill Level 4 Suicide.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartLevel4SuicideEffect(void)
{
    BeginLevel4Suicide();
}
