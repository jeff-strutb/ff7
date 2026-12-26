#include "game.h"

#pragma pack(push, 1)
/* The script interpreter's working record at aiMachine, seen by operand. */
struct OperandState {
    /* 0x00 */ int _00[10];
    /* 0x28 */ u16 mask[2];
    /* 0x2C */ int value[2][10];
    /* 0x7C */ u8 stack[1];
};
#pragma pack(pop)

/* WHAT IT DOES: Writes a value into a variable of the battle scripts.
 * HOW: Addresses count bits. The size says whether one bit, a byte, a word or a double word is
 *      written.
 * Entry: the actor, the size, the address, and the value.
 * Exit: nothing; the variable is changed. */
/* @implements 0x005D7C60 ff7 WriteAiVariable */
void WriteAiVariable(int actor, int size, int address, int newValue)
{
    u8 bit;
    int *block;
    s16 *words;
    u8 *bytePlace;

    address = FindAiVariableBlock(actor, address, (int *)&block);
    switch (size) {
    case 0:
        bytePlace = (u8 *)block;
        *(int *)&bytePlace += address >> 3;
        bit = 1 << (address & 7);
        *bytePlace &= ~bit;
        if (newValue) {
            *bytePlace |= bit;
        }
        break;
    case 1:
        bytePlace = (u8 *)block;
        *(int *)&bytePlace += address / 8;
        *bytePlace = newValue;
        break;
    case 2:
        words = (s16 *)block;
        *(int *)&words += address / 16 * 2;
        *words = newValue;
        break;
    case 3:
        *(int *)&block += address / 32 * 4;
        *block = newValue;
    }
}

/* WHAT IT DOES: Finds the memory a variable of the battle scripts lies in.
 * HOW: Addresses below 0x2000 are the actor's own variables, those below 0x4000 belong to the
 *      whole battle, and the rest are the values of the actor itself.
 * Entry: the actor, the address in bits, and where to put the start of the memory.
 * Exit: the address in bits within that memory; the start is written. */
/* @implements 0x005D7D62 ff7 FindAiVariableBlock */
int FindAiVariableBlock(int actor, int address, int *blockStart)
{
    int bitOffset;

    bitOffset = address;
    if (bitOffset < 0x2000) {
        *blockStart = actor * 128 + (int)&actorScriptVars[0].variables;
    } else if (bitOffset < 0x4000) {
        *blockStart = (int)&lastCommandId;
        bitOffset -= 0x2000;
    } else {
        *blockStart = actor * 104 + (int)&battleActors[0].statuses;
        bitOffset -= 0x4000;
    }
    return bitOffset;
}

/* WHAT IT DOES: Reads a variable of the battle scripts.
 * HOW: Addresses count bits. The size says whether one bit, a byte, a word or a double word is
 *      read.
 * Entry: the actor, the size, and the address.
 * Exit: the value. */
/* @implements 0x005D7DCC ff7 ReadAiVariable */
int ReadAiVariable(int actor, int size, int address)
{
    int *block;
    int found;
    u16 *wordPlace;
    u8 *bytePlaceUsed;

    address = FindAiVariableBlock(actor, address, (int *)&block);
    switch (size) {
    case 0:
        bytePlaceUsed = (u8 *)block;
        found = bytePlaceUsed[(address >> 3)] & 1 << (address & 7) ? 1 : 0;
        break;
    case 1:
        bytePlaceUsed = (u8 *)block;
        found = bytePlaceUsed[(address >> 3)];
        break;
    case 2:
        wordPlace = (u16 *)block;
        found = wordPlace[(address >> 4)];
        break;
    case 3:
        found = block[(address >> 5)];
    }
    return found;
}

/* WHAT IT DOES: Spreads the value of a script operand of kind 2 over all ten actors.
 * HOW: Takes the value of the first actor in the mask of the operand, 0 if the mask is empty,
 *      writes it for all ten and sets the whole mask.
 * Entry: which operand, 0 or 1.
 * Exit: 1 when the operand was of that kind, otherwise 0. */
