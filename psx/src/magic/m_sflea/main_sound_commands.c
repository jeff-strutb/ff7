/* The same code as main/sound_commands.c, with the addresses of m_sflea (tools/clone.py). */
#include "ff7.h"
void BeginShadowFlare(void);
void StartShadowFlareEffect(void);

/*
 * @routine m_sflea 801B0054 StartShadowFlareEffect
 * WHAT IT DOES: Calls BeginShadowFlare, which starts Shadow Flare on the first of the targets.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartShadowFlareEffect(void)
{
    BeginShadowFlare();
}
