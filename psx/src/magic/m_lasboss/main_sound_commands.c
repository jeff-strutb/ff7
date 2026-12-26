/* The same code as main/sound_commands.c, with the addresses of m_lasboss (tools/clone.py). */
#include "ff7.h"
void StartLasboss1Tasks(void);
void StartLasboss1Effect(void);

/*
 * @routine m_lasboss 801B0040 StartLasboss1Effect
 * WHAT IT DOES: Calls StartLasboss1Tasks, which starts the attack.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartLasboss1Effect(void)
{
    StartLasboss1Tasks();
}
