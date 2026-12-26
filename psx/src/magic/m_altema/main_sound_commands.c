/* The same code as main/sound_commands.c, with the addresses of m_altema (tools/clone.py). */
#include "ff7.h"
void StartUltimaTasks(void);
void StartUltimaEffect(void);

/*
 * @routine m_altema 801B0054 StartUltimaEffect
 * WHAT IT DOES: Calls StartUltimaTasks, which starts the spell Ultima.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartUltimaEffect(void)
{
    StartUltimaTasks();
}
