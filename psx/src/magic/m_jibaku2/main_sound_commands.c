/* The same code as main/sound_commands.c, with the addresses of m_jibaku2 (tools/clone.py). */
#include "ff7.h"
void StartJibaku2Targets(void);
void StartJibaku2Effect(void);

/*
 * @routine m_jibaku2 801B0000 StartJibaku2Effect
 * WHAT IT DOES: Calls StartJibaku2Targets, which starts the self-destruction.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartJibaku2Effect(void)
{
    StartJibaku2Targets();
}
