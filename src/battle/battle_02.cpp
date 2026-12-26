#include "game.h"

/* WHAT IT DOES: Takes the answer the player gave to a question asked in battle.
 * HOW: Bit 0 says that there is an answer, bit 1 that it is yes.
 * Entry: not 0 for yes.
 * Exit: nothing; battlePromptAnswer is set. */
/* @implements 0x00431BF0 ff7 AnswerBattlePrompt */
void AnswerBattlePrompt(int isYes)
{
    int answer;

    answer = 1;
    if (isYes) {
        answer |= 2;
    }
    battlePromptAnswer = answer;
}

/* WHAT IT DOES: Asks between two battles of the arena whether the player goes on, and turns the
 *      reels when he does.
 * HOW: Goes on by one step in a call. The turn gauges stop, all members are taken out of the
 *      line for commands, four rounds of animations are played, and window 28 opens. While the
 *      player thinks the animations go on. A yes applies the handicap of the reels.
 * Entry: nothing.
 * Exit: 1 when the player goes on, 0 otherwise; arenaPromptDone is 1 after the last step. */
/* @implements 0x00431C16 ff7 RunArenaPrompt */
int RunArenaPrompt(void)
{
    int notUsed;
    int member;
    int goesOn;

    goesOn = 0;
    switch (arenaPromptStep) {
    case 0:
        battlePromptAnswer = 0;
        specialBattleFlags |= 2;
        for (member = 0; member < 3; member++) {
            QueueBattleEvent(0, member, 4, 0);
        }
        arenaPromptStep = 1;
    case 1:
        RunBattleAnimations();
        if (animationsDone) {
            animationsDone = 0;
            arenaPromptRound++;
            if (arenaPromptRound >= 4) {
                arenaPromptRound = 0;
                arenaPromptStep = 2;
            }
        }
        arenaPromptWaitFrame = 1;
        break;
    case 2:
        battleInputWindow = 28;
        OpenBattleWindow(-1, -1, 28);
        arenaPromptStep = 3;
    case 3:
        switch (arenaPromptAnimating) {
        case 0:
            if (battlePromptAnswer) {
                arenaPromptAnimating = 0;
                arenaPromptStep = 4;
                break;
            }
            arenaPromptAnimating = 1;
        case 1:
            RunBattleAnimations();
            if (animationsDone) {
                animationsDone = 0;
                arenaPromptAnimating = 0;
            }
            arenaPromptWaitFrame = 1;
        }
        break;
    case 4:
        if (battlePromptAnswer & 2) {
            ApplyArenaHandicap();
            goesOn = 1;
        }
        arenaPromptStep = 0;
        arenaPromptDone = 1;
    }
    return goesOn;
}

/* WHAT IT DOES: Asks in a battle of several parties whether to change to another party.
 * HOW: Works like RunArenaPrompt with window 9. At the end the turn gauges run again and the
 *      members come back into the line for commands.
 * Entry: nothing.
 * Exit: 1 when the party is to change, 0 otherwise; partySwitchPromptDone is 1 after the last
 *        step. */
/* @implements 0x00431DB9 ff7 RunPartySwitchPrompt */
int RunPartySwitchPrompt(void)
{
    int member;
    int switches;

    switches = 0;
    switch (partySwitchStep) {
    case 0:
        battlePromptAnswer = 0;
        specialBattleFlags |= 2;
        for (member = 0; member < 3; member++) {
            QueueBattleEvent(0, member, 4, 0);
        }
        partySwitchStep = 1;
    case 1:
        RunBattleAnimations();
        if (animationsDone) {
            animationsDone = 0;
            partySwitchRound++;
            if (partySwitchRound > 3) {
                partySwitchRound = 0;
                partySwitchStep = 2;
            }
        }
        break;
    case 2:
        battleInputWindow = 9;
        OpenBattleWindow(-1, -1, 9);
        partySwitchStep = 3;
    case 3:
        switch (partySwitchAnimating) {
        case 0:
            if (battlePromptAnswer) {
                partySwitchAnimating = 0;
                partySwitchStep = 4;
                break;
            }
            partySwitchAnimating = 1;
        case 1:
            RunBattleAnimations();
            if (animationsDone) {
                animationsDone = 0;
                partySwitchAnimating = 0;
            }
        }
        if (partySwitchStep != 4) {
            break;
        }
    case 4:
        specialBattleFlags &= 0xfffd;
        for (member = 0; member < 3; member++) {
            QueueBattleEvent(0, member, 6, 0);
        }
        if (battlePromptAnswer & 2) {
            switches = 1;
        }
        partySwitchStep = 0;
        partySwitchPromptDone = 1;
        break;
    default:
        partySwitchStep = 0;
        partySwitchPromptDone = 1;
    }
    return switches;
}
