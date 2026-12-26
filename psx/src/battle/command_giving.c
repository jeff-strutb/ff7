/* The battle menu draws its windows, and hands the chosen commands over to the rules. */
#include "command_windows.h"

#define PARTY_TARGETS 0xF               /* the units of the player's side */

/*
 * @routine battle 800DDE90 DrawBattleWindowsLow
 * WHAT IT DOES: Draws every open window of the battle menu.
 * HOW: The word Pause comes first while the battle is paused. When the member of the command window has left
 *      the party, all windows are closed. While the square button is held only the status window is
 *      drawn. The hand comes last.
 * Entry: the drawing list. Exit: nothing.
 */
void DrawBattleWindowsLow(u32 *places)
{
    s16 window;

    if (isBattlePaused) {
        DrawBattlePauseLow();
    }
    if (commandWindowState && party_members[commandMember] == NOBODY) {
        for (window = 1; window < WINDOWS; window++) {
            if (battleWindowStates[window]) {
                CloseBattleWindow(window);
            }
        }
    }
    drawnWindowCount = 0;
    for (window = 0; window < WINDOWS; window++) {
        if (window && (!battleWindowStates[window] || heldButtons & BUTTON_SQUARE)) {
            continue;
        }
        if (battleWindowStates[window]) {
            DrawBattleWindowLow(places, window);
        }
    }
    DrawBattleMenuHandLow(places);
}

/*
 * @routine battle 800DDFEC GiveBattleCommand
 * WHAT IT DOES: Puts the chosen command, with its action and targets, in the line of commands that wait, and
 *      closes the menu.
 * HOW: The unit is the member of the command window, or the manipulated enemy when its window is open. All open
 *      windows are closed; the enemy skill window is asked for twice. The mask of targets depends on how the
 *      target was chosen: one unit, all, the party's side or the enemies' side. When a side stands on both ends
 *      of the field, only the group that is aimed at is taken.
 * Entry: the choices made in the menu. Exit: nothing; no window has the input any more.
 */
s32 GiveBattleCommand(void)
{
    s16 unit;

    unit = commandMember;
    SoundPlayBothSides(SOUND_CHOOSE);
    battleButtonUsed = 1;
    battleInputWindow = -1;
    if (manipulateWindowState == WINDOW_RUNS) {
        unit = manipulatedEnemy + FIRST_ENEMY;
        CloseBattleWindow(WINDOW_MANIPULATE);
    }
    if (magicWindowState == WINDOW_RUNS) {
        CloseBattleWindow(WINDOW_MAGIC);
    }
    if (itemWindowState == WINDOW_RUNS) {
        CloseBattleWindow(WINDOW_ITEMS);
    }
    if (summonWindowState == WINDOW_RUNS) {
        CloseBattleWindow(WINDOW_SUMMONS);
    }
    if (enemySkillWindowState == WINDOW_RUNS) {
        CloseBattleWindow(WINDOW_ENEMY_SKILLS);
    }
    if (enemySkillWindowState == WINDOW_RUNS) {
        CloseBattleWindow(WINDOW_ENEMY_SKILLS);
    }
    if (commandWindowState == WINDOW_RUNS) {
        CloseBattleWindow(WINDOW_COMMANDS);
    }
    if (coinWindowState == WINDOW_RUNS) {
        CloseBattleWindow(WINDOW_COIN);
    }
    switch (targetMode) {
    case 0:
    case 1:
    case 2:
        QueuePlayerCommand(unit, chosenCommand, chosenAction, 1 << chosenTarget);
        break;
    case 4:
        QueuePlayerCommand(unit, chosenCommand, chosenAction, selectableTargets);
        break;
    case 5:
        switch (battleSetup.battleFormation) {
        case 3:
        case 5:
        case 6:
        case 7:
            QueuePlayerCommand(unit, chosenCommand, chosenAction,
                         battleSetup.targetGroups[chosenTargetGroup] & PARTY_TARGETS & selectableTargets);
            break;
        default:
            QueuePlayerCommand(unit, chosenCommand, chosenAction, selectableTargets & PARTY_TARGETS);
            break;
        }
        break;
    case 6:
        switch (battleSetup.battleFormation) {
        case 4:
            QueuePlayerCommand(unit, chosenCommand, chosenAction,
                         selectableTargets & ~PARTY_TARGETS & battleSetup.targetGroups[chosenTargetGroup]);
            break;
        default:
            QueuePlayerCommand(unit, chosenCommand, chosenAction, selectableTargets & ~PARTY_TARGETS);
            break;
        }
        break;
    }
}

/*
 * @routine battle 800DE2B4 GiveDoubleBattleCommand
 * WHAT IT DOES: Gives both commands of W-Magic, W-Summon or W-Item, one after the other.
 * HOW: Puts the second choice aside, brings back the first and gives it, then gives the second.
 * Entry: both choices, from the menu. Exit: nothing.
 */
void GiveDoubleBattleCommand(void)
{
    s16 firstMode;
    s16 secondMode;
    s16 secondMask;
    s16 firstAction;
    s16 secondTarget;
    s16 firstTarget;
    s16 secondEntry;
    s16 firstEntry;
    s16 firstMask;
    s16 secondGroup;
    s16 firstGroup;
    s16 secondAction;

    firstAction = firstChoiceAction;
    firstEntry = firstChoiceEntry;
    firstMode = firstChoiceMode;
    firstMask = firstChoiceMask;
    firstTarget = firstChoiceTarget;
    firstGroup = firstChoiceGroup;
    secondAction = chosenAction;
    secondEntry = chosenEntry;
    secondMode = targetMode;
    secondMask = selectableTargets;
    secondTarget = chosenTarget;
    secondGroup = chosenTargetGroup;
    targetMode = firstMode;
    selectableTargets = firstMask;
    chosenTarget = firstTarget;
    chosenAction = firstAction;
    chosenEntry = firstEntry;
    chosenTargetGroup = firstGroup;
    GiveBattleCommand();
    targetMode = secondMode;
    selectableTargets = secondMask;
    chosenTarget = secondTarget;
    chosenAction = secondAction;
    chosenEntry = secondEntry;
    chosenTargetGroup = secondGroup;
    GiveBattleCommand();
}
