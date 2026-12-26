/* The same code as main/sound_commands.c, with the addresses of m_wep4 (tools/clone.py). */
#include "ff7.h"
void StartAireTamTasks(void);
void StartAireTamEffect(void);

/*
 * @routine m_wep4 801B0054 StartAireTamEffect
 * WHAT IT DOES: Calls StartAireTamTasks, which starts the tasks of Aire Tam Storm.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartAireTamEffect(void)
{
    StartAireTamTasks();
}
