/* Opcodes that choose the battles of the field, and those for the eyes and the drawing effects of models. */
#include "ff7.h"
#include "script_engine.h"

extern ModelEntry *model_entries;
extern ModelSet *model_set;

#define EFFECT_EYES 0
#define EFFECT_RUNS 1

/*
 * @routine field 800D4378 SetEncounterTableOpcode
 * WHAT IT DOES: Opcode 4B, btltb: chooses the table of battles of the field.
 * HOW: Puts the argument in the state of the field.
 * Entry: nothing. Exit: goes on.
 */
s32 SetEncounterTableOpcode(void)
{
    TRACE_OPCODE("btltb", 1)
    STATE->encounterTable = ARGUMENT(1);
    PLACE += 2;
    return GO_ON;
}

/*
 * @routine field 800D4420 SwitchBlinkingOpcode
 * WHAT IT DOES: Opcode 26, blink: says whether the entity's model blinks.
 * HOW: 0 lets it blink. An entity without a model is ignored.
 * Entry: nothing. Exit: goes on.
 */
s32 SwitchBlinkingOpcode(void)
{
    TRACE_OPCODE("blink", 8)
    if (entityModel[currentEntity] != NOBODY) {
        MODEL_OF(currentEntity).blinkOff = ARGUMENT(1);
    }
    PLACE += 2;
    return GO_ON;
}

/*
 * @routine field 800D44E8 StartModelEffectOpcode
 * WHAT IT DOES: Opcode 28, kawai: starts a drawing effect on the entity's model.
 * HOW: The first byte is the length of the opcode, the second the effect; the effect reads the bytes behind these
 *      itself. Effect 0 sets the eyes; with both open the model blinks again, else it stops. When the entity has no
 *      model, the effect is never set before it is compared.
 * Entry: nothing. Exit: goes on.
 */
s32 StartModelEffectOpcode(void)
{
    u8 effect;
    s16 length;

    TRACE_OPCODE("kawai", 8)
    length = ARGUMENT(1);
    if (entityModel[currentEntity] != NOBODY) {
        effect = model_set->models[model_entries[entityModel[currentEntity]].model].effect = ARGUMENT(2);
        MODEL_OF(currentEntity).effectState = EFFECT_RUNS;
        MODEL_OF(currentEntity).effectStep = 0;
        MODEL_OF(currentEntity).effectArgs = (u8 *)fieldScript + PLACE + 3;
    }
    if (effect == EFFECT_EYES) {
        if (MODEL_OF(currentEntity).effectArgs[0] == 1 && MODEL_OF(currentEntity).effectArgs[1] == 1 && MODEL_OF(currentEntity).effectArgs[2] == 0) {
            MODEL_OF(currentEntity).blinkOff = 0;
            MODEL_OF(currentEntity).blinkWait = 0;
        } else {
            MODEL_OF(currentEntity).blinkOff = 1;
        }
    }
    PLACE += length;
    return GO_ON;
}
