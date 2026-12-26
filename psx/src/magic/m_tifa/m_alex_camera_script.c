/* The same code as magic/m_alex/camera_script.c, with the addresses of m_tifa (tools/clone.py). */
#include "ff7.h"
extern u8 tifa_battle_data[];
extern void PrepareTifaLimits(void);

/*
 * @routine m_tifa 801B0088 StartTifaLimitAction
 * WHAT IT DOES: Calls PrepareTifaLimits, which makes everything ready that all of the blows use.
 * HOW: The same few steps as AlexanderEntry of m_alex.
 * Entry and exit: those of what it calls.
 */
u8 *StartTifaLimitAction(void)
{
    PrepareTifaLimits();
    return tifa_battle_data;
}
