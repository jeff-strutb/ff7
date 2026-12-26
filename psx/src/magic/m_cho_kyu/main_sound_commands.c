/* The same code as main/sound_commands.c, with the addresses of m_cho_kyu (tools/clone.py). */
#include "ff7.h"
void AimUltimaBeam(void);
void PlayUltimaBeam(void);

/*
 * @routine m_cho_kyu 801B0000 PlayUltimaBeam
 * WHAT IT DOES: Calls AimUltimaBeam, which starts Ultima Beam.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void PlayUltimaBeam(void)
{
    AimUltimaBeam();
}
