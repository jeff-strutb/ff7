/* The windows of the battle menu as a whole: how they grow and shrink, what runs them on every step, the
 * choice of a target, and the menu's start. */
#include "command_windows.h"

#define MOST_OF_AN_ITEM 99

/* The line of the item list under a cursor. */
#ifdef JAPAN
#define ENTRY_AT(cursor) ((cursor)->firstRow * 2 + ((cursor)->row * 2 + (cursor)->column))
#else
#define ENTRY_AT(cursor) ((cursor)->row + (cursor)->firstRow)
#endif

/*
 * @routine battle 800E08C4 GrowBattleWindow
 * WHAT IT DOES: Lets a window that opens grow by one step.
 * HOW: Adds a fifth of its size each step, for the party's window a 45th of the width and one line. When it is
 *      larger than its full size both ways, the window runs. The opening stays in the middle.
 * Entry: the window's number. Exit: nothing.
 */
void GrowBattleWindow(s16 window)
{
    if (!window) {
        battleWindows[window].shownW += battleWindows[window].w / 45;
        battleWindows[window].shownH++;
    } else {
        battleWindows[window].shownW += battleWindows[window].w / 5;
        battleWindows[window].shownH += battleWindows[window].h / 5;
    }
    if (battleWindows[window].shownW > battleWindows[window].w && battleWindows[window].shownH > battleWindows[window].h) {
        battleWindowStates[window] = WINDOW_RUNS;
    }
    if (battleWindows[window].shownW > battleWindows[window].w) {
        battleWindows[window].shownW = battleWindows[window].w;
    }
    if (battleWindows[window].shownH > battleWindows[window].h) {
        battleWindows[window].shownH = battleWindows[window].h;
    }
    battleWindows[window].offsetX = battleWindows[window].w / 2 - battleWindows[window].shownW / 2;
    battleWindows[window].offsetY = battleWindows[window].h / 2 - battleWindows[window].shownH / 2;
}

/*
 * @routine battle 800E0BE0 ShrinkBattleWindow
 * WHAT IT DOES: Lets a window that closes shrink by one step.
 * HOW: Takes a quarter of its size away each step and keeps the opening in the middle, at least 1 by 1. The
 *      window is closed when nothing is left both ways.
 * Entry: the window's number. Exit: nothing.
 */
void ShrinkBattleWindow(s16 window)
{
    battleWindows[window].shownW -= battleWindows[window].w / 4;
    battleWindows[window].shownH -= battleWindows[window].h / 4;
    if (battleWindows[window].shownW < 1 && battleWindows[window].shownH < 1) {
        battleWindowStates[window] = WINDOW_CLOSED;
    }
    if (battleWindows[window].shownW < 1) {
        battleWindows[window].shownW = 1;
    }
    if (battleWindows[window].shownH < 1) {
        battleWindows[window].shownH = 1;
    }
    battleWindows[window].offsetX = battleWindows[window].w / 2 - battleWindows[window].shownW / 2;
    battleWindows[window].offsetY = battleWindows[window].h / 2 - battleWindows[window].shownH / 2;
}

/*
 * @routine battle 800E0DF4 ClearBattleWindows
 * WHAT IT DOES: Marks all windows of the battle menu as closed.
 * HOW: Sets the 32 states to 0.
 * Entry: nothing. Exit: nothing.
 */
void ClearBattleWindows(void)
{
    s16 window;

    for (window = 0; window < WINDOWS; window++) {
        battleWindowStates[window] = WINDOW_CLOSED;
    }
}

/*
 * @routine battle 800E0E34 UpdateBattleMenu
 * WHAT IT DOES: Runs the windows of the battle menu for one step, and the choice of a target while no window takes
 *      the input.
 * HOW: Closes all windows when the member of the command window has left the party. Triangle passes the turn to the
 *      next unit in line. A window that opens grows, one that is open runs its own routine, one that closes
 *      shrinks. The arena's window always runs, the others only while it is closed. While a target is chosen,
 *      circle confirms: one of the item is taken away, and its line is emptied when none is left. The first of two
 *      choices is put aside and its list comes back; after the second both are given. Cross goes back, and
 *      gives back an item that the first of two choices took.
 * Entry: nothing. Exit: nothing; battleInputWindow is the window that has the input next, battleButtonUsed is set when a button
 *      was used.
 */
