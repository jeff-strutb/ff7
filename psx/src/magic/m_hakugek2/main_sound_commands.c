/* The same code as main/sound_commands.c, with the addresses of m_hakugek2 (tools/clone.py). */
#include "ff7.h"
void StartSingleMortar(void);
void StartSingleMortarEffect(void);

/*
 * @routine m_hakugek2 801B0000 StartSingleMortarEffect
 * WHAT IT DOES: Calls StartSingleMortar, which starts the single mortar.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartSingleMortarEffect(void)
{
    StartSingleMortar();
}
