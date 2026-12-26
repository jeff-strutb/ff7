/* The same code as magic/m_alex/camera_script.c, with the addresses of m_beat (tools/clone.py). */
#include "ff7.h"
extern u8 pulse_of_life_battle_data[];
extern void StartPulseOfLife(void);

/*
 * @routine m_beat 801B0000 PulseOfLifeEntry
 * WHAT IT DOES: Calls StartPulseOfLife, which starts Pulse of Life.
 * HOW: The same few steps as AlexanderEntry of m_alex.
 * Entry and exit: those of what it calls.
 */
u8 *PulseOfLifeEntry(void)
{
    StartPulseOfLife();
    return pulse_of_life_battle_data;
}
