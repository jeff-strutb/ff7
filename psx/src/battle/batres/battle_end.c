/* The end of a battle: the pose, what was won, and the way back to the game. */
#include "ff7.h"
#include "../battle_records.h"

/* battleEndFlags: how the battle came to its end. */
#define LOST 2
#define FLED 4
#define DRIVEN_OFF 8
#define EVENT_END 0x20
#define ARENA_END 0x40
#define NO_SPOILS 0xDE

/* What the game is told of the battle. */
#define EXIT_LOST 1
#define EXIT_FLED 8

#define SHOW_RESULTS 4                  /* the picture that the blank draws for the screens of the results */
#define KEPT_STATUSES 0x1831

extern SceneView sceneView;
extern PartyBattles experience_count;
extern Spoils battle_exp;
extern u8 gil_bonus;
extern u16 battleExitFlags[];
extern volatile s16 blank_picture;
extern u16 victoryPosePending;
extern u16 battleEndMusicPending;

extern void NextProgramLoad(void);
extern s32 CountBits(s32 mask);
extern void InitBattleResults(void);
extern void ClearNewMateria(void);
extern void QueueAnimNote(s32 a, s32 b, s32 c, s32 d);
extern void RunBattleAnimations(void);
extern void GiveMateriaAp(s32 member, s32 ap);
extern void ReturnReservedItems(s16 unit);
extern void RunActorAiScript(s32 unit, s32 script, s32 event);
extern void QueueBattleEvent(s32 queue, s32 unit, s32 job, s32 value);
extern u16 RollEnemyItem(SceneEnemy *enemy, s32 rare, s32 steals, s32 chance);
extern void ShowBattleText(s32 text);
extern void StopBattleSounds(void);
extern void ShowBattleMessage(s16 text);
extern void SaveBattleStateToParty(s32 hp, s32 mp);
extern void SaveLearnedEnemySkills(SavedCharacter *saved, s32 skills);
extern void GiveExpToAbsentMembers(s32 absent);
extern void ResetBattleSpoils(void);
extern void GiveCharacterExp(SavedCharacter *saved, s32 exp, s32 member);
extern u16 UpdateLearnedLimits(SavedCharacter *saved, s32 kills, s32 uses);

/*
 * @routine batres 801B0000 RunBattleEnd
 * WHAT IT DOES: Ends a battle: the last scripts, the victory pose, the experience, AP, gil and items, and the
 *      party as it is saved.
 * HOW: The next program is loaded while the pose is shown, or after it when a pose or its music has to begin
 *      first. Only a battle that was won brings anything. An enemy counts when it was beaten and did not
 *      leave; it drops an item unless one was stolen from it or it was changed into one. Characters who did
 *      not fight get half the experience.
 * Entry: nothing. Exit: nothing.
 */
