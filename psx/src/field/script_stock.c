/* Opcodes for items and materia, the one that holds the rarer actions, and those for the far layers of the background. */
#include "ff7.h"
#include "script_engine.h"

#define ITEM_NUMBERS 0x200
#define ALL_99 0xC600       /* 99 pieces of the item whose number is in the low nine bits */
#define MATERIA_KINDS 80
#define NO_ITEM 0xFFFF
#define MATERIA_KEPT -1     /* the materia found a place */
#define TEXT_END 255

/* The actions of the opcode spcal. */
enum {
    ACTION_POINTER = 245,
    ACTION_NAME_GET,
    ACTION_SPEED_GET,
    ACTION_SPEED_SET,
    ACTION_ALL_MATERIA,
    ACTION_ALL_ITEMS,
    ACTION_BATTLE_LOCK,
    ACTION_MOVIE_LOCK,
    ACTION_NAME_SET,
    ACTION_CLEAR_VARIABLES,
    ACTION_NO_ITEMS
};

extern u8 moviesLocked;
extern u8 battles_are_off;
extern u8 pointerHidden;

void TakeItem(u16 item);
u16 FindItem(u16 item);
void AddItem(u16 item);
s32 AddMateria(s32 materia);
void TakeMateria(s32 materia, s32 count);
s32 CountMateria(s32 materia, s32 all);
u8 *GetCharacterName(s32 character);
void ResetSavedVars(void);
void SetCharacterNameFromText(s32 character, s32 text);

/*
 * @routine field 800D1F20 AddItemOpcode
 * WHAT IT DOES: Opcode 58, stitm: puts a number of one item into the stock.
 * HOW: The number goes above the item's nine bits.
 * Entry: nothing. Exit: goes on.
 */
s32 AddItemOpcode(void)
{
    u16 item;

    TRACE_OPCODE("stitm", 4)
    item = ReadFieldArgumentByte(2, 4) << 9;
    item |= ReadFieldArgumentWord(1, 2);
    TRACE_VALUE("S item=", item, 4)
    AddItem(item);
    PLACE += 5;
    return GO_ON;
}

/*
 * @routine field 800D1FDC TakeItemOpcode
 * WHAT IT DOES: Opcode 59, dlitm: takes a number of one item out of the stock.
 * HOW: The number goes above the item's nine bits.
 * Entry: nothing. Exit: goes on.
 */
s32 TakeItemOpcode(void)
{
    u16 item;

    TRACE_OPCODE("dlitm", 4)
    item = ReadFieldArgumentByte(2, 4) << 9;
    item |= ReadFieldArgumentWord(1, 2);
    TRACE_VALUE("G item=", item, 4)
    TakeItem(item);
    PLACE += 5;
    return GO_ON;
}

/*
 * @routine field 800D2098 CountItemOpcode
 * WHAT IT DOES: Opcode 5A, ckitm: puts into a variable how many of an item there are.
 * HOW: The count is the upper part of the stock's entry.
 * Entry: nothing. Exit: goes on.
 */
s32 CountItemOpcode(void)
{
    u16 item;

    TRACE_OPCODE("ckitm", 4)
    item = ReadFieldArgumentWord(1, 2);
    item = FindItem(item);
    TRACE_VALUE("C item=", item, 4)
    if (item == NO_ITEM) {
        item = 0;
    }
    WriteFieldVariableByte(2, 4, item >> 9);
    PLACE += 5;
    return GO_ON;
}

/*
 * @routine field 800D2164 SpecialOpcode
 * WHAT IT DOES: Opcode 0F, spcal: does one of eleven rarer actions.
 * HOW: The first byte says which: hide the pointing hand, write a character's name into the variables, read or set the
 *      speed of the messages, give all materia or all items, lock battles or movies, name a character, clear the
 *      variables, or take all items away. The place for a name is the start of a bank of variables. Any other number is
 *      skipped. In the Japanese release the four that give or take everything or clear the variables do nothing.
 * Entry: nothing. Exit: goes on.
 */
