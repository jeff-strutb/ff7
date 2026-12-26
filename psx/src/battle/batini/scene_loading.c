/* The reading of a battle's scene from the disc. */
#include "ff7.h"
#include "../battle_records.h"

#define SCENE_FILE 7                    /* its number in the battle's table of files */
#define BLOCK 0x2000
#define SECTORS 4                       /* of a block */
#define BLOCKS 64
#define SCENE_BUFFER 0x801C0000
#define SCENES 4                        /* battles that share one scene */
#define ARENA_STAGE 37
#define CAN_RUN 4                       /* formationFlags */
#define NEVER_PRE_EMPTIVE 0x10

/* One scene as it is unpacked: three kinds of enemies and four battles with them. */
typedef struct {
    s16 enemyIds[4];                    /* 0x0000 */
    u8 places[SCENES][0x14];            /* 0x0008 */
    u8 cameras[SCENES][0x30];           /* 0x0058 */
    EnemyPlace enemies[SCENES][ENEMIES]; /* 0x0118 */
    SceneEnemy kinds[3];                /* 0x0298 */
    Attack attacks[32];                 /* 0x04C0 */
    u16 attackIds[32];                  /* 0x0840 */
    u8 attackNames[0x400];              /* 0x0880 */
    u16 formationScripts[0x100];        /* 0x0C80 */
    u16 enemyScripts[0x800];            /* 0x0E80 */
} SceneFile;

extern u8 sceneBlockStarts[];
extern u8 battleAttackTypes[];
extern SceneView sceneView;

extern s32 BattleFileSector(s32 file);
extern void DiscWait(void (*wait)(void));
extern void CopyWords(void *to, void *from, s32 size);
extern u8 BattleRandomByte(void);
extern s32 UnpackGzip(u8 *source, u8 *dest);
extern s32 DiscRead(s32 sector, s32 size, void *to, void (*done)(void));
s32 FindSceneBlock(s32 scene);
s32 RaiseArenaEnemyStat(s32 value);

/*
 * @routine batini 801B23E0 LoadBattleScene
 * WHAT IT DOES: Reads the enemies and the place of a battle.
 * HOW: A block of the file holds several packed scenes behind a table of where each begins. The scene is
 *      unpacked on the stack and its parts are copied to their places. In the arena the place, the camera and
 *      the running are set, and the enemies get twice their HP and a quarter more attack.
 * Entry: the number of the battle, what to run while the disc is read. Exit: nothing.
 */
void LoadBattleScene(s32 battle, void (*wait)(void))
{
    u8 unused[0x100];                   /* the original leaves room for this on the stack */
    SceneFile scene;
    s32 *buffer;
    s32 number;
    s32 block;
    s32 place;
    s32 i;

    buffer = (s32 *)SCENE_BUFFER;
    number = battle / SCENES;
    block = FindSceneBlock(number);
    DiscRead(BattleFileSector(SCENE_FILE) + block * SECTORS, BLOCK, (void *)SCENE_BUFFER, NULL);
    place = number - sceneBlockStarts[block];
    DiscWait(wait);
    place = buffer[place];
    UnpackGzip((u8 *)(buffer + place), (u8 *)&scene);
    place = battle % SCENES;
    CopyWords(sceneView.enemyIds, scene.enemyIds, sizeof(scene.enemyIds));
    CopyWords(&sceneView.view, scene.places[place], sizeof(scene.places[0]));
    CopyWords(sceneView.view.formationCameras, scene.cameras[place], sizeof(scene.cameras[0]));
    CopyWords(sceneView.view.formationEnemies, scene.enemies[place], sizeof(scene.enemies[0]));
    CopyWords(battleWork.sceneEnemies, scene.kinds, sizeof(scene.kinds));
    CopyWords(battleWork.sceneAttacks, scene.attacks, sizeof(scene.attacks));
    CopyWords(battleWork.sceneAttackIds, scene.attackIds, sizeof(scene.attackIds));
    CopyWords(battleWork.sceneAttackNames, scene.attackNames, sizeof(scene.attackNames));
    CopyWords(battleWork.formationAiScripts, scene.formationScripts, sizeof(scene.formationScripts));
    CopyWords(battleWork.enemyAiScripts, scene.enemyScripts, sizeof(scene.enemyScripts));
    if (sceneView.view.battleModeFlags & PRE_EMPTIVE && sceneView.view.formationFlags & NEVER_PRE_EMPTIVE) {
        if (!sceneView.view.battleFormation) {
            sceneView.view.battleFormation = 1;
        }
    }
    battleWork.battleAttackType = battleAttackTypes[sceneView.view.battleFormation];
    if (sceneView.view.battleModeFlags & IN_ARENA) {
        sceneView.view.formationFlags |= CAN_RUN;
        sceneView.view.stage = ARENA_STAGE;
        sceneView.view.openingCamera = (BattleRandomByte() & 3) + 96;
        sceneView.view.runCount = 1;
        for (i = 0; i < 3; i++) {
            battleWork.sceneEnemies[i].hp *= 2;
            battleWork.sceneEnemies[i].attack = RaiseArenaEnemyStat(battleWork.sceneEnemies[i].attack);
            battleWork.sceneEnemies[i].magicAttack = RaiseArenaEnemyStat(battleWork.sceneEnemies[i].magicAttack);
        }
    } else if (sceneView.view.battleModeFlags & CANNOT_RUN) {
        sceneView.view.formationFlags &= ~CAN_RUN;
    }
    if (!(sceneView.view.formationFlags & CAN_RUN)) {
        sceneView.view.battleModeFlags |= CANNOT_RUN;
    }
    battleWork.escapeCounter = sceneView.view.runCount;
    if (battleWork.battleAttackType == 1 || battleWork.battleAttackType == 3) {
        battleWork.escapeCounter = 1;
    }
    battleWork.escapeCounterSeen = battleWork.escapeCounter;
}

/*
 * @routine batini 801B2738 FindSceneBlock
 * WHAT IT DOES: Finds the block of the scene file in which a scene stands.
 * HOW: A table holds the first scene of each of the 64 blocks.
 * Entry: the scene. Exit: the block.
 */
s32 FindSceneBlock(s32 scene)
{
    u32 block;

    for (block = 1; block < BLOCKS; block++) {
        if (scene < sceneBlockStarts[block]) {
            break;
        }
    }
    return block - 1;
}

/*
 * @routine batini 801B2770 RaiseArenaEnemyStat
 * WHAT IT DOES: Raises an attack value of an enemy in the arena by a quarter.
 * HOW: Not above 255.
 * Entry: the value. Exit: the new one.
 */
s32 RaiseArenaEnemyStat(s32 value)
{
    value = value * 125 / 100;
    if (value > 255) {
        value = 255;
    }
    return value;
}
