/* The same code as main/sound_commands.c, with the addresses of m_sting (tools/clone.py). */
#include "ff7.h"
void StageRubyTentacleRise(void);
void StartRubyTentacleRiseEffect(void);
void StageRubyTentacleSink(void);
void StartRubyTentacleSinkEffect(void);

/*
 * @routine m_sting 801B0040 StartRubyTentacleRiseEffect
 * WHAT IT DOES: Calls StageRubyTentacleRise, which lets the tentacles come out of the ground.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartRubyTentacleRiseEffect(void)
{
    StageRubyTentacleRise();
}

/*
 * @routine m_sting 801B0060 StartRubyTentacleSinkEffect
 * WHAT IT DOES: Calls StageRubyTentacleSink, which lets the tentacles go back into the ground.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartRubyTentacleSinkEffect(void)
{
    StageRubyTentacleSink();
}
