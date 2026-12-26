/* The battle menu's windows with a list: items, magic, summons, enemy skills and limit breaks; and the two
 * small windows beside the commands, Change and Defend. */
#include "command_windows.h"

#define NO_INFO -1
#define NOT_FOR_USE 2                   /* bits of an item's restrictions */
#define NOT_FOR_THROWING 8

/*
 * @routine battle 800DF24C StartItemWindow
 * WHAT IT DOES: Prepares the item list of the battle.
 * HOW: Sets the cursor for one column with three rows in sight, in the Japanese release for two. Keeps the place
 *      unless the cursor is not remembered.
 * Entry: nothing. Exit: nothing.
 */
void StartItemWindow(void)
{
    MenuCursor *cursor;

    cursor = &battleMenuCursors[commandMember][CURSOR_ITEMS];
    if (!cursorRemembered) {
        cursor->column = 0;
        cursor->row = 0;
        cursor->firstColumn = 0;
        cursor->firstRow = 0;
    }
    cursor->visibleColumns = ITEM_COLUMNS;
    cursor->visibleRows = 3;
    cursor->totalColumns = ITEM_COLUMNS;
    cursor->totalRows = ITEM_ROWS;
    cursor->columnWrap = 2;
    cursor->rowWrap = 0;
    cursor->columnStep = 0;
    cursor->rowStep = 0;
    cursor->scrollState = 0;
}

/*
 * @routine battle 800DF2CC RunItemWindow
 * WHAT IT DOES: Lets the player choose an item to use or to throw.
 * HOW: Waits one step after the items have changed. Circle takes the entry unless it is empty or refused: one bit
 *      refuses use, another throwing. Then goes on to the choice of a target, and opens the window with HP, MP or
 *      status when the item calls for one. Cross goes back to the commands.
 * Entry: nothing. Exit: nothing.
 */
void RunItemWindow(void)
{
    s16 entry;
    BattleItem *items;
    s32 refused;
    MenuCursor *cursor;

    items = battleItems;
    cursor = &battleMenuCursors[commandMember][CURSOR_ITEMS];
    if (battleInputWindow == WINDOW_ITEMS) {
        if (battleItemsChanged) {
            battleItemsChanged = 0;
            battleButtonUsed = 1;
        }
        if (!battleButtonUsed) {
            MenuCursorMove(cursor);
            if (!cursor->scrollState) {
                if (menu_pad_repeated & BUTTON_CIRCLE) {
                    battleButtonUsed = 1;
                    entry = cursor->column + cursor->row * ITEM_COLUMNS + cursor->firstRow * ITEM_COLUMNS;
                    if (commandMenuKind == OPENS_ITEMS || commandMenuKind == OPENS_ITEMS_TWICE) {
                        refused = items[entry].restrictions & NOT_FOR_USE;
                    } else {
                        refused = items[entry].restrictions & NOT_FOR_THROWING;
                    }
                    if (!refused && items[entry].item != NOTHING) {
                        SoundPlayBothSides(SOUND_CHOOSE);
                        chosenAction = items[entry].item;
                        chosenTargetFlags = items[entry].targetFlags;
                        chosenEntry = entry;
                        StartTargetChoice();
                        battleInputWindow = 0;
                        targetReturnWindow = WINDOW_ITEMS;
                        targetInfoKind = GetActionTargetInfoKind(TEXTS_ITEMS, items[entry].item);
                        if (targetInfoKind != NO_INFO) {
                            OpenBattleWindow(-1, -1, WINDOW_TARGET_INFO);
                        }
                    } else {
                        SoundPlayBothSides(SOUND_REFUSED);
                    }
                } else if (menu_pad_repeated & BUTTON_CROSS) {
                    SoundPlayBothSides(SOUND_BACK);
                    battleButtonUsed = 1;
                    battleInputWindow = WINDOW_COMMANDS;
                    CloseBattleWindow(WINDOW_ITEMS);
                }
            }
        }
    }
}

/*
 * @routine battle 800DF528 EndItemWindow
 * WHAT IT DOES: Nothing, when the item window closes.
 * HOW: Empty. It stands in the table of routines for closed windows.
 * Entry: nothing. Exit: nothing.
 */
void EndItemWindow(void)
{
}

/*
 * @routine battle 800DF530 StartMagicWindow
 * WHAT IT DOES: Prepares the magic list of a party member.
 * HOW: Sets the cursor for three columns and eighteen rows, three of them in sight. Keeps the place unless the
 *      cursor is not remembered. Looks again which spells can be used.
 * Entry: nothing. Exit: nothing.
 */
