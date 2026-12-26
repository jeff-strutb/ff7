/* The same code as main/sound_commands.c, with the addresses of m_shaku (tools/clone.py). */
#include "ff7.h"
void AimWaveArtillery(void);
void StartWaveArtilleryEffect(void);

/*
 * @routine m_shaku 801B0000 StartWaveArtilleryEffect
 * WHAT IT DOES: Calls AimWaveArtillery, which starts Wave Artillery.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartWaveArtilleryEffect(void)
{
    AimWaveArtillery();
}
