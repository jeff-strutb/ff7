/* The same code as main/sound_commands.c, with the addresses of m_lasboss2 (tools/clone.py). */
#include "ff7.h"
void StartSuperNova(void);
void StartSuperNovaEffect(void);

/*
 * @routine m_lasboss2 801B0000 StartSuperNovaEffect
 * WHAT IT DOES: Calls StartSuperNova, which starts the attack.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartSuperNovaEffect(void)
{
    StartSuperNova();
}
