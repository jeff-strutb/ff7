/* The same code as magic/m_alex/camera_script.c, with the addresses of m_daichi (tools/clone.py). */
#include "ff7.h"
extern u8 earth_breath_battle_data[];
extern void StartBreathOfEarth(void);

/*
 * @routine m_daichi 801B0000 PlayBreathOfEarth
 * WHAT IT DOES: Calls StartBreathOfEarth, which starts Breath of the Earth.
 * HOW: The same few steps as AlexanderEntry of m_alex.
 * Entry and exit: those of what it calls.
 */
u8 *PlayBreathOfEarth(void)
{
    StartBreathOfEarth();
    return earth_breath_battle_data;
}
