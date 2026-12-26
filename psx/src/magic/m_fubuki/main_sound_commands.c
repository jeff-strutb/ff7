/* The same code as main/sound_commands.c, with the addresses of m_fubuki (tools/clone.py). */
#include "ff7.h"
void StartHubukiTargets(void);
void StartHubukiEffect(void);

/*
 * @routine m_fubuki 801B0020 StartHubukiEffect
 * WHAT IT DOES: Calls StartHubukiTargets, which starts the whole effect.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartHubukiEffect(void)
{
    StartHubukiTargets();
}
