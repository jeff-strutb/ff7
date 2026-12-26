/* The same code as main/sound_commands.c, with the addresses of m_lv5deth (tools/clone.py). */
#include "ff7.h"
void BeginLevel5Death(void);
void StartLevel5DeathEffect(void);

/*
 * @routine m_lv5deth 801B0054 StartLevel5DeathEffect
 * WHAT IT DOES: Calls BeginLevel5Death, which begins the enemy skill Level 5 Death.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartLevel5DeathEffect(void)
{
    BeginLevel5Death();
}