void StartMagicWindow(void)
{
    MenuCursor *cursor;

    cursor = &battleMenuCursors[commandMember][CURSOR_MAGIC];
    if (!cursorRemembered) {
        cursor->column = 0;
        cursor->row = 0;
        cursor->firstColumn = 0;
        cursor->firstRow = 0;
    }
    cursor->visibleColumns = 3;
    cursor->visibleRows = 3;
    cursor->totalColumns = 3;
    cursor->totalRows = 18;
    cursor->columnWrap = 2;
    cursor->rowWrap = 0;
    cursor->columnStep = 0;
    cursor->rowStep = 0;
    cursor->scrollState = 0;
    RefreshActorMenu(commandMember, LIST_MAGIC);
}

/*
 * @routine battle 800DF5C8 RunMagicWindow
 * WHAT IT DOES: Lets the player choose a spell.
 * HOW: Looks at the list again and moves the cursor. Circle takes a spell that is there and not refused, goes on
 *      to the choice of a target and opens the window with HP, MP or status when the spell calls for one. Cross
 *      goes back to the commands.
 * Entry: nothing. Exit: nothing.
 */
void RunMagicWindow(void)
{
    s32 entry;
    SpellLine *spells;
    MenuCursor *cursor;

    RefreshActorMenu(commandMember, LIST_MAGIC);
    spells = memberBattleRecords[commandMember].spells;
    cursor = &battleMenuCursors[commandMember][CURSOR_MAGIC];
    if (battleInputWindow == WINDOW_MAGIC && !battleButtonUsed) {
        MenuCursorMove(cursor);
        if (!cursor->scrollState) {
            if (menu_pad_repeated & BUTTON_CIRCLE) {
                battleButtonUsed = 1;
                entry = cursor->column + cursor->row * 3 + cursor->firstRow * 3;
                if (!(spells[entry].lock & LINE_REFUSED) && spells[entry].id != NOBODY) {
                    SoundPlayBothSides(SOUND_CHOOSE);
                    chosenAction = spells[entry].id;
                    chosenTargetFlags = spells[entry].targetFlags;
                    chosenEntry = entry;
                    StartTargetChoice();
                    battleInputWindow = 0;
                    targetReturnWindow = WINDOW_MAGIC;
                    targetInfoKind = GetActionTargetInfoKind(TEXTS_ATTACKS, spells[entry].id);
                    if (targetInfoKind != NO_INFO) {
                        OpenBattleWindow(-1, -1, WINDOW_TARGET_INFO);
                    }
                } else {
                    SoundPlayBothSides(SOUND_REFUSED);
                }
            } else if (menu_pad_repeated & BUTTON_CROSS) {
                SoundPlayBothSides(SOUND_BACK);
                battleButtonUsed = 1;
                battleInputWindow = WINDOW_COMMANDS;
                CloseBattleWindow(WINDOW_MAGIC);
            }
        }
    }
}

/*
 * @routine battle 800DF7BC EndMagicWindow
 * WHAT IT DOES: Nothing, when the magic window closes.
 * HOW: Empty. It stands in the table of routines for closed windows.
 * Entry: nothing. Exit: nothing.
 */
void EndMagicWindow(void)
{
}

/*
 * @routine battle 800DF7C4 StartChangeWindow
 * WHAT IT DOES: Nothing, when the Change window opens.
 * HOW: Empty. It stands in the table of routines for windows that open.
 * Entry: nothing. Exit: nothing.
 */
void StartChangeWindow(void)
{
}

/*
 * @routine battle 800DF7CC RunChangeWindow
 * WHAT IT DOES: Runs the window of the Change command, which moves a member to the other row.
 * HOW: Circle gives the command; in the battle formations 3 to 8 it is refused with the error sound. Cross, or
 *      right, goes back to the commands.
 * Entry: nothing. Exit: nothing.
 */
void RunChangeWindow(void)
{
    s32 allowed;

    switch (battleSetup.battleFormation) {
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        allowed = 0;
        break;
    default:
        allowed = 1;
        break;
    }
    if (battleInputWindow == WINDOW_CHANGE && !battleButtonUsed) {
        if (menu_pad_repeated & BUTTON_CIRCLE) {
            if (allowed) {
                SoundPlayBothSides(SOUND_CHOOSE);
                battleButtonUsed = 1;
                battleInputWindow = -1;
                QueuePlayerCommand(commandMember, chosenCommand, chosenAction, selectableTargets);
                CloseBattleWindow(WINDOW_COMMANDS);
                CloseBattleWindow(WINDOW_CHANGE);
            } else {
                SoundPlayBothSides(SOUND_REFUSED);
            }
        } else if (menu_pad_repeated & BUTTON_CROSS || menu_pad_repeated & BUTTON_RIGHT) {
            SoundPlayBothSides(SOUND_BACK);
            battleButtonUsed = 1;
            battleInputWindow = WINDOW_COMMANDS;
            CloseBattleWindow(WINDOW_CHANGE);
        }
    }
}