s32 SpecialOpcode(void)
{
    u16 bank;
    u16 length;
    s32 i;
    u16 item;
    u8 *name;

    TRACE_OPCODE("spcal", 8)
    switch (ARGUMENT(1)) {
    case ACTION_NO_ITEMS:
        TRACE_OPCODE("clitm", 8)
#ifndef JAPAN
        for (i = 0; i < ITEM_NUMBERS; i++) {
            item = i;
            item |= ALL_99;
            TakeItem(item);
        }
#endif
        PLACE += 2;
        return GO_ON;
    case ACTION_CLEAR_VARIABLES:
        TRACE_OPCODE("rsglb", 8)
#ifndef JAPAN
        ResetSavedVars();
#endif
        PLACE += 2;
        return GO_ON;
    case ACTION_NAME_SET:
        TRACE_OPCODE("spcnm", 8)
        SetCharacterNameFromText(ARGUMENT(2), ARGUMENT(3));
        PLACE += 4;
        return GO_ON;
    case ACTION_MOVIE_LOCK:
        TRACE_OPCODE("mvlck", 2)
        moviesLocked = ARGUMENT(2);
        PLACE += 3;
        return GO_ON;
    case ACTION_BATTLE_LOCK:
        TRACE_OPCODE("btlck", 2)
        battles_are_off = ARGUMENT(2);
        PLACE += 3;
        return GO_ON;
    case ACTION_ALL_ITEMS:
        TRACE_OPCODE("flitm", 8)
#ifndef JAPAN
        for (i = 0; i < ITEM_NUMBERS; i++) {
            item = i;
            item |= ALL_99;
            AddItem(item);
        }
#endif
        PLACE += 2;
        return GO_ON;
    case ACTION_ALL_MATERIA:
        TRACE_OPCODE("flmat", 8)
#ifndef JAPAN
        for (i = 0; i < MATERIA_KINDS; i++) {
            AddMateria(i);
        }
#endif
        PLACE += 2;
        return GO_ON;
    case ACTION_SPEED_SET:
        TRACE_OPCODE("smspd", 3)
        savedGame.fieldMessageSpeed = ~ReadFieldArgumentByte(4, 3);
        PLACE += 4;
        return GO_ON;
    case ACTION_SPEED_GET:
        TRACE_OPCODE("gmspd", 3)
        WriteFieldVariableByte(4, 3, ~savedGame.fieldMessageSpeed);
        PLACE += 4;
        return GO_ON;
    case ACTION_NAME_GET:
        TRACE_OPCODE("pname", 8)
        name = GetCharacterName(ReadFieldArgumentByte(3, 3));
        length = ARGUMENT(5);
        bank = 0;
        switch (ARGUMENT(2) & 0xF) {
        case 15:
            bank += 0x100;
        case 13:
            bank += 0x100;
        case 11:
            bank += 0x100;
        case 3:
            bank += 0x100;
        }
        for (i = 0; i < length; i++) {
            savedGame.savedVars[bank + i] = *name;
            name++;
        }
        savedGame.savedVars[bank + i] = TEXT_END;
        PLACE += 6;
        return GO_ON;
    case ACTION_POINTER:
        TRACE_OPCODE("arrow", 8)
        pointerHidden = ARGUMENT(2);
        PLACE += 3;
        return GO_ON;
    default:
        TRACE_OPCODE("?????", 8)
        PLACE += 2;
        return GO_ON;
    }
}

/*
 * @routine field 800D2794 SetLayerSpeedOpcode
 * WHAT IT DOES: Opcode 2D, bgscr: lets a far layer of the background move by itself.
 * HOW: The first argument is the layer, 2 for the third and 3 for the fourth; then come the two speeds.
 * Entry: nothing. Exit: goes on.
 */
