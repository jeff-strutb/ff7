/* The same code as main/sound_commands.c, with the addresses of m_dethper (tools/clone.py). */
#include "ff7.h"
void StartDeSpellOnTargets(void);
void PlayDeSpell(void);

/*
 * @routine m_dethper 801B0054 PlayDeSpell
 * WHAT IT DOES: Calls StartDeSpellOnTargets, which starts the spell DeSpell.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void PlayDeSpell(void)
{
    StartDeSpellOnTargets();
}
