/* The same code as main/sound_commands.c, with the addresses of m_deadsef (tools/clone.py). */
#include "ff7.h"
void StageDeadSephirothScene(void);
void DeadSephirothEntry(void);

/*
 * @routine m_deadsef 801B0040 DeadSephirothEntry
 * WHAT IT DOES: Calls StageDeadSephirothScene, which starts the scene of Sephiroth's end.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void DeadSephirothEntry(void)
{
    StageDeadSephirothScene();
}
