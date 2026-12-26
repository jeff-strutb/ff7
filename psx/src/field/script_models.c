/* Opcodes that give entities their models and set the animations of these. */
#include "ff7.h"
#include "field_script.h"

#define OPCODE_ANIME_ON 0xAE

extern u8 scriptModelCount;
extern u8 modelIdleAnim[];
extern s16 idleAnimSpeed[];
extern s16 modelAnimSpeed[];
extern u8 modelAnimState[];
extern ScriptModel field_models[];
extern ModelEntry *model_entries;
extern ModelSet *model_set;

/* The running entity's model: its number and its record. */
#define MODEL entityModel[currentEntity]
#define MODEL_RECORD scriptModels[entityModel[currentEntity]]

/*
 * @routine field 800C5668 SetPlayerEntityOpcode
 * WHAT IT DOES: Opcode BF, cc: chooses the entity whose model the player moves.
 * HOW: An entity without a model is ignored.
 * Entry: nothing. Exit: goes on.
 */
s32 SetPlayerEntityOpcode(void)
{
    u8 entity;

    TRACE_OPCODE("cc", 1)
    entity = ARGUMENT(1);
    if (entityModel[entity] != NOBODY) {
        fieldState->player_model = entityModel[entity];
    }
    PLACE += 2;
    return GO_ON;
}

/*
 * @routine field 800C5740 TakeModelOpcode
 * WHAT IT DOES: Opcode A1, char: makes the entity a model on the field.
 * HOW: Takes the next of the field's models, shows it and notes whose it is.
 * Entry: nothing. Exit: goes on.
 */
s32 TakeModelOpcode(void)
{
    TRACE_OPCODE("char", 1)
    MODEL = scriptModelCount++;
    MODEL_RECORD.model_number = ARGUMENT(1);
    MODEL_RECORD.visible = 1;
    MODEL_RECORD.entity = currentEntity;
    PLACE += 2;
    return GO_ON;
}

/*
 * @routine field 800C5898 SetIdleAnimationOpcode
 * WHAT IT DOES: Opcode A2, dfanm: sets the animation a model shows while it stands, and its speed.
 * HOW: The speed is the usual one divided by the second argument. A model held on a last frame is let go.
 * Entry: nothing. Exit: the turn is over.
 */
s32 SetIdleAnimationOpcode(void)
{
    TRACE_OPCODE("dfanm", 2)
    if (MODEL != NOBODY) {
        modelIdleAnim[MODEL] = ARGUMENT(1);
        idleAnimSpeed[MODEL] = modelAnimSpeed[MODEL] / ARGUMENT(2);
        if (modelAnimState[MODEL] == ANIMATION_HELD) {
            modelAnimState[MODEL] = ANIMATION_FREE;
        }
    }
    PLACE += 3;
    return TURN_OVER;
}

/*
 * @routine field 800C5A2C SetPlayerAnimationOpcode
 * WHAT IT DOES: Opcode DC, ccanm: changes the animations of the player's model.
 * HOW: The third argument says which: 0 to stand, 1 to walk, 2 to run.
 * Entry: nothing. Exit: goes on.
 */
s32 SetPlayerAnimationOpcode(void)
{
    TRACE_OPCODE("ccanm", 3)
    switch (ARGUMENT(3)) {
    case 0:
        fieldState->stand_animation = ARGUMENT(1);
        break;
    case 1:
        fieldState->walk_animation = ARGUMENT(1);
        break;
    case 2:
        fieldState->run_animation = ARGUMENT(1);
        break;
    }
    PLACE += 4;
    return GO_ON;
}

/*
 * @routine field 800C5B38 StartScriptAnimation
 * WHAT IT DOES: Starts the animation an opcode names on the running entity's model.
 * HOW: The speed is the usual one divided by the second argument. It begins at frame 0 and ends at the last frame
 *      the model's file has.
 * Entry: nothing. Exit: nothing.
 */
void StartScriptAnimation(void)
{
    Model *model;
    Animation *animations;

    MODEL_RECORD.animation = ARGUMENT(1);
    MODEL_RECORD.animation_speed = modelAnimSpeed[MODEL] / ARGUMENT(2);
    MODEL_RECORD.frame = 0;
    model = &model_set->models[model_entries[MODEL].model];
    animations = (Animation *)(model->data + model->animations_at);
    MODEL_RECORD.last_frame = animations[field_models[MODEL].animation].frames - 1;
}

/*
 * @routine field 800C5CE8 PlayAnimationOpcode
 * WHAT IT DOES: Opcode A3 and AE, anime: plays an animation once.
 * HOW: Opcode A3 waits for its end, AE does not. An entity without a model skips it.
 * Entry: nothing. Exit: goes on, or the turn is over while the animation plays.
 */
s32 PlayAnimationOpcode(void)
{
    TRACE_OPCODE("anime", 2)
    if (MODEL == NOBODY) {
        PLACE += 3;
        return GO_ON;
    }
    switch (modelAnimState[MODEL]) {
    case ANIMATION_FREE:
    case ANIMATION_MOVE:
    case ANIMATION_HELD:
        StartScriptAnimation();
        if (currentOpcode == OPCODE_ANIME_ON) {
            modelAnimState[MODEL] = ANIMATION_ONCE;
            PLACE += 3;
            return GO_ON;
        }
        modelAnimState[MODEL] = ANIMATION_WAITED;
        break;
    case ANIMATION_DONE:
        modelAnimState[MODEL] = ANIMATION_FREE;
        PLACE += 3;
        return GO_ON;
    }
    return TURN_OVER;
}
