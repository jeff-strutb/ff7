/* What the windows of the battle menu do when they open, on every step and when they close: the party's
 * window, the commands, the coins and the commands of a manipulated enemy. */
#include "command_windows.h"

#define MOST_GIL_THROWN 600000
#define COIN_TARGETS 23                 /* the targeting flags of the coins */

/* An option the save keeps among the party's flags for the field: the marks over the enemies. */
#define FIELD_FLAGS savedGame.unkC19[5]
#define MARKS_HIDDEN 0x40
#define HELP_SHOWN 0x4000

/* How far the window of Defend lies over that of the commands. */
#ifdef JAPAN
#define DEFEND_OVERLAP 0
#else
#define DEFEND_OVERLAP 8
#endif

#define COMMAND_THROW 8
#define COMMAND_CHANGE 18
#define COMMAND_DEFEND 19
#define COMMAND_MANIPULATED 32

#define TIFA 2
#define CAIT_SITH 6

/* The line of the command list under a cursor: four to a column. */
#define LINE_AT(cursor) ((cursor)->row + (cursor)->column * 4)

/*
 * @routine battle 800DE3CC StartManipulateWindow
 * WHAT IT DOES: Prepares the window with the commands of a manipulated enemy.
 * HOW: Clears its cursor: one column of three rows that goes round. Clears the kind of command and the double
 *      choice.
 * Entry: nothing. Exit: nothing.
 */
void StartManipulateWindow(void)
{
    doubleChoiceStep = 0;
    battleMenuCursors[0][CURSOR_MANIPULATE].column = 0;
    battleMenuCursors[0][CURSOR_MANIPULATE].row = 0;
    battleMenuCursors[0][CURSOR_MANIPULATE].firstColumn = 0;
    battleMenuCursors[0][CURSOR_MANIPULATE].firstRow = 0;
    battleMenuCursors[0][CURSOR_MANIPULATE].visibleColumns = 1;
    battleMenuCursors[0][CURSOR_MANIPULATE].totalColumns = 1;
    battleMenuCursors[0][CURSOR_MANIPULATE].visibleRows = 3;
    battleMenuCursors[0][CURSOR_MANIPULATE].totalRows = 3;
    battleMenuCursors[0][CURSOR_MANIPULATE].columnWrap = 0;
    battleMenuCursors[0][CURSOR_MANIPULATE].rowWrap = 1;
    battleMenuCursors[0][CURSOR_MANIPULATE].columnStep = 0;
    battleMenuCursors[0][CURSOR_MANIPULATE].rowStep = 0;
    battleMenuCursors[0][CURSOR_MANIPULATE].scrollState = 0;
    commandMenuKind = 0;
    ignoresCover = 1;
    commandSoundPlayed = 0;
}

/*
 * @routine battle 800DE46C RunManipulateWindow
 * WHAT IT DOES: Lets the player choose what a manipulated enemy does.
 * HOW: Moves the cursor in the list of the enemy. Circle takes an entry that is not refused, as command 32 with
 *      all living enemies as targets, and goes on to the choice of a target. An entry that is refused only gives
 *      the error sound.
 * Entry: nothing. Exit: nothing.
 */
void RunManipulateWindow(void)
{
    CommandLine *commands;
    s32 line;

    if (!commandSoundPlayed) {
        SoundPlayBothSides(SOUND_OPENS);
        commandSoundPlayed = 1;
    }
    commands = enemyCommandLists[manipulatedEnemy];
    if (battleInputWindow == WINDOW_MANIPULATE && !battleButtonUsed) {
        MenuCursorMove(&battleMenuCursors[0][CURSOR_MANIPULATE]);
        if (menu_pad_repeated & BUTTON_CIRCLE) {
            battleButtonUsed = 1;
            line = battleMenuCursors[0][CURSOR_MANIPULATE].row + battleMenuCursors[0][CURSOR_MANIPULATE].firstRow;
            if (!(commands[line].lock & LINE_REFUSED)) {
                SoundPlayBothSides(SOUND_CHOOSE);
                chosenCommand = COMMAND_MANIPULATED;
                chosenAction = commands[line].id;
                selectableTargets = battleSetup.livingEnemies;
                if (commands[line].menu == OPENS_TARGETS) {
                    targetReturnWindow = WINDOW_MANIPULATE;
                    battleInputWindow = 0;
                    chosenTargetFlags = commands[line].targetFlags;
                    StartTargetChoice();
                }
            } else {
                SoundPlayBothSides(SOUND_REFUSED);
            }
        }
    }
}

