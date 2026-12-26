/* The battle menu's windows with a game or a question: the reels of Tifa and Cait Sith, the Battle Square
 * between two fights, and the question whether the player worries about the other members. */
#include "command_windows.h"

/* The steps of the arena's window. */
#define ARENA_ASKS 0
#define ARENA_REEL_TURNS 1
#define ARENA_WAITS 2
#define ARENA_SHOWS_HANDICAP 3
#define ARENA_DONE 4
#define ARENA_PRAISES 5

/*
 * @routine battle 800E0294 RunTifaReelWindow
 * WHAT IT DOES: Runs the window of Tifa's reels: gives the limit command when all have stopped.
 * HOW: The reels are stopped where they are drawn. When all stand, circle gives the command, keeps the results
 *      and closes the windows. Cross goes back to the commands as long as no reel is stopped.
 * Entry: nothing. Exit: nothing.
 */
void RunTifaReelWindow(void)
{
    Limits *limits;

    limits = &memberBattleRecords[limitMember].limits;
    if (battleInputWindow == WINDOW_TIFA_REELS && !battleButtonUsed) {
        if (menu_pad_repeated & BUTTON_CIRCLE) {
            if (GetTifaReelState() == REELS_ALL_STAND) {
                battleButtonUsed = 1;
                SoundPlayBothSides(SOUND_CHOOSE);
                chosenTargetFlags = limits->targetFlags[0];
                chosenAction = limits->ids[0];
                chosenEntry = 0;
                StartTargetChoice();
                GiveBattleCommand();
                StoreTifaReelResults();
                CloseBattleWindow(WINDOW_TIFA_REELS);
                CloseBattleWindow(WINDOW_COMMANDS);
            }
        } else if (menu_pad_repeated & BUTTON_CROSS && GetTifaReelState() == REELS_ALL_TURN) {
            SoundPlayBothSides(SOUND_BACK);
            battleButtonUsed = 1;
            battleInputWindow = WINDOW_COMMANDS;
            CloseBattleWindow(WINDOW_TIFA_REELS);
        }
    }
}

/*
 * @routine battle 800E03C8 EndTifaReelWindow
 * WHAT IT DOES: Nothing, when the window of Tifa's reels closes.
 * HOW: Empty. It stands in the table of routines for closed windows.
 * Entry: nothing. Exit: nothing.
 */
void EndTifaReelWindow(void)
{
}

/*
 * @routine battle 800E03F0 RunCaitSlotWindow
 * WHAT IT DOES: Runs the window of Cait Sith's slots: gives the limit command when all reels have stopped.
 * HOW: The reels are stopped where they are drawn. When all stand, circle gives the command, keeps the results
 *      and closes the windows. Cross goes back to the commands as long as no reel is stopped.
 * Entry: nothing. Exit: nothing.
 */
void RunCaitSlotWindow(void)
{
    Limits *limits;

    limits = &memberBattleRecords[limitMember].limits;
    if (battleInputWindow == WINDOW_CAIT_SLOTS && !battleButtonUsed) {
        if (menu_pad_repeated & BUTTON_CIRCLE) {
            battleButtonUsed = 1;
            if (GetCaitSlotState() == REELS_ALL_STAND) {
                SoundPlayBothSides(SOUND_CHOOSE);
                chosenTargetFlags = limits->targetFlags[0];
                chosenAction = limits->ids[0];
                chosenEntry = 0;
                StartTargetChoice();
                GiveBattleCommand();
                StoreCaitSlotResults();
                CloseBattleWindow(WINDOW_CAIT_SLOTS);
                CloseBattleWindow(WINDOW_COMMANDS);
            }
        } else if (menu_pad_repeated & BUTTON_CROSS && GetCaitSlotState() == REELS_ALL_TURN) {
            SoundPlayBothSides(SOUND_BACK);
            battleButtonUsed = 1;
            battleInputWindow = WINDOW_COMMANDS;
            CloseBattleWindow(WINDOW_CAIT_SLOTS);
        }
    }
}

/*
 * @routine battle 800E0528 EndCaitSlotWindow
 * WHAT IT DOES: Nothing, when the window of Cait Sith's slots closes.
 * HOW: Empty. It stands in the table of routines for closed windows.
 * Entry: nothing. Exit: nothing.
 */
void EndCaitSlotWindow(void)
{
}

