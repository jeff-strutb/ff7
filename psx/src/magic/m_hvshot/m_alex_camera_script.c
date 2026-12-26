/* The same code as magic/m_alex/camera_script.c, with the addresses of m_hvshot (tools/clone.py). */
#include "ff7.h"
extern u8 big_shot_movements[];
extern void StartBigShot(void);

/*
 * @routine m_hvshot 801B0000 StartBigShotEffect
 * WHAT IT DOES: Calls StartBigShot, which starts the limit break.
 * HOW: Hands the movements that the attack brings with it back to the battle.
 * Entry: that of what it calls. Exit: the address of the movements' table.
 */
u8 *StartBigShotEffect(void)
{
    StartBigShot();
    return big_shot_movements;
}
