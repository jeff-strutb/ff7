/* The same code as magic/m_alex/camera_script.c, with the addresses of m_mdance (tools/clone.py). */
#include "ff7.h"
extern u8 mog_dance_data[];
extern void BeginMogDance(void);

/*
 * @routine m_mdance 801B0054 StartMogDanceEffect
 * WHAT IT DOES: Calls BeginMogDance, which begins Mog Dance.
 * HOW: The same few steps as AlexanderEntry of m_alex.
 * Entry and exit: those of what it calls.
 */
u8 *StartMogDanceEffect(void)
{
    BeginMogDance();
    return mog_dance_data;
}
