/* The same code as main/sound_commands.c, with the addresses of m_jammer2 (tools/clone.py). */
#include "ff7.h"
void StartJammer2Task(void);
void StartJammer2Effect(void);

/*
 * @routine m_jammer2 801B0000 StartJammer2Effect
 * WHAT IT DOES: Calls StartJammer2Task, which starts the effect: its packets, its textures, its first sound and its timetable, and lets the
 *      stage go dark and green.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartJammer2Effect(void)
{
    StartJammer2Task();
}
