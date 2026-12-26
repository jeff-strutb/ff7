/* The same code as main/sound_commands.c, with the addresses of m_rollfire (tools/clone.py). */
#include "ff7.h"
void BeginFourFlames(void);
void StartFourFlamesEffect(void);

/*
 * @routine m_rollfire 801B0000 StartFourFlamesEffect
 * WHAT IT DOES: Calls BeginFourFlames, which starts the four streams of flames.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartFourFlamesEffect(void)
{
    BeginFourFlames();
}
