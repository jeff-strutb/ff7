/* Opcodes that shift the drawn model away from the place where it stands. */
#include "ff7.h"
#include "script_opcodes.h"

/*
 * @routine field 800C8B98 ShiftModelOpcode
 * WHAT IT DOES: Opcode C3, ofstd, ofstl and ofstc: shifts the drawn model of the entity to an offset.
 * HOW: The third byte says how: 0 at once, 1 in even steps, 2 with a slow start and end. The program makes the steps.
 * Entry: nothing. Exit: goes on.
 */
s32 ShiftModelOpcode(void)
{
    if (MODEL != NOBODY) {
        if (TRACE_ON) {
            switch (ARGUMENT(3)) {
            case TURN_NONE:
                ScriptTraceOpcode("ofstd", 5);
                break;
            case TURN_EVEN:
                ScriptTraceOpcode("ofstl", 5);
                break;
            case TURN_SMOOTH:
                ScriptTraceOpcode("ofstc", 5);
                break;
            }
        }
        MODEL_RECORD.offsetStep = 0;
        MODEL_RECORD.offsetSteps = ReadFieldArgumentWord(4, 10);
        MODEL_RECORD.offsetToX = ReadFieldArgumentWord(1, 4);
        MODEL_RECORD.offsetToY = ReadFieldArgumentWord(2, 6);
        MODEL_RECORD.offsetToZ = ReadFieldArgumentWord(3, 8);
        if ((MODEL_RECORD.offsetMode = ARGUMENT(3)) != TURN_NONE) {
            MODEL_RECORD.offsetFromX = MODEL_RECORD.offsetX;
            MODEL_RECORD.offsetFromY = MODEL_RECORD.offsetY;
            MODEL_RECORD.offsetFromZ = MODEL_RECORD.offsetZ;
        } else {
            MODEL_RECORD.offsetX = MODEL_RECORD.offsetToX;
            MODEL_RECORD.offsetY = MODEL_RECORD.offsetToY;
            MODEL_RECORD.offsetZ = MODEL_RECORD.offsetToZ;
        }
    }
    PLACE += 12;
    return GO_ON;
}

/*
 * @routine field 800C8F64 WaitForShiftOpcode
 * WHAT IT DOES: Opcode C4, ofstw: waits until the shift of the entity's drawn model has ended.
 * HOW: Looks at the shift's mode, 0 for none and 3 for done, and clears it.
 * Entry: nothing. Exit: goes on, or the turn is over while the shift runs.
 */
s32 WaitForShiftOpcode(void)
{
    TRACE_OPCODE("ofstw", 0)
    if (MODEL == NOBODY) {
        PLACE++;
        return GO_ON;
    }
    switch (MODEL_RECORD.offsetMode) {
    case TURN_NONE:
    case TURN_DONE:
        MODEL_RECORD.offsetMode = TURN_NONE;
        MODEL_RECORD.offsetStep = 0;
        MODEL_RECORD.offsetSteps = 0;
        PLACE++;
        return GO_ON;
    }
    return TURN_OVER;
}
