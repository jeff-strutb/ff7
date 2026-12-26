/* The battle scripts' machine: its variables, its stack, its sums and the loop that runs a script. */
#include "ff7.h"
#include "battle_rules.h"
#include "ai_machine.h"

#define COMMON_VARIABLES 0x2000
#define ACTOR_VARIABLES 0x4000
#define COMMAND_TEXT 33
#define KEPT_TEXTS 0x100
#define TEXT_END 0xFF
#define FIRST_VALUE_CODE 234
#define AFTER_VALUE_CODES 242

/* Values a script leaves with a text that nobody shows. */
typedef struct {
    u8 *text;
    s32 values[17];
} Note;

extern u8 actorScriptVars[][0x80];
extern u16 aiSelfMask;
extern u16 aiMessageValues[];
extern s32 aiConstantTypes[];
extern void SetCharacterAiScript(s32 character, s32 set);
extern void MarkElementReactions(s32 elements, s32 statuses, s32 mode);
extern void QueueAiAction(s16 actor, s16 command, s16 argument);
extern s32 GetAttackMpCost(s32 attack);
extern void MoveAiSavedByte(s32 way, s32 place);
extern void ReplaceActor(s32 new, s32 old);
extern u16 AiRandomWord(void);
extern s32 CountMaskBits(u16 mask);
extern u16 PickRandomMaskBit(u16 mask);

/*
 * @routine battle 800B1368 ReadAiScriptWord
 * WHAT IT DOES: Reads a number of 16 bits from the battle script.
 * HOW: The low byte comes first; the script moves on by two.
 * Entry: nothing. Exit: the number.
 */
u16 ReadAiScriptWord(void)
{
    s32 word;

    word = aiScript[aiMachine->at++];
    word |= aiScript[aiMachine->at++] << 8;
    return word;
}

/*
 * @routine battle 800B13B0 FindAiVariableBlock
 * WHAT IT DOES: Finds the block of variables that an address of a battle script lies in.
 * HOW: Up to 0x2000 it is a variable of the actor's own, up to 0x4000 one that all share, and above that a value
 *      of an actor.
 * Entry: the actor, the address in bits, where the block's address goes. Exit: the address within the block.
 */
s32 FindAiVariableBlock(s32 actor, s32 address, s32 **block)
{
    if (address < COMMON_VARIABLES) {
        *block = (s32 *)actorScriptVars[actor];
    } else if (address < ACTOR_VARIABLES) {
        *block = (s32 *)&battleScriptVars;
        address -= COMMON_VARIABLES;
    } else {
        *block = (s32 *)&battleScriptVars.battleActors[actor];
        address -= ACTOR_VARIABLES;
    }
    return address;
}

/*
 * @routine battle 800B141C WriteAiVariable
 * WHAT IT DOES: Writes a value into a variable of the battle scripts.
 * HOW: Addresses count bits. The size says whether one bit, a byte, a word or a double word is written.
 * Entry: the actor, the size, the address, the value. Exit: nothing.
 */
void WriteAiVariable(s32 actor, s32 size, s32 address, s32 value)
{
    s32 *block;
    u8 *bits;
    u8 *byte;
    u16 *word;
    s32 bit;

    address = FindAiVariableBlock(actor, address, &block);
    switch (size) {
    case 0:
        bits = (u8 *)block;
        bits += address >> 3;
        bit = 1 << (address & 7);
        *bits &= ~bit;
        if (value) {
            *bits |= bit;
        }
        break;
    case 1:
        byte = (u8 *)block;
        byte += address / 8;
        *byte = value;
        break;
    case 2:
        word = (u16 *)block;
        word += address / 16;
        *word = value;
        break;
    case 3:
        block += address / 32;
        *block = value;
    }
}

/*
 * @routine battle 800B153C ReadAiVariable
 * WHAT IT DOES: Reads a variable of the battle scripts.
 * HOW: Addresses count bits. The size says whether one bit, a byte, a word or a double word is read.
 * Entry: the actor, the size, the address. Exit: the value.
 */
