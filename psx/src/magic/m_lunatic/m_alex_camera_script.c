/* The same code as magic/m_alex/camera_script.c, with the addresses of m_lunatic (tools/clone.py). */
#include "ff7.h"
extern u8 lunatic_high_data[];
extern void StartLunaticHighTasks(void);

/*
 * @routine m_lunatic 801B0054 StartLunaticHigh
 * WHAT IT DOES: Calls StartLunaticHighTasks, which gets the limit break Lunatic High ready.
 * HOW: The same few steps as AlexanderEntry of m_alex.
 * Entry and exit: those of what it calls.
 */
u8 *StartLunaticHigh(void)
{
    StartLunaticHighTasks();
    return lunatic_high_data;
}
