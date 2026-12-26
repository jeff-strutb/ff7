/* What stands between two battles: the arena's choice, and the screens a battle stops for. */
#include "ff7.h"
#include "battle_rules.h"

extern volatile s32 battlePromptAnswer;
extern void PictureLoad(void *program);
extern void SetBinArchive(void *file);
extern u16 GetBinEntryType(void);
extern void UnpackNextBinEntry(void *to);
extern void OpenBattleWindow(s32 x, s32 y, s32 what);
extern void ApplyArenaHandicap(void);

/*
 * @routine battle 800A35F8 RunBattleArenaInterval
 * WHAT IT DOES: Chooses the next battle of the arena, or ends the row.
 * HOW: The formation names up to four battles and one of them is drawn. The programs of the arena are
 *      loaded meanwhile. The party's HP and MP go to the save data. After each round but the eighth the
 *      player is asked; saying no sets a bit of the end flags.
 * Entry: nothing. Exit: the formation, or 0xFFFF for none.
 */
s32 RunBattleArenaInterval(void)
{
    s32 next;
    s32 mask;
    s32 i;
    s32 j;
    s32 part;
    s32 choice;
    s32 id;
    u8 *to;

    next = NOTHING;
    mask = 0;
    for (i = 0; i < 4; i++) {
        if (battleSetup.nextBattles[i] != NOTHING) {
            mask |= 1 << i;
        }
    }
    if (mask) {
        BattleFileLoad(9, LOAD_BUFFER, NULL);
        DiscWait(RunBattleAnimations);
        SetBinArchive(LOAD_BUFFER);
        while ((part = GetBinEntryType()) != NOTHING) {
            to = (u8 *)OVERLAY + (part << 15);
            UnpackNextBinEntry(to);
            if (part == 1) {
                PictureLoad(to);
            }
        }
        choice = GetHighestBit(PickRandomBit(mask));
        for (i = 0; i < PARTY; i++) {
            id = savedGame.partyMembers[i];
            for (j = 0; j < 9; j++) {
                if (savedGame.characterRecords[j].id == id) {
                    savedGame.characterRecords[j].hp = battleScriptVars.battleActors[i].hp;
                    savedGame.characterRecords[j].mp = battleScriptVars.battleActors[i].mp;
                    break;
                }
            }
        }
        if (++battleSetup.arenaBattlesWon < 8) {
            if (RunArenaPrompt()) {
                next = battleSetup.nextBattles[choice];
            } else {
                battleScriptVars.battleEndFlags |= 4;
            }
        }
    }
    return next;
}

/*
 * @routine battle 800A4844 AnswerBattlePrompt
 * WHAT IT DOES: Takes the player's answer to the question a battle stops for.
 * HOW: Bit 0 says there is an answer, bit 1 that it is yes.
 * Entry: the answer. Exit: nothing; sets battlePromptAnswer.
 */
void AnswerBattlePrompt(s32 yes)
{
    s32 answer;

    answer = 1;
    if (yes) {
        answer |= 2;
    }
    battlePromptAnswer = answer;
}

/*
 * @routine battle 800A4860 RunArenaPrompt
 * WHAT IT DOES: Asks whether to go on to the next battle of the arena.
 * HOW: Stops the clocks and the menus, lets four pictures pass, opens screen 28 and draws until it is
 *      answered.
 * Entry: nothing. Exit: 1 for yes.
 */
s32 RunArenaPrompt(void)
{
    s32 yes;
    s32 i;

    yes = 0;
    battlePromptAnswer = 0;
    battleScriptVars.specialBattleFlags |= 2;
    for (i = 0; i < PARTY; i++) {
        QueueBattleEvent(TO_MENU, i, 4, 0);
    }
    for (i = 0; i < 4; i++) {
        RunBattleAnimations();
    }
    battleInputWindow = 28;
    OpenBattleWindow(-1, -1, 28);
    while (battlePromptAnswer == 0) {
        RunBattleAnimations();
    }
    if (battlePromptAnswer & 2) {
        ApplyArenaHandicap();
        yes = 1;
    }
    return yes;
}

/*
 * @routine battle 800A4954 RunPartySwitchPrompt
 * WHAT IT DOES: Asks in the middle of a battle, when some of the enemies that could act are gone and others stay.
 * HOW: As the arena's question, with screen 9. After it the clocks and the menus go on.
 * Entry: nothing. Exit: 1 for yes.
 */
s32 RunPartySwitchPrompt(void)
{
    s32 yes;
    s32 i;

    yes = 0;
    battlePromptAnswer = 0;
    battleScriptVars.specialBattleFlags |= 2;
    for (i = 0; i < PARTY; i++) {
        QueueBattleEvent(TO_MENU, i, 4, 0);
    }
    for (i = 0; i < 4; i++) {
        RunBattleAnimations();
    }
    battleInputWindow = 9;
    OpenBattleWindow(-1, -1, 9);
    while (battlePromptAnswer == 0) {
        RunBattleAnimations();
    }
    battleScriptVars.specialBattleFlags &= 0xFFFD;
    for (i = 0; i < PARTY; i++) {
        QueueBattleEvent(TO_MENU, i, 6, 0);
    }
    if (battlePromptAnswer & 2) {
        yes = 1;
    }
    return yes;
}
