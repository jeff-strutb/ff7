/* The same code as main/sound_commands.c, with the addresses of m_magma2 (tools/clone.py). */
#include "ff7.h"
void StartMagma2Task(void);
void StartMagma2Effect(void);

/*
 * @routine m_magma2 801B0000 StartMagma2Effect
 * WHAT IT DOES: Calls StartMagma2Task, which starts this kind of Magma.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartMagma2Effect(void)
{
    StartMagma2Task();
}