/*
 * @routine battle 800DE5D8 EndManipulateWindow
 * WHAT IT DOES: Nothing, when the window of a manipulated enemy closes.
 * HOW: Empty. It stands in the table of routines for closed windows.
 * Entry: nothing. Exit: nothing.
 */
void EndManipulateWindow(void)
{
}

/*
 * @routine battle 800DE5E0 StartPlainWindow
 * WHAT IT DOES: Nothing, when a window opens that needs no preparation.
 * HOW: Empty. It stands in the table of routines for windows that open.
 * Entry: nothing. Exit: nothing.
 */
void StartPlainWindow(void)
{
}

/*
 * @routine battle 800DE5E8 EndPlainWindow
 * WHAT IT DOES: Nothing, when a window without input closes.
 * HOW: Empty. It stands in the table of routines for closed windows.
 * Entry: nothing. Exit: nothing.
 */
void EndPlainWindow(void)
{
}

/*
 * @routine battle 800DE5F0 RunPlainWindow
 * WHAT IT DOES: Nothing, on each step of a window that takes no input.
 * HOW: Empty. It stands in the table of routines for open windows.
 * Entry: nothing. Exit: nothing.
 */
void RunPlainWindow(void)
{
}

/*
 * @routine battle 800DE5F8 StartTargetInfoWindow
 * WHAT IT DOES: Nothing, when the window opens that shows HP, MP or status while a target is chosen.
 * HOW: Empty. It stands in the table of routines for windows that open.
 * Entry: nothing. Exit: nothing.
 */
void StartTargetInfoWindow(void)
{
}

/*
 * @routine battle 800DE600 RunTargetInfoWindow
 * WHAT IT DOES: Nothing, on each step of the window that shows HP, MP or status while a target is chosen.
 * HOW: Empty. It stands in the table of routines for open windows.
 * Entry: nothing. Exit: nothing.
 */
void RunTargetInfoWindow(void)
{
}

/*
 * @routine battle 800DE608 EndTargetInfoWindow
 * WHAT IT DOES: Nothing, when the window closes that shows HP, MP or status while a target is chosen.
 * HOW: Empty. It stands in the table of routines for closed windows.
 * Entry: nothing. Exit: nothing.
 */
void EndTargetInfoWindow(void)
{
}

/*
 * @routine battle 800DE610 StartStatusWindow
 * WHAT IT DOES: Nothing, when the window with the party's HP, MP and gauges opens.
 * HOW: Empty. It stands in the table of routines for windows that open.
 * Entry: nothing. Exit: nothing.
 */
void StartStatusWindow(void)
{
}

/*
 * @routine battle 800DE618 RunStatusWindow
 * WHAT IT DOES: Runs the window that is always there: it opens the command window for the next unit in line and
 *      closes the windows of a unit that lost its turn.
 * HOW: Plays a sound when a limit break becomes ready. R2 switches the marks over the enemies, Select the help
 *      window. Moves the shown HP and MP on. Unless the arena's window is up, asks for the first unit in line: a
 *      number from 4 on is a manipulated enemy and opens its window, any other the command window. When the first
 *      unit is another one than the open window belongs to, all windows are closed; the reels of Tifa and Cait
 *      Sith also stop their sound.
 * Entry: nothing. Exit: nothing; commandMember is the member that has the command window.
 */
