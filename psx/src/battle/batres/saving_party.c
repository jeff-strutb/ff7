/* What a battle leaves in the saved characters. */
#include "ff7.h"
#include "../battle_records.h"

#define SEVENS 7777
#define NO_LIMIT 127
#define ENEMY_SKILL 7                   /* the kind of that materia */

extern SceneView sceneView;
extern Spoils battle_exp;
/* The party as it was before the battle. */
extern u8 savedPartyMembers[];

extern void ResetExpGauges(s32 hidden);
extern s32 GetCharacterLimitAttack(s32 character, s32 place);
extern void GiveCharacterExp(SavedCharacter *saved, s32 exp, s32 member);

/*
 * @routine batres 801B09C0 SaveBattleStateToParty
 * WHAT IT DOES: Writes the party's HP, MP, limit gauge and lasting statuses back to the saved characters.
 * HOW: Adds the AP to the count of the whole game, which is kept byte by byte. Members that were joined into
 *      one each get the share given. 7777 HP become 1. One battle of the story teaches Cloud all his limits.
 *      After the arena the fighter's record from before goes back.
 * Entry: the share of HP and of MP. Exit: nothing.
 */
void SaveBattleStateToParty(s32 sharedHp, s32 sharedMp)
{
    SavedCharacter *saved;
    SavedCharacter *before;
    s32 total;
    s32 character;
    s32 fighter;
    s32 hp;
    s32 mp;
    s32 i;
    s32 j;
    s32 k;
    u32 at;

    for (at = 0; at < 4; at++) {
        ((u8 *)&total)[at] = savedGame.apWon[at];
    }
    total += battle_exp.ap;
    for (at = 0; at < 4; at++) {
        savedGame.apWon[at] = ((u8 *)&total)[at];
    }
    for (i = 0; i < PARTY; i++) {
        hp = battleScriptVars.battleActors[i].hp;
        mp = battleScriptVars.battleActors[i].mp;
        character = savedPartyMembers[i];
        if (battleWork.mergedActors & 1 << i) {
            hp = sharedHp;
            mp = sharedMp;
        }
        if (hp == SEVENS) {
            hp = 1;
        }
        for (j = 0; j < CHARACTERS; j++) {
            saved = &savedGame.characterRecords[j];
            if (character == saved->character) {
                saved->hp = hp;
                saved->mp = mp;
                saved->limitGauge = battleWork.partyActors[i].limitGauge;
                saved->statusFlags = battleScriptVars.battleActors[i].statuses & (SAD | FURIOUS);
                if (battleScriptVars.specialBattleFlags & 0x10 && !saved->character) {
                    for (k = 0; k < LIMITS; k++) {
                        if (GetCharacterLimitAttack(character, k) != NO_LIMIT) {
                            saved->limitsLearned |= 1 << k;
                        }
                    }
                    saved->limitLevel = 4;
                    saved->limitGauge = 0;
                }
                break;
            }
        }
    }
    if (sceneView.view.battleModeFlags & IN_ARENA) {
        fighter = arenaSavedCharacter.character;
        for (j = 0; j < CHARACTERS; j++) {
            if (fighter == savedGame.characterRecords[j].character) {
                saved = &savedGame.characterRecords[j];
                before = &arenaSavedCharacter;
                *saved = *before;
                break;
            }
        }
    }
}

/*
 * @routine batres 801B0C74 SaveLearnedEnemySkills
 * WHAT IT DOES: Writes enemy skills learned in the battle into a character's materia.
 * HOW: Every materia of that kind in the weapon and the armour gets them, where others keep their AP.
 * Entry: the character's record, a bit for each skill. Exit: nothing.
 */
void SaveLearnedEnemySkills(SavedCharacter *saved, s32 skills)
{
    s32 materia;
    s32 i;

    skills <<= 8;
    for (i = 0; i < 8; i++) {
        materia = saved->weaponMateria[i] & 0xFF;
        if (materia != NOBODY && (materia_records[materia].kind & 0xF) == ENEMY_SKILL) {
            saved->weaponMateria[i] |= skills;
        }
        materia = saved->armorMateria[i] & 0xFF;
        if (materia != NOBODY && (materia_records[materia].kind & 0xF) == ENEMY_SKILL) {
            saved->armorMateria[i] |= skills;
        }
    }
}

/*
 * @routine batres 801B0D14 GiveExpToAbsentMembers
 * WHAT IT DOES: Gives the characters who did not fight half of the experience.
 * HOW: What their most HP and MP rise by is added to what they have, unless they are at 0 HP.
 * Entry: a bit for each character that is available and was not in the party. Exit: nothing.
 */
void GiveExpToAbsentMembers(s32 absent)
{
    SavedCharacter *saved;
    s32 character;
    s32 baseHp;
    s32 baseMp;
    s32 i;

    for (i = 0; i < CHARACTERS; i++) {
        character = savedGame.characterRecords[i].character;
        if ((u32)character < PLAYABLE && absent & 1 << character) {
            saved = &savedGame.characterRecords[i];
            baseHp = saved->baseHp;
            baseMp = saved->baseMp;
            GiveCharacterExp(saved, battle_exp.exp / 2, -1);
            if (saved->hp) {
                if (saved->baseHp > baseHp) {
                    saved->hp += saved->baseHp - baseHp;
                }
                if (saved->baseMp > baseMp) {
                    saved->mp += saved->baseMp - baseMp;
                }
            }
        }
    }
}

/*
 * @routine batres 801B0E20 ResetBattleSpoils
 * WHAT IT DOES: Empties what a battle brings in, before it is counted.
 * HOW: Also tells the screen of the results which places of the party are empty.
 * Entry: nothing. Exit: nothing.
 */
void ResetBattleSpoils(void)
{
    s32 hidden;
    s32 i;

    hidden = 0;
    battle_exp.exp = 0;
    battle_exp.ap = 0;
    battle_exp.gil = 0;
    for (i = 0; i < 4; i++) {
        battle_exp.items[i].item = -1;
        battle_exp.items[i].taken = 0;
    }
    for (i = 0; i < PARTY; i++) {
        battle_exp.shown[i].limitsLearned = 0;
        battle_exp.shown[i].level = 0;
    }
    for (i = 0; i < PARTY; i++) {
        if (savedGame.partyMembers[i] == NOBODY) {
            hidden |= 1 << i;
        }
    }
    ResetExpGauges(hidden);
}