/*
 * @routine battle 800DF8F0 EndChangeWindow
 * WHAT IT DOES: Nothing, when the Change window closes.
 * HOW: Empty. It stands in the table of routines for closed windows.
 * Entry: nothing. Exit: nothing.
 */
void EndChangeWindow(void)
{
}

/*
 * @routine battle 800DF8F8 StartDefendWindow
 * WHAT IT DOES: Nothing, when the Defend window opens.
 * HOW: Empty. It stands in the table of routines for windows that open.
 * Entry: nothing. Exit: nothing.
 */
void StartDefendWindow(void)
{
}

/*
 * @routine battle 800DF900 RunDefendWindow
 * WHAT IT DOES: Runs the window of the Defend command.
 * HOW: Circle gives the command and closes the menu. Cross, or left, goes back to the commands.
 * Entry: nothing. Exit: nothing.
 */
void RunDefendWindow(void)
{
    if (battleInputWindow == WINDOW_DEFEND && !battleButtonUsed) {
        if (menu_pad_repeated & BUTTON_CIRCLE) {
            SoundPlayBothSides(SOUND_CHOOSE);
            battleButtonUsed = 1;
            battleInputWindow = -1;
            QueuePlayerCommand(commandMember, chosenCommand, chosenAction, selectableTargets);
            CloseBattleWindow(WINDOW_DEFEND);
            CloseBattleWindow(WINDOW_COMMANDS);
        } else if (menu_pad_repeated & BUTTON_CROSS || menu_pad_repeated & BUTTON_LEFT) {
            SoundPlayBothSides(SOUND_BACK);
            battleButtonUsed = 1;
            battleInputWindow = WINDOW_COMMANDS;
            CloseBattleWindow(WINDOW_DEFEND);
        }
    }
}

/*
 * @routine battle 800DF9F0 EndDefendWindow
 * WHAT IT DOES: Nothing, when the Defend window closes.
 * HOW: Empty. It stands in the table of routines for closed windows.
 * Entry: nothing. Exit: nothing.
 */
void EndDefendWindow(void)
{
}

/*
 * @routine battle 800DF9F8 StartSummonWindow
 * WHAT IT DOES: Prepares the summon list of a party member.
 * HOW: Sets the cursor for one column of sixteen rows, in the Japanese release for two of eight, three of them in
 *      sight. Keeps the place unless the cursor is not remembered. Looks again which summons can be used.
 * Entry: nothing. Exit: nothing.
 */
void StartSummonWindow(void)
{
    MenuCursor *cursor;

    cursor = &battleMenuCursors[commandMember][CURSOR_SUMMONS];
    if (!cursorRemembered) {
        cursor->column = 0;
        cursor->row = 0;
        cursor->firstColumn = 0;
        cursor->firstRow = 0;
    }
    cursor->visibleColumns = SUMMON_COLUMNS;
    cursor->visibleRows = 3;
    cursor->totalColumns = SUMMON_COLUMNS;
    cursor->totalRows = 16 / SUMMON_COLUMNS;
    cursor->columnWrap = 2;
    cursor->rowWrap = 0;
    cursor->columnStep = 0;
    cursor->rowStep = 0;
    cursor->scrollState = 0;
    RefreshActorMenu(commandMember, LIST_SUMMONS);
}

/*
 * @routine battle 800DFA94 RunSummonWindow
 * WHAT IT DOES: Lets the player choose a summon.
 * HOW: Looks at the list again and moves the cursor. Circle takes a summon that is there and not refused and goes
 *      on to the choice of a target. Cross goes back to the commands.
 * Entry: nothing. Exit: nothing.
 */