s32 SetLayerSpeedOpcode(void)
{
    TRACE_OPCODE("bgscr", 8)
    switch (ARGUMENT(2)) {
    case 2:
        STATE->layer3ScrollSpeedX = ReadFieldArgumentWord(1, 3);
        STATE->layer3ScrollSpeedY = ReadFieldArgumentWord(2, 5);
        break;
    case 3:
        STATE->layer4ScrollSpeedX = ReadFieldArgumentWord(1, 3);
        STATE->layer4ScrollSpeedY = ReadFieldArgumentWord(2, 5);
        break;
    }
    PLACE += 7;
    return GO_ON;
}

/*
 * @routine field 800D28A8 SetLayerDepthOpcode
 * WHAT IT DOES: Opcode 2C, bgdph: sets the depth of a far layer of the background.
 * HOW: The first argument is the layer, 2 for the third and 3 for the fourth.
 * Entry: nothing. Exit: goes on.
 */
s32 SetLayerDepthOpcode(void)
{
    TRACE_OPCODE("bgdph", 8)
    switch (ARGUMENT(2)) {
    case 2:
        STATE->layer3Depth = ReadFieldArgumentWord(1, 3);
        break;
    case 3:
        STATE->layer4Depth = ReadFieldArgumentWord(1, 3);
        break;
    }
    PLACE += 5;
    return GO_ON;
}

/*
 * @routine field 800D298C AddMateriaOpcode
 * WHAT IT DOES: Opcode 5B, smtra: puts a piece of materia into the stock.
 * HOW: The four arguments make one word: the kind and its AP. The variables note 1
 *      when there was no place for it.
 * Entry: nothing. Exit: goes on.
 */
s32 AddMateriaOpcode(void)
{
    s32 materia;
    s32 left;

    TRACE_OPCODE("smtra", 6)
    materia = ReadFieldArgumentByte(1, 3);
    materia |= ReadFieldArgumentByte(2, 4) << 8;
    materia |= ReadFieldArgumentByte(3, 5) << 16;
    materia |= ReadFieldArgumentByte(4, 6) << 24;
    left = AddMateria(materia);
    if (left == MATERIA_KEPT) {
        savedGame.materiaLeftOver = 0;
    } else {
        savedGame.materiaLeftOver = 1;
    }
    PLACE += 7;
    return GO_ON;
}

/*
 * @routine field 800D2A70 TakeMateriaOpcode
 * WHAT IT DOES: Opcode 5C, dmtra: is meant to take a piece of materia out of the stock.
 * HOW: Hands the word and a number to TakeMateria, which is empty, so nothing happens.
 * Entry: nothing. Exit: goes on.
 */
s32 TakeMateriaOpcode(void)
{
    s32 materia;

    TRACE_OPCODE("dmtra", 7)
    materia = ReadFieldArgumentByte(1, 3);
    materia |= ReadFieldArgumentByte(2, 4) << 8;
    materia |= ReadFieldArgumentByte(3, 5) << 16;
    materia |= ReadFieldArgumentByte(4, 6) << 24;
    TakeMateria(materia, ARGUMENT(7));
    PLACE += 8;
    return GO_ON;
}

/*
 * @routine field 800D2B60 CountMateriaOpcode
 * WHAT IT DOES: Opcode 5D, cmtra: is meant to count a kind of materia in the stock.
 * HOW: Hands the word and a byte to CountMateria, which is empty, and puts what is left in the result's register into
 *      a variable.
 * Entry: nothing. Exit: goes on.
 */
s32 CountMateriaOpcode(void)
{
    s32 materia;
    s32 count;

    TRACE_OPCODE("cmtra", 8)
    materia = ReadFieldArgumentByte(1, 4);
    materia |= ReadFieldArgumentByte(2, 5) << 8;
    materia |= ReadFieldArgumentByte(3, 6) << 16;
    materia |= ReadFieldArgumentByte(4, 7) << 24;
    count = CountMateria(materia, ARGUMENT(8));
    WriteFieldVariableByte(6, 9, count);
    PLACE += 10;
    return GO_ON;
}
