/* The same code as main/sound_commands.c, with the addresses of m_hakugek1 (tools/clone.py). */
#include "ff7.h"
void StartTwinMortar(void);
void StartTwinMortarEffect(void);

/*
 * @routine m_hakugek1 801B0000 StartTwinMortarEffect
 * WHAT IT DOES: Calls StartTwinMortar, which starts the twin mortar.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartTwinMortarEffect(void)
{
    StartTwinMortar();
}
