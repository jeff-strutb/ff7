/* The same code as main/sound_commands.c, with the addresses of m_gesui (tools/clone.py). */
#include "ff7.h"
void StartSewageWave(void);
void StartSewageWaveEffect(void);
void StartSewageWaveOther(void);
void StartSewageWaveOtherEffect(void);

/*
 * @routine m_gesui 801B0000 StartSewageWaveEffect
 * WHAT IT DOES: Calls StartSewageWave, which starts the attack with the wave of sewage.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartSewageWaveEffect(void)
{
    StartSewageWave();
}

/*
 * @routine m_gesui 801B0020 StartSewageWaveOtherEffect
 * WHAT IT DOES: Calls StartSewageWaveOther, which starts the attack with the wave of sewage, as the program's second entry.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartSewageWaveOtherEffect(void)
{
    StartSewageWaveOther();
}
