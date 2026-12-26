/* What the second card of spades does: it heals. */
#include "../m_hado/attack_effects.h"

extern s32 spade_heal_targets;

extern void StartCure2Sparkles(s32 target);

/*
 * @routine m_spade2 801B1380 StartSpadeHeal
 * WHAT IT DOES: Starts the sparkles of healing on the target of the card, and their sound.
 * HOW: The sparkles are those of Cure2. The sound comes from the side where the targets stand.
 * Entry: the target's number and the attacker's, which is not used. Exit: nothing.
 */
void StartSpadeHeal(s32 target, s32 attacker)
{
    StartCure2Sparkles(target);
    PlayEffectSound(32, GetTargetsSoundPan(spade_heal_targets), 8);
}