void RunSummonWindow(void)
{
    s32 entry;
    SpellLine *summons;
    MenuCursor *cursor;

    summons = &memberBattleRecords[commandMember].spells[FIRST_SUMMON];
    cursor = &battleMenuCursors[commandMember][CURSOR_SUMMONS];
    RefreshActorMenu(commandMember, LIST_SUMMONS);
    if (battleInputWindow == WINDOW_SUMMONS && !battleButtonUsed) {
        MenuCursorMove(cursor);
        if (!cursor->scrollState) {
            if (menu_pad_repeated & BUTTON_CIRCLE) {
                battleButtonUsed = 1;
                entry = cursor->column + cursor->row * SUMMON_COLUMNS + cursor->firstRow * SUMMON_COLUMNS;
                if (!(summons[entry].lock & LINE_REFUSED) && summons[entry].id != NOBODY) {
                    SoundPlayBothSides(SOUND_CHOOSE);
                    chosenAction = summons[entry].id;
                    chosenEntry = entry;
                    chosenTargetFlags = summons[entry].targetFlags;
                    StartTargetChoice();
                    battleInputWindow = 0;
                    targetReturnWindow = WINDOW_SUMMONS;
                } else {
                    SoundPlayBothSides(SOUND_REFUSED);
                }
            } else if (menu_pad_repeated & BUTTON_CROSS) {
                SoundPlayBothSides(SOUND_BACK);
                battleButtonUsed = 1;
                battleInputWindow = WINDOW_COMMANDS;
                CloseBattleWindow(WINDOW_SUMMONS);
            }
        }
    }
}

/*
 * @routine battle 800DFC38 EndSummonWindow
 * WHAT IT DOES: Nothing, when the summon window closes.
 * HOW: Empty. It stands in the table of routines for closed windows.
 * Entry: nothing. Exit: nothing.
 */
void EndSummonWindow(void)
{
}

/*
 * @routine battle 800DFC40 StartEnemySkillWindow
 * WHAT IT DOES: Prepares the enemy skill list of a party member.
 * HOW: Sets the cursor for two columns and twelve rows, three of them in sight. Keeps the place unless the cursor
 *      is not remembered. Looks again which skills can be used.
 * Entry: nothing. Exit: nothing.
 */
void StartEnemySkillWindow(void)
{
    if (!cursorRemembered) {
        battleMenuCursors[commandMember][CURSOR_ENEMY_SKILLS].column = 0;
        battleMenuCursors[commandMember][CURSOR_ENEMY_SKILLS].row = 0;
        battleMenuCursors[commandMember][CURSOR_ENEMY_SKILLS].firstColumn = 0;
        battleMenuCursors[commandMember][CURSOR_ENEMY_SKILLS].firstRow = 0;
    }
    battleMenuCursors[commandMember][CURSOR_ENEMY_SKILLS].visibleColumns = 2;
    battleMenuCursors[commandMember][CURSOR_ENEMY_SKILLS].visibleRows = 3;
    battleMenuCursors[commandMember][CURSOR_ENEMY_SKILLS].totalColumns = 2;
    battleMenuCursors[commandMember][CURSOR_ENEMY_SKILLS].totalRows = 12;
    battleMenuCursors[commandMember][CURSOR_ENEMY_SKILLS].columnWrap = 2;
    battleMenuCursors[commandMember][CURSOR_ENEMY_SKILLS].rowWrap = 0;
    battleMenuCursors[commandMember][CURSOR_ENEMY_SKILLS].columnStep = 0;
    battleMenuCursors[commandMember][CURSOR_ENEMY_SKILLS].rowStep = 0;
    battleMenuCursors[commandMember][CURSOR_ENEMY_SKILLS].scrollState = 0;
    RefreshActorMenu(commandMember, LIST_ENEMY_SKILLS);
}

/*
 * @routine battle 800DFE34 RunEnemySkillWindow
 * WHAT IT DOES: Lets the player choose an enemy skill.
 * HOW: Looks at the list again and moves the cursor. Circle takes a skill that is there and not refused and goes
 *      on to the choice of a target. Cross goes back to the commands, here without a sound.
 * Entry: nothing. Exit: nothing.
 */
