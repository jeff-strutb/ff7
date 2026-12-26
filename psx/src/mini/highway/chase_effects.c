/* The effects of the motorcycle chase: models that show for a short time. */
#include "ff7.h"
#include "highway.h"
#include "chase_more.h"

#define EFFECTS 100

/*
 * @routine highway 800AFE98 ResetHighwayEffects
 * WHAT IT DOES: empties the pool of effects.
 * HOW: marks all 100 as free and chains each to the one after it.
 * Entry: nothing. Exit: chase_effects, first_free_effect, next_free_effects.
 */
void ResetHighwayEffects(void)
{
    s32 i;

    for (i = 0; i < EFFECTS; i++) {
        chase_effects[i].slot = -1;
        chase_effects[i].isOn = 0;
    }
    first_free_effect = 0;
    for (i = 0; i < EFFECTS; i++) {
        next_free_effects[i] = i + 1;
    }
}

/*
 * @routine highway 800AFF0C AddHighwayEffect
 * WHAT IT DOES: takes a free effect and gives it what it is to be.
 * HOW: copies the whole record and makes the object with its model. When the pool is full nothing is made, and the
 *      number that comes back was never set.
 * Entry: effect = what it is made from, parent = the effect its object hangs on, 0 for the root. Exit: its number.
 */
s16 AddHighwayEffect(Effect *effect, s16 parent)
{
    s16 slot;
    s16 model;

    if (chase_effect_count < EFFECTS - 1) {
        chase_effect_count++;
        slot = TakeHighwayEffectPlace();
        chase_effects[slot] = *effect;
        model = effect->model;
        chase_effects[slot].isOn = 1;
        chase_effects[slot].slot = slot;
        if (parent == 0) {
            chase_effects[slot].object = MakeChaseObject(model, 0, 0, 1, &chase_root_object, effect->pos.vx, effect->pos.vy,
                                                    effect->pos.vz, effect->turn.vx, effect->turn.vy,
                                                    effect->turn.vz);
        } else {
            chase_effects[slot].object = MakeChaseObject(model, 0, 0, 1, chase_effects[parent].object, effect->pos.vx,
                                                    effect->pos.vy, effect->pos.vz, effect->turn.vx,
                                                    effect->turn.vy, effect->turn.vz);
        }
    }
    return slot;
}

/*
 * @routine highway 800B00DC RemoveHighwayEffect
 * WHAT IT DOES: takes an effect away.
 * HOW: gives its object and its number back.
 * Entry: effect. Exit: it is free.
 */
__inline__ void RemoveHighwayEffect(Effect *effect)
{
    if (effect->slot != -1) {
        chase_effect_count--;
        RemoveChaseObject(effect->object);
        GiveBackHighwayEffectPlace(effect->slot);
        effect->slot = -1;
        effect->isOn = 0;
    }
}

/*
 * @routine highway 800B01AC RunHighwayEffects
 * WHAT IT DOES: moves and draws all effects.
 * HOW: kind 1 stays with a rider on the road, falls back and rises, for 11 frames. Kinds 2 and 3 show three models in
 *      turn, for 3 frames and for 2. Kind 4 goes up, slows down and turns, for 61 frames. Then the effect goes. It is
 *      still drawn in the frame in which it goes.
 * Entry: frame = the frame. Exit: the effects and their packets.
 */
void RunHighwayEffects(Frame *frame)
{
    Effect *effect;
    RiderState *state;
    s32 i;
    u8 order;
    u8 isHidden;
    s16 depth;
    s32 unused[4];

    for (i = 0; i < EFFECTS; i++) {
        effect = &chase_effects[i];
        depth = 0;
        if (effect->isOn) {
            order = 2;
            isHidden = 0;
            switch (effect->kind) {
            case EFFECT_WITH_RIDER:
                state = &riders[effect->rider].state;
                if (!effect->isStarted) {
                    effect->isStarted = 1;
                    effect->frames = 0;
                    effect->ahead = 0;
                    effect->speed = 0;
                }
                FindRoadPlaceAndTurn(chase_place + effect->ahead + (state->ahead >> 8), state->side >> 8, &effect->pos,
                              &effect->turn);
                effect->frames++;
                effect->ahead -= 40;
                effect->speed = rand() % 20 + effect->speed;
                effect->pos.vy -= effect->speed;
                if (effect->frames > 10) {
                    RemoveHighwayEffect(effect);
                }
                break;
            case EFFECT_THREE_FRAMES:
                if (!effect->isStarted) {
                    effect->isStarted = 1;
                    effect->frames = 0;
                    effect->ahead = 0;
                    effect->speed = 0;
                    effect->step = 0;
                }
                effect->step++;
                effect->step %= 3;
                effect->shownModel = effect->step + 170;
                effect->object->model = chase_models[effect->shownModel];
                effect->frames++;
                if (effect->frames > 2) {
                    RemoveHighwayEffect(effect);
                }
                break;
            case EFFECT_TWO_FRAMES:
                if (!effect->isStarted) {
                    effect->isStarted = 1;
                    effect->frames = 0;
                    effect->ahead = 0;
                    effect->speed = 0;
                    effect->step = 0;
                }
                effect->step++;
                effect->step %= 3;
                effect->shownModel = effect->step + 178;
                effect->object->model = chase_models[effect->shownModel];
                effect->frames++;
                if (effect->frames > 1) {
                    RemoveHighwayEffect(effect);
                }
                break;
            case EFFECT_RISES:
                if (!effect->isStarted) {
                    effect->isStarted = 1;
                    effect->frames = 0;
                    effect->ahead = 0;
                    effect->speed = -30;
                    effect->step = 0;
                }
                effect->step++;
                effect->turn.vy += 0x100;
                effect->pos.vy += effect->speed;
                effect->speed++;
                effect->frames++;
                if (effect->frames > 60) {
                    RemoveHighwayEffect(effect);
                }
                break;
            }
            effect->object->matrix.t[0] = effect->pos.vx;
            effect->object->matrix.t[1] = effect->pos.vy;
            effect->object->matrix.t[2] = effect->pos.vz;
            if (order == 0) {
                RotMatrixYXZ(&effect->turn, &effect->object->matrix);
            }
            if (order == 1) {
                RotMatrixZYX(&effect->turn, &effect->object->matrix);
            }
            if (order != 0) {
                RotMatrix(&effect->turn, &effect->object->matrix);
            }
            if (!isHidden) {
                DrawChaseObject(frame, effect->object, depth, 0);
            }
        }
    }
}

/*
 * @routine highway 800B05E0 StartHighwayEffect
 * WHAT IT DOES: starts an effect.
 * HOW: fills in the record that new effects are made from and hands it on.
 * Entry: its place, its kind and its model. Exit: the effect.
 */
Effect *StartHighwayEffect(s16 x, s16 y, s16 z, s16 kind, s16 model)
{
    s16 slot;

    new_chase_effect.pos.vx = x;
    new_chase_effect.pos.vy = y;
    new_chase_effect.pos.vz = z;
    new_chase_effect.kind = kind;
    new_chase_effect.isStarted = 1;
    new_chase_effect.clearedAtStart = 0;
    new_chase_effect.model = model;
    slot = AddHighwayEffect(&new_chase_effect, 0);
    return &chase_effects[slot];
}
