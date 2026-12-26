/* Opcodes that set how near a model lets others come, from how far off it can be spoken to, and its speeds. */
#include "ff7.h"
#include "script_opcodes.h"

/*
 * @routine field 800C9B88 SetSolidRadiusOpcode
 * WHAT IT DOES: Opcode C6, slidR: sets how near others can come to the entity's model.
 * HOW: The argument, one byte, is meant for a scale of 512 and is changed to the scale the field has.
 * Entry: nothing. Exit: goes on.
 */
s32 SetSolidRadiusOpcode(void)
{
    if (MODEL != NOBODY) {
        TRACE_OPCODE("slidR", 2)
        MODEL_RECORD.solidRadius = ReadFieldArgumentByte(2, 2) * fieldState->scale / 512;
    }
    PLACE += 3;
    return GO_ON;
}

/*
 * @routine field 800C9C84 SetSolidRadiusWideOpcode
 * WHAT IT DOES: Opcode D7, sldR2: sets how near others can come to the entity's model, as opcode C6 does.
 * HOW: The argument, two bytes, is meant for a scale of 512 and is changed to the scale the field has.
 * Entry: nothing. Exit: goes on.
 */
s32 SetSolidRadiusWideOpcode(void)
{
    if (MODEL != NOBODY) {
        TRACE_OPCODE("sldR2", 3)
        MODEL_RECORD.solidRadius = ReadFieldArgumentWord(2, 2) * fieldState->scale / 512;
    }
    PLACE += 4;
    return GO_ON;
}

/*
 * @routine field 800C9D80 SetTalkRadiusOpcode
 * WHAT IT DOES: Opcode C5, talkR: sets from how far off the player can speak to the entity's model.
 * HOW: The argument, one byte, is meant for a scale of 512 and is changed to the scale the field has.
 * Entry: nothing. Exit: goes on.
 */
s32 SetTalkRadiusOpcode(void)
{
    if (MODEL != NOBODY) {
        TRACE_OPCODE("talkR", 2)
        MODEL_RECORD.talkRadius = ReadFieldArgumentByte(2, 2) * fieldState->scale / 512;
    }
    PLACE += 3;
    return GO_ON;
}

/*
 * @routine field 800C9E7C SetTalkRadiusWideOpcode
 * WHAT IT DOES: Opcode D6, tlkR2: sets from how far off the player can speak to the entity's model, as opcode C5 does.
 * HOW: The argument, two bytes, is meant for a scale of 512 and is changed to the scale the field has.
 * Entry: nothing. Exit: goes on.
 */
s32 SetTalkRadiusWideOpcode(void)
{
    if (MODEL != NOBODY) {
        TRACE_OPCODE("tlkR2", 3)
        MODEL_RECORD.talkRadius = ReadFieldArgumentWord(2, 2) * fieldState->scale / 512;
    }
    PLACE += 4;
    return GO_ON;
}

/*
 * @routine field 800C9F78 SetWalkSpeedOpcode
 * WHAT IT DOES: Opcode B2, msped: sets how fast the entity's model moves.
 * HOW: The argument, two bytes, is meant for a scale of 512 and is changed to the scale the field has.
 * Entry: nothing. Exit: goes on.
 */
s32 SetWalkSpeedOpcode(void)
{
    if (MODEL != NOBODY) {
        TRACE_OPCODE("msped", 3)
        MODEL_RECORD.moveSpeed = ReadFieldArgumentWord(2, 2) * fieldState->scale / 512;
    }
    PLACE += 4;
    return GO_ON;
}

/*
 * @routine field 800CA074 SetAnimationSpeedOpcode
 * WHAT IT DOES: Opcode BD, asped: sets the speed of the animations of the entity's model.
 * HOW: The speed goes to the animation that plays and becomes the usual one for those that follow.
 * Entry: nothing. Exit: goes on.
 */
s32 SetAnimationSpeedOpcode(void)
{
    if (MODEL != NOBODY) {
        TRACE_OPCODE("asped", 3)
        modelAnimSpeed[MODEL] = MODEL_RECORD.animSpeed = ReadFieldArgumentWord(2, 2);
    }
    PLACE += 4;
    return GO_ON;
}