u32 ReadAiVariable(s32 actor, s32 size, s32 address)
{
    s32 *block;
    u8 *bytes;
    u16 *words;
    u32 value;

    address = FindAiVariableBlock(actor, address, &block);
    switch (size) {
    case 0:
        bytes = (u8 *)block;
        value = bytes[address >> 3] & 1 << (address & 7) ? 1 : 0;
        break;
    case 1:
        bytes = (u8 *)block;
        value = bytes[address >> 3];
        break;
    case 2:
        words = (u16 *)block;
        value = words[address >> 4];
        break;
    case 3:
        value = block[address >> 5];
    }
    return value;
}

/*
 * @routine battle 800B1624 PushAiValue
 * WHAT IT DOES: Pushes a value of one, two or three bytes on the stack of the battle script.
 * HOW: The cases run into each other: the low byte goes first and the value is shifted down.
 * Entry: the size, 3 for three bytes, 2 for two, else one; the value. Exit: nothing.
 */
void PushAiValue(s32 size, u32 value)
{
    switch (size) {
    case 3:
        aiMachine->stack[--aiMachine->top] = value;
        value >>= 8;
    case 2:
        aiMachine->stack[--aiMachine->top] = value;
        value >>= 8;
    case 0:
    case 1:
        aiMachine->stack[--aiMachine->top] = value;
    }
}

/*
 * @routine battle 800B16D0 PushAiOperand
 * WHAT IT DOES: Pushes the left operand of the battle script on the stack.
 * HOW: The high half of the type says whether it is one value, an address or a value for each actor; those are
 *      pushed from the last actor to the first, then their mask. The type goes on top.
 * Entry: the type. Exit: nothing.
 */
void PushAiOperand(s32 type)
{
    s32 kind;
    s32 size;
    s32 i;

    kind = type >> 4;
    size = type & 0xF;
    switch (kind) {
    case ONE_VALUE:
        PushAiValue(size, aiMachine->values[LEFT][0]);
        break;
    case ADDRESS:
        PushAiValue(SIZE_WORD, aiMachine->values[LEFT][0]);
        break;
    case EACH_VALUE:
        for (i = UNITS; i > 0; i--) {
            if (aiMachine->masks[LEFT] & 1 << (i - 1)) {
                PushAiValue(size, aiMachine->values[LEFT][i - 1]);
            }
        }
        PushAiValue(SIZE_WORD, aiMachine->masks[LEFT]);
    }
    aiMachine->stack[--aiMachine->top] = type;
}

/*
 * @routine battle 800B17F0 PopAiValue
 * WHAT IT DOES: Takes a value of one, two or three bytes from the stack of the battle script.
 * HOW: The cases run into each other: the high byte comes first and is shifted up.
 * Entry: the size, 3 for three bytes, 2 for two, else one. Exit: the value.
 */
s32 PopAiValue(s32 size)
{
    s32 value;

    value = 0;
    switch (size) {
    case 3:
        value |= aiMachine->stack[aiMachine->top++];
    case 2:
        value *= 256;
        value |= aiMachine->stack[aiMachine->top++];
    case 0:
    case 1:
        value *= 256;
        value |= aiMachine->stack[aiMachine->top++];
    }
    return value;
}

/*
 * @routine battle 800B18A8 PopAiOperand
 * WHAT IT DOES: Takes one operand of the battle script from the stack.
 * HOW: One value is written for all ten actors, an address only for the first, and a value for each actor goes to
 *      those in the mask that comes with it.
 * Entry: which operand it becomes, 0 left or 1 right. Exit: its type.
 */
s32 PopAiOperand(s32 place)
{
    s32 type;
    s32 kind;
    s32 size;
    s32 value;
    s32 i;

    type = aiMachine->stack[aiMachine->top++];
    kind = type >> 4;
    size = type & 0xF;
    aiMachine->kinds[place] = kind;
    aiMachine->sizes[place] = size;
    switch (kind) {
    case ONE_VALUE:
        aiMachine->masks[place] = ALL_ACTORS;
        value = PopAiValue(size);
        for (i = UNITS - 1; i >= 0; i--) {
            aiMachine->values[place][i] = value;
        }
        break;
    case ADDRESS:
        aiMachine->values[place][0] = PopAiValue(SIZE_WORD);
        break;
    case EACH_VALUE:
        aiMachine->masks[place] = PopAiValue(SIZE_WORD);
        for (i = 0; i < UNITS; i++) {
            if (aiMachine->masks[place] & 1 << i) {
                aiMachine->values[place][i] = PopAiValue(size);
            }
        }
    }
    return type;
}

