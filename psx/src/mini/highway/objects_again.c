/* The same code as mini/highway/objects.c, with the addresses of highway (tools/clone.py). */
#include "ff7.h"
extern s16 next_free_effects[];
extern s16 first_free_effect;
extern s16 TakeHighwayEffectPlace(void);
extern void GiveBackHighwayEffectPlace(s16 slot);

/*
 * @routine highway 800B0148 TakeHighwayEffectPlace
 * WHAT IT DOES: takes a free place for an effect from the pool.
 * HOW: the first of the chain of free ones; there is no test for the pool's end.
 * Entry: nothing. Exit: the place's number.
 */
s16 TakeHighwayEffectPlace(void)
{
    s32 slot;

    slot = first_free_effect;
    first_free_effect = next_free_effects[slot];
    return slot;
}

/*
 * @routine highway 800B017C GiveBackHighwayEffectPlace
 * WHAT IT DOES: gives an effect's place back to the pool.
 * HOW: puts it in front of the chain of free ones.
 * Entry: slot = the place's number. Exit: first_free_effect, next_free_effects.
 */
void GiveBackHighwayEffectPlace(s16 slot)
{
    s16 next;

    next = first_free_effect;
    first_free_effect = slot;
    next_free_effects[slot] = next;
}
