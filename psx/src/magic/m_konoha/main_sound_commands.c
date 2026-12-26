/* The same code as main/sound_commands.c, with the addresses of m_konoha (tools/clone.py). */
#include "ff7.h"
void StartKonohaTask(void);
void StartKonohaEffect(void);

/*
 * @routine m_konoha 801B0000 StartKonohaEffect
 * WHAT IT DOES: Calls StartKonohaTask, which starts the attack with the leaves.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartKonohaEffect(void)
{
    StartKonohaTask();
}