/*
 * @routine battle 800B1A5C PeekAiOperand
 * WHAT IT DOES: Reads one operand of the battle script and leaves it on the stack.
 * HOW: Takes it and sets the stack back.
 * Entry: which operand it becomes. Exit: its type.
 */
s32 PeekAiOperand(s32 place)
{
    s32 top;
    s32 type;

    top = aiMachine->top;
    type = PopAiOperand(place);
    aiMachine->top = top;
    return type;
}

/*
 * @routine battle 800B1AA0 CalculateAiValue
 * WHAT IT DOES: Works out one sum of a battle script.
 * HOW: The opcode chooses between plus, minus, times, divided by, rest, and, or, not.
 * Entry: the actor whose left value is taken, the one whose right value is taken. Exit: the result.
 */
u32 CalculateAiValue(s32 left, s32 right)
{
    u32 a;
    u32 b;
    u32 result;

    result = 0;
    a = aiMachine->values[LEFT][left];
    b = aiMachine->values[RIGHT][right];
    switch (aiMachine->opcode) {
    case 0x30:
        result = a + b;
        break;
    case 0x31:
        result = a - b;
        break;
    case 0x32:
        result = a * b;
        break;
    case 0x33:
        result = a / b;
        break;
    case 0x34:
        result = a % b;
        break;
    case 0x35:
        result = a & b;
        break;
    case 0x36:
        result = a | b;
        break;
    case 0x37:
        result = ~a;
    }
    return result;
}

/*
 * @routine battle 800B1B64 CompareAiValues
 * WHAT IT DOES: Compares two values of a battle script.
 * HOW: The opcode chooses the comparison. The values have no sign.
 * Entry: the actor whose left value is taken, the one whose right value is taken. Exit: 1 when it is true, else 0.
 */
s32 CompareAiValues(s32 left, s32 right)
{
    u32 a;
    u32 b;
    s32 result;

    result = 0;
    a = aiMachine->values[LEFT][left];
    b = aiMachine->values[RIGHT][right];
    switch (aiMachine->opcode) {
    case 0x40:
        if (a == b) {
            result = 1;
        }
        break;
    case 0x41:
        if (a != b) {
            result = 1;
        }
        break;
    case 0x42:
        if (a >= b) {
            result = 1;
        }
        break;
    case 0x43:
        if (a <= b) {
            result = 1;
        }
        break;
    case 0x44:
        if (a > b) {
            result = 1;
        }
        break;
    case 0x45:
        if (a < b) {
            result = 1;
        }
    }
    return result;
}

/*
 * @routine battle 800B1C1C IsAiOperandTrue
 * WHAT IT DOES: Says whether an operand of the battle script is true for any actor.
 * HOW: Collects a bit for each actor that is in the mask and has a value other than 0.
 * Entry: which operand. Exit: 1 or 0.
 */
s32 IsAiOperandTrue(s32 place)
{
    s32 i;
    u16 found;

    found = 0;
    for (i = 0; i < UNITS; i++) {
        if (aiMachine->masks[place] & 1 << i && aiMachine->values[place][i]) {
            found |= 1 << i;
        }
    }
    return found != 0;
}

/*
 * @routine battle 800B1C94 SpreadAiOperand
 * WHAT IT DOES: Makes one value for all actors out of an operand with a value for each.
 * HOW: Takes the value of the first actor in the mask, 0 when the mask is empty.
 * Entry: which operand. Exit: 1 when the operand was of that kind, otherwise 0.
 */
s32 SpreadAiOperand(s32 place)
{
    s32 spread;
    s32 i;
    u32 value;

    spread = 0;
    if (aiMachine->kinds[place] == EACH_VALUE) {
        value = 0;
        for (i = 0; i < UNITS; i++) {
            if (aiMachine->masks[place] & 1 << i) {
                value = aiMachine->values[place][i];
                break;
            }
        }
        aiMachine->masks[place] = ALL_ACTORS;
        for (i = UNITS - 1; i >= 0; i--) {
            aiMachine->values[place][i] = value;
        }
        spread = 1;
    }
    return spread;
}

