/* The same code as main/sound_commands.c, with the addresses of m_bacume (tools/clone.py). */
#include "ff7.h"
void StartVacuum(void);
void PlayVacuum(void);

/*
 * @routine m_bacume 801B0000 PlayVacuum
 * WHAT IT DOES: Calls StartVacuum, which starts Vacuum.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void PlayVacuum(void)
{
    StartVacuum();
}