void RunStatusWindow(void)
{
    s16 changes;
    s16 i;
    s16 ready;

    if (battleSetup.readyMembers != limitReadyBefore) {
        changes = battleSetup.readyMembers ^ limitReadyBefore;
        changes &= battleSetup.readyMembers;
        if (changes) {
            SoundPlayBothSides(SOUND_OPENS);
        }
        for (i = 0; i < PARTY; i++) {
            if (changes & 1 << i) {
                AnnounceLimitReady(party_members[i]);
            }
        }
    }
    limitReadyBefore = battleSetup.readyMembers;
#ifdef JAPAN
    if (menu_pad_repeated & BUTTON_SELECT) {
        savedGame.optionFlags ^= HELP_SHOWN;
    }
    if (menu_pad_repeated & BUTTON_R2) {
        FIELD_FLAGS ^= MARKS_HIDDEN;
    }
#else
    if (menu_pad_repeated & BUTTON_R2) {
        FIELD_FLAGS ^= MARKS_HIDDEN;
    }
    if (menu_pad_repeated & BUTTON_SELECT) {
        savedGame.optionFlags ^= HELP_SHOWN;
    }
#endif
    StepShownHpAndMp();
    if (!arenaWindowState) {
        ready = GetFirstReadyActor();
        if ((ready & 0xFF) != NOBODY && (!commandWindowState && !manipulateWindowState)) {
            if ((ready & 0xFF) >= FIRST_ENEMY) {
                manipulatedEnemy = (ready & 0xFF) - FIRST_ENEMY;
                battleInputWindow = WINDOW_MANIPULATE;
                OpenBattleWindow(-1, -1, WINDOW_MANIPULATE);
            } else {
                commandMember = ready & 0xFF;
                battleInputWindow = WINDOW_COMMANDS;
                OpenBattleWindow(-1, -1, WINDOW_COMMANDS);
            }
        }
        if (commandWindowState && ((ready & 0xFF) == NOBODY || (ready & 0xFF) != commandMember)) {
            for (i = 1; i < WINDOWS; i++) {
                if (battleWindowStates[i]) {
                    CloseBattleWindow(i);
                    if (i == WINDOW_TIFA_REELS || i == WINDOW_CAIT_SLOTS) {
                        PlayBattleSoundVoice4(SOUND_REELS_END);
                    }
                }
            }
            battleInputWindow = -1;
        }
        if (manipulateWindowState && ((ready & 0xFF) == NOBODY || (ready & 0xFF) != manipulatedEnemy + FIRST_ENEMY)) {
            for (i = 1; i < WINDOWS; i++) {
                if (battleWindowStates[i]) {
                    CloseBattleWindow(i);
                }
            }
            battleInputWindow = -1;
        }
    }
}

/*
 * @routine battle 800DE910 EndStatusWindow
 * WHAT IT DOES: Nothing, when the party's window closes.
 * HOW: Empty. It stands in the table of routines for closed windows.
 * Entry: nothing. Exit: nothing.
 */
void EndStatusWindow(void)
{
}

/*
 * @routine battle 800DE918 StartCoinWindow
 * WHAT IT DOES: Prepares the window in which the player chooses how much gil to throw.
 * HOW: Starts with all the party's gil, but at most 600,000.
 * Entry: nothing. Exit: nothing; gilToThrow is the amount.
 */
void StartCoinWindow(void)
{
    gilToThrow = savedGame.partyGil;
    if (gilToThrow > MOST_GIL_THROWN) {
        gilToThrow = MOST_GIL_THROWN;
    }
}

/*
 * @routine battle 800DE94C RunCoinWindow
 * WHAT IT DOES: Lets the player set the amount of gil to throw.
 * HOW: Right and left change it by 1,000, up and down by 10,000. It stays between 0 and 600,000 and within the
 *      party's gil. Circle takes it, in tens of gil, and goes on to the choice of a target. Cross goes back to
 *      the commands.
 * Entry: nothing. Exit: nothing.
 */
void RunCoinWindow(void)
{
    if (battleInputWindow == WINDOW_COIN && !battleButtonUsed) {
        if (menu_pad_repeated & BUTTON_CIRCLE) {
            battleButtonUsed = 1;
            battleInputWindow = 0;
            targetReturnWindow = WINDOW_COIN;
            chosenTargetFlags = COIN_TARGETS;
            chosenAction = gilToThrow / 10;
            StartTargetChoice();
        } else if (menu_pad_repeated & BUTTON_CROSS) {
            battleButtonUsed = 1;
            battleInputWindow = WINDOW_COMMANDS;
            CloseBattleWindow(WINDOW_COIN);
            SoundPlayBothSides(SOUND_BACK);
        } else {
            if (menu_pad_repeated & BUTTON_RIGHT) {
                gilToThrow += 1000;
            } else if (menu_pad_repeated & BUTTON_LEFT) {
                gilToThrow -= 1000;
            } else if (menu_pad_repeated & BUTTON_UP) {
                gilToThrow += 10000;
            } else if (menu_pad_repeated & BUTTON_DOWN) {
                gilToThrow -= 10000;
            }
            if ((s32)gilToThrow < 0) {
                gilToThrow = 0;
            }
            if (gilToThrow > MOST_GIL_THROWN) {
                gilToThrow = MOST_GIL_THROWN;
            }
            if (gilToThrow > savedGame.partyGil) {
                gilToThrow = savedGame.partyGil;
            }
        }
    }
}

