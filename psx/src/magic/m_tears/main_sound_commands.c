/* The same code as main/sound_commands.c, with the addresses of m_tears (tools/clone.py). */
#include "ff7.h"
void StartTranquilizerTargets(void);
void StartTranquilizerEffect(void);

/*
 * @routine m_tears 801B0000 StartTranquilizerEffect
 * WHAT IT DOES: Calls StartTranquilizerTargets, which starts the effect of the Tranquilizer.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartTranquilizerEffect(void)
{
    StartTranquilizerTargets();
}
