#include "game.h"

/* WHAT IT DOES: Starts the effect of the spell Comet2.
 * HOW: Hands both values on. It stands in the table of effects, whose routines give a value
 *      back.
 * Entry: the two values each effect of the table gets.
 * Exit: 0. */
/* @implements 0x005C0B90 ff7 BeginComet2Effect */
int BeginComet2Effect(int targetMask, int actor)
{
    StartComet2Effect(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts the effect with the falling icicles.
 * HOW: Hands both values on. It stands in the table of effects.
 * Entry: the two values each effect of the table gets.
 * Exit: 0. */
/* @implements 0x005C0BA7 ff7 BeginIcicleEffect */
int BeginIcicleEffect(int targetMask, int actor)
{
    StartIcicleEffect(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts one of the special actions.
 * HOW: Hands both values on. It stands in the table of effects at three places.
 * Entry: the two values each effect of the table gets.
 * Exit: 0. */
/* @implements 0x005C0BBE ff7 BeginSpecialActionEffect */
int BeginSpecialActionEffect(int targetMask, int actor)
{
    StartSpecialActionEffect(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts the effect of the enemy skill L5 Death.
 * HOW: Hands both values on. It stands in the table of effects.
 * Entry: the two values each effect of the table gets.
 * Exit: 0. */
/* @implements 0x005C0BD5 ff7 BeginLevel5DeathEffect */
int BeginLevel5DeathEffect(int targetMask, int actor)
{
    StartLevel5DeathEffect(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts the effect in which a model falls on the targets.
 * HOW: Hands both values on. It stands in the table of effects.
 * Entry: the two values each effect of the table gets.
 * Exit: 0. */
/* @implements 0x005C0BEC ff7 BeginFallingModelEffect */
int BeginFallingModelEffect(int targetMask, int actor)
{
    StartFallingModelEffect(targetMask, actor);
    return 0;
}
