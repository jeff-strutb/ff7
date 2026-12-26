/* The same code as main/sound_commands.c, with the addresses of m_knights (tools/clone.py). */
#include "ff7.h"
void StartKnightsScene(void);
void StartKnightsOfTheRoundSummon(void);

/*
 * @routine m_knights 801B0050 StartKnightsOfTheRoundSummon
 * WHAT IT DOES: Calls StartKnightsScene, which starts the summon Knights of the Round.
 * HOW: Nothing but the call.
 * Entry and exit: those of what it calls.
 */
void StartKnightsOfTheRoundSummon(void)
{
    StartKnightsScene();
}
