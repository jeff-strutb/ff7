/* The same code as main/sound_commands.c, with the addresses of m_nanntoka (tools/clone.py). */
#include "ff7.h"
void BeginPandorasBox(void);
void StartPandorasBoxEffect(void);

/*
 * @routine m_nanntoka 801B006C StartPandorasBoxEffect
 * WHAT IT DOES: Calls BeginPandorasBox, which starts Pandora's Box.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartPandorasBoxEffect(void)
{
    BeginPandorasBox();
}