/*
 * @routine battle 800DEB10 EndCoinWindow
 * WHAT IT DOES: Nothing, when the coin window closes.
 * HOW: Empty. It stands in the table of routines for closed windows.
 * Entry: nothing. Exit: nothing.
 */
void EndCoinWindow(void)
{
}

/*
 * @routine battle 800DEB18 StartCommandWindow
 * WHAT IT DOES: Prepares the command window of a party member.
 * HOW: Makes the member's commands again and the window as wide as their columns need, four commands to a column.
 *      Puts the cursor back on the first command unless the option to remember it is set.
 * Entry: nothing. Exit: nothing.
 */
void StartCommandWindow(void)
{
    s16 columns;
    MenuCursor *cursor;

    commandSoundPlayed = 0;
    RefreshActorMenu(commandMember, LIST_COMMANDS);
    columns = memberBattleRecords[commandMember].commandColumns;
    cursor = &battleMenuCursors[commandMember][CURSOR_COMMANDS];
    battleWindows[WINDOW_COMMANDS].w = commandWindowWidths[columns - 1];
    battleWindows[WINDOW_COMMANDS].frames[0].right = commandWindowWidths[columns - 1];
    if (!cursorRemembered) {
        cursor->column = 0;
        cursor->row = 0;
        cursor->firstColumn = 0;
        cursor->firstRow = 0;
    }
    cursor->visibleColumns = columns;
    cursor->visibleRows = 4;
    cursor->totalColumns = columns;
    cursor->totalRows = 4;
    cursor->columnWrap = 0;
    cursor->rowWrap = 1;
    cursor->columnStep = 0;
    cursor->rowStep = 0;
    cursor->scrollState = 0;
}

/*
 * @routine battle 800DEC10 RunCommandWindow
 * WHAT IT DOES: Lets the player choose the command of a party member.
 * HOW: Moves the cursor and steps on over empty places, at most twenty times. Left at the first column opens
 *      Change, right at the last one Defend. Circle takes a command that is not refused; the kind of its line
 *      decides which window follows. Coin and Throw in one place take turns every 64 steps. A limit opens the
 *      reels for Tifa and for Cait Sith's second level, else the list.
 * Entry: nothing. Exit: nothing.
 */
