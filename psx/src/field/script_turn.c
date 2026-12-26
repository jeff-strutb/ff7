/* Opcodes that turn a model to a direction, at once or step by step. */
#include "ff7.h"
#include "script_opcodes.h"

/*
 * @routine field 800C9080 WaitForTurnOpcode
 * WHAT IT DOES: Opcode DE, turnw: waits until the entity's model has turned.
 * HOW: Looks at the turn's mode, 0 for none and 3 for done, and clears a turn that is done.
 * Entry: nothing. Exit: goes on, or the turn is over while the model still turns.
 */
s32 WaitForTurnOpcode(void)
{
    if (MODEL != NOBODY) {
        TRACE_OPCODE("turnw", 0)
        switch (MODEL_RECORD.turnMode) {
        case TURN_NONE:
            PLACE++;
            return GO_ON;
        case TURN_DONE:
            MODEL_RECORD.turnMode = TURN_NONE;
            MODEL_RECORD.turnStep = 0;
            MODEL_RECORD.turnSteps = 0;
            PLACE++;
            return GO_ON;
        }
        return TURN_OVER;
    }
    PLACE++;
    return GO_ON;
}

/*
 * @routine field 800C91D8 TurnToAngleOpcode
 * WHAT IT DOES: Opcode B5, turn and turnc: turns the entity's model to a direction step by step.
 * HOW: The arguments are the direction, which may lie outside 0 to 255 to choose the way round, the number of steps and
 *      the mode, 1 for even steps or 2 for a slow start and end. The turn is set up in the first turn, or when the
 *      arguments are others than those it runs with. The program makes the steps.
 * Entry: nothing. Exit: goes on when the model has turned, else the turn is over.
 */
s32 TurnToAngleOpcode(void)
{
    s16 direction;

    if (MODEL != NOBODY) {
        if (TRACE_ON) {
            switch (ARGUMENT(5)) {
            case TURN_EVEN:
                ScriptTraceOpcode("turn", 5);
                break;
            case TURN_SMOOTH:
                ScriptTraceOpcode("turnc", 5);
                break;
            }
        }
        if (MODEL_RECORD.turnMode == TURN_DONE) {
            MODEL_RECORD.turnMode = TURN_NONE;
            MODEL_RECORD.turnStep = 0;
            MODEL_RECORD.turnSteps = 0;
            PLACE += 6;
            return GO_ON;
        }
        direction = ReadFieldArgumentWord(2, 2);
        if (MODEL_RECORD.turnStep == 0 || direction != MODEL_RECORD.turnTo || MODEL_RECORD.turnMode != ARGUMENT(5)
            || MODEL_RECORD.turnSteps != ARGUMENT(4)) {
            MODEL_RECORD.turnFrom = MODEL_RECORD.direction;
            MODEL_RECORD.turnMode = ARGUMENT(5);
            MODEL_RECORD.turnSteps = ARGUMENT(4);
            MODEL_RECORD.turnTo = direction;
        }
    } else {
        PLACE += 6;
        return GO_ON;
    }
    return TURN_OVER;
}

/*
 * @routine field 800C955C TurnToDirectionOpcode
 * WHAT IT DOES: Opcode B4, turnl, turnr, trnlc and trnrc: turns the entity's model to a direction, with a way round.
 * HOW: The arguments are the direction, the way round, the number of steps and the mode, 1 for even steps or 2 for a slow
 *      start and end. The end lies above 255 or below 0 when the way asked for passes 0: way 0 goes up, way 1 down,
 *      way 2 the shorter way. The program makes the steps.
 * Entry: nothing. Exit: goes on when the model has turned, else the turn is over.
 */
s32 TurnToDirectionOpcode(void)
{
    s16 way;

    if (MODEL != NOBODY) {
        if (TRACE_ON) {
            switch (ARGUMENT(5)) {
            case TURN_EVEN:
                ScriptTraceOpcode(ARGUMENT(3) ? "turnl" : "turnr", 5);
                break;
            case TURN_SMOOTH:
                ScriptTraceOpcode(ARGUMENT(3) ? "trnlc" : "trnrc", 5);
                break;
            }
        }
        if (MODEL_RECORD.turnMode == TURN_DONE) {
            MODEL_RECORD.turnMode = TURN_NONE;
            MODEL_RECORD.turnStep = 0;
            MODEL_RECORD.turnSteps = 0;
            PLACE += 6;
            return GO_ON;
        }
        if (MODEL_RECORD.turnStep == 0 || MODEL_RECORD.turnMode != ARGUMENT(5) || MODEL_RECORD.turnSteps != ARGUMENT(4)) {
            MODEL_RECORD.turnFrom = MODEL_RECORD.direction;
            MODEL_RECORD.turnMode = ARGUMENT(5);
            MODEL_RECORD.turnSteps = ARGUMENT(4);
            MODEL_RECORD.turnTo = ReadFieldArgumentByte(2, 2);
            switch (ARGUMENT(3)) {
            case WAY_SHORT:
                way = MODEL_RECORD.turnTo - MODEL_RECORD.turnFrom;
                if (way < 0) {
                    way = ~way;
                    way++;
                }
                if (way > 128) {
                    if (MODEL_RECORD.turnTo > MODEL_RECORD.turnFrom) {
                        MODEL_RECORD.turnTo -= 256;
                    } else {
                        MODEL_RECORD.turnTo += 256;
                    }
                }
                break;
            case WAY_DOWN:
                if (MODEL_RECORD.turnTo > MODEL_RECORD.direction) {
                    MODEL_RECORD.turnTo -= 256;
                }
                break;
            case WAY_UP:
                if (MODEL_RECORD.turnTo < MODEL_RECORD.direction) {
                    MODEL_RECORD.turnTo += 256;
                }
                break;
            }
        }
    } else {
        PLACE += 6;
        return GO_ON;
    }
    return TURN_OVER;
}

/*
 * @routine field 800C9A20 SetDirectionOpcode
 * WHAT IT DOES: Opcode B3, dir: gives the entity's model a direction at once.
 * HOW: A turn that still runs is dropped.
 * Entry: nothing. Exit: the turn is over, or goes on when the entity has no model.
 */
s32 SetDirectionOpcode(void)
{
    if (MODEL != NOBODY) {
        TRACE_OPCODE("dir", 2)
        MODEL_RECORD.direction = ReadFieldArgumentByte(2, 2);
        MODEL_RECORD.turnMode = TURN_NONE;
        MODEL_RECORD.turnStep = 0;
        PLACE += 3;
        return TURN_OVER;
    }
    PLACE += 3;
    return GO_ON;
}