/*
 * @routine battle 800B1D48 RunAiBytecode
 * WHAT IT DOES: Runs the byte code of a battle script to its end.
 * HOW: A machine with a stack. The high half of each opcode chooses a group: variables, constants, sums,
 *      comparisons, logic, jumps, questions about masks, orders, and a note that skips a text and takes its values
 *      off the stack. A value can be one for all or one for each of the ten actors.
 * Entry: the actor that runs it, the script, the character whose scripts it may change or a number below 0.
 * Exit: nothing.
 */
void RunAiBytecode(s32 actor, u8 *script, s32 character)
{
    Note note;
    u8 unused[0x100];
    s32 done;

    done = 0;
    aiScript = script;
    aiMachine = (AiMachine *)currentAttack;
    aiMachine->actor = actor;
    aiMachine->at = 0;
    aiMachine->top = STACK_SIZE;
    while (!done) {
        aiMachine->opcode = aiScript[aiMachine->at++];
        aiMachine->size = aiMachine->opcode & 0xF;
        aiMachine->group = aiMachine->opcode >> 4;
        switch (aiMachine->group) {
        case 0: {
            s32 address;
            s32 i;

            address = ReadAiScriptWord();
            if (address >= ACTOR_VARIABLES) {
                for (i = 0; i < UNITS; i++) {
                    aiMachine->values[LEFT][i] = ReadAiVariable(i, aiMachine->opcode, address);
                }
                aiMachine->masks[LEFT] = ALL_ACTORS;
                PushAiOperand(aiMachine->size + TYPE_EACH);
            } else {
                aiMachine->values[LEFT][0] = ReadAiVariable(aiMachine->actor, aiMachine->opcode, address);
                PushAiOperand(aiMachine->opcode);
            }
            break;
        }
        case 1:
            aiMachine->values[LEFT][0] = ReadAiScriptWord();
            PushAiOperand(aiMachine->opcode);
            break;
        case 3: {
            s32 i;
            s32 type;

            aiMachine->sizes[RIGHT] = 0;
            aiMachine->kinds[RIGHT] = 0;
            aiMachine->masks[RIGHT] = ALL_ACTORS;
            if (aiMachine->size != 7) {
                PopAiOperand(RIGHT);
            }
            PopAiOperand(LEFT);
            for (i = 0; i < UNITS; i++) {
                if (aiMachine->masks[LEFT] & aiMachine->masks[RIGHT] & 1 << i) {
                    aiMachine->values[LEFT][i] = CalculateAiValue(i, i);
                }
            }
            type = aiMachine->sizes[LEFT] > aiMachine->sizes[RIGHT] ? aiMachine->sizes[LEFT]
                                                                     : aiMachine->sizes[RIGHT];
            if (aiMachine->kinds[LEFT] || aiMachine->kinds[RIGHT]) {
                type |= TYPE_EACH;
                aiMachine->masks[LEFT] &= aiMachine->masks[RIGHT];
            }
            PushAiOperand(type);
            break;
        }
        case 4: {
            s32 found;
            s32 i;

            found = 0;
            PopAiOperand(RIGHT);
            PopAiOperand(LEFT);
            for (i = 0; i < UNITS; i++) {
                if (aiMachine->masks[LEFT] & aiMachine->masks[RIGHT] & 1 << i && CompareAiValues(i, i)) {
                    found |= 1 << i;
                }
            }
            if (!aiMachine->kinds[LEFT] && !aiMachine->kinds[RIGHT]) {
                aiMachine->values[LEFT][0] = found != 0;
                PushAiOperand(0);
            } else {
                aiMachine->values[LEFT][0] = found;
                PushAiOperand(SIZE_WORD);
            }
            break;
        }
        case 5:
            switch (aiMachine->size) {
            case 0:
                PopAiOperand(RIGHT);
                PopAiOperand(LEFT);
                aiMachine->values[LEFT][0] = IsAiOperandTrue(RIGHT) & IsAiOperandTrue(LEFT);
                PushAiOperand(0);
                break;
            case 1:
                PopAiOperand(RIGHT);
                PopAiOperand(LEFT);
                aiMachine->values[LEFT][0] = IsAiOperandTrue(RIGHT) | IsAiOperandTrue(LEFT);
                PushAiOperand(0);
                break;
            case 2:
                PopAiOperand(LEFT);
                aiMachine->values[LEFT][0] = !IsAiOperandTrue(LEFT);
                PushAiOperand(0);
            }
            break;
        case 6: {
            s32 bytes;

            bytes = 0;
            aiMachine->values[LEFT][0] = 0;
            switch (aiMachine->size) {
            case 2:
                aiMachine->values[LEFT][0] |= aiScript[aiMachine->at + 2] << 16;
                bytes++;
            case 1:
                aiMachine->values[LEFT][0] |= aiScript[aiMachine->at + 1] << 8;
                bytes++;
            case 0:
                aiMachine->values[LEFT][0] |= aiScript[aiMachine->at];
                aiMachine->at++;
                aiMachine->at += bytes;
                PushAiOperand(aiConstantTypes[bytes]);
            }
            break;
        }
        case 7:
            switch (aiMachine->size) {
            case 0: {
                s32 to;

                to = ReadAiScriptWord();
                PopAiOperand(LEFT);
                SpreadAiOperand(LEFT);
                if (!aiMachine->values[LEFT][0]) {
                    aiMachine->at = to;
                }
                break;
            }
            case 1: {
                s32 to;

                to = ReadAiScriptWord();
                PopAiOperand(RIGHT);
                SpreadAiOperand(RIGHT);
                PeekAiOperand(LEFT);
                SpreadAiOperand(LEFT);
                if (aiMachine->values[LEFT][0] != aiMachine->values[RIGHT][0]) {
                    aiMachine->at = to;
                }
                break;
            }
            case 2:
                aiMachine->at = ReadAiScriptWord();
                break;
            case 3:
                done = 1;
                break;
            case 4:
                PopAiOperand(LEFT);
                break;
            case 5:
                PopAiOperand(LEFT);
                if (character >= 0) {
                    SetCharacterAiScript(character, aiMachine->values[LEFT][0]);
                }
            }
            break;
        case 8:
            switch (aiMachine->size) {
            case 0: {
                s32 type;

                PeekAiOperand(LEFT);
                if (aiMachine->kinds[LEFT] != ADDRESS) {
                    type = PopAiOperand(LEFT);
                    PopAiOperand(RIGHT);
                    aiMachine->masks[LEFT] &= aiMachine->values[RIGHT][0];
                    PushAiOperand(type);
                }
                break;
            }
            case 2:
                PopAiOperand(LEFT);
                aiMachine->values[LEFT][0] = PickRandomMaskBit(aiMachine->values[LEFT][0]);
                PushAiOperand(SIZE_WORD);
                break;
            case 1:
                aiMachine->values[LEFT][0] = AiRandomWord();
                PushAiOperand(SIZE_WORD);
                break;
            case 3: {
                s32 type;

                type = 1;
                PopAiOperand(LEFT);
                if (SpreadAiOperand(LEFT)) {
                    type = aiMachine->sizes[LEFT];
                } else {
                    aiMachine->values[LEFT][0] = CountMaskBits(aiMachine->values[LEFT][0] & ALL_ACTORS);
                }
                PushAiOperand(type);
                break;
            }
            case 4: {
                u32 most;
                u16 found;
                s32 i;

                most = 0;
                found = 0;
                PopAiOperand(LEFT);
                for (i = 0; i < UNITS; i++) {
                    if (aiMachine->masks[LEFT] & 1 << i) {
                        if (aiMachine->values[LEFT][i] == most) {
                            found |= 1 << i;
                        } else if (aiMachine->values[LEFT][i] > most) {
                            most = aiMachine->values[LEFT][i];
                            found = 1 << i;
                        }
                    }
                }
                aiMachine->values[LEFT][0] = found;
                PushAiOperand(SIZE_WORD);
                break;
            }
            case 5: {
                u32 least;
                u16 found;
                s32 i;

                least = 0xFFFFFF;
                found = 0;
                PopAiOperand(LEFT);
                for (i = 0; i < UNITS; i++) {
                    if (aiMachine->masks[LEFT] & 1 << i) {
                        if (aiMachine->values[LEFT][i] == least) {
                            found |= 1 << i;
                        } else if (aiMachine->values[LEFT][i] < least) {
                            least = aiMachine->values[LEFT][i];
                            found = 1 << i;
                        }
                    }
                }
                aiMachine->values[LEFT][0] = found;
                PushAiOperand(SIZE_WORD);
                break;
            }
            case 6:
                PopAiOperand(LEFT);
                aiMachine->values[LEFT][0] = GetAttackMpCost(aiMachine->values[LEFT][0]);
                PushAiOperand(SIZE_WORD);
                break;
            case 7:
                PopAiOperand(LEFT);
                aiMachine->values[LEFT][0] = 1 << aiMachine->values[LEFT][0];
                PushAiOperand(SIZE_WORD);
            }
            break;
        case 9:
            switch (aiMachine->size) {
            case 0: {
                s32 size;
                s32 address;
                u32 actors;
                s32 i;

                PopAiOperand(LEFT);
                SpreadAiOperand(LEFT);
                PopAiOperand(RIGHT);
                size = aiMachine->sizes[RIGHT];
                if (aiMachine->values[RIGHT][0] >= ACTOR_VARIABLES) {
                    address = aiMachine->values[RIGHT][0];
                    PopAiOperand(RIGHT);
                    actors = ReadAiVariable(aiMachine->actor, aiMachine->sizes[RIGHT], aiMachine->values[RIGHT][0]);
                    for (i = 0; i < UNITS; i++) {
                        if (1 << i & actors) {
                            WriteAiVariable(i, size, address, aiMachine->values[LEFT][0]);
                        }
                    }
                } else {
                    WriteAiVariable(aiMachine->actor, size, aiMachine->values[RIGHT][0], aiMachine->values[LEFT][0]);
                }
                break;
            }
            case 1:
                PopAiOperand(LEFT);
                break;
            case 2:
                PopAiOperand(RIGHT);
                PopAiOperand(LEFT);
                QueueAiAction(GetHighestBit(aiSelfMask), aiMachine->values[LEFT][0], aiMachine->values[RIGHT][0]);
                break;
            case 3: {
                u8 letter;

                QueueAiAction(aiMachine->actor, COMMAND_TEXT,
                              MakeBattleMessage(aiScript + aiMachine->at, aiMessageValues) + KEPT_TEXTS);
                while ((letter = aiScript[aiMachine->at++]) != TEXT_END) {
                    if (letter >= FIRST_VALUE_CODE && letter < AFTER_VALUE_CODES) {
                        aiMachine->at += 2;
                    }
                }
                break;
            }
            case 4: {
                s32 old;
                s32 new;

                PopAiOperand(RIGHT);
                PopAiOperand(LEFT);
                for (old = 0; old < UNITS; old++) {
                    if (aiMachine->values[RIGHT][0] & 1 << old) {
                        for (new = 0; new < UNITS; new++) {
                            if (aiMachine->values[LEFT][0] & 1 << new) {
                                ReplaceActor(new, old);
                            }
                        }
                        break;
                    }
                }
                break;
            }
            case 5:
                PopAiOperand(RIGHT);
                PopAiOperand(LEFT);
                MoveAiSavedByte(aiMachine->values[LEFT][0], aiMachine->values[RIGHT][0]);
                break;
            case 6:
                PopAiOperand(RIGHT);
                PopAiOperand(LEFT);
                MarkElementReactions(aiMachine->values[LEFT][0], aiMachine->values[RIGHT][0], 0);
            }
            break;
        case 10:
            switch (aiMachine->size) {
            case 0: {
                s32 count;
                s32 i;

                count = aiScript[aiMachine->at++];
                note.text = aiScript + aiMachine->at;
                while (aiScript[aiMachine->at++]) {
                }
                for (i = 0; i < count; i++) {
                    PopAiOperand(LEFT);
                    SpreadAiOperand(LEFT);
                    note.values[i] = aiMachine->values[LEFT][0];
                }
                break;
            }
            case 1:
                PopAiOperand(RIGHT);
                PopAiOperand(LEFT);
            }
        }
    }
}
