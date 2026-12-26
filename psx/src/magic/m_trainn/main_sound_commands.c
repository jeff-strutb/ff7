/* The same code as main/sound_commands.c, with the addresses of m_trainn (tools/clone.py). */
#include "ff7.h"
void BeginTrine(void);
void StartTrineEffect(void);

/*
 * @routine m_trainn 801B0054 StartTrineEffect
 * WHAT IT DOES: Calls BeginTrine, which begins Trine.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartTrineEffect(void)
{
    BeginTrine();
}
