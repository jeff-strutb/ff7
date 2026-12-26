/* The second part of the first heart card, an attack of an enemy that throws a playing card: the target sparkles all over. */
#include "../m_hado/attack_effects.h"

extern s32 heart_sparkle_targets;

extern void StartHeartSparkles(s32 target);

/*
 * @routine m_heart1 801B137C PlayHeartSparkles
 * WHAT IT DOES: Starts the sparkling of the target and its sound.
 * HOW: The sound comes from the side of the targets.
 * Entry: the target. Exit: nothing.
 */
void PlayHeartSparkles(s32 target)
{
    StartHeartSparkles(target);
    PlayEffectSound(32, GetTargetsSoundPan(heart_sparkle_targets), 6);
}
