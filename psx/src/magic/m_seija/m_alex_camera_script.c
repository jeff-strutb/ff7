/* The same code as magic/m_alex/camera_script.c, with the addresses of m_seija (tools/clone.py). */
#include "ff7.h"
extern u8 doom_of_the_living_movements[];
extern void StartDoomOfTheLivingTask(void);

/*
 * @routine m_seija 801B0000 StartDoomOfTheLiving
 * WHAT IT DOES: Calls StartDoomOfTheLivingTask, which starts Bloodfest.
 * HOW: The same few steps as AlexanderEntry of m_alex.
 * Entry and exit: those of what it calls.
 */
u8 *StartDoomOfTheLiving(void)
{
    StartDoomOfTheLivingTask();
    return doom_of_the_living_movements;
}