/* @implements 0x005D7E86 ff7 SpreadAiOperand */
int SpreadAiOperand(int operand)
{
    int firstValue;
    int slot;
    int wasList;

    wasList = 0;
    if (*(int *)((char *)aiMachine + operand * 4 + 24) == 2) {
        firstValue = 0;
        for (slot = 0; slot < 10; slot++) {
            if (1 << slot & *(u16 *)((char *)aiMachine + operand * 2 + 40)) {
                firstValue = ((OperandState *)aiMachine)->value[operand][slot];
                break;
            }
        }
        *(s16 *)((char *)aiMachine + operand * 2 + 40) = 0x3ff;
        for (slot = 0; slot < 10; slot++) {
            ((OperandState *)aiMachine)->value[operand][slot] = firstValue;
        }
        wasList = 1;
    }
    return wasList;
}

/* WHAT IT DOES: Runs the byte code of a battle script to its end.
 * HOW: A stack machine. The high half of each opcode selects a group: loads, constants,
 *      arithmetic, compares, logic, jumps, bit masks, actions, and a group that skips a text
 *      and takes its values off the stack. Operands go into one of two places, each with a
 *      value for every one of the ten actors and a mask. The machine works in the memory of the
 *      current attack, whose stack grows down from 512.
 * Entry: the actor that runs it, the script, and the character whose choice of script it may
 *        change, below 0 for none.
 * Exit: nothing; the state of the machine is changed. */
