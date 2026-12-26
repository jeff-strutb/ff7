/* The same code as magic/m_alex/camera_script.c, with the addresses of m_erave (tools/clone.py). */
#include "ff7.h"
extern u8 earth_rave_movements[];
extern void StartEarthRave(void);

/*
 * @routine m_erave 801B0054 StartEarthRaveEffect
 * WHAT IT DOES: Calls StartEarthRave, which starts the limit break Earth Rave.
 * HOW: Hands the movements that the attack brings with it back to the battle.
 * Entry: that of what it calls. Exit: the address of the movements' table.
 */
u8 *StartEarthRaveEffect(void)
{
    StartEarthRave();
    return earth_rave_movements;
}