void RunCommandWindow(void)
{
    s16 oldRow;
    s16 oldColumn;
    s32 tries;
    s16 rowMove;
    s16 columnMove;
    CommandLine *commands;
    MenuCursor *cursor;

    RefreshActorMenu(commandMember, LIST_COMMANDS);
    if (!commandSoundPlayed) {
        SoundPlayBothSides(SOUND_OPENS);
        commandSoundPlayed = 1;
    }
    cursor = &battleMenuCursors[commandMember][CURSOR_COMMANDS];
    commands = memberBattleRecords[commandMember].commands;
    if (battleInputWindow == WINDOW_COMMANDS && !battleButtonUsed) {
        oldColumn = cursor->column;
        oldRow = cursor->row;
        MenuCursorMove(cursor);
        columnMove = cursor->column - oldColumn;
        rowMove = cursor->row - oldRow;
        for (tries = 0; tries < 20; tries++) {
            if (commands[LINE_AT(cursor)].id != NOBODY) {
                break;
            }
            cursor->row += rowMove;
            cursor->column += columnMove;
            cursor->row &= 3;
            cursor->column %= memberBattleRecords[commandMember].commandColumns;
        }
        if (cursor->column == oldColumn && menu_pad_repeated & BUTTON_LEFT) {
            SoundPlayBothSides(SOUND_CHOOSE);
            chosenCommand = COMMAND_CHANGE;
            battleInputWindow = WINDOW_CHANGE;
            OpenBattleWindow(battleWindows[WINDOW_COMMANDS].x - 48, cursor->row * 12 + 3, WINDOW_CHANGE);
            battleButtonUsed = 1;
        } else if (cursor->column == oldColumn && menu_pad_repeated & BUTTON_RIGHT) {
            SoundPlayBothSides(SOUND_CHOOSE);
            chosenCommand = COMMAND_DEFEND;
            battleInputWindow = WINDOW_DEFEND;
            OpenBattleWindow(battleWindows[WINDOW_COMMANDS].x + battleWindows[WINDOW_COMMANDS].w - DEFEND_OVERLAP, cursor->row * 12 + 3,
                          WINDOW_DEFEND);
            battleButtonUsed = 1;
        } else if (menu_pad_repeated & BUTTON_CIRCLE) {
            ignoresCover = 1;
            battleButtonUsed = 1;
            if (!(commands[LINE_AT(cursor)].lock & LINE_REFUSED)) {
                SoundPlayBothSides(SOUND_CHOOSE);
                commandMenuKind = commands[LINE_AT(cursor)].menu;
                chosenCommand = commands[LINE_AT(cursor)].id;
                selectableTargets = battleSetup.livingEnemies;
                doubleChoiceStep = 0;
                switch (commandMenuKind) {
                case OPENS_TARGETS:
                    ignoresCover = 1;
                    targetReturnWindow = WINDOW_COMMANDS;
                    battleInputWindow = 0;
                    chosenTargetFlags = commands[LINE_AT(cursor)].targetFlags;
                    StartTargetChoice();
                    break;
                case OPENS_ANY_TARGETS:
                    ignoresCover = 0;
                    targetReturnWindow = WINDOW_COMMANDS;
                    battleInputWindow = 0;
                    chosenTargetFlags = commands[LINE_AT(cursor)].targetFlags;
                    StartTargetChoice();
                    break;
                case OPENS_MAGIC_TWICE:
                    doubleChoiceStep = 1;
                case OPENS_MAGIC:
                    battleInputWindow = WINDOW_MAGIC;
                    OpenBattleWindow(-1, -1, WINDOW_MAGIC);
                    break;
                case OPENS_ITEMS_TWICE:
                    doubleChoiceStep = 1;
                case OPENS_ITEMS:
                    battleInputWindow = WINDOW_ITEMS;
                    OpenBattleWindow(-1, -1, WINDOW_ITEMS);
                    break;
                case OPENS_SUMMONS_TWICE:
                    doubleChoiceStep = 1;
                case OPENS_SUMMONS:
                    battleInputWindow = WINDOW_SUMMONS;
                    battleButtonUsed = 1;
                    OpenBattleWindow(-1, -1, WINDOW_SUMMONS);
                    break;
                case OPENS_ENEMY_SKILLS:
                    battleInputWindow = WINDOW_ENEMY_SKILLS;
                    battleButtonUsed = 1;
                    OpenBattleWindow(-1, -1, WINDOW_ENEMY_SKILLS);
                    break;
                case OPENS_THROWING_OR_COINS:
                    if (battleMenuFrame & 0x40) {
                        battleInputWindow = WINDOW_COIN;
                        battleButtonUsed = 1;
                        OpenBattleWindow(-1, -1, WINDOW_COIN);
                    } else {
                        battleInputWindow = WINDOW_ITEMS;
                        battleButtonUsed = 1;
                        commandMenuKind = OPENS_THROWING;
                        chosenCommand = COMMAND_THROW;
                        OpenBattleWindow(-1, -1, WINDOW_ITEMS);
                    }
                    break;
                case OPENS_THROWING:
                    battleInputWindow = WINDOW_ITEMS;
                    OpenBattleWindow(-1, -1, WINDOW_ITEMS);
                    break;
                case OPENS_LIMITS:
                    limitMember = commandMember;
                    battleButtonUsed = 1;
                    if (party_members[commandMember] == TIFA) {
                        battleInputWindow = WINDOW_TIFA_REELS;
                        OpenBattleWindow(-1, -1, WINDOW_TIFA_REELS);
                        PlayBattleSoundVoice4(SOUND_REELS);
                    } else if (party_members[commandMember] == CAIT_SITH) {
                        if (character_records[CAIT_SITH].limitLevel == 2) {
                            battleInputWindow = WINDOW_CAIT_SLOTS;
                            OpenBattleWindow(-1, -1, WINDOW_CAIT_SLOTS);
                            PlayBattleSoundVoice4(SOUND_REELS);
                        } else {
                            battleInputWindow = WINDOW_LIMITS;
                            OpenBattleWindow(-1, -1, WINDOW_LIMITS);
                        }
                    } else {
                        battleInputWindow = WINDOW_LIMITS;
                        OpenBattleWindow(-1, -1, WINDOW_LIMITS);
                    }
                    break;
                }
            } else {
                SoundPlayBothSides(SOUND_REFUSED);
            }
        }
    }
}

/*
 * @routine battle 800DF244 EndCommandWindow
 * WHAT IT DOES: Nothing, when the command window closes.
 * HOW: Empty. It stands in the table of routines for closed windows.
 * Entry: nothing. Exit: nothing.
 */
void EndCommandWindow(void)
{
}
