/* The same code as main/sound_commands.c, with the addresses of m_aqua (tools/clone.py). */
#include "ff7.h"
void BeginAqualung(void);
void StartAqualungEffect(void);

/*
 * @routine m_aqua 801B0054 StartAqualungEffect
 * WHAT IT DOES: Calls BeginAqualung, which starts the enemy skill Aqualung.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartAqualungEffect(void)
{
    BeginAqualung();
}
