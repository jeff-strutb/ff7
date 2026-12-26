/* Loading the models of a battle one after the other while the picture goes on. Each load names the routine that
 * takes the file in and starts the next one. */
#include "ff7.h"
#include "battle_rules.h"
#include "battle_picture.h"

#define FROG_SECTOR 30046
#define FROG_SIZE 43008

/* A member's model still to be loaded. */
typedef struct {
    s16 model;                          /* 0x0  200: there is no further one */
    s16 member;                         /* 0x2 */
} ModelToLoad;

extern s32 enemyModelFiles[];
extern s32 partyModelFiles[];
extern ModelToLoad partyModelsToLoad[];
extern u8 partyModelMemory[][0xF000];
extern u8 enemyModelMemory[];
extern u8 frogModelFile[];
extern ModelFile *frogModel;

extern void ChoosePlayerModels(void);

void FinishFirstEnemyModel(void);
void FinishSecondMemberModel(void);
void FinishThirdMemberModel(void);

/*
 * @routine battle 800B38E0 LoadEnemyModels
 * WHAT IT DOES: Starts to load the model of the first kind of enemy.
 * HOW: The routine that takes it in starts the next one.
 * Entry: nothing. Exit: nothing.
 */
void LoadEnemyModels(void)
{
    DiscReadPacked(DISC_FILE(enemyModelFiles, formationShown.modelNumbers[0]), OVERLAY, FinishFirstEnemyModel);
    CheckEffectThread();
}

/*
 * @routine battle 800B3934 FinishThirdEnemyModel
 * WHAT IT DOES: Takes in the model of the third kind of enemy.
 * HOW: First its textures, then the model.
 * Entry: nothing. Exit: nothing; three models are ready. The disc's reader calls it.
 */
void FinishThirdEnemyModel(void)
{
    LoadEnemyTextures(2);
    UnpackEnemyModel(2);
    battleModelsReady = 3;
}

/*
 * @routine battle 800B3968 FinishSecondEnemyModel
 * WHAT IT DOES: Takes in the model of the second kind of enemy and starts to load the third.
 * HOW: The third model begins where the second ends.
 * Entry: nothing. Exit: nothing; two models are ready. The disc's reader calls it.
 */
void FinishSecondEnemyModel(void)
{
    LoadEnemyTextures(1);
    loadedModels[5] = (ModelFile *)(UnpackEnemyModel(1) + (s32)loadedModels[4]);
    battleModelsReady = 2;
    if (formationShown.kindCount >= 3) {
        DiscReadPacked(DISC_FILE(enemyModelFiles, formationShown.modelNumbers[2]), OVERLAY, FinishThirdEnemyModel);
        CheckEffectThread();
    }
}

/*
 * @routine battle 800B3A04 FinishFirstEnemyModel
 * WHAT IT DOES: Takes in the model of the first kind of enemy and starts to load the second.
 * HOW: The second model begins where the first ends.
 * Entry: nothing. Exit: nothing; one model is ready. The disc's reader calls it.
 */
void FinishFirstEnemyModel(void)
{
    loadedModels[3] = (ModelFile *)enemyModelMemory;
    LoadEnemyTextures(0);
    loadedModels[4] = (ModelFile *)(UnpackEnemyModel(0) + (s32)loadedModels[3]);
    battleModelsReady = 1;
    if (formationShown.kindCount >= 2) {
        DiscReadPacked(DISC_FILE(enemyModelFiles, formationShown.modelNumbers[1]), OVERLAY, FinishSecondEnemyModel);
        CheckEffectThread();
    }
}

/*
 * @routine battle 800B3AB8 FinishFirstMemberModel
 * WHAT IT DOES: Takes in the model of the first member of the party and starts to load the next.
 * HOW: Each member has a place of its own in memory. When there is no next member, the party is ready.
 * Entry: nothing. Exit: nothing. The disc's reader calls it.
 */
void FinishFirstMemberModel(void)
{
    loadedModels[partyModelsToLoad[0].member] = (ModelFile *)partyModelMemory[partyModelsToLoad[0].member];
    FinishPartyModel(partyModelsToLoad[0].member);
    ReadMemberWeaponModel(partyModelsToLoad[0].member);
    if (partyModelsToLoad[1].model != NO_MODEL) {
        DiscReadPacked(DISC_FILE(partyModelFiles, partyModelsToLoad[1].model), OVERLAY, FinishSecondMemberModel);
        CheckEffectThread();
    } else {
        battleModelsReady = 3;
    }
}

/*
 * @routine battle 800B3B84 FinishSecondMemberModel
 * WHAT IT DOES: Takes in the model of the second member of the party and starts to load the next.
 * HOW: Each member has a place of its own in memory. When there is no next member, the party is ready.
 * Entry: nothing. Exit: nothing. The disc's reader calls it.
 */
void FinishSecondMemberModel(void)
{
    loadedModels[partyModelsToLoad[1].member] = (ModelFile *)partyModelMemory[partyModelsToLoad[1].member];
    FinishPartyModel(partyModelsToLoad[1].member);
    ReadMemberWeaponModel(partyModelsToLoad[1].member);
    if (partyModelsToLoad[2].model != NO_MODEL) {
        DiscReadPacked(DISC_FILE(partyModelFiles, partyModelsToLoad[2].model), OVERLAY, FinishThirdMemberModel);
        CheckEffectThread();
    } else {
        battleModelsReady = 3;
    }
}

/*
 * @routine battle 800B3C50 FinishThirdMemberModel
 * WHAT IT DOES: Takes in the model of the third member of the party.
 * HOW: Like the two before it, but nothing is left to load.
 * Entry: nothing. Exit: nothing; the party is ready. The disc's reader calls it.
 */
void FinishThirdMemberModel(void)
{
    loadedModels[partyModelsToLoad[2].member] = (ModelFile *)partyModelMemory[partyModelsToLoad[2].member];
    FinishPartyModel(partyModelsToLoad[2].member);
    ReadMemberWeaponModel(partyModelsToLoad[2].member);
    battleModelsReady = 3;
}

/*
 * @routine battle 800B3CD0 FinishFrogTextures
 * WHAT IT DOES: Takes in the textures of the frog and starts to load the first member of the party.
 * HOW: The frog's model itself is part of the battle program.
 * Entry: nothing. Exit: nothing. The disc's reader calls it.
 */
void FinishFrogTextures(void)
{
    EffectTexturesLoad(OVERLAY, 0, 0, 0);
    DiscReadPacked(DISC_FILE(partyModelFiles, partyModelsToLoad[0].model), OVERLAY, FinishFirstMemberModel);
    CheckEffectThread();
}

/*
 * @routine battle 800B3D38 StartLoadingPartyModels
 * WHAT IT DOES: Starts to load the models of the party.
 * HOW: Chooses the model of each member, then loads the frog's textures; what follows is a chain of loads.
 * Entry: nothing. Exit: nothing.
 */
void StartLoadingPartyModels(void)
{
    ChoosePlayerModels();
    frogModel = (ModelFile *)frogModelFile;
    DiscReadPacked(FROG_SECTOR, FROG_SIZE, OVERLAY, FinishFrogTextures);
    CheckEffectThread();
}
