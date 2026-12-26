/* The battle's main loop: one pass for each battle of a row, one turn of the inner loop for each action. */
#include "ff7.h"
#include "battle_rules.h"

#define STATUS_BITS 0x0FFFFFFF

extern u8 savedPartyMembers[];
extern BattleRequest battleRequest;
extern s32 currentBattleFormation;
extern s16 game_mode;
extern void StartLoadedProgram(void);
extern void SetupBattle(s32 formation);
extern void SetupNextBattle(s32 formation);
extern void RunBattleEntrance(void);
extern void RunNextBattleEntrance(void);
extern void ApplyBattleTimePassed(void);
extern s32 HandleStatusChanges(void);
extern s32 RunActionQueue(s32 levels);

/*
 * @routine battle 800A1158 BattleMainLoop
 * WHAT IT DOES: Runs a battle from its first screen to its results, and the battles that follow it at once.
 * HOW: Each battle loads a program that sets it up: one for the first, another for the later ones. Then the
 *      queued actions run one at a time, with the poison and the clocks between them, until a bit of the end
 *      flags is set and nothing waits. The arena chooses its next battle; elsewhere the formation names it.
 *      The party is kept before and given back after. The last program shows the results.
 * Entry: the request at battleRequest. Exit: nothing; game_mode is 1.
 */
void BattleMainLoop(void)
{
    s32 i;
    s32 formation;
    s32 battle;
    s32 could_act;
    s32 left;
    s32 idle;
    void (*start)(void);
    void (*wait)(void);
    void (*setup)(s32);

    for (i = 0; i < 4; i++) {
        savedPartyMembers[i] = savedGame.partyMembers[i];
    }
    formation = battleRequest.battleSceneNumber;
    battle_error = -1;
    battleSetup.battleModeFlags = battleRequest.battleExitFlags;
    mimicActionsLeft = 0;
    battle = 0;
    while (formation != NOTHING) {
        battle++;
        currentBattleFormation = formation;
        battleRequest.battleExitFlags = 0;
        if (battle != 1) {
            start = RunNextBattleEntrance;
            wait = RunBattleAnimations;
            setup = SetupNextBattle;
        } else {
            start = RunBattleEntrance;
            wait = NULL;
            setup = SetupBattle;
        }
        BattleFileLoad(6, LOAD_BUFFER, NULL);
        DiscWait(wait);
        UnpackBinWithClearedEnd(LOAD_BUFFER, OVERLAY);
        setup(formation);
        battleScriptVars.specialBattleFlags &= 0xFFFD;
        for (i = 0; i < UNITS; i++) {
            shown_actors[i].statuses = battleScriptVars.battleActors[i].statuses & STATUS_BITS;
            shown_actors[i].shownStatuses = shown_actors[i].statuses;
            battleWork.actorTimers[i].menuPartsToRefresh |= 0xF;
        }
        start();
        for (i = FIRST_ENEMY; i < UNITS; i++) {
            if (battleScriptVars.battleActors[i].aimBone != NOBODY) {
                SetActorAimBone(i, battleScriptVars.battleActors[i].aimBone);
            }
            battleWork.actorTimers[i].firstDeathEffect = shown_actors[i].deathEffect;
        }
        for (i = 0; i < PARTY; i++) {
            if (battleWork.actorTimers[i].gaugeStep != 0) {
                QueueBattleEvent(TO_MENU, i, 6, 0);
            }
        }
        idle = battleScriptVars.battleEndFlags;      /* nobody reads this value */
        battleScriptVars.battleEndFlags = 0;
        could_act = battleSetup.activeActors;
        RunPendingAnimations();
        do {
            idle = RunActionQueue(battleScriptVars.battleEndFlags & 0x25 ? 1 : 7);
            battleWork.lastQueuedPriority = -1;
            for (i = 0; i < UNITS; i++) {
                shown_actors[i].statuses = battleScriptVars.battleActors[i].statuses & STATUS_BITS;
            }
            RunBattleAnimations();
            ApplyBattleTimePassed();
            RunBattleEvents(TO_RULES);
            while (HandleStatusChanges()) {
            }
            ReturnReservedItems(10);
            for (i = 0; i < PARTY; i++) {
                battleWork.partyActors[i].shownLimitGauge = battleWork.partyActors[i].limitGauge;
            }
            for (i = 0; i < UNITS; i++) {
                shown_actors[i].statuses = battleScriptVars.battleActors[i].statuses & STATUS_BITS;
                shown_actors[i].shownStatuses = shown_actors[i].statuses;
            }
            RunPendingAnimations();
            RunBattleEvents(TO_RULES);
            UpdateTargetMasks();
            CopyHpMpToDisplay();
            if (battleWork.lastQueuedPriority != -1) {
                idle = 0;
            }
            for (i = 0; i < PARTY; i++) {
                if (battleWork.partyActors[i].lastMp != battleScriptVars.battleActors[i].mp) {
                    QueueBattleEvent(TO_MENU, i, 12, 15);
                }
                battleWork.partyActors[i].lastMp = battleScriptVars.battleActors[i].mp;
            }
            battleScriptVars.battleEndFlags &= 0xFFDD;
            if (!(battleSetup.activeActors & ~battleWork.petrifiedActors & 0xF)) {
                battleScriptVars.battleEndFlags |= 0x22;
            } else if (!(battleSetup.activeActors & ~battleWork.petrifiedActors & 0x3F0)) {
                battleScriptVars.battleEndFlags |= 0x20;
            }
            if (battleSetup.battleModeFlags & 2 && savedGame.countdownTime == 0) {
                battleScriptVars.battleEndFlags |= 0x30;
                battleRequest.battleExitFlags |= 2;
                battleSetup.formationFlags &= 0xFFF7;
            }
            if (battleScriptVars.specialBattleFlags & 4 && battleWork.actionQueueWrite[0] == battleWork.actionQueueRead[0]) {
                left = battleSetup.activeActors & could_act & 0x3F0;
                if ((could_act & 0x3F0) != left && left != 0) {
                    if (RunPartySwitchPrompt()) {
                        break;
                    }
                }
                could_act = battleSetup.activeActors;
            }
        } while (!(battleScriptVars.battleEndFlags & 8) && (battleScriptVars.battleEndFlags == 0 || !idle));
        if (battleSetup.battleModeFlags & 0x40 && battleScriptVars.battleEndFlags & 4) {
            battleScriptVars.battleEndFlags = (battleScriptVars.battleEndFlags & 0xFFFB) | 2;
        }
        if (battleScriptVars.battleEndFlags & 0x1E) {
            formation = NOTHING;
        } else {
            formation = battleSetup.nextBattle;
            if (battleSetup.battleModeFlags & 0x40) {
                formation = RunBattleArenaInterval();
            }
        }
    }
    BattleFileLoad(8, LOAD_BUFFER, NULL);
    DiscWait(RunBattleAnimations);
    UnpackBinWithClearedEnd(LOAD_BUFFER, OVERLAY);
    StartLoadedProgram();
    for (i = 0; i < 4; i++) {
        savedGame.partyMembers[i] = savedPartyMembers[i];
    }
    game_mode = 1;
}
