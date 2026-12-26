/* The same code as main/sound_commands.c, with the addresses of m_escape (tools/clone.py). */
#include "ff7.h"
void SetupEscapeEffect(void);
void StartEscapeEffect(void);

/*
 * @routine m_escape 801B0000 StartEscapeEffect
 * WHAT IT DOES: Calls SetupEscapeEffect, which starts the magic Escape.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartEscapeEffect(void)
{
    SetupEscapeEffect();
}