/* @implements 0x005D7F54 ff7 RunAiBytecode */
void RunAiBytecode(int actor, u8 *script, int character)
{
    int curArgumentIndex;
    int debugTextWord;
    int theDebugValues[17];
    int thisArgumentCount;
    int ownUnused[64];
    int sourceCur;
    int copyActorUsed;
    u8 textByte;
    int actorMaskUsed;
    int theWriteActor;
    int writeAddress;
    int oneWriteSize;
    u32 lowest;
    int lowActorUsed;
    u16 lowestActors;
    int maxActor;
    u32 largest;
    u16 theHighestActors;
    int countType;
    int pushType;
    int unequalTargetHeld;
    int falseTarget;
    int myConstantSize;
    int compareActor;
    int trueActors;
    int mathActor;
    int mathType;
    int loadActor;
    int address;
    int finished;

    finished = 0;
    aiScript = script;
    aiMachine = (AiMachineState *)currentAttack;
    aiMachine->actor = actor;
    aiMachine->position = 0;
    aiMachine->stackPosition = 512;
    while (!finished) {
        aiMachine->opcode = aiScript[aiMachine->position];
        aiMachine->position++;
        aiMachine->opcodeLow = aiMachine->opcode & 0xf;
        aiMachine->opcodeGroup = aiMachine->opcode >> 4;
        switch ((u32)aiMachine->opcodeGroup) {
        case 0:
            address = ReadAiScriptWord();
            if (address >= 0x4000) {
                for (loadActor = 0; loadActor < 10; loadActor++) {
                    *(int *)((char *)aiMachine + loadActor * 4 + 44) = ReadAiVariable(loadActor, aiMachine->opcode, address);
                }
                aiMachine->leftMask = 0x3ff;
                PushAiOperand(aiMachine->opcodeLow + 32);
            } else {
                aiMachine->leftValue = ReadAiVariable(aiMachine->actor, aiMachine->opcode, address);
                PushAiOperand(aiMachine->opcode);
            }
            break;
        case 1:
            aiMachine->leftValue = ReadAiScriptWord();
            PushAiOperand(aiMachine->opcode);
            break;
        case 3:
            aiMachine->rightSize = 0;
            aiMachine->rightKind = 0;
            aiMachine->rightMask = 0x3ff;
            if (aiMachine->opcodeLow != 7) {
                PopAiOperand(1);
            }
            PopAiOperand(0);
            for (mathActor = 0; mathActor < 10; mathActor++) {
                if (aiMachine->leftMask & aiMachine->rightMask & 1 << mathActor) {
                    *(int *)((char *)aiMachine + mathActor * 4 + 44) = CalculateAiValue(mathActor, mathActor);
                }
            }
            mathType = aiMachine->leftSize > aiMachine->rightSize ? aiMachine->leftSize : aiMachine->rightSize;
            if (aiMachine->leftKind || aiMachine->rightKind) {
                mathType |= 0x20;
                aiMachine->leftMask &= aiMachine->rightMask;
            }
            PushAiOperand(mathType);
            break;
        case 4:
            trueActors = 0;
            PopAiOperand(1);
            PopAiOperand(0);
            for (compareActor = 0; compareActor < 10; compareActor++) {
                if (aiMachine->leftMask & aiMachine->rightMask & 1 << compareActor && CompareAiValues(compareActor, compareActor)) {
                    trueActors |= 1 << compareActor;
                }
            }
            if (!aiMachine->leftKind && !aiMachine->rightKind) {
                aiMachine->leftValue = trueActors != 0;
                PushAiOperand(0);
            } else {
                aiMachine->leftValue = trueActors;
                PushAiOperand(2);
            }
            break;
        case 5:
            switch (aiMachine->opcodeLow) {
            case 0:
                PopAiOperand(1);
                PopAiOperand(0);
                aiMachine->leftValue = IsAiOperandTrue(1) & IsAiOperandTrue(0);
                PushAiOperand(0);
                break;
            case 1:
                PopAiOperand(1);
                PopAiOperand(0);
                aiMachine->leftValue = IsAiOperandTrue(1) | IsAiOperandTrue(0);
                PushAiOperand(0);
                break;
            case 2:
                PopAiOperand(0);
                aiMachine->leftValue = !IsAiOperandTrue(0);
                PushAiOperand(0);
            }
            break;
        case 6:
            myConstantSize = 0;
            aiMachine->leftValue = 0;
            switch (aiMachine->opcodeLow) {
            case 2:
                aiMachine->leftValue |= aiScript[aiMachine->position + 2] << 16;
                myConstantSize++;
            case 1:
                aiMachine->leftValue |= aiScript[aiMachine->position + 1] * 256;
                myConstantSize++;
            case 0:
                aiMachine->leftValue |= aiScript[aiMachine->position];
                aiMachine->position = aiMachine->position + myConstantSize + 1;
                PushAiOperand(aiConstantTypes[myConstantSize]);
            }
            break;
        case 7:
            switch ((u32)aiMachine->opcodeLow) {
            case 0:
                falseTarget = ReadAiScriptWord();
                PopAiOperand(0);
                SpreadAiOperand(0);
                if (!aiMachine->leftValue) {
                    aiMachine->position = falseTarget;
                }
                break;
            case 1:
                unequalTargetHeld = ReadAiScriptWord();
                PopAiOperand(1);
                SpreadAiOperand(1);
                PeekAiOperand(0);
                SpreadAiOperand(0);
                if (aiMachine->leftValue != aiMachine->rightValue) {
                    aiMachine->position = unequalTargetHeld;
                }
                break;
            case 2:
                aiMachine->position = ReadAiScriptWord();
                break;
            case 3:
                finished = 1;
                break;
            case 4:
                PopAiOperand(0);
                break;
            case 5:
                PopAiOperand(0);
                if (character >= 0) {
                    SetCharacterAiScript(character, aiMachine->leftValue);
                }
            }
            break;
        case 8:
            switch ((u32)aiMachine->opcodeLow) {
            case 0:
                PeekAiOperand(0);
                if (aiMachine->leftKind != 1) {
                    pushType = PopAiOperand(0);
                    PopAiOperand(1);
                    aiMachine->leftMask &= aiMachine->rightValue;
                    PushAiOperand(pushType);
                }
                break;
            case 2:
                PopAiOperand(0);
                aiMachine->leftValue = PickRandomMaskBit(aiMachine->leftValue);
                PushAiOperand(2);
                break;
            case 1:
                aiMachine->leftValue = AiRandomWord();
                PushAiOperand(2);
                break;
            case 3:
                countType = 1;
                PopAiOperand(0);
                if (SpreadAiOperand(0)) {
                    countType = aiMachine->leftSize;
                } else {
                    aiMachine->leftValue = CountMaskBits(aiMachine->leftValue & 0x3ff);
                }
                PushAiOperand(countType);
                break;
            case 4:
                largest = 0;
                theHighestActors = 0;
                PopAiOperand(0);
                for (maxActor = 0; maxActor < 10; maxActor++) {
                    if (aiMachine->leftMask & 1 << maxActor) {
                        if (*(int *)((char *)aiMachine + maxActor * 4 + 44) == largest) {
                            theHighestActors |= 1 << maxActor;
                        } else if (*(int *)((char *)aiMachine + maxActor * 4 + 44) > largest) {
                            largest = *(int *)((char *)aiMachine + maxActor * 4 + 44);
                            theHighestActors = 1 << maxActor;
                        }
                    }
                }
                aiMachine->leftValue = theHighestActors;
                PushAiOperand(2);
                break;
            case 5:
                lowest = 0xffffff;
                lowestActors = 0;
                PopAiOperand(0);
                for (lowActorUsed = 0; lowActorUsed < 10; lowActorUsed++) {
                    if (aiMachine->leftMask & 1 << lowActorUsed) {
                        if (*(int *)((char *)aiMachine + lowActorUsed * 4 + 44) == lowest) {
                            lowestActors |= 1 << lowActorUsed;
                        } else if (*(int *)((char *)aiMachine + lowActorUsed * 4 + 44) < lowest) {
                            lowest = *(int *)((char *)aiMachine + lowActorUsed * 4 + 44);
                            lowestActors = 1 << lowActorUsed;
                        }
                    }
                }
                aiMachine->leftValue = lowestActors;
                PushAiOperand(2);
                break;
            case 6:
                PopAiOperand(0);
                aiMachine->leftValue = GetAttackMpCost(aiMachine->leftValue);
                PushAiOperand(2);
                break;
            case 7:
                PopAiOperand(0);
                aiMachine->leftValue = 1 << aiMachine->leftValue;
                PushAiOperand(2);
            }
            break;
        case 9:
            switch ((u32)aiMachine->opcodeLow) {
            case 0:
                PopAiOperand(0);
                SpreadAiOperand(0);
                PopAiOperand(1);
                oneWriteSize = aiMachine->rightSize;
                if (aiMachine->rightValue >= 0x4000) {
                    writeAddress = aiMachine->rightValue;
                    PopAiOperand(1);
                    actorMaskUsed = ReadAiVariable(aiMachine->actor, aiMachine->rightSize, aiMachine->rightValue);
                    for (theWriteActor = 0; theWriteActor < 10; theWriteActor++) {
                        if (1 << theWriteActor & actorMaskUsed) {
                            WriteAiVariable(theWriteActor, oneWriteSize, writeAddress, aiMachine->leftValue);
                        }
                    }
                } else {
                    WriteAiVariable(aiMachine->actor, oneWriteSize, aiMachine->rightValue, aiMachine->leftValue);
                }
                break;
            case 1:
                PopAiOperand(0);
                break;
            case 2:
                PopAiOperand(1);
                PopAiOperand(0);
                QueueAiAction(GetHighestBit(aiSelfMask), aiMachine->leftValue, aiMachine->rightValue);
                break;
            case 3:
                QueueAiAction(aiMachine->actor, 33, MakeBattleMessage((GameText *)((int)aiScript + aiMachine->position), (u16 *)aiMessageValues) + 256);
                while ((textByte = aiScript[aiMachine->position++]) != 255) {
                    if (textByte >= 234 && textByte < 242) {
                        aiMachine->position += 2;
                    }
                }
                break;
            case 4:
                PopAiOperand(1);
                PopAiOperand(0);
                for (sourceCur = 0; sourceCur < 10; sourceCur++) {
                    if (aiMachine->rightValue & 1 << sourceCur) {
                        for (copyActorUsed = 0; copyActorUsed < 10; copyActorUsed++) {
                            if (aiMachine->leftValue & 1 << copyActorUsed) {
                                ReplaceActor(copyActorUsed, sourceCur);
                            }
                        }
                        break;
                    }
                }
                break;
            case 5:
                PopAiOperand(1);
                PopAiOperand(0);
                MoveAiSavedByte(aiMachine->leftValue, aiMachine->rightValue);
                break;
            case 6:
                PopAiOperand(1);
                PopAiOperand(0);
                MarkElementReactions(aiMachine->leftValue, aiMachine->rightValue, 0);
            }
            break;
        case 10:
            switch (aiMachine->opcodeLow) {
            case 0:
                thisArgumentCount = aiScript[aiMachine->position];
                aiMachine->position++;
                debugTextWord = (int)aiScript + aiMachine->position;
                while (aiScript[aiMachine->position++]) {
                }
                for (curArgumentIndex = 0; curArgumentIndex < thisArgumentCount; curArgumentIndex++) {
                    PopAiOperand(0);
                    SpreadAiOperand(0);
                    theDebugValues[curArgumentIndex] = aiMachine->leftValue;
                }
                break;
            case 1:
                PopAiOperand(1);
                PopAiOperand(0);
            }
        }
    }
}

