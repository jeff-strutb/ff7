/* The same code as battle/summon_effects.c, with the addresses of m_joker1 (tools/clone.py). */
#include "ff7.h"
typedef void (*Task)(void);
extern s32 StartEffectTask(Task task);
void PlaceJoker1Creature(void);

/*
 * @routine m_joker1 801B1198 StartJoker1Creature
 * WHAT IT DOES: Starts the creature at the target.
 * HOW: As an effect task, PlaceJoker1Creature.
 * Entry: nothing. Exit: nothing.
 */
void StartJoker1Creature(void)
{
    StartEffectTask(PlaceJoker1Creature);
}
