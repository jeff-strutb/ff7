#include "game.h"

/* WHAT IT DOES: Loads the scene of a battle: its three kinds of enemies, their attacks and
 *      scripts, and the one formation of four that is wanted.
 * HOW: Works in three steps, so that it can wait between frames. The first finds the block of 8
 *      KB in scene.bin that holds the scene and reads it. The second calls the given routine
 *      until the battle animations are done, or is passed over without one. The third unpacks
 *      the scene and copies its parts to their places. A formation is one of the four of its
 *      scene. When the battle allows a first strike and the formation has the flag for it, the
 *      party strikes first. In the arena the stage is number 37, the opening camera is one of
 *      96 to 99 by chance, the enemies have twice their HP, and their strength and magic grow
 *      by a quarter. When flag 4 of the formation is clear, or the battle forbids it, the party
 *      can not run away. After a first strike or an attack of kind 3 the escape counter is 1.
 * Entry: the number of the battle, and a routine to run while waiting, or 0.
 * Exit: nothing; sceneLoadDone is set when all is in place. */
/* @implements 0x005D0FC0 ff7 LoadBattleScene */
void LoadBattleScene(int battle, int waitRoutineArg)
{
    int theSavedFolder[51];
    int myEnemyKind;
    int sceneData[2];
    int oneSetups[20];
    int cameras[48];
    int enemy_places_room[96];
    int curEnemyRecords[138];
    int attackRecords[224];
    int myAttackIds[16];
    int attackNames[256];
    int ownFormationScripts[128];
    int enemyScripts[1024];
    int *theBlock;
    int blockNumber;
    int size;
    int sceneNumberNow;

    switch (sceneLoadStep) {
    case 0:
        sceneNumberNow = battle / 4;
        blockNumber = FindSceneBlock(sceneNumberNow);
        EnterBattleDataDir(theSavedFolder);
        LoadFilePart(sceneFileName, blockNumber << 13, 0x2000, (int *)&battleFileData, 0);
        LeaveBattleDataDir(theSavedFolder);
        sceneLoadIndex = sceneNumberNow - sceneBlockFirsts[blockNumber];
        sceneLoadStep = 1;
    case 1:
        if (waitRoutineArg) {
            ((int (*)())waitRoutineArg)();
            if (animationsDone) {
                animationsDone = 0;
                sceneLoadStep = 2;
            }
            break;
        }
        sceneLoadStep = 2;
    case 2:
        theBlock = (int *)battleFileData;
        sceneLoadIndex = theBlock[sceneLoadIndex];
        size = UnpackGzip((u8 *)((int)theBlock + sceneLoadIndex * 4), (u8 *)sceneData);
        FreeMemory((int)battleFileData, "C:\\FF7\\src\\Battle\\yama\\inits.cpp", 154);
        battleFileData = 0;
        sceneLoadIndex = battle % 4;
        CopyWords((int *)&sceneEnemyIds[0], sceneData, 8);
        CopyWords((int *)&battleSetup, (int *)((int)oneSetups + sceneLoadIndex * 20), 20);
        CopyWords((int *)&formationCameras[0].eyeX, (int *)((int)cameras + sceneLoadIndex * 48), 48);
        CopyWords((int *)&formationEnemies[0].enemy, (int *)((int)enemy_places_room + sceneLoadIndex * 96), 96);
        CopyWords((int *)sceneEnemies, curEnemyRecords, 552);
        CopyWords((int *)sceneAttacks, attackRecords, 896);
        CopyWords((int *)&sceneAttackIds[0], myAttackIds, 64);
        CopyWords((int *)sceneAttackNames, attackNames, 0x400);
        CopyWords((int *)formationAiScripts, ownFormationScripts, 512);
        CopyWords((int *)enemyAiScripts, enemyScripts, 0x1000);
        if (battleModeFlags & 4 && (formationFlags & 0x10 && !battleFormation)) {
            battleFormation = 1;
        }
        battleAttackType = battleAttackTypes[battleFormation];
        if (battleModeFlags & 0x40) {
            formationFlags |= 4;
            battleSetup = 37;
            openingCamera = (BattleRandomByte() & 3) + 96;
            formationEscapeCounter = 1;
            for (myEnemyKind = 0; myEnemyKind < 3; myEnemyKind++) {
                sceneEnemyStats[myEnemyKind].maxHp *= 2;
                sceneEnemyStats[myEnemyKind].strength = RaiseArenaEnemyStat(sceneEnemyStats[myEnemyKind].strength);
                sceneEnemyStats[myEnemyKind].magic = RaiseArenaEnemyStat(sceneEnemyStats[myEnemyKind].magic);
            }
        } else if (battleModeFlags & 8) {
            formationFlags &= 0xfffb;
        }
        if (!(formationFlags & 4)) {
            battleModeFlags |= 8;
        }
        escapeCounter = formationEscapeCounter;
        if (battleAttackType == 1 || battleAttackType == 3) {
            escapeCounter = 1;
        }
        escapeCounterSeen = escapeCounter;
        sceneLoadStep = 0;
        sceneLoadDone = 1;
        break;
    default:
        sceneLoadStep = 0;
        sceneLoadDone = 1;
    }
}

/* WHAT IT DOES: Finds the block of scene.bin that holds a scene.
 * HOW: Goes through the 64 first scene numbers until one is higher than the scene wanted, and
 *      takes the block before it.
 * Entry: the number of the scene.
 * Exit: the number of the block. */
/* @implements 0x005D1419 ff7 FindSceneBlock */
int FindSceneBlock(int scene)
{
    u32 block;
    int found;

    for (block = 1; block < 64; block++) {
        if (scene < sceneBlockFirsts[block]) {
            break;
        }
    }
    found = block - 1;
    return found;
}

/* WHAT IT DOES: Raises a strength or magic value of an enemy for the arena.
 * HOW: Gives five quarters of the value, but not more than 255.
 * Entry: the value.
 * Exit: the raised value. */
/* @implements 0x005D145B ff7 RaiseArenaEnemyStat */
int RaiseArenaEnemyStat(int stat)
{
    stat = stat * 125 / 100;
    if (stat > 255) {
        stat = 255;
    }
    return stat;
}
