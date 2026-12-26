/* Opcodes that give a script the place and direction of a model, and those that put a model at a place. */
#include "ff7.h"
#include "script_opcodes.h"

/*
 * @routine field 800CA158 GetEntityDirectionOpcode
 * WHAT IT DOES: Opcode B7, gtdir: gives a variable the direction of another entity's model.
 * HOW: An entity without a model leaves the variable as it is.
 * Entry: nothing. Exit: goes on.
 */
s32 GetEntityDirectionOpcode(void)
{
    u8 entity;

    entity = ARGUMENT(2);
    if (MODEL_OF(entity) != NOBODY) {
        TRACE_OPCODE("gtdir", 3)
        WriteFieldVariableByte(2, 3, RECORD_OF(entity).direction);
    }
    PLACE += 4;
    return GO_ON;
}

/*
 * @routine field 800CA254 GetPartyDirectionOpcode
 * WHAT IT DOES: Opcode 73, pgtdr: gives a variable the direction of the model of a member of the party.
 * HOW: The argument is the member's place in the party. An empty place, or a member without a model on the field, leaves
 *      the variable as it is.
 * Entry: nothing. Exit: goes on.
 */
s32 GetPartyDirectionOpcode(void)
{
    u8 member;
    u8 entity;

    member = ARGUMENT(2);
    if (member < 3) {
        member = fieldParty[member];
        if (member != NOBODY) {
            entity = characterEntity[member];
            if (entity != NOBODY && MODEL_OF(entity) != NOBODY) {
                TRACE_OPCODE("pgtdr", 3)
                WriteFieldVariableByte(2, 3, RECORD_OF(entity).direction);
            }
        }
    }
    PLACE += 4;
    return GO_ON;
}

/*
 * @routine field 800CA394 GetEntityTriangleOpcode
 * WHAT IT DOES: Opcode B9, getai: gives a variable the triangle of the ground another entity's model stands on.
 * HOW: An entity without a model leaves the variable as it is.
 * Entry: nothing. Exit: goes on.
 */
s32 GetEntityTriangleOpcode(void)
{
    u8 entity;

    entity = ARGUMENT(2);
    if (MODEL_OF(entity) != NOBODY) {
        TRACE_OPCODE("getai", 3)
        WriteFieldVariableWord(2, 3, RECORD_OF(entity).triangle);
    }
    PLACE += 4;
    return GO_ON;
}

/*
 * @routine field 800CA490 GetEntityPlaceOpcode
 * WHAT IT DOES: Opcode B8, getaxy: gives two variables the place of another entity's model across the ground.
 * HOW: An entity without a model leaves the variables as they are.
 * Entry: nothing. Exit: goes on.
 */
s32 GetEntityPlaceOpcode(void)
{
    u8 entity;

    entity = ARGUMENT(2);
    if (MODEL_OF(entity) != NOBODY) {
        TRACE_OPCODE("getaxy", 4)
        WriteFieldVariableWord(1, 3, RECORD_OF(entity).x >> 12);
        WriteFieldVariableWord(2, 4, RECORD_OF(entity).y >> 12);
    }
    PLACE += 5;
    return GO_ON;
}

/*
 * @routine field 800CA5D4 GetEntityPositionOpcode
 * WHAT IT DOES: Opcode C1, axyzi: gives four variables the place of another entity's model and its triangle of the ground.
 * HOW: An entity without a model leaves the variables as they are.
 * Entry: nothing. Exit: goes on.
 */
s32 GetEntityPositionOpcode(void)
{
    u8 entity;

    entity = ARGUMENT(3);
    TRACE_OPCODE("axyzi", 7)
    if (MODEL_OF(entity) != NOBODY) {
        WriteFieldVariableWord(1, 4, RECORD_OF(entity).x >> 12);
        WriteFieldVariableWord(2, 5, RECORD_OF(entity).y >> 12);
        WriteFieldVariableWord(3, 6, RECORD_OF(entity).z >> 12);
        WriteFieldVariableWord(4, 7, RECORD_OF(entity).triangle);
    }
    PLACE += 8;
    return GO_ON;
}

/*
 * @routine field 800CA77C GetPartyPositionOpcode
 * WHAT IT DOES: Opcode 75, pxyzi: gives four variables the place of the model of a member of the party and its triangle of
 *      the ground.
 * HOW: The argument is the member's place in the party. An empty place, or a member without a model on the field, leaves
 *      the variables as they are.
 * Entry: nothing. Exit: goes on.
 */
