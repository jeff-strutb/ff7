/* The same code as main/sound_commands.c, with the addresses of m_nonoshi (tools/clone.py). */
#include "ff7.h"
void StartCurseLettersOnTargets(void);
void StartCurseLettersEffect(void);

/*
 * @routine m_nonoshi 801B0000 StartCurseLettersEffect
 * WHAT IT DOES: Calls StartCurseLettersOnTargets, which starts the curse on all targets.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartCurseLettersEffect(void)
{
    StartCurseLettersOnTargets();
}