/* WHAT IT DOES: Reads the next word of a battle script.
 * HOW: Takes two bytes, the low one first, and moves the place in the script on.
 * Entry: none.
 * Exit: the word. */
/* @implements 0x005D8DD3 ff7 ReadAiScriptWord */
u16 ReadAiScriptWord(void)
{
    s16 word;

    word = aiScript[aiMachine->position];
    aiMachine->position++;
    word |= aiScript[aiMachine->position] * 256;
    aiMachine->position++;
    return word;
}

/* WHAT IT DOES: Puts the first operand on the stack of the battle script.
 * HOW: The type byte goes on last. Kind 0 is one value, kind 1 an address, and kind 2 a value
 *      for each actor in the mask, the last actor first, with the mask on top.
 * Entry: the type: the kind in the high half and the size in the low half.
 * Exit: nothing; the stack is changed. */
/* @implements 0x005D8E3F ff7 PushAiOperand */
void PushAiOperand(int typeByte)
{
    int actorCount;
    int thisKind;
    int size;

    thisKind = typeByte >> 4;
    size = typeByte & 0xf;
    switch (thisKind) {
    case 0:
        PushAiValue(size, aiMachine->leftValue);
        break;
    case 1:
        PushAiValue(2, aiMachine->leftValue);
        break;
    case 2:
        for (actorCount = 10; actorCount > 0; actorCount--) {
            if (1 << actorCount - 1 & aiMachine->leftMask) {
                PushAiValue(size, *(int *)((char *)aiMachine + actorCount * 4 + 40));
            }
        }
        PushAiValue(2, aiMachine->leftMask);
    }
    aiMachine->stackPosition--;
    *(u8 *)((char *)aiMachine + aiMachine->stackPosition + 124) = typeByte;
}