void UpdateBattleMenu(void)
{
    BattleItem *items;
    s16 window;
    MenuCursor *cursor;

    if (commandWindowState && party_members[commandMember] == NOBODY) {
        for (window = 1; window < WINDOWS; window++) {
            if (battleWindowStates[window]) {
                CloseBattleWindow(window);
            }
        }
    }
    cursor = &battleMenuCursors[commandMember][CURSOR_ITEMS];
    items = battleItems;
    if (heldButtons & BUTTON_SQUARE) {
        battleButtonUsed = 1;
    } else {
        battleButtonUsed = 0;
    }
    if (!battleButtonUsed && (commandWindowState == WINDOW_RUNS || manipulateWindowState == WINDOW_RUNS) && caitSlotWindowState != WINDOW_RUNS
        && tifaReelWindowState != WINDOW_RUNS && menu_pad_pressed & BUTTON_TRIANGLE) {
        SoundPlayBothSides(SOUND_CHOOSE);
        MoveReadyActorToEnd();
        battleButtonUsed = 1;
        battleInputWindow = -1;
        for (window = 1; window < WINDOWS; window++) {
            if (battleWindowStates[window]) {
                CloseBattleWindow(window);
            }
        }
    }
    for (window = 0; window < WINDOWS; window++) {
        switch (battleWindowStates[window]) {
        case WINDOW_OPENS:
            GrowBattleWindow(window);
            break;
        case WINDOW_RUNS:
            if (window == WINDOW_ARENA) {
                battleWindowRunners[window]();
            } else if (!arenaWindowState) {
                battleWindowRunners[window]();
            }
            break;
        case WINDOW_CLOSES:
            ShrinkBattleWindow(window);
            break;
        case WINDOW_CLOSED:
        case 4:
            break;
        }
    }
    if (!battleInputWindow) {
        RefreshSelectableTargets();
        UpdateTargetChoice();
        targetNotAllowed = 0;
        if (!(selectableTargets & 1 << pointedActor)) {
            targetNotAllowed = 1;
        }
        if (battleItemsChanged
            && (commandMenuKind == OPENS_ITEMS_TWICE || commandMenuKind == OPENS_ITEMS || commandMenuKind == OPENS_THROWING)) {
            battleItemsChanged = 0;
            battleInputWindow = targetReturnWindow;
            pointerNeedsErase = 1;
            battleButtonUsed = 1;
            if (targetInfoWindowState) {
                CloseBattleWindow(WINDOW_TARGET_INFO);
            }
        } else if (!battleButtonUsed) {
            if (menu_pad_repeated & BUTTON_CIRCLE) {
                if (cinematicEffectActive || targetNotAllowed) {
                    SoundPlayBothSides(SOUND_REFUSED);
                    battleButtonUsed = 1;
                } else if (doubleChoiceStep) {
                    if (doubleChoiceStep == 2) {
                        if (commandMenuKind == OPENS_ITEMS_TWICE) {
                            items[ENTRY_AT(cursor)].count--;
                            if (!items[ENTRY_AT(cursor)].count) {
                                items[ENTRY_AT(cursor)].item = NOTHING;
                            }
                        }
                        GiveDoubleBattleCommand();
                    } else {
                        if (commandMenuKind == OPENS_ITEMS_TWICE) {
                            items[ENTRY_AT(cursor)].count--;
                            if (!items[ENTRY_AT(cursor)].count) {
                                items[ENTRY_AT(cursor)].item = NOTHING;
                            }
                        }
                        doubleChoiceStep++;
                        firstChoiceAction = chosenAction;
                        firstChoiceEntry = chosenEntry;
                        firstChoiceMode = targetMode;
                        firstChoiceMask = selectableTargets;
                        firstChoiceTarget = chosenTarget;
                        firstChoiceGroup = chosenTargetGroup;
                        battleInputWindow = targetReturnWindow;
                        pointerNeedsErase = 1;
                        battleButtonUsed = 1;
                        if (targetInfoWindowState) {
                            CloseBattleWindow(WINDOW_TARGET_INFO);
                        }
                    }
                } else {
                    if (commandMenuKind == OPENS_ITEMS || commandMenuKind == OPENS_ITEMS_TWICE || commandMenuKind == OPENS_THROWING) {
                        items[ENTRY_AT(cursor)].count--;
                        if (!items[ENTRY_AT(cursor)].count) {
                            items[ENTRY_AT(cursor)].item = NOTHING;
                        }
                    }
                    GiveBattleCommand();
                }
            } else if (menu_pad_repeated & BUTTON_CROSS) {
                if (doubleChoiceStep == 2 && commandMenuKind == OPENS_ITEMS_TWICE) {
                    if (!items[firstChoiceEntry].count) {
                        items[firstChoiceEntry].item = firstChoiceAction;
                    }
                    items[firstChoiceEntry].count++;
                    if (items[firstChoiceEntry].count > MOST_OF_AN_ITEM) {
                        items[firstChoiceEntry].count = MOST_OF_AN_ITEM;
                    }
                }
                SoundPlayBothSides(SOUND_BACK);
                battleInputWindow = targetReturnWindow;
                pointerNeedsErase = 1;
                battleButtonUsed = 1;
                if (targetInfoWindowState) {
                    CloseBattleWindow(WINDOW_TARGET_INFO);
                }
            }
        }
    }
}

/*
 * @routine battle 800E15D8 InitBattleMenu
 * WHAT IT DOES: Sets the start values of the battle menu for a new battle.
 * HOW: Clears the count of won arena fights and picks the row of the arena's reels from the lower seven bits of the
 *      play time. No window has the input, all are closed. Reads from the options whether the cursor is
 *      remembered.
 * Entry: nothing. Exit: nothing.
 */
void InitBattleMenu(void)
{
    menu_draw_flag = 1;
    arenaFightsWon = 0;
    arenaReelRow = savedGame.playSeconds & 0x7F;
    clearedMenuValueB = 0;
    StepShownHpAndMp();
    limitReadyBefore = battleSetup.readyMembers;
    battleMenuStarting = 1;
    battleInputWindow = -1;
    ClearBattleWindows();
    if (battleMenuStarting) {
        battleMenuStarting = 0;
    }
    battle_paused = 0;
    isBattlePaused = 0;
    readyMembersShown = battleSetup.readyMembers;
    cursorRemembered = savedGame.optionFlags >> 4 & 3;
}
