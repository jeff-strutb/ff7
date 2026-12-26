/* The same code as magic/m_alex/camera_script.c, with the addresses of m_mrain (tools/clone.py). */
#include "ff7.h"
extern u8 meteorain_data[];
extern void StartMeteorainTasks(void);

/*
 * @routine m_mrain 801B0054 StartMeteorainEffect
 * WHAT IT DOES: Calls StartMeteorainTasks, which starts the limit break Meteorain.
 * HOW: The same few steps as AlexanderEntry of m_alex.
 * Entry and exit: those of what it calls.
 */
u8 *StartMeteorainEffect(void)
{
    StartMeteorainTasks();
    return meteorain_data;
}
