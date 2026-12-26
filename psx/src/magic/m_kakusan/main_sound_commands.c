/* The same code as main/sound_commands.c, with the addresses of m_kakusan (tools/clone.py). */
#include "ff7.h"
void StartKakusanTask(void);
void StartKakusanEffect(void);

/*
 * @routine m_kakusan 801B0000 StartKakusanEffect
 * WHAT IT DOES: Calls StartKakusanTask, which starts the attack.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartKakusanEffect(void)
{
    StartKakusanTask();
}
