/* The same code as world/map_encounters.c, with the addresses of m_beam (tools/clone.py). */
#include "ff7.h"
extern s32 emerald_second_colour;
void StartEmeraldLaserTasks(void);

/*
 * @routine m_beam 801B0054 StartEmeraldLaserFirstColour
 * WHAT IT DOES: Calls StartEmeraldLaserTasks, which starts the laser, in its first colour.
 * HOW: The same few steps as ResetWorldEncounters of world.
 * Entry and exit: those of what it calls.
 */
void StartEmeraldLaserFirstColour(void)
{
    emerald_second_colour = 0;
    StartEmeraldLaserTasks();
}
