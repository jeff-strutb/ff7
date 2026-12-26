/* The same code as main/sound_commands.c, with the addresses of m_esna (tools/clone.py). */
#include "ff7.h"
void StartEsunaOnTargets(void);
void StartEsunaEffect(void);

/*
 * @routine m_esna 801B0000 StartEsunaEffect
 * WHAT IT DOES: Calls StartEsunaOnTargets, which starts the spell Esuna.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartEsunaEffect(void)
{
    StartEsunaOnTargets();
}