/* WHAT IT DOES: Pushes a value of one, two or three bytes on the stack of the battle script.
 * HOW: The cases fall through. Each byte goes on the stack low byte first and the value is
 *      shifted down.
 * Entry: the type, which gives the size, and the value.
 * Exit: nothing; the stack pointer is moved. */
/* @implements 0x005D8F37 ff7 PushAiValue */
void PushAiValue(int size, int pushed)
{
    switch ((u32)size) {
    case 3:
        ((OperandState *)aiMachine)->stack[--aiMachine->stackPosition] = pushed & 0xff;
        pushed = (u32)pushed >> 8;
    case 2:
        ((OperandState *)aiMachine)->stack[--aiMachine->stackPosition] = pushed & 0xff;
        pushed = (u32)pushed >> 8;
    case 0:
    case 1:
        ((OperandState *)aiMachine)->stack[--aiMachine->stackPosition] = pushed & 0xff;
    }
}

/* WHAT IT DOES: Pops one operand of the battle script into operand place 0 or 1.
 * HOW: The type byte holds the kind and the size. Kind 0 is one value for all ten actors, kind
 *      1 is an address, kind 2 is a mask followed by a value for each actor in it.
 * Entry: which operand place.
 * Exit: the type byte. */
/* @implements 0x005D9009 ff7 PopAiOperand */
int PopAiOperand(int operand)
{
    int actor;
    int operandKind;
    int size;
    int myTypeByte;
    int single;

    myTypeByte = *(u8 *)((char *)aiMachine + aiMachine->stackPosition + 124);
    aiMachine->stackPosition++;
    operandKind = myTypeByte >> 4;
    size = myTypeByte & 0xf;
    *(int *)((char *)aiMachine + operand * 4 + 24) = operandKind;
    *(int *)((char *)aiMachine + operand * 4 + 32) = size;
    switch (operandKind) {
    case 0:
        *(s16 *)((char *)aiMachine + operand * 2 + 40) = 0x3ff;
        single = PopAiValue(size);
        for (actor = 0; actor < 10; actor++) {
            ((OperandState *)aiMachine)->value[operand][actor] = single;
        }
        break;
    case 1:
        *(int *)((char *)aiMachine + operand * 40 + 44) = PopAiValue(2);
        break;
    case 2:
        *(s16 *)((char *)aiMachine + operand * 2 + 40) = PopAiValue(2);
        for (actor = 0; actor < 10; actor++) {
            if (1 << actor & *(u16 *)((char *)aiMachine + operand * 2 + 40)) {
                ((OperandState *)aiMachine)->value[operand][actor] = PopAiValue(size);
            }
        }
    }
    return myTypeByte;
}

