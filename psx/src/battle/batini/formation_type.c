/* The kind of attack a battle starts with, and what it means for rows and facing. */
#include "ff7.h"
#include "../battle_records.h"

#define LEFT_BEHIND 2                   /* flags: stands in the last of the three groups */
#define BACK_ROW 0x40
#define TURNED 0x80
#define SILENT_BATTLE 982               /* this one begins without its text */

/* The ways a battle begins. */
#define NORMAL 0
#define PRE_EMPTIVE_ATTACK 1
#define BACK_ATTACK 2
#define PINCERED 4

extern SceneView sceneView;
extern u8 battleAttackTypeTexts[];

extern void ShowBattleText(s32 text);

/*
 * @routine batini 801B19AC ApplyBattleFormationType
 * WHAT IT DOES: Shows how the battle begins and sets rows, facing and the three groups on the screen.
 * HOW: Normally the party stands on one side and the enemies on the other. In a pincer attack the party is in
 *      the middle with the enemies around it. In a side attack the enemies are in the middle, between the
 *      second member and the others. A back attack changes the rows over, the later kinds put all in front.
 * Entry: nothing. Exit: the targetGroups, the units' flags.
 */
void ApplyBattleFormationType(void)
{
    s32 enemies;
    s32 party;
    s32 firstSide;
    s32 text;
    s32 back;
    s32 i;
    u16 turned;
    u16 groups[3];

    enemies = battleScriptVars.enemyActorMask;
    party = battleScriptVars.partyActorMask;
    firstSide = 5;
    if (sceneView.view.battleFormation == 7) {
        firstSide = ~firstSide;
    }
    text = battleAttackTypeTexts[battleWork.battleAttackType];
    if (text != NOBODY && battleScriptVars.battleFormationNumber != SILENT_BATTLE) {
        ShowBattleText(text);
    }
    turned = 0;
    groups[0] = 0;
    groups[1] = 0;
    groups[2] = 0;
    switch (battleWork.battleAttackType) {
    case NORMAL:
        turned = enemies;
    case PRE_EMPTIVE_ATTACK:
        groups[0] = party;
        groups[1] = enemies;
        break;
    case BACK_ATTACK:
        turned = party;
        groups[0] = enemies;
        groups[1] = party;
        break;
    case PINCERED:
        groups[1] = party;
        for (i = 0; i < ENEMIES; i++) {
            if (enemies & 1 << (i + FIRST_ENEMY)) {
                groups[battleScriptVars.battleActors[i + FIRST_ENEMY].flags & LEFT_BEHIND ? 2 : 0] |= 1 << (i + FIRST_ENEMY);
            }
        }
        turned = groups[2] | (party & 2);
        if (battleScriptVars.battleFormationNumber == SILENT_BATTLE) {
            turned &= ~party;
        }
        break;
    default:
        groups[0] = party & firstSide;
        groups[1] = enemies;
        groups[2] = party & ~firstSide;
        turned = groups[2];
        for (i = 0; i < ENEMIES; i++) {
            if (enemies & 1 << (i + FIRST_ENEMY) && sceneView.view.formationEnemies[i].placeZ >= 0) {
                turned |= 1 << (i + FIRST_ENEMY);
            }
        }
        break;
    }
    for (i = 0; i < UNITS; i++) {
        battleScriptVars.battleActors[i].flags &= ~(LEFT_BEHIND | TURNED);
        if (groups[2] & 1 << i) {
            battleScriptVars.battleActors[i].flags |= LEFT_BEHIND;
        }
        if (turned & 1 << i) {
            battleScriptVars.battleActors[i].flags |= TURNED;
        }
    }
    for (i = 0; i < PARTY; i++) {
        back = battleScriptVars.battleActors[i].flags & BACK_ROW ? 1 : 0;
        switch (battleWork.battleAttackType) {
        case NORMAL:
        case PRE_EMPTIVE_ATTACK:
            break;
        case BACK_ATTACK:
            back = !back;
            battleScriptVars.battleActors[i].flags ^= BACK_ROW;
            break;
        default:
            back = 0;
            battleScriptVars.battleActors[i].flags &= ~BACK_ROW;
            break;
        }
        sceneView.view.shownActors[i].backRow = back;
    }
    sceneView.view.targetGroups[0] = groups[0];
    sceneView.view.targetGroups[1] = groups[1];
    sceneView.view.targetGroups[2] = groups[2];
}
