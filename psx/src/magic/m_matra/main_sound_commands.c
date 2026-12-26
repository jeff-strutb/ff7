/* The same code as main/sound_commands.c, with the addresses of m_matra (tools/clone.py). */
#include "ff7.h"
void BeginMatraMagic(void);
void StartMatraMagicEffect(void);

/*
 * @routine m_matra 801B0070 StartMatraMagicEffect
 * WHAT IT DOES: Calls BeginMatraMagic, which begins the enemy skill Matra Magic.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartMatraMagicEffect(void)
{
    BeginMatraMagic();
}
