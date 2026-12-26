/* Opcodes that open the menu, hand the messages their variables and work out sines. */
#include "ff7.h"
#include "script_engine.h"

/* What the main loop is asked for, and what became of it. */
#define REQUEST_BATTLE 4
#define REQUEST_MENU 9
#define REQUEST_BEHIND_BATTLE 20
#define CARRIED_OUT 2

#define WINDOW_VARIABLES 8  /* numbers that the text of one window can show */

extern u8 closeWindowsPending;
extern u8 messageVarBank[][WINDOW_VARIABLES];
extern s16 messageVarPlace[][WINDOW_VARIABLES];

s32 rsin(s32 angle);
s32 rcos(s32 angle);

/*
 * @routine field 800D2C60 OpenMenuOpcode
 * WHAT IT DOES: Opcode 49, menu: opens a menu and waits until it is left.
 * HOW: Closes the windows and asks the main loop for the menu. The main menu itself is not waited for: its opcode is
 *      left behind at once. When a menu is left, the party of the field is brought in line with the menu's.
 * Entry: nothing. Exit: the turn is over until the request is carried out.
 */
s32 OpenMenuOpcode(void)
{
    TRACE_OPCODE("menu", 3)
    TRACE_VALUE("evt cmd=", STATE->request, 2)
    switch (STATE->request) {
    case 0:
        STATE->request = ARGUMENT(2);
        STATE->requestValue = ReadFieldArgumentByte(2, 3);
        STATE->requestState = 0;
        closeWindowsPending = 1;
        if (STATE->request == REQUEST_MENU && STATE->requestValue == 0) {
            PLACE += 4;
        }
        return TURN_OVER;
    default:
        if (STATE->request == ARGUMENT(2)) {
            TRACE_VALUE("evt result=", STATE->requestState, 1)
            if (STATE->requestState == CARRIED_OUT) {
                PLACE += 4;
                STATE->request = 0;
                STATE->requestState = 0;
                SyncFieldParty();
                return GO_ON;
            }
        } else if (ARGUMENT(2) == REQUEST_BEHIND_BATTLE && STATE->request == REQUEST_BATTLE) {
            STATE->request = ARGUMENT(2);
            STATE->requestState = 0;
        }
        return TURN_OVER;
    }
}

/*
 * @routine field 800D2E94 SwitchMenuOpcode
 * WHAT IT DOES: Opcode 4A, menu: keeps the player from opening the menu, or lets him.
 * HOW: Puts the argument in the state of the field; 0 lets him.
 * Entry: nothing. Exit: goes on.
 */
s32 SwitchMenuOpcode(void)
{
    TRACE_OPCODE("menu", 1)
    STATE->menuOff = ARGUMENT(1);
    PLACE += 2;
    return GO_ON;
}

/*
 * @routine field 800D2F3C GetPartyCharacterOpcode
 * WHAT IT DOES: Opcode 74, getpc: puts a member of the party into a variable.
 * HOW: The argument is the place in the menu's party. A place over 2 leaves the variable alone.
 * Entry: nothing. Exit: goes on.
 */
s32 GetPartyCharacterOpcode(void)
{
    s16 member;

    TRACE_OPCODE("getpc", 3)
    member = ARGUMENT(2);
    if (member < PARTY_SIZE) {
        member = savedGame.partyMembers[member];
        WriteFieldVariableByte(2, 3, member);
    }
    PLACE += 4;
    return GO_ON;
}

/*
 * @routine field 800D3004 SetMessageVariableOpcode
 * WHAT IT DOES: Opcode 41, mpara: names a variable of one byte for a number in a window's text.
 * HOW: Keeps the variable's bank and its place there. The arguments are the window and which of its eight numbers.
 * Entry: nothing. Exit: goes on.
 */
s32 SetMessageVariableOpcode(void)
{
    s16 window;
    s16 number;

    TRACE_OPCODE("mpara", 4)
    window = ARGUMENT(2);
    number = ReadFieldArgumentByte(1, 3);
    messageVarBank[window][number] = ARGUMENT(1) & 0xF;
    messageVarPlace[window][number] = ARGUMENT(4);
    PLACE += 5;
    return GO_ON;
}

/*
 * @routine field 800D3124 SetMessageVariableWideOpcode
 * WHAT IT DOES: Opcode 42, mpra2: names a variable for a number in a window's text, its place two bytes long.
 * HOW: As SetMessageVariableOpcode; the low byte of the place comes first.
 * Entry: nothing. Exit: goes on.
 */
s32 SetMessageVariableWideOpcode(void)
{
    s16 window;
    s16 number;

    TRACE_OPCODE("mpra2", 5)
    window = ARGUMENT(2);
    number = ReadFieldArgumentByte(1, 3);
    messageVarBank[window][number] = ARGUMENT(1) & 0xF;
    messageVarPlace[window][number] = ARGUMENT(4);
    messageVarPlace[window][number] |= ARGUMENT(5) << 8;
    PLACE += 6;
    return GO_ON;
}

/*
 * @routine field 800D3264 SineOpcode
 * WHAT IT DOES: Opcode D4, sin: works out a sine.
 * HOW: The variable gets (sine of the first argument * the second + the third) / 4096; a sine of 4096 is one.
 * Entry: nothing. Exit: goes on.
 */
s32 SineOpcode(void)
{
    s32 value;

    TRACE_OPCODE("sin", 8)
    value = rsin(ReadFieldArgumentWord(1, 3));
    value *= ReadFieldArgumentWord(2, 5);
    value += ReadFieldArgumentWord(3, 7);
    WriteFieldVariableWord(4, 9, value >> 12);
    PLACE += 10;
    return GO_ON;
}

/*
 * @routine field 800D3330 CosineOpcode
 * WHAT IT DOES: Opcode D5, cos: works out a cosine.
 * HOW: As SineOpcode.
 * Entry: nothing. Exit: goes on.
 */
s32 CosineOpcode(void)
{
    s32 value;

    TRACE_OPCODE("cos", 8)
    value = rcos(ReadFieldArgumentWord(1, 3));
    value *= ReadFieldArgumentWord(2, 5);
    value += ReadFieldArgumentWord(3, 7);
    WriteFieldVariableWord(4, 9, value >> 12);
    PLACE += 10;
    return GO_ON;
}
