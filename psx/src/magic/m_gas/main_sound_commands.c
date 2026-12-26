/* The same code as main/sound_commands.c, with the addresses of m_gas (tools/clone.py). */
#include "ff7.h"
void StartGasShell(void);
void StartGasShellEffect(void);

/*
 * @routine m_gas 801B0010 StartGasShellEffect
 * WHAT IT DOES: Calls StartGasShell, which starts the attack Gas Shell.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartGasShellEffect(void)
{
    StartGasShell();
}
