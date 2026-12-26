/* The same code as main/sound_commands.c, with the addresses of m_whirl (tools/clone.py). */
#include "ff7.h"
void WaterSpoutTargetsStart(void);
void WaterSpoutEffectStart(void);

/*
 * @routine m_whirl 801B0000 WaterSpoutEffectStart
 * WHAT IT DOES: Calls WaterSpoutTargetsStart, which starts the attack.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void WaterSpoutEffectStart(void)
{
    WaterSpoutTargetsStart();
}
