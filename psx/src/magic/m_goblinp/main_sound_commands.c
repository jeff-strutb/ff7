/* The same code as main/sound_commands.c, with the addresses of m_goblinp (tools/clone.py). */
#include "ff7.h"
void BeginGoblinPunch(void);
void StartGoblinPunchEffect(void);

/*
 * @routine m_goblinp 801B0054 StartGoblinPunchEffect
 * WHAT IT DOES: Calls BeginGoblinPunch, which starts the enemy skill Goblin Punch.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartGoblinPunchEffect(void)
{
    BeginGoblinPunch();
}
