/* The same code as magic/m_alex/camera_script.c, with the addresses of m_hmoon (tools/clone.py). */
#include "ff7.h"
extern u8 howling_moon_movements[];
extern void StartHowlingMoon(void);

/*
 * @routine m_hmoon 801B0054 StartHowlingMoonEffect
 * WHAT IT DOES: Calls StartHowlingMoon, which starts the limit break Howling Moon.
 * HOW: Hands the movements that the attack brings with it back to the battle.
 * Entry: that of what it calls. Exit: the address of the movements' table.
 */
u8 *StartHowlingMoonEffect(void)
{
    StartHowlingMoon();
    return howling_moon_movements;
}
