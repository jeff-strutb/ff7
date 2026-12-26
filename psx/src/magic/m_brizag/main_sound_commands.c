/* The same code as main/sound_commands.c, with the addresses of m_brizag (tools/clone.py). */
#include "ff7.h"
void StartIce3Tasks(void);
void StartIce3Effect(void);

/*
 * @routine m_brizag 801B0054 StartIce3Effect
 * WHAT IT DOES: Calls StartIce3Tasks, which starts the spell.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartIce3Effect(void)
{
    StartIce3Tasks();
}
