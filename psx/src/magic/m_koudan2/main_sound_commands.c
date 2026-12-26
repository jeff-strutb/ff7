/* The same code as main/sound_commands.c, with the addresses of m_koudan2 (tools/clone.py). */
#include "ff7.h"
void StartKoudan2Targets(void);
void StartKoudan2Effect(void);

/*
 * @routine m_koudan2 801B0030 StartKoudan2Effect
 * WHAT IT DOES: Calls StartKoudan2Targets, which starts the attack with the three balls of light.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartKoudan2Effect(void)
{
    StartKoudan2Targets();
}