void RunBattleEnd(void)
{
    BattleItem *line;
    SceneEnemy *scene;
    SavedCharacter *saved;
    Member *member;
    s32 frames;
    s32 won;
    s32 flags;
    s32 result;
    s32 absent;
    s32 hp;
    s32 mp;
    s32 count;
    s32 party;
    s32 waits;
    s32 kind;
    s32 exp;
    s32 skills;
    s32 i;
    s32 j;
    u16 item;

    frames = 0;
    won = 0;
    flags = battleScriptVars.battleEndFlags;
    result = 0;
    absent = savedGame.availableCharacters;
    hp = 0;
    mp = 0;
    for (i = 0; i < UNITS; i++) {
        if (battleScriptVars.battleActors[i].kind != -1) {
            RunActorAiScript(i, 6, 6);
        }
    }
    if (battleScriptVars.specialBattleFlags & 4) {
        party = experience_count.enemyParty;
        for (i = 0; i < ENEMIES; i++) {
            experience_count.enemyHp[party][i] = battleScriptVars.battleActors[i + FIRST_ENEMY].hp;
        }
    }
    if (battleWork.mergedActors) {
        s32 merged = CountBits(battleWork.mergedActors);

        count = 0;
        for (i = 0; i < FIRST_ENEMY; i++) {
            if (battleScriptVars.battleActors[i].kind != -1) {
                hp += battleScriptVars.battleActors[i].hp;
                mp += battleScriptVars.battleActors[i].mp;
                count++;
            }
        }
        hp /= merged;
        mp /= merged;
        if (!count) {
            battleWork.mergedActors = 0;
        }
    }
    if (sceneView.view.battleModeFlags & IN_ARENA) {
        flags |= ARENA_END;
    }
    if (sceneView.view.battleModeFlags & 0x80) {
        flags |= 0x80;
    }
    if (flags & ARENA_END) {
        flags &= ~EVENT_END;
    }
    if (flags & EVENT_END) {
        flags &= ~FLED;
    }
    if (flags & LOST) {
        flags &= ~DRIVEN_OFF;
        if (battleWork.removedActors & 0xF) {
            flags &= ~LOST;
            flags |= DRIVEN_OFF;
        }
    }
    ResetBattleSpoils();
    for (i = 0; i < UNITS; i++) {
        QueueBattleEvent(TO_MENU, i, 4, 0);
    }
    for (i = 0; i < PARTY; i++) {
        sceneView.view.shownActors[i].statuses &= KEPT_STATUSES;
        sceneView.view.shownActors[i].shownStatuses = sceneView.view.shownActors[i].statuses;
    }
    if (!(flags & DRIVEN_OFF)) {
        if (flags & LOST) {
            if (!(flags & ARENA_END)) {
                frames = 30;
                ShowBattleText(8);
                battleEndMusicPending = 1;
            }
        } else if (flags & FLED) {
            if (!(flags & ARENA_END)) {
                frames = 8;
                for (i = 0; i < PARTY; i++) {
                    battleScriptVars.battleActors[i].forcedIdleAnimation = 14;
                }
            }
        } else if (sceneView.view.formationFlags & 8 && !(sceneView.view.battleModeFlags & 0x100)) {
            for (i = 0; i < PARTY; i++) {
                battleScriptVars.battleActors[i].forcedIdleAnimation = 12;
            }
            frames = 49;
            victoryPosePending = 1;
        }
    }
    waits = victoryPosePending | battleEndMusicPending;
    if (!waits) {
        NextProgramLoad();
    }
    for (i = 0; i < frames; i++) {
        RunBattleAnimations();
    }
    while (victoryPosePending | battleEndMusicPending) {
        RunBattleAnimations();
    }
    if (waits) {
        NextProgramLoad();
    }
    if (!(battleScriptVars.specialBattleFlags & 8)) {
        QueueAnimNote(0, 0, 0, 0);
    }
    if (flags & LOST) {
        battleExitFlags[0] |= EXIT_LOST;
    } else if (flags & (FLED | DRIVEN_OFF)) {
        battleExitFlags[0] |= EXIT_FLED;
    }
    for (i = 0; i < ENEMIES; i++) {
        if (battleScriptVars.battleActors[i + FIRST_ENEMY].kind != -1 && !(battleWork.removedActors & 1 << (i + FIRST_ENEMY))) {
            break;
        }
    }
    if (i == ENEMIES) {
        battleExitFlags[0] |= EXIT_FLED;
    }
    for (i = 0; i < 16; i++) {
        RunBattleAnimations();
        ReturnReservedItems(10);
        for (j = 0; j < PARTY; j++) {
            ReturnReservedItems(j);
        }
    }
    ShowBattleMessage(-1);
    for (i = 0; i < BAG; i++) {
        line = &battleItems[i];
        savedGame.itemStock[i] = NOTHING;
        if (line->item != NOTHING) {
            savedGame.itemStock[i] = (line->item & 0x1FF) | (line->count << 9 & ~0x1FF);
        }
    }
    if (!(flags & NO_SPOILS) && !(battleScriptVars.specialBattleFlags & 0x20)) {
        result = SHOW_RESULTS;
        for (i = 0; i < ENEMIES; i++) {
            kind = sceneView.view.formationEnemies[i].enemy;
            if (kind != -1) {
                scene = &battleWork.sceneEnemies[kind];
                if (battleScriptVars.battleActors[i + FIRST_ENEMY].statuses & (DEAD | STONE) &&
                    !(battleWork.removedActors & 1 << (i + FIRST_ENEMY))) {
                    battle_exp.exp += battleScriptVars.battleActors[i + FIRST_ENEMY].exp;
                    battle_exp.gil += battleScriptVars.battleActors[i + FIRST_ENEMY].gil;
                    battle_exp.ap += scene->ap;
                    if (!(battleWork.actorTimers[i + FIRST_ENEMY].flags & 0x11)) {
                        item = RollEnemyItem(scene, 0, 0, 256);
                        if (item != NOTHING) {
                            for (j = 0; j < won; j++) {
                                if (battle_exp.items[j].item == item) {
                                    battle_exp.items[j].count++;
                                    break;
                                }
                            }
                            if (j == won) {
                                battle_exp.items[j].item = item;
                                battle_exp.items[j].count = 1;
                                won++;
                            }
                        }
                    }
                }
            }
        }
        if (gil_bonus) {
            battle_exp.gil = battle_exp.gil * gil_bonus >> 4;
        }
        ClearNewMateria();
        for (i = 0; i < PARTY; i++) {
            for (j = 0; j < CHARACTERS; j++) {
                if (savedGame.partyMembers[i] == savedGame.characterRecords[j].character) {
                    exp = 0;
                    absent &= ~(1 << savedGame.characterRecords[j].character);
                    saved = &savedGame.characterRecords[j];
                    member = &memberBattleRecords[i];
                    if (!(battleScriptVars.battleActors[i].statuses & (DEAD | STONE))) {
                        GiveMateriaAp(i, battle_exp.ap);
                        exp = battle_exp.exp;
                        if (member->expBonus) {
                            exp = (u32)(exp * member->expBonus) >> 4;
                        }
                    }
                    GiveCharacterExp(saved, exp, i);
                    battle_exp.shown[i].limitsLearned =
                        UpdateLearnedLimits(saved, battleWork.partyActors[i].kills, battleWork.partyActors[i].limitUses);
                    skills = battleWork.partyActors[i].knownEnemySkills ^ battleWork.partyActors[i].firstEnemySkills;
                    if (skills) {
                        SaveLearnedEnemySkills(saved, skills);
                    }
                }
            }
        }
        GiveExpToAbsentMembers(absent);
    }
    SaveBattleStateToParty(hp, mp);
    StopBattleSounds();
    blank_picture = result;
    if (blank_picture == SHOW_RESULTS) {
        InitBattleResults();
    }
}
