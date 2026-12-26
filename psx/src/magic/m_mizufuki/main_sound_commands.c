/* The same code as main/sound_commands.c, with the addresses of m_mizufuki (tools/clone.py). */
#include "ff7.h"
void StartMizufukiTargets(void);
void StartMizufukiEffect(void);

/*
 * @routine m_mizufuki 801B0000 StartMizufukiEffect
 * WHAT IT DOES: Calls StartMizufukiTargets, which starts the attack.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartMizufukiEffect(void)
{
    StartMizufukiTargets();
}