/*
 * @routine battle 800E0530 StartArenaWindow
 * WHAT IT DOES: Prepares the window of the Battle Square that comes up between two fights.
 * HOW: Sets a cursor for two answers side by side, closes the windows 1 to 27, starts with the step that praises
 *      the player, and takes the data of the next reel.
 * Entry: nothing. Exit: nothing.
 */
void StartArenaWindow(void)
{
    s32 window;

    MenuCursorInit(&battleMenuCursors[0][CURSOR_ARENA], 0, 0, 2, 1, 0, 0, 2, 1, 0, 0, 1, 0, 0);
    for (window = 1; window < WINDOW_ARENA; window++) {
        if (battleWindowStates[window]) {
            CloseBattleWindow(window);
        }
    }
    arenaStep = ARENA_PRAISES;
    LoadArenaReel();
}

/*
 * @routine battle 800E05E4 RunArenaWindow
 * WHAT IT DOES: Runs the window of the Battle Square between two fights: go on or stop, and the reel with the
 *      handicap.
 * HOW: Works in steps, each left with circle: the praise, the question whether to go on, the word to start the
 *      slot, the turning reel, what it brought, the end. Answering no to the question ends the challenge. After
 *      the handicap is shown the prompt is answered with yes, and the count of won fights goes up and is kept
 *      for the saved game.
 * Entry: nothing. Exit: nothing.
 */
void RunArenaWindow(void)
{
    if (battleInputWindow == WINDOW_ARENA) {
        switch (arenaStep) {
        case ARENA_ASKS:
            MenuCursorMove(&battleMenuCursors[0][CURSOR_ARENA]);
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                if (!battleMenuCursors[0][CURSOR_ARENA].column) {
                    StartArenaReel();
                    arenaStep = ARENA_WAITS;
                } else {
                    AnswerBattlePrompt(0);
                }
            }
            break;
        case ARENA_REEL_TURNS:
            if (menu_pad_pressed & BUTTON_CIRCLE && IsArenaReelStopped()) {
                arenaStep = ARENA_SHOWS_HANDICAP;
            }
            break;
        case ARENA_WAITS:
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                PlayBattleSoundVoice4(SOUND_REELS);
                arenaStep = ARENA_REEL_TURNS;
            }
            break;
        case ARENA_SHOWS_HANDICAP:
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                AnswerBattlePrompt(1);
                CloseBattleWindow(WINDOW_ARENA);
                savedGame.arenaRound = arenaFightsWon;
                arenaFightsWon++;
                arenaStep = ARENA_DONE;
            }
            break;
        case ARENA_PRAISES:
            if (menu_pad_pressed & BUTTON_CIRCLE) {
                arenaStep = ARENA_ASKS;
            }
            break;
        }
    }
}

/*
 * @routine battle 800E078C EndArenaWindow
 * WHAT IT DOES: Nothing, when the window of the Battle Square closes.
 * HOW: Empty. It stands in the table of routines for closed windows.
 * Entry: nothing. Exit: nothing.
 */
void EndArenaWindow(void)
{
}

/*
 * @routine battle 800E0794 StartWorryWindow
 * WHAT IT DOES: Prepares the window that asks whether the player is worried about the other members.
 * HOW: Sets a cursor for two answers side by side and closes all windows but this one and the party's.
 * Entry: nothing. Exit: nothing.
 */
void StartWorryWindow(void)
{
    s32 window;

    MenuCursorInit(&battleMenuCursors[0][CURSOR_WORRY], 0, 0, 2, 1, 0, 0, 2, 1, 0, 0, 1, 0, 0);
    for (window = 1; window < WINDOWS; window++) {
        if (window == WINDOW_WORRY) {
            continue;
        }
        if (battleWindowStates[window]) {
            CloseBattleWindow(window);
        }
    }
}

/*
 * @routine battle 800E084C RunWorryWindow
 * WHAT IT DOES: Lets the player answer whether he is worried about the other members.
 * HOW: Circle takes the answer: 1 for the left one, 0 for the right one. Then closes the window.
 * Entry: nothing. Exit: nothing.
 */
void RunWorryWindow(void)
{
    if (battleInputWindow == WINDOW_WORRY) {
        MenuCursorMove(&battleMenuCursors[0][CURSOR_WORRY]);
        if (menu_pad_pressed & BUTTON_CIRCLE) {
            if (!battleMenuCursors[0][CURSOR_WORRY].column) {
                AnswerBattlePrompt(1);
            } else {
                AnswerBattlePrompt(0);
            }
            CloseBattleWindow(WINDOW_WORRY);
        }
    }
}
