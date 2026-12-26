/* The same code as magic/m_alex/camera_script.c, with the addresses of m_m_break (tools/clone.py). */
#include "ff7.h"
extern u8 mindblow_data[];
extern void StartMindblowTargets(void);

/*
 * @routine m_m_break 801B0000 StartMindblowEffect
 * WHAT IT DOES: Calls StartMindblowTargets, which starts the limit break.
 * HOW: The same few steps as AlexanderEntry of m_alex.
 * Entry and exit: those of what it calls.
 */
u8 *StartMindblowEffect(void)
{
    StartMindblowTargets();
    return mindblow_data;
}