/* WHAT IT DOES: Takes a value of one, two or three bytes from the stack of the battle script.
 * HOW: The cases fall through. The high byte lies on top.
 * Entry: the type, which gives the size.
 * Exit: the value. */
/* @implements 0x005D9178 ff7 PopAiValue */
int PopAiValue(int size)
{
    int popped;

    popped = 0;
    switch (size) {
    case 3:
        popped |= *(u8 *)((char *)aiMachine + aiMachine->stackPosition + 124);
        aiMachine->stackPosition++;
    case 2:
        popped *= 256;
        popped |= *(u8 *)((char *)aiMachine + aiMachine->stackPosition + 124);
        aiMachine->stackPosition++;
    case 0:
    case 1:
        popped *= 256;
        popped |= *(u8 *)((char *)aiMachine + aiMachine->stackPosition + 124);
        aiMachine->stackPosition++;
    }
    return popped;
}

/* WHAT IT DOES: Reads the operand on top of the stack and leaves it there.
 * HOW: Pops it and puts the stack pointer back.
 * Entry: which operand place.
 * Exit: the type byte. */
/* @implements 0x005D925B ff7 PeekAiOperand */
int PeekAiOperand(int operand)
{
    int savedPosition;
    int thisTypeByte;

    savedPosition = aiMachine->stackPosition;
    thisTypeByte = PopAiOperand(operand);
    aiMachine->stackPosition = savedPosition;
    return thisTypeByte;
}

/* WHAT IT DOES: Does the arithmetic of a battle script for one actor.
 * HOW: Opcodes 48 to 55 add, subtract, multiply, divide, give the rest, and, or, and turn all
 *      bits over. Nothing guards against a division by zero.
 * Entry: the actor in the first operand and the one in the second.
 * Exit: the result. */
/* @implements 0x005D928D ff7 CalculateAiValue */
int CalculateAiValue(int leftActor, int rightActor)
{
    int right;
    u32 first;
    int result;

    result = 0;
    first = *(int *)((char *)aiMachine + leftActor * 4 + 44);
    right = *(int *)((char *)aiMachine + rightActor * 4 + 84);
    switch (aiMachine->opcode) {
    case 48:
        result = first + right;
        break;
    case 49:
        result = first - right;
        break;
    case 50:
        result = first * right;
        break;
    case 51:
        result = first / right;
        break;
    case 52:
        result = first % right;
        break;
    case 53:
        result = first & right;
        break;
    case 54:
        result = first | right;
        break;
    case 55:
        result = ~first;
    }
    return result;
}

/* WHAT IT DOES: Compares two values of a battle script for one actor.
 * HOW: Opcodes 64 to 69 ask for equal, not equal, not less, not more, more, and less. The
 *      values have no sign.
 * Entry: the actor in the first operand and the one in the second.
 * Exit: 1 when it is true, else 0. */
/* @implements 0x005D935F ff7 CompareAiValues */
int CompareAiValues(int leftActor, int rightActor)
{
    u32 right;
    u32 first;
    int result;

    result = 0;
    first = *(int *)((char *)aiMachine + leftActor * 4 + 44);
    right = *(int *)((char *)aiMachine + rightActor * 4 + 84);
    switch (aiMachine->opcode) {
    case 64:
        if (first == right) {
            result = 1;
        }
        break;
    case 65:
        if (first != right) {
            result = 1;
        }
        break;
    case 66:
        if (first >= right) {
            result = 1;
        }
        break;
    case 67:
        if (first <= right) {
            result = 1;
        }
        break;
    case 68:
        if (first > right) {
            result = 1;
        }
        break;
    case 69:
        if (first < right) {
            result = 1;
        }
    }
    return result;
}

/* WHAT IT DOES: Says whether an operand of the battle script is true for any actor.
 * HOW: Collects a bit for each actor that is in the mask and has a value other than 0.
 * Entry: which operand place, 0 or 1.
 * Exit: 1 or 0. */
/* @implements 0x005D9433 ff7 IsAiOperandTrue */
int IsAiOperandTrue(int operand)
{
    int actor;
    u16 trueActors;

    trueActors = 0;
    for (actor = 0; actor < 10; actor++) {
        if (*(u16 *)((char *)aiMachine + operand * 2 + 40) & 1 << actor && ((OperandState *)aiMachine)->value[operand][actor]) {
            trueActors |= 1 << actor;
        }
    }
    return trueActors ? 1 : 0;
}
