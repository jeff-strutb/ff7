/* The same code as main/sound_commands.c, with the addresses of m_gravira (tools/clone.py). */
#include "ff7.h"
void StartDemi2(void);
void Demi2Entry(void);

/*
 * @routine m_gravira 801B0000 Demi2Entry
 * WHAT IT DOES: Calls StartDemi2, which starts the spell Demi2.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void Demi2Entry(void)
{
    StartDemi2();
}
