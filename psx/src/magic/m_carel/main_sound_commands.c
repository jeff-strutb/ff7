/* The same code as main/sound_commands.c, with the addresses of m_carel (tools/clone.py). */
#include "ff7.h"
void StartEnemySparklesOnAll(void);
void PlayEnemySparklesOnAll(void);

/*
 * @routine m_carel 801B0000 PlayEnemySparklesOnAll
 * WHAT IT DOES: Calls StartEnemySparklesOnAll, which starts a sparkle effect that the program's first entry leads to; which action it
 *      belongs to is not known.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void PlayEnemySparklesOnAll(void)
{
    StartEnemySparklesOnAll();
}