void RunEnemySkillWindow(void)
{
    s32 entry;
    SpellLine *skills;
    MenuCursor *cursor;

    RefreshActorMenu(commandMember, LIST_ENEMY_SKILLS);
    skills = &memberBattleRecords[commandMember].spells[FIRST_ENEMY_SKILL];
    cursor = &battleMenuCursors[commandMember][CURSOR_ENEMY_SKILLS];
    if (battleInputWindow == WINDOW_ENEMY_SKILLS && !battleButtonUsed) {
        MenuCursorMove(cursor);
        if (!cursor->scrollState) {
            if (menu_pad_repeated & BUTTON_CIRCLE) {
                battleButtonUsed = 1;
                entry = cursor->column + cursor->row * 2 + cursor->firstRow * 2;
                if (!(skills[entry].lock & LINE_REFUSED) && skills[entry].id != NOBODY) {
                    SoundPlayBothSides(SOUND_CHOOSE);
                    chosenAction = skills[entry].id;
                    chosenTargetFlags = skills[entry].targetFlags;
                    chosenEntry = entry;
                    StartTargetChoice();
                    battleInputWindow = 0;
                    targetReturnWindow = WINDOW_ENEMY_SKILLS;
                } else {
                    SoundPlayBothSides(SOUND_REFUSED);
                }
            } else if (menu_pad_repeated & BUTTON_CROSS) {
                battleButtonUsed = 1;
                battleInputWindow = WINDOW_COMMANDS;
                CloseBattleWindow(WINDOW_ENEMY_SKILLS);
            }
        }
    }
}

/*
 * @routine battle 800DFFDC EndEnemySkillWindow
 * WHAT IT DOES: Nothing, when the enemy skill window closes.
 * HOW: Empty. It stands in the table of routines for closed windows.
 * Entry: nothing. Exit: nothing.
 */
void EndEnemySkillWindow(void)
{
}

/*
 * @routine battle 800DFFE4 StartLimitWindow
 * WHAT IT DOES: Prepares the window with the limit breaks of a party member.
 * HOW: Takes the number of limit breaks and the window's height that goes with it. The cursor goes round unless
 *      there is only one. Keeps the place unless the cursor is not remembered.
 * Entry: nothing. Exit: nothing; limitBreakCount is the number of lines.
 */
void StartLimitWindow(void)
{
    s16 count;
    Limits *limits;
    MenuCursor *cursor;

    limits = &memberBattleRecords[commandMember].limits;
    cursor = &battleMenuCursors[commandMember][CURSOR_LIMITS];
    count = limits->count;
    limitBreakCount = count;
    if (party_members[limitMember] == NOBODY) {
        limitBreakCount = 1;
    }
    count--;
    battleWindows[WINDOW_LIMITS].h = limitWindowHeights[count];
    battleWindows[WINDOW_LIMITS].frames[0].bottom = limitWindowHeights[count] - 3;
    if (!cursorRemembered) {
        cursor->column = 0;
        cursor->row = 0;
        cursor->firstColumn = 0;
        cursor->firstRow = 0;
    }
    cursor->visibleColumns = 1;
    cursor->visibleRows = limitBreakCount;
    cursor->totalColumns = 1;
    cursor->totalRows = limitBreakCount;
    cursor->columnWrap = 0;
    if (limitBreakCount == 1) {
        cursor->rowWrap = 0;
    } else {
        cursor->rowWrap = 1;
    }
    cursor->columnStep = 0;
    cursor->rowStep = 0;
    cursor->scrollState = 0;
}

/*
 * @routine battle 800E010C RunLimitWindow
 * WHAT IT DOES: Lets the player choose a limit break.
 * HOW: Circle takes the limit break under the cursor with its targeting flags and goes on to the choice of a
 *      target. Cross goes back to the commands.
 * Entry: nothing. Exit: nothing.
 */
void RunLimitWindow(void)
{
    Limits *limits;
    MenuCursor *cursor;

    limits = &memberBattleRecords[limitMember].limits;
    cursor = &battleMenuCursors[limitMember][CURSOR_LIMITS];
    if (battleInputWindow == WINDOW_LIMITS && !battleButtonUsed) {
        MenuCursorMove(cursor);
        if (menu_pad_repeated & BUTTON_CIRCLE) {
            SoundPlayBothSides(SOUND_CHOOSE);
            chosenTargetFlags = limits->targetFlags[cursor->row];
            chosenAction = limits->ids[cursor->row];
            chosenEntry = cursor->row;
            StartTargetChoice();
            battleInputWindow = 0;
            targetReturnWindow = WINDOW_LIMITS;
            battleButtonUsed = 1;
        } else if (menu_pad_repeated & BUTTON_CROSS) {
            SoundPlayBothSides(SOUND_BACK);
            battleButtonUsed = 1;
            battleInputWindow = WINDOW_COMMANDS;
            CloseBattleWindow(WINDOW_LIMITS);
        }
    }
}

/*
 * @routine battle 800E026C EndLimitWindow
 * WHAT IT DOES: Nothing, when the limit window closes.
 * HOW: Empty. It stands in the table of routines for closed windows.
 * Entry: nothing. Exit: nothing.
 */
void EndLimitWindow(void)
{
}
