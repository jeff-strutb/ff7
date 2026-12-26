/* Opcodes that jump in the script, and those that send the player to another field, a game or a battle. */
#include "ff7.h"
#include "field_script.h"

/* What the main loop is asked for. */
#define COMMAND_FIELD 1
#define COMMAND_BATTLE 2
#define COMMAND_GAME 12
#define CARRIED_OUT 2

extern s16 preloadField;
extern s16 preloadState;
extern u8 closeWindowsPending;

void CloseAllFieldWindows(void);

/*
 * @routine field 800C3EA0 JumpBackOpcode
 * WHAT IT DOES: Opcode 12, back: goes back in the script.
 * HOW: The length is one byte, counted from the opcode.
 * Entry: nothing. Exit: the turn is over, so a loop takes a turn for each round.
 */
s32 JumpBackOpcode(void)
{
    TRACE_OPCODE("back", 1)
    PLACE -= ARGUMENT(1);
    return TURN_OVER;
}

/*
 * @routine field 800C3F1C JumpBackLongOpcode
 * WHAT IT DOES: Opcode 13, lback: goes back in the script by a longer way.
 * HOW: The length is two bytes, counted from the opcode.
 * Entry: nothing. Exit: the turn is over, so a loop takes a turn for each round.
 */
s32 JumpBackLongOpcode(void)
{
    s16 length;

    TRACE_OPCODE("lback", 2)
    length = ARGUMENT(1);
    length |= ARGUMENT(2) << 8;
    PLACE -= length;
    return TURN_OVER;
}

/*
 * @routine field 800C3FA0 JumpAheadOpcode
 * WHAT IT DOES: Opcode 10, skip: goes forward in the script.
 * HOW: The length is one byte, counted from where it stands itself.
 * Entry: nothing. Exit: goes on.
 */
s32 JumpAheadOpcode(void)
{
    TRACE_OPCODE("skip", 1)
    PLACE += ARGUMENT(1) + 1;
    return GO_ON;
}

/*
 * @routine field 800C401C JumpAheadLongOpcode
 * WHAT IT DOES: Opcode 11, lskip: goes forward in the script by a longer way.
 * HOW: The length is two bytes, counted from where it stands itself.
 * Entry: nothing. Exit: goes on.
 */
s32 JumpAheadLongOpcode(void)
{
    u16 length;

    TRACE_OPCODE("lskip", 2)
    length = ARGUMENT(1);
    length |= ARGUMENT(2) << 8;
    PLACE += length + 1;
    return GO_ON;
}

/*
 * @routine field 800C40A4 ChangeFieldOpcode
 * WHAT IT DOES: Opcode 60, mjump: sends the player to another field.
 * HOW: Asks the main loop for it with the place to stand, its triangle and direction, and waits until the
 *      loop has done it.
 * Entry: nothing. Exit: the turn is over until the command is carried out.
 */
s32 ChangeFieldOpcode(void)
{
    TRACE_OPCODE("mjump", 8)
    switch (fieldState->command) {
    case 0:
        fieldState->command = COMMAND_FIELD;
        fieldState->load_state = 0;
        fieldState->command_map = ARGUMENT(1);
        fieldState->command_map |= ARGUMENT(2) << 8;
        fieldState->entry_x = ARGUMENT(3);
        fieldState->entry_x |= ARGUMENT(4) << 8;
        fieldState->entry_y = ARGUMENT(5);
        fieldState->entry_y |= ARGUMENT(6) << 8;
        fieldState->entry_triangle = ARGUMENT(7);
        fieldState->entry_triangle |= ARGUMENT(8) << 8;
        fieldState->entry_direction = ARGUMENT(9);
        return TURN_OVER;
    case COMMAND_FIELD:
        if (fieldState->load_state == CARRIED_OUT) {
            PLACE += 10;
            fieldState->command = 0;
            return GO_ON;
        }
    default:
        TRACE_VALUE("evt cmd=", fieldState->command, 2)
        return TURN_OVER;
    }
}

/*
 * @routine field 800C42B0 PreloadFieldOpcode
 * WHAT IT DOES: Opcode D8, pmjmp: names a field whose file is to be read ahead.
 * HOW: Two bytes are the number of the field.
 * Entry: nothing. Exit: goes on.
 */
s32 PreloadFieldOpcode(void)
{
    TRACE_OPCODE("pmjmp", 8)
    preloadField = ARGUMENT(1);
    preloadField |= ARGUMENT(2) << 8;
    PLACE += 3;
    return GO_ON;
}

/*
 * @routine field 800C4350 WaitForPreloadOpcode
 * WHAT IT DOES: Opcode D9, pmjmp: waits until the field read ahead is in memory.
 * HOW: The state of that reading is 2 when it is.
 * Entry: nothing. Exit: the turn is over until then.
 */
s32 WaitForPreloadOpcode(void)
{
    TRACE_OPCODE("pmjmp", 8)
    if (preloadState == 2) {
        PLACE++;
        return GO_ON;
    }
    return TURN_OVER;
}

/*
 * @routine field 800C43C4 StartMinigameOpcode
 * WHAT IT DOES: Opcode 20, mgame: starts one of the games beside the story.
 * HOW: Asks the main loop for it, with the field to come back to, the place to stand there and an argument for
 *      the game, and waits until the loop has done it.
 * Entry: nothing. Exit: the turn is over until the command is carried out.
 */
s32 StartMinigameOpcode(void)
{
    TRACE_OPCODE("mgame", 8)
    switch (fieldState->command) {
    case 0:
        fieldState->command = COMMAND_GAME;
        fieldState->load_state = 0;
        fieldState->command_map = ARGUMENT(1);
        fieldState->command_map |= ARGUMENT(2) << 8;
        fieldState->entry_x = ARGUMENT(3);
        fieldState->entry_x |= ARGUMENT(4) << 8;
        fieldState->entry_y = ARGUMENT(5);
        fieldState->entry_y |= ARGUMENT(6) << 8;
        fieldState->entry_triangle = ARGUMENT(7);
        fieldState->entry_triangle |= ARGUMENT(8) << 8;
        fieldState->entry_direction = ARGUMENT(9);
        fieldState->game_argument = ARGUMENT(10);
        return TURN_OVER;
    case COMMAND_GAME:
        if (fieldState->load_state == CARRIED_OUT) {
            PLACE += 11;
            fieldState->command = 0;
            return GO_ON;
        }
    default:
        return TURN_OVER;
    }
}

/*
 * @routine field 800C45AC StartBattleOpcode
 * WHAT IT DOES: Opcode 70, batle: starts a battle.
 * HOW: Closes the windows, asks the main loop for the battle and waits until it is over.
 * Entry: nothing. Exit: the turn is over until the command is carried out.
 */
s32 StartBattleOpcode(void)
{
    TRACE_OPCODE("batle", 3)
    switch (fieldState->command) {
    case 0:
        CloseAllFieldWindows();
        fieldState->command = COMMAND_BATTLE;
        fieldState->command_map = ReadFieldArgumentWord(2, 2);
        fieldState->load_state = 0;
        closeWindowsPending = 1;
        return TURN_OVER;
    case COMMAND_BATTLE:
        if (fieldState->load_state == CARRIED_OUT) {
            PLACE += 4;
            fieldState->command = 0;
            fieldState->load_state = 0;
            return GO_ON;
        }
    default:
        return TURN_OVER;
    }
}
