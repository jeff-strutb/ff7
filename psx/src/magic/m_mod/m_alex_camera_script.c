/* The same code as magic/m_alex/camera_script.c, with the addresses of m_mod (tools/clone.py). */
#include "ff7.h"
extern u8 dragon_limit_data[];
extern void StartDragonLimitTargets(void);

/*
 * @routine m_mod 801B0000 StartDragonLimitEffect
 * WHAT IT DOES: Calls StartDragonLimitTargets, which starts the limit break with the dragon.
 * HOW: The same few steps as AlexanderEntry of m_alex.
 * Entry and exit: those of what it calls.
 */
u8 *StartDragonLimitEffect(void)
{
    StartDragonLimitTargets();
    return dragon_limit_data;
}
