/* The same code as main/sound_commands.c, with the addresses of m_tsurara (tools/clone.py). */
#include "ff7.h"
void StartIcicleOnTargets(void);
void StartIcicleEffect(void);

/*
 * @routine m_tsurara 801B0000 StartIcicleEffect
 * WHAT IT DOES: Calls StartIcicleOnTargets, which starts Icicle at all targets.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartIcicleEffect(void)
{
    StartIcicleOnTargets();
}
