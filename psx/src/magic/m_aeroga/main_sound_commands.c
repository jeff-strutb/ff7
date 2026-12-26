/* The same code as main/sound_commands.c, with the addresses of m_aeroga (tools/clone.py). */
#include "ff7.h"
void AerogaStart(void);
void PlayAeroga(void);

/*
 * @routine m_aeroga 801B0000 PlayAeroga
 * WHAT IT DOES: Calls AerogaStart, which starts Aeroga.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void PlayAeroga(void)
{
    AerogaStart();
}
