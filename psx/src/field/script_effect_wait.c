/* The opcode that waits for a drawing effect of a model. */
#include "ff7.h"
#include "event_records.h"

extern u8 script_trace;

#ifdef JAPAN                    /* that release was built without the trace */
#define TRACE_OPCODE(name, arguments)
#else
#define TRACE_OPCODE(name, arguments) if (script_trace & 3) { ScriptTraceOpcode(name, arguments); }
#endif
#define MODEL scriptModels[entityModel[currentEntity]]

void ScriptTraceOpcode(u8 *name, s32 arguments);

/*
 * @routine field 800D4780 WaitForModelEffectOpcode
 * WHAT IT DOES: Opcode 29, kawiw: waits until the drawing effect of the entity's model is over.
 * HOW: The effect runs while its state is 1. An entity without a model goes on at once.
 * Entry: nothing. Exit: 1 while it waits, else 0.
 */
s32 WaitForModelEffectOpcode(void)
{
    TRACE_OPCODE("kawiw", 0)
    if (entityModel[currentEntity] != NOTHING) {
        if (MODEL.effectState != 1) {
            MODEL.effectState = 0;
            scriptPlace[currentEntity]++;
            return 0;
        }
        return 1;
    }
    scriptPlace[currentEntity]++;
    return 0;
}
