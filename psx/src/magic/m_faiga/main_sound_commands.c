/* The same code as main/sound_commands.c, with the addresses of m_faiga (tools/clone.py). */
#include "ff7.h"
void StartFire3OnTargets(void);
void StartFire3Effect(void);

/*
 * @routine m_faiga 801B0084 StartFire3Effect
 * WHAT IT DOES: Calls StartFire3OnTargets, which starts the spell Fire 3.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartFire3Effect(void)
{
    StartFire3OnTargets();
}