s32 GetPartyPositionOpcode(void)
{
    u8 member;
    u8 entity;

    member = ARGUMENT(3);
    TRACE_OPCODE("pxyzi", 7)
    if (member < 3) {
        member = fieldParty[member];
        if (member < 9) {
            entity = characterEntity[member];
            if (MODEL_OF(entity) != NOBODY) {
                WriteFieldVariableWord(1, 4, RECORD_OF(entity).x >> 12);
                WriteFieldVariableWord(2, 5, RECORD_OF(entity).y >> 12);
                WriteFieldVariableWord(3, 6, RECORD_OF(entity).z >> 12);
                WriteFieldVariableWord(4, 7, RECORD_OF(entity).triangle);
            }
        }
    }
    PLACE += 8;
    return GO_ON;
}

/*
 * @routine field 800CA95C ShowModelOpcode
 * WHAT IT DOES: Opcode A4, visi: shows or hides the entity's model.
 * HOW: The argument is 1 to show it.
 * Entry: nothing. Exit: goes on.
 */
s32 ShowModelOpcode(void)
{
    TRACE_OPCODE("visi", 1)
    if (MODEL != NOBODY) {
        MODEL_RECORD.visible = ARGUMENT(1);
    }
    PLACE += 2;
    return GO_ON;
}

/*
 * @routine field 800CAA24 SwitchTalkOpcode
 * WHAT IT DOES: Opcode 7E, tlkon: says whether the player can speak to the entity's model.
 * HOW: The argument is 0 when the player can.
 * Entry: nothing. Exit: goes on.
 */
s32 SwitchTalkOpcode(void)
{
    TRACE_OPCODE("tlkon", 1)
    if (MODEL != NOBODY) {
        MODEL_RECORD.talkOff = ARGUMENT(1);
    }
    PLACE += 2;
    return GO_ON;
}

/*
 * @routine field 800CAAEC PlaceModelOpcode
 * WHAT IT DOES: Opcode A5, xyzi: puts the entity's model at a place with its height and on a triangle of the ground.
 * HOW: The height is the script's, not that of the ground.
 * Entry: nothing. Exit: the turn is over.
 */
s32 PlaceModelOpcode(void)
{
    if (MODEL != NOBODY) {
        TRACE_OPCODE("xyzi", 8)
        MODEL_RECORD.x = ReadFieldArgumentWord(1, 3) << 12;
        MODEL_RECORD.y = ReadFieldArgumentWord(2, 5) << 12;
        MODEL_RECORD.z = ReadFieldArgumentWord(3, 7) << 12;
        MODEL_RECORD.triangle = ReadFieldArgumentWord(4, 9);
    }
    PLACE += 11;
    return TURN_OVER;
}

/*
 * @routine field 800CAC98 PlaceModelKeepTriangleOpcode
 * WHAT IT DOES: Opcode A7, xyz: puts the entity's model at a place with its height.
 * HOW: The model keeps the triangle it had.
 * Entry: nothing. Exit: the turn is over.
 */
s32 PlaceModelKeepTriangleOpcode(void)
{
    if (MODEL != NOBODY) {
        TRACE_OPCODE("xyz", 8)
        MODEL_RECORD.x = ReadFieldArgumentWord(1, 3) << 12;
        MODEL_RECORD.y = ReadFieldArgumentWord(2, 5) << 12;
        MODEL_RECORD.z = ReadFieldArgumentWord(3, 7) << 12;
    }
    PLACE += 9;
    return TURN_OVER;
}

/*
 * @routine field 800CADFC PlaceModelKeepHeightOpcode
 * WHAT IT DOES: Opcode A6, xyi: puts the entity's model at a place on a triangle of the ground.
 * HOW: The model keeps the height it had.
 * Entry: nothing. Exit: the turn is over.
 */
s32 PlaceModelKeepHeightOpcode(void)
{
    if (MODEL != NOBODY) {
        TRACE_OPCODE("xyi", 8)
        MODEL_RECORD.x = ReadFieldArgumentWord(1, 3) << 12;
        MODEL_RECORD.y = ReadFieldArgumentWord(2, 5) << 12;
        MODEL_RECORD.triangle = ReadFieldArgumentWord(3, 7);
    }
    PLACE += 9;
    return TURN_OVER;
}
