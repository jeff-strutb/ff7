#include "game.h"

/* WHAT IT DOES: Brings the first battle onto the screen, one step in each frame.
 * HOW: First it restores the tables of the party's places from their copies, makes the 3D
 *      state, reads the formation, loads the stage and starts the shaded bands. Then it waits
 *      for the change of screen, opens the battle menu and loads the models of the enemies. The
 *      enemies fade in and the party's models are loaded. When they are ready the party fades
 *      in too. The entrance ends when its 61 frames are over.
 * Entry: nothing.
 * Exit: nothing; the step and the show state are moved on, and the end is marked. */
/* @implements 0x00429A30 ff7 RunBattleEntrance */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void RunBattleEntrance(void)
{
    int enemy;

    switch ((u32)entranceStep) {
    case 0:
        memcpy(&partyPlaces[0].placeX, (const void *)partyPlacesOriginal, 162);
        memcpy(&pairPlaces[0].placeX, (const void *)pairPlacesOriginal, 108);
        memcpy(&partyTurns[0].turn, (const void *)partyTurnsOriginal, 54);
        memcpy(&pairTurns[0].turn, (const void *)pairTurnsOriginal, 36);
        ClearAnimationHolds();
        battleResources = CreateBattle3d();
        battleOrderingTable = (int)battleDrawBufferFirst;
        drawBufferStart = 0;
        drawBufferIndex = drawBufferStart;
        battleViewDistance = 512;
        LoadStageAndCameras();
        SetupStageMatrices();
        battleMenuBackBlue = 0;
        battleMenuBackGreen = battleMenuBackBlue;
        battleMenuBackRed = battleMenuBackGreen;
        SetBattleMenuBackground();
        ResetBattleShow();
        StartRecordCamera();
        StartDrawTask((int)CloseScreenBandsTask);
        DrawBattleShowFrame();
        entranceStep = 1;
        break;
    case 1:
        DrawBattleShowFrame();
        entranceStep = 2;
        break;
    case 2:
        if (screenChangeStep) {
            return;
        }
        OpenBattleMenuAtStart();
        entranceStep = 3;
    case 3:
        switch ((u32)battleShowState) {
        case 0:
            entranceFramesLeft = 61;
            LoadEnemyModels();
            DrawBattleShowFrame();
            battleShowState = 1;
            break;
        case 1:
            DrawBattleShowFrame();
            if (enemyKindCount == battleModelsReady && !effectLoadRunning) {
                StartLoadingPartyModels();
                PlaceEnemyActorsAtStart();
                battleShowState = 6;
            }
            break;
        case 6:
            DrawBattleShowFrame();
            PrepareEnemyActors();
            for (enemy = 4; enemy < enemyCount + 4; enemy++) {
                battleActorStates[enemy].requestFlags = battleActorStates[enemy].requestFlags | 4;
            }
            battleShowState = 2;
            break;
        case 2:
            DrawBattleShowFrame();
            if (battleModelsReady == 3 && !effectLoadRunning) {
                PreparePartyActors();
                battleActorStates[0].requestFlags = battleActorStates[0].requestFlags | 4;
                secondActorChangeFlags = secondActorChangeFlags | 4;
                thirdActorChangeFlags = thirdActorChangeFlags | 4;
                battleShowState = 3;
            }
            break;
        case 3:
            DrawBattleShowFrame();
            if (!entranceFramesLeft) {
                battleShowState = 4;
                entranceDone = 1;
                entranceStep = 0;
            }
            break;
        default:
            entranceDone = 1;
            entranceStep = 0;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Brings the next battle of a row onto the screen while the party stays.
 * HOW: Takes the old enemies off, reads the new formation and starts camera movement 84. It
 *      waits until no enemy has a size of its own any more and puts the enemy slots back at
 *      their places. Then it loads the new enemies and lets them fade in. The entrance ends
 *      when its 30 frames are over.
 * Entry: nothing.
 * Exit: nothing; the step and the show state are moved on, and the end is marked. */
/* @implements 0x00429CFA ff7 RunNextBattleEntrance */
void RunNextBattleEntrance(void)
{
    int enemy;

    switch ((u32)nextEntranceStep) {
    case 0:
        battleShowState = 5;
        for (enemy = 4; enemy < 10; enemy++) {
            battleActorStates[enemy].displayFlags = battleActorStates[enemy].displayFlags | 0x40;
            battleActorStates[enemy].displayFlags = battleActorStates[enemy].displayFlags & ~0x80;
        }
        CancelBattlePause();
        ReadBattleFormation();
        animRecords[animRecordPlace].camera = 0xfffe;
        openingMovement = 84;
        StartRecordCamera();
        victoryShown = 0;
        escapeShown = victoryShown;
        defeatShown = escapeShown;
        oldEnemiesLeft = 1;
        nextEntranceStep = 1;
    case 1:
        if (oldEnemiesLeft) {
            oldEnemiesLeft = 1;
            if (!(firstEnemyVisualFlags & 0x20) && (!(secondEnemyVisualFlags & 0x20) && (!(thirdEnemyVisualFlags & 0x20) && (!(fourthEnemyVisualFlags & 0x20) && (!(fifthEnemyVisualFlags & 0x20) && !(sixthEnemyVisualFlags & 0x20)))))) {
                oldEnemiesLeft = 0;
            }
            DrawBattleShowFrame();
            break;
        }
        nextEntranceStep = 2;
    case 2:
        for (enemy = 4; enemy < 10; enemy++) {
            ResetActorPlace(enemy);
        }
        battleShowState = 7;
        nextEntranceStep = 3;
    case 3:
        switch ((u32)battleShowState) {
        case 7:
            entranceFramesLeft = 30;
            LoadEnemyModels();
            DrawBattleShowFrame();
            battleShowState = 8;
            break;
        case 8:
            DrawBattleShowFrame();
            if (enemyKindCount == battleModelsReady && !effectLoadRunning) {
                PlaceEnemyActorsAtStart();
                battleShowState = 9;
            }
            break;
        case 9:
            DrawBattleShowFrame();
            PrepareEnemyActors();
            for (enemy = 4; enemy < enemyCount + 4; enemy++) {
                battleActorStates[enemy].requestFlags = battleActorStates[enemy].requestFlags | 4;
            }
            battleShowState = 10;
            break;
        case 10:
            DrawBattleShowFrame();
            if (!entranceFramesLeft) {
                battleShowState = 4;
                nextEntranceStep = 0;
                entranceDone = 1;
            }
            break;
        default:
            nextEntranceStep = 0;
            entranceDone = 1;
        }
    }
}

/* WHAT IT DOES: Hands the size and the background colour of the battle screen to the menu.
 * HOW: Passes 320 by 240, the view distance and three colour bytes. The routine it calls does
 *      nothing with them.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00429FDA ff7 SetBattleMenuBackground */
void SetBattleMenuBackground(void)
{
    BattleStageHeader *stageHeader;

    stageHeader = GetStageHeader((int *)battleResources);
    SetBattleMenuScreen(320, 240, battleViewDistance, battleMenuBackRed, battleMenuBackGreen, battleMenuBackBlue);
}

/* WHAT IT DOES: Opens the battle menu when the battle screen is there.
 * HOW: Sets the rate of the menu to 4, resets the menu, asks for its first window and notes
 *      that the battle is shown.
 * Entry: nothing.
 * Exit: nothing; the menu is ready and the change of screen has reached step 2. */
/* @implements 0x0042A021 ff7 OpenBattleMenuAtStart */
void OpenBattleMenuAtStart(void)
{
    battleMenuRate = 4;
    SetBattleMenuRate(battleMenuRate);
    InitBattleMenu();
    OpenBattleWindow(-1, -1, 0);
    screenChangeStep = 2;
}

/* WHAT IT DOES: Loads the stage of the battle and the camera scripts for the way the two sides
 *      stand.
 * HOW: Reads the formation first. The camera file is one of three, chosen by the formation. It
 *      is read from the folder of the battle data.
 * Entry: nothing.
 * Exit: nothing; the camera file and the stage are in memory. */
/* @implements 0x0042A057 ff7 LoadStageAndCameras */
void LoadStageAndCameras(void)
{
    int stageNumber;
    int oldFolder[51];
    int sceneNumber;

    sceneNumber = battleSceneNumber;
    ReadBattleFormation();
    EnterBattleDataDir(oldFolder);
    LoadFilePart((void *)cameraFileNames[shownFormation], 0, 0, (int *)&battleCameraFile, 0);
    LeaveBattleDataDir(oldFolder);
    stageNumber = (int)((void *)battleSetup);
    LoadBattleStage(0, stageNumber, (int *)battleResources);
}

/* WHAT IT DOES: Gives the number of the enemy that belongs to one of the loaded enemy models.
 * HOW: Takes 20 off the kept model number, since the models of the party come first.
 * Entry: which of the three kinds of enemies.
 * Exit: the number of the enemy. */
/* @implements 0x0042A0DB ff7 GetEnemyModelNumber */
int GetEnemyModelNumber(int enemyKind)
{
    return enemyModelNumbers[enemyKind] - 20;
}

/* WHAT IT DOES: Loads the models of all kinds of enemies in the formation.
 * HOW: Frees the old model of each kind and takes it from the actors that used it before it
 *      loads the new one.
 * Entry: nothing.
 * Exit: nothing; the enemy models are in the list of loaded models. */
/* @implements 0x0042A0ED ff7 LoadEnemyModels */
void LoadEnemyModels(void)
{
    int actor;
    GraphicsLoadOptions *loadOptions;
    int enemyKind;
    int modelOptionData[17];
    int ownModel;
    ModelLoadOptions *options;
    int ownLoadOptionData[29];

    options = (ModelLoadOptions *)modelOptionData;
    loadOptions = (GraphicsLoadOptions *)ownLoadOptionData;
    InitModelOptions(options);
    InitLoadOptions(loadOptions);
    for (enemyKind = 0; enemyKind < enemyKindCount; enemyKind++) {
        for (actor = 4; actor < 10; actor++) {
            if (enemyModels[enemyKind] == battleActorStates[actor].model) {
                battleActorStates[actor].model = 0;
            }
        }
        ownModel = enemyModels[enemyKind];
        if (ownModel) {
            FreeBattleModel((int *)ownModel);
            enemyModels[enemyKind] = 0;
        }
        ownModel = LoadEnemyModel(0, GetEnemyModelNumber(enemyKind), options, loadOptions);
        if (ownModel) {
            enemyModels[enemyKind] = ownModel;
        }
    }
    CheckEffectThread();
    FinishFirstEnemyModel();
}

/* WHAT IT DOES: Counts the first enemy model as ready and goes on with the second.
 * HOW: Goes on only when the formation has more than one kind of enemy.
 * Entry: nothing.
 * Exit: nothing; the number of ready models is set. */
/* @implements 0x0042A232 ff7 FinishFirstEnemyModel */
void FinishFirstEnemyModel(void)
{
    VisitEnemiesAfterLoad(0);
    battleModelsReady = 1;
    if (enemyKindCount > 1) {
        CheckEffectThread();
        FinishSecondEnemyModel();
    }
}

/* WHAT IT DOES: Counts the second enemy model as ready and goes on with the third.
 * HOW: Goes on only when the formation has more than two kinds of enemies.
 * Entry: nothing.
 * Exit: nothing; the number of ready models is set. */
/* @implements 0x0042A25E ff7 FinishSecondEnemyModel */
void FinishSecondEnemyModel(void)
{
    VisitEnemiesAfterLoad(1);
    battleModelsReady = 2;
    if (enemyKindCount > 2) {
        CheckEffectThread();
        FinishThirdEnemyModel();
    }
}

/* WHAT IT DOES: Counts the third enemy model as ready.
 * HOW: Sets the number of ready models to 3.
 * Entry: nothing.
 * Exit: nothing; the number of ready models is set. */
/* @implements 0x0042A28A ff7 FinishThirdEnemyModel */
void FinishThirdEnemyModel(void)
{
    VisitEnemiesAfterLoad(2);
    battleModelsReady = 3;
}

/* WHAT IT DOES: Loads a party model into its place in the list of loaded models.
 * HOW: Frees the model that was there first. The search for actors that still use it comes
 *      after the place was emptied, so it only finds actors that have no model.
 * Entry: 1 for a model without weapons, 1 for a part of the animations only, the place in the
 *        list, and the name of the file.
 * Exit: the model, or 0 when it could not be loaded. */
/* @implements 0x0042A2A0 ff7 ReloadPartyModel */
int ReloadPartyModel(int withoutWeaponArg, int fewAnimationsArg, int slot, int fileName)
{
    int member;
    GraphicsLoadOptions *loadOptions;
    int modelOptionData[17];
    int ownModel;
    ModelLoadOptions *options;
    int ownLoadOptionData[29];

    ownModel = 0;
    options = (ModelLoadOptions *)modelOptionData;
    loadOptions = (GraphicsLoadOptions *)ownLoadOptionData;
    InitModelOptions(options);
    InitLoadOptions(loadOptions);
    options->withoutWeapon = withoutWeaponArg;
    options->fewAnimations = fewAnimationsArg;
    if (loadedModels[slot]) {
        FreeBattleModel((int *)loadedModels[slot]);
        loadedModels[slot] = 0;
        for (member = 0; member < 3; member++) {
            if (loadedModels[slot] == battleActorStates[member].model) {
                battleActorStates[member].model = 0;
            }
        }
    }
    ownModel = LoadPlayerModel(0, slot, options, loadOptions, fileName);
    if (ownModel) {
        loadedModels[slot] = ownModel;
    }
    return ownModel;
}

/* WHAT IT DOES: Loads a party model with all its animations.
 * HOW: Passes its values on.
 * Entry: 1 for a model without weapons, the place in the list, and the name of the file.
 * Exit: nothing; the model is in the list. */
/* @implements 0x0042A3B1 ff7 LoadPartyModel */
void LoadPartyModel(int withoutWeapon, int slot, char *fileName)
{
    ReloadPartyModel(withoutWeapon, 0, slot, (int)fileName);
}

/* WHAT IT DOES: Begins to load the models of the party.
 * HOW: Chooses the three models and loads the frog first, into place 6.
 * Entry: nothing.
 * Exit: nothing; the models are loaded one after the other. */
/* @implements 0x0042A3CC ff7 StartLoadingPartyModels */
void StartLoadingPartyModels(void)
{
    ChoosePlayerModels();
    frogModel = 0;
    LoadPartyModel(1, 6, "FROG.DAT");
    CheckEffectThread();
    GoOnLoadingPartyModels();
}

/* WHAT IT DOES: Goes on with the party's own models after the frog.
 * HOW: Moves the queue of loads on and calls the routine for the first member.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0042A3FB ff7 GoOnLoadingPartyModels */
void GoOnLoadingPartyModels(void)
{
    CheckEffectThread();
    LoadFirstPartyModels();
}

/* WHAT IT DOES: Loads the models of the first two party members, in the order of their model
 *      numbers.
 * HOW: When there is no second model, number 200, the party is ready at once.
 * Entry: nothing.
 * Exit: nothing; the models are in the list, or the number of ready models is 3. */
/* @implements 0x0042A40A ff7 LoadFirstPartyModels */
void LoadFirstPartyModels(void)
{
    int secondPlace;
    int secondFile;
    int first;
    int thisFirstFile;

    first = 0;
    thisFirstFile = playerModelFiles[playerModelOrder[first].model];
    LoadPartyModel(0, playerModelOrder[first].partySlot, (char *)thisFirstFile);
    FinishPartyModel(playerModelOrder[0].partySlot);
    if (playerModelOrderNext[0].model != 200) {
        CheckEffectThread();
        secondPlace = 1;
        secondFile = playerModelFiles[playerModelOrder[secondPlace].model];
        LoadPartyModel(0, playerModelOrder[secondPlace].partySlot, (char *)secondFile);
        LoadThirdPartyModel();
    } else {
        battleModelsReady = 3;
    }
}

/* WHAT IT DOES: Finishes the second party member and loads the model of the third.
 * HOW: When there is no third model, number 200, the party is ready at once.
 * Entry: nothing.
 * Exit: nothing; the model is in the list, or the number of ready models is 3. */
/* @implements 0x0042A4B2 ff7 LoadThirdPartyModel */
void LoadThirdPartyModel(void)
{
    int place;
    int fileName;

    FinishPartyModel(playerModelOrderNext[0].partySlot);
    if (thirdPartyModel != 200) {
        CheckEffectThread();
        place = 2;
        fileName = playerModelFiles[playerModelOrder[place].model];
        LoadPartyModel(0, playerModelOrder[place].partySlot, (char *)fileName);
        FinishPartyModels();
    } else {
        battleModelsReady = 3;
    }
}

/* WHAT IT DOES: Finishes the third party member and counts the party as ready.
 * HOW: Sets the number of ready models to 3.
 * Entry: nothing.
 * Exit: nothing; the number of ready models is set. */
/* @implements 0x0042A524 ff7 FinishPartyModels */
void FinishPartyModels(void)
{
    FinishPartyModel(thirdPartySlot);
    battleModelsReady = 3;
}

/* WHAT IT DOES: Makes the enemies ready to be shown.
 * HOW: Puts them at their places, resets their looks and starts their scripts.
 * Entry: nothing.
 * Exit: nothing; the actors 4 to 9 are set. */
/* @implements 0x0042A540 ff7 PrepareEnemyActors */
void PrepareEnemyActors(void)
{
    PutEnemiesAtPlaces();
    ResetActorLooks(4, 10);
    StaggerEnemyScripts();
}

/* WHAT IT DOES: Runs the scripts of the enemies a different number of steps, so that they do
 *      not move in step.
 * HOW: The first enemy is left out, the second one runs 4 steps, the third one 8 and so on.
 *      Formation flag 2 turns this off.
 * Entry: nothing.
 * Exit: nothing; the animations of the enemies are moved on. */
/* @implements 0x0042A55B ff7 StaggerEnemyScripts */
void StaggerEnemyScripts(void)
{
    int kind;
    BattleModelHeader *modelHeader;
    int j;
    int i;
    int stepCount;

    if (formationFlags & 2) {
    } else {
        stepCount = 4;
        for (i = 5; i < enemyCount + 4; i++) {
            for (j = 0; j < stepCount; j++) {
                kind = enemyPlaces[i - 4].modelIndex;
                if (loadedModels[kind]) {
                    modelHeader = (BattleModelHeader *)*(int *)loadedModels[kind];
                    battleActorStates[i].model = loadedModels[kind];
                    RunActorScript(i, (u8 **)((int)modelHeader + 104), 0, 0);
                }
            }
            stepCount += 4;
        }
    }
}

/* WHAT IT DOES: Makes the party ready to be shown.
 * HOW: Sets up the three members and resets their looks. On stage 57 no actor has a shadow.
 * Entry: nothing.
 * Exit: nothing; the actors 0 to 2 are set. */
/* @implements 0x0042A62F ff7 PreparePartyActors */
void PreparePartyActors(void)
{
    int actor;

    PlacePartyActorsAtStart();
    ResetActorLooks(0, 3);
    ResetActorLooks(3, 3);
    if (battleSetup == 57) {
        for (actor = 0; actor < 10; actor++) {
            battleActorStates[actor].displayFlags = battleActorStates[actor].displayFlags | 0x10;
        }
    }
}

/* WHAT IT DOES: Sets the picture side of the battle to its start.
 * HOW: Clears the marks of the win, the defeat and the escape, the list places, the counters
 *      and the hidden stage parts. All scripts count as idle, fades take 14 frames, and the
 *      opening camera is chosen.
 * Entry: nothing.
 * Exit: nothing; the tasks and messages are empty. */
/* @implements 0x0042A69D ff7 ResetBattleShow */
void ResetBattleShow(void)
{
    int index;

    battleShowState = 0;
    emptyCallMade = 0;
    screenFlashOn = 0;
    battleShowIdle = 1;
    cameraViewNumber = 0;
    cameraGlideOn = 1;
    animRecordPlace = 0;
    hitsShownStart = 0;
    hitsShown = hitsShownStart;
    actingActor = 0;
    singleTargetActor = 0;
    turnMarkerHideUsed = 0;
    turnMarkerHidden = turnMarkerHideUsed;
    cinematicEffectActive = 0;
    victoryShown = 0;
    escapeShown = victoryShown;
    defeatShown = escapeShown;
    endMusicStarted = defeatShown;
    actorMoveDelay = 0;
    readyMembersCopy = 0;
    stageHideFlags = 0;
    for (index = 0; index < 10; index++) {
        battleActorStates[index].scriptIdle = 1;
    }
    for (index = 0; index < 3; index++) {
        memberStatusShown[index] = 0;
    }
    battleActorStates[actingActor].actionIndex = 0;
    actorFadeFrames = 14;
    animRecords[animRecordPlace].camera = 0xfffe;
    ClearEffectTasks();
    ClearBattleMessages();
}

/* WHAT IT DOES: Takes over from the scene which enemies stand where.
 * HOW: Counts the kinds that are used and the enemies. Kinds that no enemy has are taken out
 *      and the ones after them move up, in the list of models and in the places alike. Each
 *      enemy then gets the place of its model in the list of loaded models, where the first
 *      three belong to the party.
 * Entry: nothing.
 * Exit: nothing; the formation, the model numbers and the places are set. */
/* @implements 0x0042A7D9 ff7 ReadBattleFormation */
void ReadBattleFormation(void)
{
    int index;

    shownFormation = battleFormation;
    openingMovement = openingCamera;
    fixedCameraNumber = 0;
    enemyKindCount = 0;
    for (index = 0; index < 3; index++) {
        if (CountUsedEnemyKind(index) == -1) {
            enemyModelNumbers[index] = -1;
        } else {
            enemyModelNumbers[index] = sceneEnemyIds[index] + 20;
        }
    }
    enemyCount = 0;
    for (index = 0; index < 6; index++) {
        if (formationEnemies[index].enemy != -1) {
            enemyCount++;
        }
    }
    for (index = 0; index < 6; index++) {
        enemyPlaces[index].modelIndex = formationEnemies[index].enemy;
        enemyPlaces[index].x = formationEnemies[index].placeX;
        enemyPlaces[index].y = formationEnemies[index].placeY;
        enemyPlaces[index].z = formationEnemies[index].placeZ;
        enemyPlaces[index].startFlags = formationEnemies[index].startFlags;
    }
    if (enemyModelNumbers[0] == -1) {
        for (index = 0; index < 6; index++) {
            if (enemyPlaces[index].modelIndex != -1) {
                enemyPlaces[index].modelIndex--;
            }
        }
    }
    if (secondEnemyModelNumber == -1) {
        for (index = 0; index < 6; index++) {
            if (enemyPlaces[index].modelIndex != -1 && enemyPlaces[index].modelIndex) {
                enemyPlaces[index].modelIndex--;
            }
        }
    }
    for (index = 0; index < 3; index++) {
        if (enemyModelNumbers[0] == -1) {
            enemyModelNumbers[0] = secondEnemyModelNumber;
            secondEnemyModelNumber = thirdEnemyModelNumber;
            thirdEnemyModelNumber = -1;
        }
    }
    for (index = 0; index < 2; index++) {
        if (secondEnemyModelNumber == -1) {
            secondEnemyModelNumber = thirdEnemyModelNumber;
            thirdEnemyModelNumber = -1;
        }
    }
    for (index = 0; index < 6; index++) {
        if (enemyPlaces[index].modelIndex != -1) {
            enemyPlaces[index].modelIndex += 3;
        }
    }
}

/* WHAT IT DOES: Tells whether an enemy of a given kind stands in the formation and counts the
 *      kind.
 * HOW: Looks through the six places.
 * Entry: which of the three kinds.
 * Exit: 0 when the kind is used, -1 when it is not. */
/* @implements 0x0042AABA ff7 CountUsedEnemyKind */
int CountUsedEnemyKind(int enemyKind)
{
    int place;

    for (place = 0; place < 6; place++) {
        if (formationEnemies[place].enemy == enemyKind) {
            enemyKindCount++;
            return 0;
        }
    }
    return -1;
}

/* WHAT IT DOES: Hangs the moving parts of the stage on the camera and gives them their start
 *      places.
 * HOW: Clears ten nodes with their turns and places. The kind of the stage decides which nodes
 *      hang on the camera. For the stage with a passing landscape the nodes lie 10,000 apart;
 *      the place of the ninth is stored into the eighth by mistake. The actors, the texture
 *      movements and the stage colour are reset, and stage 58 gets its rain.
 * Entry: nothing.
 * Exit: nothing; the matrices of the camera, the stage and the actors are set. */
/* @implements 0x0042AB01 ff7 SetupStageMatrices */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void SetupStageMatrices(void)
{
    int index;
    BattleStageHeader *header;

    stageShakeCounter[0] = 0;
    stageShakeCounter2 = 16;
    memset(battleCameraMatrix, 0, 52);
    memset(battleViewMatrix, 0, 30);
    for (index = 0; index < 10; index++) {
        stageNodeTurns[index].turnZ = 0;
        stageNodeTurns[index].turnY = 0;
        stageNodeTurns[index].turnX = 0;
        stageNodeTurns[index].z = 0;
        stageNodeTurns[index].y = 0;
        stageNodeTurns[index].x = 0;
    }
    SetMatrixParent((int)battleCameraMatrix, (PsxMatrixNode *)stagePartMatrices);
    header = GetStageHeader((int *)battleResources);
    switch (header->stageKind) {
    case 2:
        SetMatrixParent((int)battleCameraMatrix, (PsxMatrixNode *)stageNode1Matrix);
        SetMatrixParent((int)battleCameraMatrix, (PsxMatrixNode *)stageNode2Matrix);
        SetMatrixParent((int)battleCameraMatrix, (PsxMatrixNode *)stagePart3Matrix);
        SetMatrixParent((int)battleCameraMatrix, (PsxMatrixNode *)stageNode4Matrix);
        stageNode4Height = 0x30d4;
        break;
    case 0:
        for (index = 0; index < 10; index++) {
            SetMatrixParent((int)battleCameraMatrix, (PsxMatrixNode *)(index * 52 + (int)stagePartMatrices));
        }
        stageNode2Z = 0x7530;
        stagePart3Z = 0x4e20;
        stageNode4Z = 0x2710;
        stageNode5Z = 0;
        stageNode6Z = 0xd8f0;
        stageNode7Z = 0xb1e0;
        stageNode8Z = 0x8ad0;
        stageNode8Z = 0x63c0;
        break;
    case 4:
        SetMatrixParent((int)battleCameraMatrix, (PsxMatrixNode *)stageNode6Matrix);
        SetMatrixParent((int)battleCameraMatrix, (PsxMatrixNode *)stageNode5Matrix);
        SetMatrixParent((int)battleCameraMatrix, (PsxMatrixNode *)stageNode4Matrix);
    case 3:
        SetMatrixParent((int)battleCameraMatrix, (PsxMatrixNode *)stageNode1Matrix);
        SetMatrixParent((int)battleCameraMatrix, (PsxMatrixNode *)stageNode2Matrix);
        SetMatrixParent((int)battleCameraMatrix, (PsxMatrixNode *)stagePart3Matrix);
    }
    for (index = 0; index < 10; index++) {
        battleActorStates[index].z = 0;
        battleActorStates[index].y = 0;
        battleActorStates[index].x = 0;
        actorLooks[index].textureScrollRun = 0;
    }
    stageColourBlue = 0;
    stageColourGreen = stageColourBlue;
    stageColourRed = stageColourGreen;
    stageFadeLevel = 0;
    stageCounterSpare = 31;
    if (battleSetup == 58) {
        SetupStageRain();
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Makes the party's actors out of their loaded models and puts them at their
 *      places.
 * HOW: Turns the offsets in the model files into addresses, for the frog and for each member in
 *      use. Two members have their own table of places and ways to face. One member stands in
 *      the middle and three use the main table. The back row stands 516 further from the enemy.
 * Entry: nothing.
 * Exit: nothing; the actors 0 to 2 are set. */
/* @implements 0x0042ADE3 ff7 PlacePartyActorsAtStart */
void PlacePartyActorsAtStart(void)
{
    int index;
    int member;
    BattleModelHeader *header;

    for (member = 0; member < 3; member++) {
        actorLooks[member].modelSlot = member;
    }
    header = (BattleModelHeader *)*frogModel;
    for (index = 0; index < 74; index++) {
        *(int *)((char *)header + index * 4 + 104) += *frogModel;
    }
    for (index = 0; index < 8; index++) {
        *(int *)((char *)header + index * 4 + 36) += *frogModel;
    }
    partyActorCount = 0;
    for (member = 0; member < 3; member++) {
        if (shownActors[member].character != -1) {
            partyActorCount++;
        }
    }
    for (member = 0; member < 3; member++) {
        if (shownActors[member].character != -1) {
            header = (BattleModelHeader *)*(int *)loadedModels[member];
            for (index = 0; index < 74; index++) {
                *(int *)((char *)header + index * 4 + 104) += *(int *)loadedModels[member];
            }
            for (index = 0; index < 8; index++) {
                *(int *)((char *)header + index * 4 + 36) += *(int *)loadedModels[member];
            }
            CountToEightOnSetup(member);
        }
    }
    LoadPlayerActorData(0);
    LoadPlayerActorData(1);
    LoadPlayerActorData(2);
    SetActorPicturePlace(0, 0);
    SetActorPicturePlace(1, 16);
    SetActorPicturePlace(2, 17);
    switch (partyActorCount) {
    case 1:
        MoveBackRowMembers();
        for (member = 0; member < 3; member++) {
            actorStartPlaces[member].x = 0;
            actorStartPlaces[member].y = *(s16 *)((char *)partyPlaces + shownFormation * 18 + member * 6 + 2);
            actorStartPlaces[member].z = *(s16 *)((char *)partyPlaces + shownFormation * 18 + member * 6 + 4);
        }
        TurnPartyAtStart();
        break;
    case 2:
        index = 0;
        for (member = 0; member < 3; member++) {
            if (shownActors[member].character != -1) {
                if (shownActors[member].backRow & 1) {
                    if (!*(s16 *)((char *)pairTurns + shownFormation * 4 + index * 2)) {
                        *(s16 *)((char *)pairPlaces + shownFormation * 12 + index * 6 + 4) += 516;
                    } else {
                        *(s16 *)((char *)pairPlaces + shownFormation * 12 + index * 6 + 4) -= 516;
                    }
                }
                index++;
            }
        }
        index = 0;
        for (member = 0; member < 3; member++) {
            if (shownActors[member].character != -1) {
                actorStartPlaces[member].x = *(s16 *)((char *)pairPlaces + shownFormation * 12 + index * 6);
                actorStartPlaces[member].y = *(s16 *)((char *)pairPlaces + shownFormation * 12 + index * 6 + 2);
                actorStartPlaces[member].z = *(s16 *)((char *)pairPlaces + shownFormation * 12 + index * 6 + 4);
                index++;
            }
        }
        index = 0;
        for (member = 0; member < 3; member++) {
            if (shownActors[member].character != -1) {
                battleActorStates[member].homeFacing = *(s16 *)((char *)pairTurns + shownFormation * 4 + index * 2);
                if (shownFormation == 2) {
                    battleActorStates[member].turnY = 0;
                } else {
                    battleActorStates[member].turnY = *(s16 *)((char *)pairTurns + shownFormation * 4 + index * 2);
                }
                battleActorStates[member].turnZ = 0;
                battleActorStates[member].turnX = 0;
                index++;
            }
        }
        break;
    default:
        MoveBackRowMembers();
        for (member = 0; member < 3; member++) {
            actorStartPlaces[member].x = *(s16 *)((char *)partyPlaces + shownFormation * 18 + member * 6);
            actorStartPlaces[member].y = *(s16 *)((char *)partyPlaces + shownFormation * 18 + member * 6 + 2);
            actorStartPlaces[member].z = *(s16 *)((char *)partyPlaces + shownFormation * 18 + member * 6 + 4);
        }
        TurnPartyAtStart();
    }
    for (member = 0; member < 3; member++) {
        actorIdleAnimations[member] = shownActors[member].idleAnimation;
    }
    for (member = 0; member < 3; member++) {
        battleActorStates[member].x = actorStartPlaces[member].x;
        battleActorStates[member].y = actorStartPlaces[member].y;
        battleActorStates[member].z = actorStartPlaces[member].z;
    }
}

/* WHAT IT DOES: Puts the members of the back row further away from the enemy.
 * HOW: Adds 516 to their place in the main table, or takes it off when they face the other way.
 *      The tables are restored from their copies when a battle starts.
 * Entry: nothing.
 * Exit: nothing; the table of places is changed. */
/* @implements 0x0042B41F ff7 MoveBackRowMembers */
void MoveBackRowMembers(void)
{
    int member;

    for (member = 0; member < 3; member++) {
        if (shownActors[member].backRow & 1) {
            if (!*(s16 *)((char *)partyTurns + shownFormation * 6 + member * 2)) {
                *(s16 *)((char *)partyPlaces + shownFormation * 18 + member * 6 + 4) += 516;
            } else {
                *(s16 *)((char *)partyPlaces + shownFormation * 18 + member * 6 + 4) -= 516;
            }
        }
    }
}

/* WHAT IT DOES: Turns the party the way it faces at the start of the battle.
 * HOW: Takes the way from the table of the formation. In a battle from behind the members first
 *      look away. Scene 982 always faces 0.
 * Entry: nothing.
 * Exit: nothing; the turns of the actors 0 to 2 are set. */
/* @implements 0x0042B4E9 ff7 TurnPartyAtStart */
void TurnPartyAtStart(void)
{
    int member;

    for (member = 0; member < 3; member++) {
        battleActorStates[member].homeFacing = *(s16 *)((char *)partyTurns + shownFormation * 6 + member * 2);
        if (shownFormation == 2) {
            battleActorStates[member].turnY = 0;
        } else if (battleSceneNumber == 982) {
            battleActorStates[member].turnY = 0;
            battleActorStates[member].homeFacing = 0;
        } else {
            battleActorStates[member].turnY = *(s16 *)((char *)partyTurns + shownFormation * 6 + member * 2);
        }
        battleActorStates[member].turnZ = 0;
        battleActorStates[member].turnX = 0;
    }
}

/* WHAT IT DOES: Sets the values of a party actor from its model header.
 * HOW: Copies the size, the shadow, the heights of the marks, the factors and places for the
 *      camera and the sixteen body parts effects hang on. A model with a weapon gets its weapon
 *      matrix hung on the actor.
 * Entry: the party member.
 * Exit: nothing; an empty place is left alone. */
/* @implements 0x0042B5DA ff7 LoadPlayerActorData */
void LoadPlayerActorData(s8 member)
{
    int index;
    int slot;
    BattleModelHeader *header;

    if (shownActors[member].character != -1) {
        slot = actorLooks[member].modelSlot;
        ResetActorMatrices(member, 0, 0);
        header = (BattleModelHeader *)*(int *)loadedModels[slot];
        battleActorStates[member].modelFlags = header->modelFlags;
        battleActorStates[member].bodyRadius = header->bodyRadius;
        battleActorStates[member].shadowScaleX = header->shadowScaleX;
        battleActorStates[member].shadowScaleZ = header->shadowScaleZ;
        battleActorStates[member].shadowOffsetZ = header->shadowOffsetZ;
        battleActorStates[member].modelId = header->modelNumber;
        actorLooks[member].height = header->height;
        actorLooks[member].moveSetting = header->moveSetting;
        actorLooks[member].countdownHeight = header->countdownHeight;
        actorLooks[member].textureScroll = 0;
        actorLooks[member].cameraLift = header->cameraLift;
        for (index = 0; index < 4; index++) {
            *(s16 *)((char *)actorLooks + member * 116 + index * 2 + 4) = *(s16 *)((char *)header + index * 2 + 68);
        }
        for (index = 0; index < 6; index++) {
            *(s16 *)((char *)actorLooks + member * 116 + index * 2 + 14) = *(s16 *)((char *)header + index * 2 + 76);
            *(s16 *)((char *)actorLooks + member * 116 + index * 2 + 26) = *(s16 *)((char *)header + index * 2 + 88);
        }
        if (battleActorStates[member].modelFlags & 0x80) {
            SetMatrixParent(member * 0x1aec + (int)actorRootMatrices, (PsxMatrixNode *)(member * 64 + (int)actorWeaponMatrices));
            ResetWeaponRootMotion(member * 64 + (int)weaponRecordEnds, 0, member);
        }
        for (slot = 0; slot < 16; slot++) {
            *(u8 *)((char *)battleActorStates + member * 6892 + slot + 43) = *(u8 *)((char *)header + slot + 18);
        }
    }
}

/* WHAT IT DOES: Makes the enemies' actors out of their loaded models and puts them at their
 *      places.
 * HOW: Turns the offsets in the model files into addresses, copies the values of the headers
 *      and takes the places from the formation. The formation and the side of the field an
 *      enemy stands on decide which way it faces. When the party strikes first the enemies look
 *      away at first.
 * Entry: nothing.
 * Exit: nothing; the actors from 4 on are set. */
/* @implements 0x0042B842 ff7 PlaceEnemyActorsAtStart */
void PlaceEnemyActorsAtStart(void)
{
    BattleModelHeader *modelHeader;
    int index;
    int i;

    for (i = 4; i < enemyCount + 4; i++) {
        actorLooks[i].modelSlot = 0;
    }
    for (i = 3; i < enemyKindCount + 3; i++) {
    }
    for (i = 3; i < enemyKindCount + 3; i++) {
        modelHeader = (BattleModelHeader *)*(int *)loadedModels[i];
        for (index = 0; index < 8; index++) {
            *(int *)((char *)modelHeader + index * 4 + 36) += *(int *)loadedModels[i];
        }
    }
    for (i = 3; i < enemyKindCount + 3; i++) {
        modelHeader = (BattleModelHeader *)*(int *)loadedModels[i];
        for (index = 0; index < 32; index++) {
            *(int *)((char *)modelHeader + index * 4 + 104) += *(int *)loadedModels[i];
        }
    }
    for (i = 4; i < enemyCount + 4; i++) {
        LoadEnemyActorData(i);
    }
    for (i = 4; i < enemyCount + 4; i++) {
        actorIdleAnimations[i] = shownActors[i].idleAnimation;
        actorStartPlaces[i].x = enemyPlaces[i - 4].x;
        actorStartPlaces[i].y = enemyPlaces[i - 4].y;
        actorStartPlaces[i].z = enemyPlaces[i - 4].z;
        battleActorStates[i].turnZ = 0;
        battleActorStates[i].turnX = 0;
        switch (shownFormation) {
        case 1:
            battleActorStates[i].homeFacing = 0x800;
            battleActorStates[i].turnY = 0;
            break;
        case 3:
        case 5:
        case 6:
        case 7:
            if (actorStartPlaces[i].z < 0) {
                battleActorStates[i].turnY = 0;
                battleActorStates[i].homeFacing = 0;
            } else {
                battleActorStates[i].turnY = 0x800;
                battleActorStates[i].homeFacing = 0x800;
            }
            break;
        default:
            if (actorStartPlaces[i].z < 0) {
                battleActorStates[i].turnY = 0x800;
                battleActorStates[i].homeFacing = 0x800;
            } else {
                battleActorStates[i].turnY = 0;
                battleActorStates[i].homeFacing = 0;
            }
        }
    }
}

/* WHAT IT DOES: Sets the values of an enemy actor from its model header.
 * HOW: Copies the size, the shadow, the heights of the marks, the factors and places for the
 *      camera and the sixteen body parts effects hang on. Countdown numbers stand 900 above the
 *      marks. The low bits of the model flags say how the enemy vanishes when it dies. An enemy
 *      that is a frog uses model 6.
 * Entry: the actor.
 * Exit: nothing; the actor is set. */
/* @implements 0x0042BB85 ff7 LoadEnemyActorData */
void LoadEnemyActorData(s8 actor)
{
    BattleModelHeader *modelHeader;
    int index;
    int modelIndex;

    if (actorLooks[actor].modelSlot == 6) {
        modelIndex = 6;
    } else {
        modelIndex = enemyPlaces[actor - 4].modelIndex;
    }
    ResetActorMatrices(actor, 0, 1);
    modelHeader = (BattleModelHeader *)*(int *)loadedModels[modelIndex];
    battleActorStates[actor].modelFlags = modelHeader->modelFlags;
    battleActorStates[actor].bodyRadius = modelHeader->bodyRadius;
    battleActorStates[actor].shadowScaleX = modelHeader->shadowScaleX;
    battleActorStates[actor].shadowScaleZ = modelHeader->shadowScaleZ;
    battleActorStates[actor].shadowOffsetZ = modelHeader->shadowOffsetZ;
    battleActorStates[actor].blue = 0;
    battleActorStates[actor].green = 0;
    battleActorStates[actor].red = 0;
    battleActorStates[actor].modelId = loadedModelNumbers[modelIndex].modelNumber;
    if (modelHeader->modelNumber) {
        battleActorStates[actor].modelFlags = battleActorStates[actor].modelFlags | 0x40;
    }
    actorLooks[actor].height = modelHeader->height;
    actorLooks[actor].moveSetting = modelHeader->moveSetting;
    actorLooks[actor].countdownHeight = modelHeader->height - 900;
    actorLooks[actor].textureScroll = 0;
    actorLooks[actor].cameraLift = modelHeader->cameraLift;
    for (index = 0; index < 4; index++) {
        *(s16 *)((char *)actorLooks + actor * 116 + index * 2 + 4) = *(s16 *)((char *)modelHeader + index * 2 + 68);
    }
    for (index = 0; index < 6; index++) {
        *(s16 *)((char *)actorLooks + actor * 116 + index * 2 + 14) = *(s16 *)((char *)modelHeader + index * 2 + 76);
        *(s16 *)((char *)actorLooks + actor * 116 + index * 2 + 26) = *(s16 *)((char *)modelHeader + index * 2 + 88);
    }
    shownActors[actor].deathEffect = battleActorStates[actor].modelFlags & 0x3f;
    if (battleActorStates[actor].modelFlags & 0x80) {
        SetMatrixParent(actor * 0x1aec + (int)actorRootMatrices, (PsxMatrixNode *)(actor * 64 + (int)actorWeaponMatrices));
        ResetWeaponRootMotion(actor * 64 + (int)weaponRecordEnds, 0, actor);
    }
    for (modelIndex = 0; modelIndex < 16; modelIndex++) {
        *(u8 *)((char *)battleActorStates + actor * 6892 + modelIndex + 43) = *(u8 *)((char *)modelHeader + modelIndex + 18);
    }
}

/* WHAT IT DOES: Puts the enemies at their start places.
 * HOW: Goes through the kinds of enemies for a step that does nothing any more. It gives the
 *      seven later actors their slot offsets, 192 apart, with 0 for the first enemy on stage
 *      78, and hangs their marks on them.
 * Entry: nothing.
 * Exit: nothing; the actors 4 to 9 are set. */
/* @implements 0x0042BE83 ff7 PutEnemiesAtPlaces */
void PutEnemiesAtPlaces(void)
{
    int actor;
    int index;

    for (index = 0; index < enemyKindCount; index++) {
        for (actor = 4; actor < 10; actor++) {
            if (battleActorStates[actor].modelId == enemyModelNumbers[index]) {
                if (battleSetup == 78) {
                    SetActorPicturePlace(actor, index + 19);
                } else {
                    SetActorPicturePlace(actor, index + 18);
                }
                break;
            }
        }
    }
    creatureSlotOffset = 576;
    if (battleSetup == 78) {
        enemySlotOffset1 = 0;
    } else {
        enemySlotOffset1 = 768;
    }
    enemySlotOffset2 = 960;
    enemySlotOffset3 = 0x480;
    enemySlotOffset4 = 0x540;
    enemySlotOffset5 = 0x600;
    enemySlotOffset6 = 0x6c0;
    for (index = 4; index < 10; index++) {
        SetMatrixParent(index * 0x1aec + (int)actorRootMatrices, (PsxMatrixNode *)(index * 0x1aec + (int)actorMarkMatrices));
        battleActorStates[index].x = actorStartPlaces[index].x;
        battleActorStates[index].y = actorStartPlaces[index].y;
        battleActorStates[index].z = actorStartPlaces[index].z;
    }
}

/* WHAT IT DOES: Puts an actor back at its start place.
 * HOW: Also gives it back its normal size and clears its flags, its shown statuses and one word
 *      of each body part.
 * Entry: the actor.
 * Exit: nothing; the actor is changed. */
/* @implements 0x0042C017 ff7 ResetActorPlace */
void ResetActorPlace(s8 actor)
{
    int part;

    battleActorStates[actor].x = actorStartPlaces[actor].x;
    battleActorStates[actor].y = actorStartPlaces[actor].y;
    battleActorStates[actor].z = actorStartPlaces[actor].z;
    battleActorStates[actor].scale = 0x1000;
    actorLooks[actor].scaleZ = 0x1000;
    actorLooks[actor].scaleY = 0x1000;
    actorLooks[actor].scaleX = 0x1000;
    actorLooks[actor].flags = 0;
    actorLooks[actor].statuses = 0;
    for (part = 0; part < battleActorStates[actor].partCount; part++) {
        *(s16 *)((char *)battleActorStates + actor * 6892 + part * 52 + 412) = 0;
    }
}

/* WHAT IT DOES: Does nothing that can be seen.
 * HOW: Reads the weapon model of a party member into a local that is not used.
 * Entry: the party member.
 * Exit: nothing. */
/* @implements 0x0042C124 ff7 ReadMemberWeaponModel */
void ReadMemberWeaponModel(int member)
{
    int modelNumber;
    PartyMemberStats *battleRecord;
    int unusedValue;

    unusedValue = weaponModelSpare;
    battleRecord = GetMemberBattleRecord(member);
    modelNumber = battleRecord->weaponModel & 0xf;
}

/* WHAT IT DOES: Does nothing that can be seen.
 * HOW: Reads one global into a local that is not used and runs an empty loop. Each empty if (0)
 *      is a test the compiler left out: no code of it is left, only a gap in the order the
 *      registers are used.
 * Entry: a value that is not read.
 * Exit: nothing. */
/* @implements 0x0042C156 ff7 VisitEnemiesAfterLoad */
void VisitEnemiesAfterLoad(int enemyKind)
{
    int enemy;
    int unusedValue;

    unusedValue = partyModelSpare;
    if (0) {
        /* left out by the compiler */
    }
    for (enemy = 4; enemy < enemyCount + 4; enemy++) {
    }
}

/* WHAT IT DOES: Makes the actor of a party member ready after its model was loaded.
 * HOW: Gives it a slot offset of 0, 192 or 384 and hangs its marks on it. Two other numbers are
 *      chosen by the place too, but they are not used.
 * Entry: the place in the party.
 * Exit: nothing; an empty place is left alone. */
/* @implements 0x0042C18B ff7 FinishPartyModel */
void FinishPartyModel(int member)
{
    int step;
    int rowNumber;
    int paletteNumber;
    int unusedValue;

    switch (member) {
    case 0:
        paletteNumber = 0;
        rowNumber = 0;
        step = 0;
        break;
    case 1:
        paletteNumber = 16;
        rowNumber = 1;
        step = 192;
        break;
    case 2:
        paletteNumber = 17;
        rowNumber = 2;
        step = 384;
    }
    if (shownActors[member].character != -1) {
        unusedValue = partyModelSpare;
        battleActorStates[member].slotOffset = step;
        SetMatrixParent(member * 0x1aec + (int)actorRootMatrices, (PsxMatrixNode *)(member * 0x1aec + (int)actorMarkMatrices));
    }
}

/* WHAT IT DOES: Makes an actor and its weapon be drawn see-through.
 * HOW: Sets bit 8 in the drawing flags of both.
 * Entry: the actor.
 * Exit: nothing; the flags are set. */
/* @implements 0x0042C247 ff7 MakeActorTransparent */
void MakeActorTransparent(s16 actor)
{
    battleActorStates[actor].renderFlags |= 8;
    weaponRootMotions[actor].drawFlags |= 8;
}

/* WHAT IT DOES: Starts the fades an actor was asked for.
 * HOW: Request 2 starts a fade out and request 4 a fade in, each over the set number of frames.
 *      The colour added to the actor changes with it. A fade in also shows the actor again, but
 *      an enemy only when its start flags allow it.
 * Entry: the actor.
 * Exit: nothing; the requests are taken off and the tasks started. */
/* @implements 0x0042C28C ff7 StartRequestedFades */
void StartRequestedFades(s16 actorArg)
{
    if (battleActorStates[actorArg].requestFlags & 2) {
        battleActorStates[actorArg].requestFlags = battleActorStates[actorArg].requestFlags & ~0x2;
        *battleWorkA = StartActorTask((int)FadeActorOutTask);
        actorTasks[*battleWorkA].framesLeft = actorFadeFrames;
        actorTasks[*battleWorkA].value0 = actorArg;
        battleActorStates[actorArg].transparency = 0;
        actorTasks[*battleWorkA].actor = battleActorStates[actorArg].red / actorFadeFrames;
        actorTasks[*battleWorkA].otherActor = battleActorStates[actorArg].green / actorFadeFrames;
        actorTasks[*battleWorkA].stepX = battleActorStates[actorArg].blue / actorFadeFrames;
        actorTasks[*battleWorkA].stepZ = 0x1000 / actorFadeFrames;
        MakeActorTransparent(actorArg);
    }
    if (battleActorStates[actorArg].requestFlags & 4) {
        battleActorStates[actorArg].requestFlags = battleActorStates[actorArg].requestFlags & ~0x4;
        *battleWorkA = StartActorTask((int)FadeActorInTask);
        actorTasks[*battleWorkA].framesLeft = actorFadeFrames;
        actorTasks[*battleWorkA].value0 = actorArg;
        battleActorStates[actorArg].transparency = 0x1000;
        actorTasks[*battleWorkA].actor = battleActorStates[actorArg].red / actorFadeFrames;
        actorTasks[*battleWorkA].otherActor = battleActorStates[actorArg].green / actorFadeFrames;
        actorTasks[*battleWorkA].stepX = battleActorStates[actorArg].blue / actorFadeFrames;
        actorTasks[*battleWorkA].stepZ = 0x1000 / actorFadeFrames;
        if (actorArg == 3) {
            battleActorStates[actorArg].displayFlags = battleActorStates[actorArg].displayFlags & ~0x4;
            MakeActorTransparent(actorArg);
        }
        if (actorArg < 4) {
            battleActorStates[actorArg].displayFlags = battleActorStates[actorArg].displayFlags & ~0x4;
        } else if (enemyPlaces[actorArg - 4].startFlags & 1) {
            battleActorStates[actorArg].displayFlags = battleActorStates[actorArg].displayFlags & ~0x4;
        }
        MakeActorTransparent(actorArg);
    }
}

/* WHAT IT DOES: Task that lets an actor fade away.
 * HOW: Adds to the transparency and takes from the colour in each frame. At the end the actor
 *      is hidden and solid again.
 * Entry: nothing.
 * Exit: nothing; the task ends itself. */
/* @implements 0x0042C5DD ff7 FadeActorOutTask */
void FadeActorOutTask(void)
{
    *battleWorkC = actorTasks[currentActorTask].value0;
    if (!actorTasks[currentActorTask].framesLeft) {
        battleActorStates[*battleWorkC].transparency = 0;
        battleActorStates[*battleWorkC].displayFlags = battleActorStates[*battleWorkC].displayFlags | 4;
        actorTasks[currentActorTask].state = 0xffff;
        actorLooks[*battleWorkC].fading = 0;
    } else {
        battleActorStates[*battleWorkC].transparency += actorTasks[currentActorTask].stepZ;
        battleActorStates[*battleWorkC].red -= actorTasks[currentActorTask].actor;
        battleActorStates[*battleWorkC].green -= actorTasks[currentActorTask].otherActor;
        battleActorStates[*battleWorkC].blue -= actorTasks[currentActorTask].stepX;
        actorLooks[*battleWorkC].fading = 1;
        actorTasks[currentActorTask].framesLeft--;
    }
}

/* WHAT IT DOES: Task that lets an actor appear.
 * HOW: Takes from the transparency and adds to the colour in each frame. At the end the
 *      see-through flags are cleared and the actor is asked to show its statuses.
 * Entry: nothing.
 * Exit: nothing; the task ends itself. */
/* @implements 0x0042C793 ff7 FadeActorInTask */
void FadeActorInTask(void)
{
    int unused;

    *battleWorkC = actorTasks[currentActorTask].value0;
    if (!actorTasks[currentActorTask].framesLeft) {
        battleActorStates[*battleWorkC].transparency = 0;
        battleActorStates[*battleWorkC].renderFlags = battleActorStates[*battleWorkC].renderFlags & ~0x8;
        weaponRootMotions[*battleWorkC].drawFlags = weaponRootMotions[*battleWorkC].drawFlags & ~0x8;
        actorTasks[currentActorTask].state = 0xffff;
        actorLooks[*battleWorkC].fading = 0;
        battleActorStates[*battleWorkC].requestFlags = battleActorStates[*battleWorkC].requestFlags | 0x20;
    } else {
        battleActorStates[*battleWorkC].transparency -= actorTasks[currentActorTask].stepZ;
        battleActorStates[*battleWorkC].red += actorTasks[currentActorTask].actor;
        battleActorStates[*battleWorkC].green += actorTasks[currentActorTask].otherActor;
        battleActorStates[*battleWorkC].blue += actorTasks[currentActorTask].stepX;
        actorLooks[*battleWorkC].fading = 1;
        actorTasks[currentActorTask].framesLeft--;
    }
}

/* WHAT IT DOES: Sets the looks of a row of actors to their start.
 * HOW: No colour, no fading, normal size, script 0 to be started. The start flags of an enemy
 *      decide whether it is hidden and whether it is drawn at all.
 * Entry: the first actor, and the one after the last.
 * Exit: nothing; the actors are changed. */
/* @implements 0x0042C9A4 ff7 ResetActorLooks */
void ResetActorLooks(int firstActor, int endActor)
{
    int actor;

    for (actor = firstActor; actor < endActor; actor++) {
        battleActorStates[actor].pulseTimer = 31;
        battleActorStates[actor].transparency = 0;
        battleActorStates[actor].red = 0;
        battleActorStates[actor].green = 0;
        battleActorStates[actor].blue = 0;
        battleActorStates[actor].displayFlags = 128;
        if (actor >= 4) {
            if (!(enemyPlaces[actor - 4].startFlags & 4)) {
                battleActorStates[actor].displayFlags = battleActorStates[actor].displayFlags & ~0x80;
            }
            if (!(enemyPlaces[actor - 4].startFlags & 1)) {
                battleActorStates[actor].displayFlags = battleActorStates[actor].displayFlags | 4;
            }
        }
        battleActorStates[actor].requestFlags = 0;
        battleActorStates[actor].requestFlags = battleActorStates[actor].requestFlags | 1;
        battleActorStates[actor].requestFlags = battleActorStates[actor].requestFlags & ~0x8;
        battleActorStates[actor].actionScript = 0;
        battleActorStates[actor].scale = 0x1000;
        actorLooks[actor].scaleZ = 0x1000;
        actorLooks[actor].scaleY = 0x1000;
        actorLooks[actor].scaleX = 0x1000;
        battleActorStates[actor].scriptIdle = 1;
        actorLooks[actor].speedState = 0;
    }
}

/* WHAT IT DOES: Plays the list of animation records, one after the other, and draws the battle.
 * HOW: The kind of the record decides: 0 whitens the screen, 1 lets an actor act, 2 shows a
 *      message, 3 shows an effect without an actor's script, 4 changes the size of an actor and
 *      5 shows new statuses. Kinds 1, 3 and 4 wait until the battle picture is idle before they
 *      start, and stay until it is idle again. For kind 1 the targets are gathered first, and
 *      one target or several decides where the camera and the actor turn. Every branch draws
 *      one frame.
 * Entry: nothing.
 * Exit: nothing; at the end of the list the end mark is set when effects may move on. */
/* @implements 0x0042CB69 ff7 RunAnimRecords */
void RunAnimRecords(void)
{
    int task;

    if (testAnimOn) {
        SetTestAnimRecord();
    }
    if (animRecords[animRecordPlace].actor != -1) {
        switch (*(s8 *)&animRecords[animRecordPlace].kind) {
        case 5:
            battleActorStates[animRecords[animRecordPlace].actor].requestFlags = battleActorStates[animRecords[animRecordPlace].actor].requestFlags | 0x20;
            actorLooks[animRecords[animRecordPlace].actor].statuses = shownActors[animRecords[animRecordPlace].actor].statuses;
            if (actorLooks[animRecords[animRecordPlace].actor].statuses != 16 && actorLooks[animRecords[animRecordPlace].actor].statuses != 32) {
                battleActorStates[animRecords[animRecordPlace].actor].turnY = battleActorStates[animRecords[animRecordPlace].actor].homeFacing;
            }
            DrawBattleShowFrame();
            animRecordPlace++;
            break;
        case 0:
            StartDrawTask((int)FadeToBlackTask);
            DrawBattleShowFrame();
            animRecordPlace++;
            break;
        case 2:
            QueueBattleMessage(animRecords[animRecordPlace].argument, animRecords[animRecordPlace].animation, animRecords[animRecordPlace].command, animRecords[animRecordPlace].action);
            DrawBattleShowFrame();
            animRecordPlace++;
            break;
        case 4:
            if (battleShowIdle) {
                battleShowIdle = 0;
                *battleWorkB = animRecords[animRecordPlace].animation * 256;
                *battleWorkC = battleActorStates[animRecords[animRecordPlace].actor].scale;
                task = StartEffectTask((int)ScaleActorTask);
                if (*battleWorkB < *battleWorkC) {
                    effectTasks[task].frame = (*battleWorkC - *battleWorkB) / animRecords[animRecordPlace].argument;
                } else {
                    effectTasks[task].frame = (*battleWorkB - *battleWorkC) / animRecords[animRecordPlace].argument;
                }
                battleActorStates[animRecords[animRecordPlace].actor].scriptIdle = 0;
                effectTasks[task].y = animRecords[animRecordPlace].actor;
                effectTasks[task].x = animRecords[animRecordPlace].argument;
                animRecords[animRecordPlace].camera = 0xffff;
            }
            DrawBattleShowFrame();
            if (battleShowIdle) {
                animRecordPlace++;
            }
            break;
        case 3:
            if (battleShowIdle) {
                battleShowIdle = 0;
                StartRecordCamera();
                actingActor = targetResults[animRecords[animRecordPlace].firstTarget].attacker;
                battleActorStates[actingActor].scriptIdle = 1;
                BeginActorAction();
                actionTargetCount = 0;
                while (targetResults[animRecords[animRecordPlace].firstTarget].target != -1) {
                    AddActionTarget();
                    animRecords[animRecordPlace].firstTarget++;
                }
                actionEffectWaiting = 1;
                BuildTargetMasks();
            }
            DrawBattleShowFrame();
            if (battleShowIdle) {
                animRecordPlace++;
            }
            break;
        case 1:
            if (battleShowIdle) {
                battleShowIdle = 0;
                StartRecordCamera();
                actingActor = animRecords[animRecordPlace].actor;
                battleActorStates[actingActor].requestFlags = battleActorStates[actingActor].requestFlags | 1;
                battleActorStates[actingActor].scriptIdle = 0;
                BeginActorAction();
                actionTargetCount = 0;
                while (targetResults[animRecords[animRecordPlace].firstTarget].target != -1) {
                    hitSourceActor = targetResults[animRecords[animRecordPlace].firstTarget].attacker;
                    AddActionTarget();
                    if (actionTargetCount == 1) {
                        singleTargetActor = targetResults[animRecords[animRecordPlace].firstTarget].target;
                        attackedActor = singleTargetActor;
                        cameraSubject = attackedActor;
                        if (targetResults[animRecords[animRecordPlace].firstTarget].reaction == 9) {
                            attackedActor = targetResults[animRecords[animRecordPlace].firstTarget].attacker;
                        }
                        severalTargets = 0;
                    } else {
                        singleTargetActor = 15;
                        cameraSubject = singleTargetActor;
                        attackedActor = 15;
                        severalTargets = 1;
                    }
                    animRecords[animRecordPlace].firstTarget++;
                }
                BuildTargetMasks();
            }
            actionEffectWaiting = 0;
            DrawBattleShowFrame();
            if (battleShowIdle) {
                animRecordPlace++;
            }
        }
    } else {
        DrawBattleShowFrame();
        if (effectsAdvance) {
            animRecordPlace = 0;
            animRecordsDone = 1;
        }
    }
}

/* WHAT IT DOES: Gives the acting actor the action of the present animation record.
 * HOW: After an attack from behind or a first strike, the side that looked away is turned round
 *      for good. Then the script, the kind and number of the action and the number for its name
 *      are copied, and the targets of the last action are cleared.
 * Entry: nothing.
 * Exit: nothing; the acting actor is changed. */
/* @implements 0x0042D197 ff7 BeginActorAction */
void BeginActorAction(void)
{
    if (shownFormation == 2 && actingActor < 4) {
        battleActorStates[actingActor].homeFacing = 0x800;
        battleActorStates[actingActor].turnY = battleActorStates[actingActor].homeFacing;
    }
    if (shownFormation == 1 && actingActor >= 4) {
        battleActorStates[actingActor].homeFacing = 0x800;
        battleActorStates[actingActor].turnY = battleActorStates[actingActor].homeFacing;
    }
    battleActorStates[actingActor].actionScript = animRecords[animRecordPlace].animation;
    battleActorStates[actingActor].actionIndex = animRecords[animRecordPlace].action;
    battleActorStates[actingActor].actionKind = animRecords[animRecordPlace].command;
    actorLooks[actingActor].actionArgument = animRecords[animRecordPlace].argument;
    hitsShown = 0;
    keepAttackerTurned = 0;
    ClearActionTargets();
}

/* WHAT IT DOES: Empties the lists of the targets of an action.
 * HOW: Clears 78 places.
 * Entry: nothing.
 * Exit: nothing; the lists are empty. */
/* @implements 0x0042D2E9 ff7 ClearActionTargets */
void ClearActionTargets(void)
{
    int index;

    for (index = 0; index < 78; index++) {
        effectTargetList[index] = 255;
        targetLooks[index].actor = 0;
        targetLooks[index].flags = 0;
        targetLooks[index].statuses = 0;
    }
}

/* WHAT IT DOES: Adds the present target result to the targets of the running action.
 * HOW: Notes the target with its flags and new statuses and gives it the script it reacts with.
 *      The number to show, the sound and the hit mark come from the damage record. Without a
 *      record the sound and the mark are -1.
 * Entry: nothing.
 * Exit: nothing; the count of targets goes up by one. */
/* @implements 0x0042D33B ff7 AddActionTarget */
void AddActionTarget(void)
{
    targetLooks[actionTargetCount].actor = targetResults[animRecords[animRecordPlace].firstTarget].target;
    effectTargetList[actionTargetCount] = targetLooks[actionTargetCount].actor;
    targetLooks[actionTargetCount].flags = *(u16 *)&targetResults[animRecords[animRecordPlace].firstTarget].flags;
    targetLooks[actionTargetCount].statuses = targetResults[animRecords[animRecordPlace].firstTarget].statuses;
    battleActorStates[targetLooks[actionTargetCount].actor].hurtScript = targetResults[animRecords[animRecordPlace].firstTarget].reaction;
    pendingHits[actionTargetCount].amount = damageRecords[targetResults[animRecords[animRecordPlace].firstTarget].damageRecord].amount;
    pendingHits[actionTargetCount].damageFlags = damageRecords[targetResults[animRecords[animRecordPlace].firstTarget].damageRecord].flags;
    pendingHits[actionTargetCount].damageRecord = targetResults[animRecords[animRecordPlace].firstTarget].damageRecord;
    pendingHits[actionTargetCount].resultPlace = animRecords[animRecordPlace].firstTarget;
    if (targetResults[animRecords[animRecordPlace].firstTarget].damageRecord == -1) {
        pendingHits[actionTargetCount].sound = 0xffff;
        pendingHits[actionTargetCount].hitEffect = 0xffff;
    } else {
        pendingHits[actionTargetCount].sound = damageRecords[targetResults[animRecords[animRecordPlace].firstTarget].damageRecord].sound;
        pendingHits[actionTargetCount].hitEffect = damageRecords[targetResults[animRecords[animRecordPlace].firstTarget].damageRecord].hitEffect;
    }
    actionTargetCount++;
}

/* WHAT IT DOES: Makes masks out of the targets of an action.
 * HOW: One mask holds all targets. Six others hold those with one of the flags from 1 to 0x20:
 *      hit, stopped by a barrier, killed, with changed statuses, and halved by one of the two
 *      barriers.
 * Entry: nothing.
 * Exit: nothing; the masks are set. */
/* @implements 0x0042D58B ff7 BuildTargetMasks */
void BuildTargetMasks(void)
{
    int index;

    magicBarrierTargets = 0;
    barrierHalvedTargets = magicBarrierTargets;
    statusChangeTargets = barrierHalvedTargets;
    deathTargets = statusChangeTargets;
    barrierTargets = deathTargets;
    hitTargetMask = barrierTargets;
    actionTargets = hitTargetMask;
    for (index = 0; index < actionTargetCount; index++) {
        actionTargets = 1 << targetLooks[index].actor | actionTargets;
        if (targetLooks[index].flags & 1) {
            hitTargetMask = 1 << targetLooks[index].actor | hitTargetMask;
        }
        if (targetLooks[index].flags & 2) {
            barrierTargets = 1 << targetLooks[index].actor | barrierTargets;
        }
        if (targetLooks[index].flags & 4) {
            deathTargets = 1 << targetLooks[index].actor | deathTargets;
        }
        if (targetLooks[index].flags & 8) {
            statusChangeTargets = 1 << targetLooks[index].actor | statusChangeTargets;
        }
        if (targetLooks[index].flags & 0x10) {
            barrierHalvedTargets = 1 << targetLooks[index].actor | barrierHalvedTargets;
        }
        if (targetLooks[index].flags & 0x20) {
            magicBarrierTargets = 1 << targetLooks[index].actor | magicBarrierTargets;
        }
    }
}

/* WHAT IT DOES: Runs and draws one frame of the battle picture.
 * HOW: Moves the queue of loads on, chooses the packet memory of the buffer in use and handles
 *      the messages and the scene. The picture counts as idle when no actor plays an action
 *      script and no effect task runs. Then follow the turn state, the top window, the timer
 *      and the change of buffers.
 * Entry: nothing.
 * Exit: nothing; the frame counter goes up by one. */
/* @implements 0x0042D778 ff7 DrawBattleShowFrame */
void DrawBattleShowFrame(void)
{
    int actor;

    CheckEffectThread();
    battlePacketPointer = drawBufferIndex ? (PsxTexturedPacket *)-0x7fe7c000 : (PsxTexturedPacket *)-0x7fe98000;
    MarkBattleFramePart(1);
    RunBattleMessages();
    RunBattleScene();
    for (actor = 0; actor < 10; actor++) {
        if (!battleActorStates[actor].scriptIdle) {
            battleShowIdle = 0;
            break;
        }
        if (!effectTaskCount) {
            battleShowIdle = 1;
        } else {
            battleShowIdle = 0;
        }
    }
    UpdateBattleTurnState();
    MarkBattleFramePart(2);
    if (IsPrimitiveDrawingOn()) {
        DrawBattleTopWindow(battleOrderingTable + 0x40e4);
    }
    if (!emptyCallMade) {
        PsxEmptyCallB(1);
        emptyCallMade = 1;
    }
    if (battleModeFlags & 2) {
        DrawBattleTimer(battleOrderingTable + 0x40e4, 16, 16, countdownTime);
    }
    frameMarkSpare = 0;
    CheckEffectThread();
    if (IsPrimitiveDrawingOn()) {
        drawBufferResult = SwapBattleDrawBuffers();
    }
    PsxSetGeomScreen(battleViewDistance);
    battleFrameCounter++;
    AdvanceBattleLoads();
    PublishActorScreenPlaces();
    readyMembersCopy = limitReadyMembersShown;
}

/* WHAT IT DOES: Moves the queue of battle files that wait to be loaded on.
 * HOW: Calls the routine that handles one entry.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0042D8D2 ff7 AdvanceBattleLoads */
void AdvanceBattleLoads(void)
{
    CheckEffectThread();
}

/* WHAT IT DOES: Does nothing.
 * HOW: Is called with 1 before and with 2 after the scene of a frame.
 * Entry: a number that is not read.
 * Exit: nothing. */
/* @implements 0x0042D8DC ff7 MarkBattleFramePart */
void MarkBattleFramePart(int framePart)
{
}

/* WHAT IT DOES: Makes the camera matrix of the battle from the eye and the point looked at.
 * HOW: Passes the four camera records on.
 * Entry: nothing.
 * Exit: nothing; the camera matrix is set. */
/* @implements 0x0042D8E1 ff7 UpdateBattleCamera */
void UpdateBattleCamera(void)
{
    BuildBattleCameraMatrix((PsxMatrixNode *)battleCameraMatrix, (PsxTurnMatrix *)battleViewMatrix, (EffectScratchVector *)&cameraEyeX, (PointWork *)&cameraTargetX);
}

/* WHAT IT DOES: Runs and draws the stage, the actors, the effects and the camera for one frame.
 * HOW: Draws the stage first. How far the entrance is decides whether only the enemies or all
 *      actors run and are drawn. After that it looks for the end of the battle, moves the
 *      camera and sends idle actors back to their normal pose. Nothing but the effect tasks and
 *      the drawing goes on while effects may not move on.
 * Entry: nothing.
 * Exit: nothing; the scene is moved on. */
/* @implements 0x0042D902 ff7 RunBattleScene */
void RunBattleScene(void)
{
    DrawBattleStage();
    if (entranceFramesLeft) {
        entranceFramesLeft--;
    }
    switch (battleShowState) {
    case 0:
    case 1:
    case 6:
        break;
    case 2:
        if (effectsAdvance) {
            RunEnemyActorScripts();
            RunActorTasks();
        }
        QueueEnemyModels();
        DrawActorModels(0);
        break;
    default:
        if (effectsAdvance) {
            RunPartyActorScripts();
            RunEnemyActorScripts();
            StartWaitingActionEffect(actionEffectWaiting);
            RunActorTasks();
        }
        CheckEffectThread();
        QueueActorModels();
        DrawActorModels(0);
        HandleEffectMessages();
    }
    CheckEffectThread();
    activeActorsCopy = activeActors;
    CheckBattleEndPicture();
    if (effectsAdvance) {
        RunCameraScripts(cameraMovement, battleActorStates[actingActor].actionIndex);
        if (IsPrimitiveDrawingOn()) {
            ChooseBattleCamera(cameraMovement);
        }
    }
    ReturnActorsToIdle();
    DrawEffectCreaturePass(0);
    PsxSetFarColour(0, 0, 0);
    if (effectsAdvance) {
        RunDrawTasks();
    }
    RunEffectTasks();
}

/* WHAT IT DOES: Starts the effect of an action that has no actor's script.
 * HOW: Does so once when it is asked for.
 * Entry: not 0 when an effect is waiting.
 * Exit: nothing; the waiting mark is taken off. */
/* @implements 0x0042DA55 ff7 StartWaitingActionEffect */
void StartWaitingActionEffect(int isWaiting)
{
    if (isWaiting) {
        StartActionEffect(actingActor);
        actionEffectWaiting = 0;
    }
}

/* WHAT IT DOES: Lets actors with nothing to do play the animation that fits their state.
 * HOW: Restarts the script of each actor that is idle, plays no reaction and has another idle
 *      animation than the one it plays.
 * Entry: nothing.
 * Exit: nothing; the scripts are asked to start again. */
/* @implements 0x0042DA75 ff7 ReturnActorsToIdle */
void ReturnActorsToIdle(void)
{
    int actor;

    for (actor = 0; actor < 10; actor++) {
        actorIdleAnimations[actor] = shownActors[actor].idleAnimation;
        if (!(actorLooks[actor].flags & 8) && (battleActorStates[actor].actionScript != actorIdleAnimations[actor] && battleActorStates[actor].scriptIdle == 1)) {
            battleActorStates[actor].requestFlags = battleActorStates[actor].requestFlags | 1;
            battleActorStates[actor].actionScript = actorIdleAnimations[actor];
        }
    }
    creatureStartScript = 0;
}

/* WHAT IT DOES: Chooses in which order the party and the enemies are drawn.
 * HOW: Normally the party comes first. When a member hangs on another actor the enemies come
 *      first, so that the part it hangs on is up to date.
 * Entry: nothing.
 * Exit: nothing; the models are noted for this frame. */
/* @implements 0x0042DB42 ff7 QueueActorModels */
void QueueActorModels(void)
{
    int member;

    for (member = 0; member < 3; member++) {
        if (actorLooks[member].flags & 1) {
            QueueEnemyModels();
            QueuePartyModels();
            return;
        }
    }
    QueuePartyModels();
    QueueEnemyModels();
}

/* WHAT IT DOES: Starts the picture of the end of a battle when it has been decided.
 * HOW: The win starts its music and camera movement -3 and shows the party's last statuses. The
 *      defeat and the escape start movement -1, and the escape gives the members their idle
 *      animation. Each is done once and marked with 100. The end music without a pose starts
 *      here too.
 * Entry: nothing.
 * Exit: nothing; the show state goes to 5. */
/* @implements 0x0042DB90 ff7 CheckBattleEndPicture */
void CheckBattleEndPicture(void)
{
    int member;

    if (victoryShown != 100 && victoryPosePending) {
        StartVictoryMusic();
        battleShowState = 5;
        CancelBattlePause();
        victoryShown = 100;
        animRecords[animRecordPlace].camera = 0xfffd;
        StartRecordCamera();
        for (member = 0; member < 3; member++) {
            battleActorStates[member].requestFlags = battleActorStates[member].requestFlags | 0x20;
            actorLooks[member].statuses = shownActors[member].statuses;
        }
    }
    if (defeatShown != 100 && battleExitFlags & 1) {
        battleShowState = 5;
        CancelBattlePause();
        defeatShown = 100;
        animRecords[animRecordPlace].camera = 0xffff;
        StartRecordCamera();
    }
    if (!endMusicStarted && battleEndMusicPending) {
        StartEndMusic();
        endMusicStarted = 1;
    }
    if (escapeShown != 100 && battleExitFlags & 8) {
        for (member = 0; member < 3; member++) {
            battleActorStates[member].requestFlags = battleActorStates[member].requestFlags | 1;
            battleActorStates[member].actionScript = shownActors[member].idleAnimation;
            battleActorStates[member].requestFlags = battleActorStates[member].requestFlags | 0x20;
            actorLooks[member].statuses = shownActors[member].statuses;
        }
        escapeShown = 100;
        battleShowState = 5;
        CancelBattlePause();
        animRecords[animRecordPlace].camera = 0xffff;
        StartRecordCamera();
    }
}

/* WHAT IT DOES: Finds the place of an actor in the target list of the running action.
 * HOW: Looks through 78 places.
 * Entry: the actor.
 * Exit: the place, or -1 when it is no target. */
/* @implements 0x0042DD95 ff7 FindActionTarget */
s16 FindActionTarget(int actor)
{
    int index;

    for (index = 0; index < 78; index++) {
        if (actor == effectTargetList[index]) {
            return index;
        }
    }
    return -1;
}

/* WHAT IT DOES: Carries out what the running effects have reported.
 * HOW: Reads all messages. Numbers 4, 5 and 10 show a hit and the new statuses, 10 being one of
 *      several hits. Number 9 shows a hit only. Number 1 gives the place of the effect creature
 *      and starts its task, and 2 ends it. Number 6 shows the barrier that stops an attack, and
 *      7 moves the queue of loads on.
 * Entry: nothing.
 * Exit: nothing; the queue of messages is empty. */
/* @implements 0x0042DDD1 ff7 HandleEffectMessages */
void HandleEffectMessages(void)
{
    int actor;
    int messageKind;
    EffectMessage *report;

    while ((messageKind = ReadEffectMessage((int *)&report)) != 0) {
        switch (messageKind) {
        case 4:
        case 5:
            oneHitOfSeveral = 0;
            actor = report->actor;
            ShowActorHit(actor);
            battleActorStates[actor].requestFlags = battleActorStates[actor].requestFlags | 0x20;
            actorLooks[actor].statuses = targetLooks[FindActionTarget(actor)].statuses;
            break;
        case 9:
            oneHitOfSeveral = 0;
            actor = report->actor;
            ShowActorHit(actor);
            break;
        case 10:
            oneHitOfSeveral = 1;
            actor = report->actor;
            ShowActorHitOfSeveral(actor, report->value);
            battleActorStates[actor].requestFlags = battleActorStates[actor].requestFlags | 0x20;
            actorLooks[actor].statuses = targetLooks[FindActionTarget(actor)].statuses;
            hitsShown++;
            break;
        case 1:
            creatureStartX = report->x;
            creatureStartY = report->y;
            creatureStartZ = report->z;
            creatureStartTurn = report->value;
            StartEffectTask((int)RunEffectCreatureTask);
            creatureStep = 0;
            break;
        case 2:
            creatureStep = 255;
            break;
        case 6:
            actor = report->actor;
            StartReflectEffect(actor);
            battleActorStates[actor].scriptIdle = 1;
            break;
        case 7:
            CheckEffectThread();
        }
    }
}

/* WHAT IT DOES: Shows the hit an actor takes from the running action.
 * HOW: Starts the hit task and fills it from the actor's entry among the targets.
 * Entry: the actor.
 * Exit: nothing; the task is started. */
/* @implements 0x0042DFCA ff7 ShowActorHit */
void ShowActorHit(int actor)
{
    int targetIndex;
    int task;

    task = StartEffectTask((int)ShowHitTask);
    effectTasks[task].x = 0;
    effectTasks[task].z = actor;
    targetIndex = FindActionTarget(actor);
    FillHitTask(targetIndex, task);
}

/* WHAT IT DOES: Shows one of several hits an actor takes from the running action.
 * HOW: Starts the hit task and fills it from the given entry. Flag 0x10 of the actor tells
 *      whether this hit kills it.
 * Entry: the actor and the place of the hit among the targets.
 * Exit: nothing; the task is started. */
/* @implements 0x0042E029 ff7 ShowActorHitOfSeveral */
void ShowActorHitOfSeveral(int actor, int hitIndex)
{
    int task;

    task = StartEffectTask((int)ShowHitTask);
    effectTasks[task].x = 0;
    effectTasks[task].z = actor;
    FillHitTask(hitIndex, task);
    if (targetLooks[hitIndex].flags & 4) {
        actorLooks[actor].flags = actorLooks[actor].flags | 0x10;
    } else {
        actorLooks[actor].flags = actorLooks[actor].flags & ~0x10;
    }
}

/* WHAT IT DOES: Gives a hit task the number, sound and hit mark it is to show.
 * HOW: Copies them from the waiting hits.
 * Entry: the place among the waiting hits and the slot of the task.
 * Exit: nothing; the task is set. */
/* @implements 0x0042E0C6 ff7 FillHitTask */
void FillHitTask(int hitIndex, int taskSlot)
{
    effectTasks[taskSlot].valueA = pendingHits[hitIndex].amount;
    effectTasks[taskSlot].stepY = pendingHits[hitIndex].damageFlags;
    effectTasks[taskSlot].stepX = actingActor;
    effectTasks[taskSlot].stepZ = pendingHits[hitIndex].sound;
    effectTasks[taskSlot].valueC = pendingHits[hitIndex].hitEffect;
    effectTasks[taskSlot].y = pendingHits[hitIndex].damageRecord;
    effectTasks[taskSlot].valueD = hitTaskSilent;
    effectTasks[taskSlot].eventNumber = pendingHits[hitIndex].resultPlace;
}

/* WHAT IT DOES: Ends the special look of an actor after an effect.
 * HOW: Its script counts as idle, its own size in three directions no longer counts, and an
 *      enemy is no longer drawn.
 * Entry: the actor.
 * Exit: nothing; the flags are changed. */
/* @implements 0x0042E189 ff7 EndActorSpecialLook */
void EndActorSpecialLook(s8 actor)
{
    battleActorStates[actor].scriptIdle = 1;
    battleActorStates[actor].displayFlags = battleActorStates[actor].displayFlags & ~0x80;
    actorLooks[actor].flags = actorLooks[actor].flags & ~0x20;
}

/* WHAT IT DOES: Runs the fades and the animation scripts of the party.
 * HOW: Leaves out empty places, halted scripts and members without a model.
 * Entry: nothing.
 * Exit: nothing; the actors 0 to 2 move on. */
/* @implements 0x0042E1E5 ff7 RunPartyActorScripts */
void RunPartyActorScripts(void)
{
    int theModelSlot;
    int member;
    BattleModelHeader *header;

    for (member = 0; member < 3; member++) {
        if (shownActors[member].character != -1) {
            StartActorFades(member);
            if (!(battleActorStates[member].displayFlags & 2)) {
                theModelSlot = actorLooks[member].modelSlot;
                if (loadedModels[theModelSlot]) {
                    header = (BattleModelHeader *)*(int *)loadedModels[theModelSlot];
                    battleActorStates[member].model = loadedModels[theModelSlot];
                    RunActorScript(member, (u8 **)((int)header + 104), 0, 0);
                }
            }
        }
    }
}

/* WHAT IT DOES: Starts the fades an actor was asked for.
 * HOW: Passes the actor on.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x0042E2A8 ff7 StartActorFades */
void StartActorFades(s16 actor)
{
    StartRequestedFades(actor);
}

/* WHAT IT DOES: Runs the animation script of an enemy.
 * HOW: Takes the model from the formation, or the frog's model when the enemy is one.
 * Entry: the actor. The other two parameters are only used as locals.
 * Exit: nothing; the actor moves on. */
/* @implements 0x0042E2BA ff7 RunEnemyActorScript */
void RunEnemyActorScript(int actor, int modelIndex, BattleModelHeader *header)
{
    if (actorLooks[actor].modelSlot == 6) {
        modelIndex = 6;
    } else {
        modelIndex = enemyPlaces[actor - 4].modelIndex;
    }
    if (loadedModels[modelIndex]) {
        header = (BattleModelHeader *)*(int *)loadedModels[modelIndex];
        battleActorStates[actor].model = loadedModels[modelIndex];
        RunActorScript(actor, (u8 **)((int)header + 104), 0, 0);
    }
}

/* WHAT IT DOES: Runs the fades and the animation scripts of the enemies.
 * HOW: Leaves out enemies that were removed or are halted. Those that asked for a new start
 *      with flag 4 set run a second time in the same frame.
 * Entry: nothing.
 * Exit: nothing; the actors from 4 on move on. */
/* @implements 0x0042E33A ff7 RunEnemyActorScripts */
void RunEnemyActorScripts(void)
{
    BattleModelHeader *header;
    int modelIndex;
    int theEnemy;

    for (theEnemy = 4; theEnemy < enemyCount + 4; theEnemy++) {
        StartActorFades(theEnemy);
        if (!(battleActorStates[theEnemy].displayFlags & 0x40) && !(battleActorStates[theEnemy].displayFlags & 2)) {
            RunEnemyActorScript(theEnemy, modelIndex, header);
        }
    }
    for (theEnemy = 4; theEnemy < enemyCount + 4; theEnemy++) {
        if (!(battleActorStates[theEnemy].displayFlags & 0x40) && (!(battleActorStates[theEnemy].displayFlags & 2) && (battleActorStates[theEnemy].requestFlags & 1 && actorLooks[theEnemy].flags & 4))) {
            RunEnemyActorScript(theEnemy, modelIndex, header);
        }
    }
}

/* WHAT IT DOES: Takes over where each actor was found on the screen in this frame.
 * HOW: Copies the places worked out while drawing to those that the menu and the sounds use.
 * Entry: nothing.
 * Exit: nothing; the screen places are set. */
/* @implements 0x0042E450 ff7 PublishActorScreenPlaces */
void PublishActorScreenPlaces(void)
{
    int actor;

    for (actor = 0; actor < 10; actor++) {
        actorScreenPlaces[actor].screenX = actorScreenPlaces[actor].markX;
        actorScreenPlaces[actor].screenY = actorScreenPlaces[actor].markY;
    }
}

/* WHAT IT DOES: Draws the stage of the battle for one frame.
 * HOW: The kind of the stage selects which parts are drawn and which of them move. Kind 0 has a
 *      landscape that passes by, 2 has two platforms with walls that scroll, 3 has parts that
 *      turn about the y axis at three speeds, 4 turns its nodes about the z axis, and 1 and 5
 *      stand still. Moving parts start again when they reach a limit. Flags leave groups of
 *      parts out. Stage 58 also has rain.
 * Entry: nothing.
 * Exit: nothing; the places and angles of the moving parts are advanced unless the battle is
 *        paused. */
/* @implements 0x0042E49E ff7 DrawBattleStage */
void DrawBattleStage(void)
{
    int part;
    int partCount;
    BattleStageHeader *header;

    partCount = GetStagePartCount((int *)battleResources);
    partCount++;
    if (!(stageHideFlags & 8) && battleSetup == 58) {
        DrawStageRain();
    }
    PsxSetFarColour(stageColourRed, stageColourGreen, stageColourBlue);
    PsxRotMatrixYXZ((EffectScratchVector *)&stageNodeTurns[0].turnX, (PsxMatrix *)stagePartMatrices);
    ApplyChildMatrix((PsxMatrixNode *)stagePartMatrices);
    header = GetStageHeader((int *)battleResources);
    switch ((u32)header->stageKind) {
    case 0:
        if (!(stageHideFlags & 2)) {
            RattleStage();
            DrawFadedStagePart(1, battleOrderingTable + 112, 12, 0);
            DrawFadedStagePart(5, battleOrderingTable + 112, 12, 0);
            DrawFadedStagePart(6, battleOrderingTable + 112, 12, 0);
            DrawFadedStagePart(7, battleOrderingTable + 112, 12, 0);
            DrawFadedStagePart(11, battleOrderingTable + 112, 12, 0);
        }
        if (!(stageHideFlags & 1)) {
            if (!(stageHideFlags & 4)) {
                PsxRotMatrixYXZ((EffectScratchVector *)stageNode1Turn, (PsxMatrix *)stageNode1Matrix);
                ApplyChildMatrix((PsxMatrixNode *)stageNode1Matrix);
                DrawFadedStagePart(4, battleOrderingTable + 0x40a4, 4, 0);
                DrawFadedStagePart(3, battleOrderingTable + 0x40a4, 4, 0);
                DrawFadedStagePart(2, battleOrderingTable + 0x40a4, 4, 0);
            }
            DrawPassingLandscape(2, 1000, 0x7530, 0x9c40);
            DrawPassingLandscape(3, 1000, 0x4e20, 0x7530);
            DrawPassingLandscape(4, 1000, 0x2710, 0x4e20);
            DrawPassingLandscape(5, 1000, 0, 0x2710);
            DrawPassingLandscape(6, 1000, -0x2710, 0);
            DrawPassingLandscape(7, 1000, -0x4e20, -0x2710);
            DrawPassingLandscape(8, 1000, -0x7530, -0x4e20);
            DrawPassingLandscape(9, 1000, -0x9c40, -0x7530);
        }
        break;
    case 3:
        if (!(stageHideFlags & 2)) {
            DrawFadedStagePart(1, battleOrderingTable + 0x4070, 0, 0);
        }
        if (!(stageHideFlags & 1)) {
            if (!(stageHideFlags & 4)) {
                DrawFadedStagePart(2, battleOrderingTable + 0x40a4, 4, 0);
                DrawFadedStagePart(3, battleOrderingTable + 0x40a4, 4, 0);
                DrawFadedStagePart(4, battleOrderingTable + 0x40a4, 4, 0);
            }
            if (!battlePaused) {
                stageNode1TurnY++;
            }
            PsxRotMatrixYXZ((EffectScratchVector *)stageNode1Turn, (PsxMatrix *)stageNode1Matrix);
            ApplyChildMatrix((PsxMatrixNode *)stageNode1Matrix);
            DrawFadedStagePart(5, battleOrderingTable + 112, 12, 0);
            if (!battlePaused) {
                stageNode2TurnY += 2;
            }
            PsxRotMatrixYXZ((EffectScratchVector *)stageNode2Turn, (PsxMatrix *)stageNode2Matrix);
            ApplyChildMatrix((PsxMatrixNode *)stageNode2Matrix);
            DrawFadedStagePart(6, battleOrderingTable + 112, 12, 0);
            if (!battlePaused) {
                stagePart3TurnY += 4;
            }
            PsxRotMatrixYXZ((EffectScratchVector *)stagePart3Turn, (PsxMatrix *)stagePart3Matrix);
            ApplyChildMatrix((PsxMatrixNode *)stagePart3Matrix);
            DrawFadedStagePart(7, battleOrderingTable + 112, 12, 0);
        }
        break;
    case 1:
        if (!(stageHideFlags & 2)) {
            DrawFadedStagePart(1, battleOrderingTable + 0x4070, 0, 0);
            for (part = 5; part < header->groundPartsEnd; part++) {
                DrawFadedStagePart(part, battleOrderingTable + 0x4070, 0, 0);
            }
        }
        if (!(stageHideFlags & 1)) {
            if (!(stageHideFlags & 4)) {
                DrawFadedStagePart(2, battleOrderingTable + 0x40a4, 4, 0);
                DrawFadedStagePart(3, battleOrderingTable + 0x40a4, 4, 0);
                DrawFadedStagePart(4, battleOrderingTable + 0x40a4, 4, 0);
            }
            for (part = header->groundPartsEnd; part < partCount; part++) {
                DrawFadedStagePart(part, battleOrderingTable + 112, 12, 0);
            }
        }
        break;
    case 2:
        if (!(stageHideFlags & 1)) {
            DrawFadedStagePart(1, battleOrderingTable + 112, 12, 0);
            DrawFadedStagePart(7, battleOrderingTable + 112, 12, 0);
            PsxRotMatrixYXZ((EffectScratchVector *)stageNode1Turn, (PsxMatrix *)stageNode1Matrix);
            ApplyChildMatrix((PsxMatrixNode *)stageNode1Matrix);
            DrawFadedStagePart(2, battleOrderingTable + 112, 12, 0);
            DrawFadedStagePart(8, battleOrderingTable + 112, 12, 0);
            PsxRotMatrixYXZ((EffectScratchVector *)stageNode2Turn, (PsxMatrix *)stageNode2Matrix);
            ApplyChildMatrix((PsxMatrixNode *)stageNode2Matrix);
            if (stageNode2Height == -0x30d4) {
                stageNode2Height = 0;
            }
            if (!battlePaused) {
                stageNode2Height -= 100;
            }
            for (part = 3; part < 6; part++) {
                DrawFadedStagePart(part, battleOrderingTable + 112, 12, 0);
            }
            for (part = 9; part < 11; part++) {
                DrawFadedStagePart(part, battleOrderingTable + 112, 12, 0);
            }
            PsxRotMatrixYXZ((EffectScratchVector *)stageNode4Turn, (PsxMatrix *)stageNode4Matrix);
            ApplyChildMatrix((PsxMatrixNode *)stageNode4Matrix);
            if (!stageNode4Height) {
                stageNode4Height = 0x30d4;
            }
            if (!battlePaused) {
                stageNode4Height -= 100;
            }
            for (part = 3; part < 6; part++) {
                DrawFadedStagePart(part, battleOrderingTable + 112, 12, 0);
            }
            for (part = 9; part < 11; part++) {
                DrawFadedStagePart(part, battleOrderingTable + 112, 12, 0);
            }
            PsxRotMatrixYXZ((EffectScratchVector *)stagePart3Turn, (PsxMatrix *)stagePart3Matrix);
            ApplyChildMatrix((PsxMatrixNode *)stagePart3Matrix);
            DrawFadedStagePart(6, battleOrderingTable + 112, 12, 0);
            if (!battlePaused) {
                SwayStageNode(0);
                SwayStageNode(1);
            }
        }
        break;
    case 4:
        if (!(stageHideFlags & 2)) {
            DrawFadedStagePart(1, battleOrderingTable + 0x40a4, 3, 0);
            DrawFadedStagePart(5, battleOrderingTable + 0x40a4, 3, 0);
        }
        if (!(stageHideFlags & 1)) {
            if (!(stageHideFlags & 4)) {
                DrawFadedStagePart(2, battleOrderingTable + 0x40a4, 4, 0);
                PsxRotMatrixYXZ((EffectScratchVector *)stageNode4Turn, (PsxMatrix *)stageNode4Matrix);
                ApplyChildMatrix((PsxMatrixNode *)stageNode4Matrix);
                DrawFadedStagePart(3, battleOrderingTable + 0x40a4, 4, 0);
                DrawFadedStagePart(4, battleOrderingTable + 0x40a4, 4, 0);
            }
            if (!battlePaused) {
                stageNode1TurnZ += 8;
                stageNode1Height = 0xf63c;
            }
            PsxRotMatrixYXZ((EffectScratchVector *)stageNode1Turn, (PsxMatrix *)stageNode1Matrix);
            ApplyChildMatrix((PsxMatrixNode *)stageNode1Matrix);
            if (!battlePaused) {
                stageNode2TurnZ += 6;
                stageNode2Height = 0xf63c;
            }
            PsxRotMatrixYXZ((EffectScratchVector *)stageNode2Turn, (PsxMatrix *)stageNode2Matrix);
            ApplyChildMatrix((PsxMatrixNode *)stageNode2Matrix);
            if (!battlePaused) {
                stageNode3TurnZ += 4;
                stagePart3Height = 0xf63c;
            }
            PsxRotMatrixYXZ((EffectScratchVector *)stagePart3Turn, (PsxMatrix *)stagePart3Matrix);
            ApplyChildMatrix((PsxMatrixNode *)stagePart3Matrix);
            DrawFadedStagePart(8, battleOrderingTable + 0x4070, 0, 0);
        }
        break;
    case 5:
        if (!(stageHideFlags & 2)) {
            DrawFadedStagePart(1, battleOrderingTable + 112, 12, 0);
            for (part = 5; part < header->groundPartsEnd; part++) {
                DrawFadedStagePart(part, battleOrderingTable + 112, 12, 0);
            }
        }
        if (!(stageHideFlags & 1)) {
            if (!(stageHideFlags & 4)) {
                DrawFadedStagePart(2, battleOrderingTable + 0x40a4, 4, 0);
                DrawFadedStagePart(3, battleOrderingTable + 0x40a4, 4, 0);
                DrawFadedStagePart(4, battleOrderingTable + 0x40a4, 4, 0);
            }
            for (part = header->groundPartsEnd; part < partCount; part++) {
                DrawFadedStagePart(part, battleOrderingTable + 112, 12, 0);
            }
        }
    }
}

/* WHAT IT DOES: Draws one piece of the landscape that passes by the stage and moves it on.
 * HOW: A piece that has reached its end place starts again at its start place. Each piece is
 *      made of the parts 8 to 10.
 * Entry: number of the stage node, the step per frame, the start place and the end place along
 *        z.
 * Exit: nothing; the piece is moved unless the battle is paused. */
/* @implements 0x0042EF22 ff7 DrawPassingLandscape */
void DrawPassingLandscape(s8 node, s16 step, int startZ, int endZ)
{
    PsxRotMatrixYXZ((EffectScratchVector *)(node * 52 + (int)&stageNodeTurns[0].turnX), (PsxMatrix *)(node * 52 + (int)stagePartMatrices));
    ApplyChildMatrix((PsxMatrixNode *)(node * 52 + (int)stagePartMatrices));
    if (stageNodeTurns[node].z == endZ) {
        stageNodeTurns[node].z = startZ;
    }
    if (!battlePaused) {
        stageNodeTurns[node].z += step;
    }
    DrawFadedStagePart(8, battleOrderingTable + 112, 12, 0);
    DrawFadedStagePart(9, battleOrderingTable + 112, 12, 0);
    DrawFadedStagePart(10, battleOrderingTable + 112, 12, 0);
}

/* WHAT IT DOES: Shakes the whole stage like a train that runs over its rails.
 * HOW: Lifts the stage by 40 in one of four frames and by 80 more in one of 32. The rest of the
 *      time it lies at 0.
 * Entry: nothing.
 * Exit: nothing; the height of the first node is set unless the battle is paused. */
/* @implements 0x0042EFF8 ff7 RattleStage */
void RattleStage(void)
{
    if (battlePaused) {
    } else {
        stageNodeTurns[0].y = 0;
        if (!stageShakeCounter[0]) {
            stageNodeTurns[0].y -= 40;
        }
        if (!stageShakeCounter2) {
            stageNodeTurns[0].y -= 80;
        }
        stageShakeCounter[0]--;
        stageShakeCounter[0] &= 3;
        stageShakeCounter2--;
        stageShakeCounter2 &= 0x1f;
    }
}

/* WHAT IT DOES: Lets a node of the stage sway up and down.
 * HOW: Moves it by 25 in each frame, 16 frames one way and 16 back.
 * Entry: number of the node, 0 or 1.
 * Exit: nothing; the height of the node is changed. */
/* @implements 0x0042F096 ff7 SwayStageNode */
void SwayStageNode(int node)
{
    if (stageShakeCounter[node] < 16) {
        stageNodeTurns[node].y -= 25;
    } else {
        stageNodeTurns[node].y += 25;
    }
    stageShakeCounter[node]--;
    stageShakeCounter[node] &= 0x1f;
}

/* WHAT IT DOES: Draws one part of the stage in the colour it is faded to.
 * HOW: Puts the far colour and the alpha of the fade level together. The depth, the shift and
 *      the last value are left from an older way of drawing and are not read.
 * Entry: number of the part, the place in the depth table, a shift and a flag.
 * Exit: nothing. */
/* @implements 0x0042F11D ff7 DrawFadedStagePart */
void DrawFadedStagePart(int part, int depthPlace, int depthShift, int drawFlag)
{
    int farColour;
    int scenery;
    int colour[1];
    int alpha;

    if (!stageDrawOn || !IsPrimitiveDrawingOn()) {
    } else if (battleResources) {
        scenery = *(int *)battleResources;
        if (scenery) {
            alpha = FadeToAlpha(stageFadeLevel);
            farColour = PsxGetFarColour();
            colour[0] = farColour;
            *(u8 *)((char *)colour + 3) = alpha;
            DrawStagePart(colour[0], part, (LoadedBattleStage *)scenery);
        }
    }
}

/* WHAT IT DOES: Notes the party's models for drawing in this frame.
 * HOW: Sets the look of each member by its statuses. A member whose script is halted is not
 *      drawn.
 * Entry: nothing.
 * Exit: nothing; the models are noted. */
/* @implements 0x0042F18F ff7 QueuePartyModels */
void QueuePartyModels(void)
{
    int member;

    for (member = 0; member < 3; member++) {
        if (!(battleActorStates[member].displayFlags & 2)) {
            UpdateActorStatusLook(member);
            QueueActorModel(1, 0, member);
        } else {
            QueueActorModel(0, 0, member);
        }
    }
}

/* WHAT IT DOES: Notes the enemies' models for drawing in this frame.
 * HOW: Sets the look of each enemy by its statuses. An enemy without display flag 0x80 or with
 *      a halted script is not drawn.
 * Entry: nothing.
 * Exit: nothing; the models are noted. */
/* @implements 0x0042F1F7 ff7 QueueEnemyModels */
void QueueEnemyModels(void)
{
    int enemy;

    for (enemy = 4; enemy < enemyCount + 4; enemy++) {
        if (battleActorStates[enemy].displayFlags & 0x80) {
            if (!(battleActorStates[enemy].displayFlags & 2)) {
                UpdateActorStatusLook(enemy);
                QueueActorModel(1, 1, enemy);
            } else {
                QueueActorModel(0, 1, enemy);
            }
        } else {
            QueueActorModel(0, 1, enemy);
        }
    }
}

/* WHAT IT DOES: Prepares the colouring of a shadow before its corners are drawn.
 * HOW: Notes what the graphics device can do and starts to count the corners at 0.
 * Entry: nothing.
 * Exit: nothing; the two marks are set. */
/* @implements 0x0042F297 ff7 BeginShadowCorners */
void BeginShadowCorners(void)
{
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    if (graphics->deviceFlags & 1) {
        shadowDeviceAbility = 1;
    } else {
        shadowDeviceAbility = 0;
    }
    shadowCornerCount = 0;
}

/* WHAT IT DOES: Sets how dark one corner of a shadow is.
 * HOW: A shadow is 96 of 255 dark, less when the actor fades. On a device with the ability
 *      asked for, the third corner is the fully dark one.
 * Entry: the colour to change and the colour of the corner.
 * Exit: nothing; the alpha of the colour is set and the corner is counted. */
/* @implements 0x0042F2D7 ff7 ShadeShadowCorner */
void ShadeShadowCorner(ShadedCornerColour *shadedColour, ShadowCornerColours *cornerColour)
{
    if (cornerColour->alpha == 255) {
        if (shadowDeviceAbility && shadowCornerCount == 2) {
            shadedColour->alpha = 255;
        } else {
            shadedColour->alpha = 96;
        }
    } else if (shadowDeviceAbility && shadowCornerCount == 2) {
        shadedColour->alpha = cornerColour->alpha;
    } else {
        shadedColour->alpha = cornerColour->alpha * 96 / 255;
    }
    shadowCornerCount++;
}

/* WHAT IT DOES: Draws an actor with its colour, size, texture movement and transparency, and
 *      its shadow.
 * HOW: Works out the size, chooses the light by colour and transparency, and puts the model in
 *      its pose at its place. The node it hangs on is the stage, the second platform, the
 *      camera for the effect creature, or a part of another actor. The status marks are drawn
 *      and the actor's place on the screen is found. The shadow is the flat model of the
 *      battle, turned and stretched under the actor; it lies 4 or 10 above the floor and is
 *      lighter for actors that no longer count. Model 158 is always see-through, model 101 has
 *      no shadow, and model 33 is lit as the effect creature is. With the fixed camera on, a
 *      raised place over each member is kept, which nothing reads.
 * Entry: the actor.
 * Exit: nothing; the bone places, the matrices and the place on the screen are set. */
/* @implements 0x0042F358 ff7 DrawBattleActor */
void DrawBattleActor(int actor)
{
    int shadowColour;
    int farColour;
    int thisShadowPlaceCopy[16];
    float turnedOffsetNow[2];
    float thisTurnedOffsetZ;
    int theShadowM00;
    int myShadowM01;
    int shadowM02Here;
    int ownNotUsed;
    int placeM10;
    int myPlaceM11;
    int shadowM12Here;
    int spareUsed;
    int shadowM20Here;
    int placeM21Word;
    int ownPlaceM22;
    int unusedWord;
    float thisShadowX;
    int placeYHeld;
    float placeZKept;
    int notUsed;
    float theShadowSizeX;
    int theShadowSizeY;
    float myShadowSizeZ;
    int shadowModel;
    int curStage;
    int sizeMatrix[16];
    int turnM00Used;
    int facingM01Kept;
    int turnM02;
    int unusedHere;
    int ownTurnM10;
    int facingM11;
    int facingM12;
    int spare;
    int facingM20;
    int facingM21;
    int myTurnM22;
    int unused[5];
    int shadowHeight;
    int oneShadowView[16];
    DrawnPolygonSet *myShadowPolygons;
    int thePartPlace;
    float seenX;
    float screenY;
    int unusedNow[2];
    int theClipPoint[4];
    int centrePartHere;
    int partyActorNow;
    BattleStageHeader *header;
    float scrollRowsLocal;
    float scrollColumnsUsed;
    ActorModelPlacement *thePlacement;
    int unused_work_held;
    BossModelRequest *drawWork;
    PsxTurnMatrix *baseMatrixNow;
    Skeleton *curSkeleton;
    int oneDrawStateData[17];
    int sizeZ;
    ModelDrawState *look;
    int sizeY;
    int sizeXHere;
    int withoutShadowVal;
    int lit_as_creature;
    int seeThroughNow;
    int ownModel;
    GraphicsState *oneGraphicsState;
    int boneMatrix[8];
    int alwaysClear;
    int opacityHeld;

    unused_work_held = spareDrawWork;
    drawWork = actorDrawWork;
    if (!IsPrimitiveDrawingOn()) {
    } else {
        *battleWorkD = 0;
        if (actorLooks[actor].flags & 0x20) {
            *battleWorkA = actorLooks[actor].scaleX * battleActorStates[actor].scale >> 12;
            *battleWorkB = actorLooks[actor].scaleY * battleActorStates[actor].scale >> 12;
            *battleWorkC = actorLooks[actor].scaleZ * battleActorStates[actor].scale >> 12;
        } else {
            *battleWorkC = battleActorStates[actor].scale;
            *battleWorkB = *battleWorkC;
            *battleWorkA = *battleWorkB;
        }
        sizeXHere = *battleWorkA;
        sizeY = *battleWorkB;
        sizeZ = *battleWorkC;
        PsxSetFarColour(battleActorStates[actor].red, battleActorStates[actor].green, battleActorStates[actor].blue);
        look = (ModelDrawState *)oneDrawStateData;
        seeThroughNow = 0;
        curSkeleton = 0;
        ownModel = 0;
        oneGraphicsState = GetGraphicsState();
        if (battleActorStates[actor].modelId == 33) {
            lit_as_creature = 1;
        } else {
            lit_as_creature = 0;
        }
        if (battleActorStates[actor].modelId == 158) {
            alwaysClear = 1;
        } else {
            alwaysClear = 0;
        }
        if (battleActorStates[actor].modelId == 101) {
            withoutShadowVal = 1;
        } else {
            withoutShadowVal = 0;
        }
        ownModel = battleActorStates[actor].model;
        if (ownModel) {
            InitVertexEffect(0, look);
            farColour = PsxGetFarColour();
            look->colour = farColour;
            opacityHeld = FadeToAlpha(battleActorStates[actor].transparency);
            *(u8 *)((char *)look + 11) = opacityHeld;
            if (alwaysClear) {
                battleActorStates[actor].renderFlags |= 8;
            }
            if (battleActorStates[actor].renderFlags & 8) {
                if (look->colour & 0xffffff) {
                    if (actor == 3) {
                        look->lightMode = 9;
                    } else {
                        look->lightMode = 11;
                    }
                } else if (actor == 3) {
                    look->lightMode = 10;
                } else {
                    look->lightMode = 12;
                }
                seeThroughNow = 1;
            } else if (look->colour & 0xffffff) {
                if (actor == 3) {
                    look->lightMode = 9;
                } else if (lit_as_creature) {
                    look->lightMode = 9;
                } else {
                    look->lightMode = 11;
                }
            } else if (actor == 3) {
                look->lightMode = 10;
            } else if (lit_as_creature) {
                look->lightMode = 10;
            } else {
                look->lightMode = 12;
            }
            if (actorLooks[actor].textureScrollOn) {
                if (*(s16 *)((char *)actorLooks + actor * 116 + 46)) {
                    look->scrollMode = 2;
                    scrollColumnsUsed = (float)(actorLooks[actor].textureScroll & 0xff);
                    scrollRowsLocal = (float)(actorLooks[actor].textureScroll >> 8);
                    look->scrollU = scrollColumnsUsed * 0.00390625f;
                    look->scrollV = scrollRowsLocal * 0.00390625f;
                } else {
                    look->scrollMode = 1;
                }
            }
            curSkeleton = (Skeleton *)*(int *)((char *)ownModel + 4);
            *(int *)&curSkeleton->isActive = 0;
            SetSkeletonColourEffect(look, curSkeleton);
            thePlacement = (ActorModelPlacement *)(ownModel + 32);
            thePlacement->scaleX = (float)sizeXHere / 4096.0f;
            thePlacement->scaleY = (float)sizeY / 4096.0f;
            thePlacement->scaleZ = (float)sizeZ / 4096.0f;
            thePlacement->turnX = (float)battleActorStates[actor].turnX * 0.087890625f;
            thePlacement->turnY = (float)battleActorStates[actor].turnY * 0.087890625f;
            thePlacement->turnZ = (float)battleActorStates[actor].turnZ * 0.087890625f;
            thePlacement->x = (float)battleActorStates[actor].x;
            thePlacement->y = (float)battleActorStates[actor].y;
            thePlacement->z = (float)battleActorStates[actor].z;
            thePlacement->partPositions = actor * 0x1aec + (int)&battleActorStates[0].partPositions;
            thePlacement->boneMatrices = actor * 0x1aec + (int)actorBoneMatrices;
            if (battleActorStates[actor].vertexEffectOn) {
                curSkeleton->poseEffect = (int *)(actor * 0x1aec + (int)&battleActorStates[0].vertexEffectOn);
            } else {
                curSkeleton->poseEffect = 0;
            }
            header = GetStageHeader((int *)battleResources);
            if (header->stageKind == 2) {
                if (actor < 3) {
                    baseMatrixNow = (PsxTurnMatrix *)stagePartMatrices;
                } else {
                    baseMatrixNow = (PsxTurnMatrix *)stageNode1Matrix;
                }
            } else if (actor == 3) {
                baseMatrixNow = (PsxTurnMatrix *)battleCameraMatrix;
            } else {
                baseMatrixNow = (PsxTurnMatrix *)stagePartMatrices;
            }
            if (actorLooks[actor].flags & 1) {
                GetActorBoneMatrix(battleActorStates[actor].carrier, battleActorStates[actor].carrierBone, (PsxTurnMatrix *)boneMatrix);
                baseMatrixNow = (PsxTurnMatrix *)boneMatrix;
            }
            PsxMatrixToTransposedFloat(baseMatrixNow, (Matrix4 *)(actor * 0x1aec + (int)actorViewMatrices));
            SetCameraMatrix(actor * 0x1aec + (int)actorViewMatrices, oneGraphicsState);
            SetBattleModelPose(battleActorStates[actor].weaponAnimationSet, battleActorStates[actor].animationIndex, battleActorStates[actor].animationFrame, ownModel);
            *(Block116 *)((char *)savedActorModelStates + actor * 116) = *(Block116 *)((char *)ownModel + 32);
            ClearMatrixLastColumn((Matrix4 *)(actor * 0x1aec + (int)actorBoneMatrices));
            MultiplyMoveMatrix((int)curSkeleton + 100, actor * 0x1aec + (int)actorViewMatrices, actor * 0x1aec + (int)actorBoneMatrices);
            PsxSetRotMatrix(baseMatrixNow);
            PsxSetTransMatrix((PsxMatrixNode *)baseMatrixNow);
            DrawActorStatusMarks(actor);
            if ((optionFlags & 0x300) == 256) {
                partyActorNow = actor;
                if (partyActorNow < 3) {
                    raisedMemberTurns[partyActorNow].parent = battleActorStates[partyActorNow].matrixParent;
                    raisedMemberTurns[partyActorNow].x = battleActorStates[partyActorNow].x;
                    raisedMemberTurns[partyActorNow].y = 0xfe0c;
                    raisedMemberTurns[partyActorNow].z = battleActorStates[partyActorNow].z;
                    raisedMemberTurns[partyActorNow].turnX = battleActorStates[partyActorNow].turnX;
                    raisedMemberTurns[partyActorNow].turnY = battleActorStates[partyActorNow].turnY;
                    raisedMemberTurns[partyActorNow].turnZ = battleActorStates[partyActorNow].turnZ;
                    PsxRotMatrixYXZ((EffectScratchVector *)(partyActorNow * 52 + (int)&raisedMemberTurns[0].turnX), (PsxMatrix *)(partyActorNow * 52 + (int)raisedMemberMatrices));
                    ApplyChildMatrix((PsxMatrixNode *)(partyActorNow * 52 + (int)raisedMemberMatrices));
                }
            }
            centrePartHere = battleActorStates[actor].centerPart;
            thePartPlace = (int)&battleActorStates[0].partPositions + actor * 0x1aec + centrePartHere * 12;
            if (ProjectPointToScreen((Matrix4 *)(actor * 0x1aec + (int)actorViewMatrices), thePartPlace, (ClipPoint *)theClipPoint, (ScreenPoint *)&seenX)) {
                actorScreenPlaces[actor].markX = (int)seenX;
                actorScreenPlaces[actor].markY = (int)screenY;
            } else {
                actorScreenPlaces[actor].markX = 0xffff;
                actorScreenPlaces[actor].markY = 0xffff;
            }
        }
        if (!(battleActorStates[actor].displayFlags & 4) && (!(battleActorStates[actor].displayFlags & 0x10) && (ownModel && !withoutShadowVal))) {
            if (!(activeActors & 1 << actor)) {
                PsxSetFarColour(battleActorStates[actor].red / 4, battleActorStates[actor].red / 4, battleActorStates[actor].red / 4);
            } else {
                PsxSetFarColour(0, 0, 0);
            }
            if (curSkeleton) {
                *(Block64 *)&theShadowM00 = *(Block64 *)((char *)curSkeleton + 100);
                MakeRotationMatrixY((float)battleActorStates[actor].turnY * 0.087890625f, (Matrix4 *)&turnM00Used);
                theShadowM00 = turnM00Used;
                myShadowM01 = facingM01Kept;
                shadowM02Here = turnM02;
                placeM10 = ownTurnM10;
                myPlaceM11 = facingM11;
                shadowM12Here = facingM12;
                shadowM20Here = facingM20;
                placeM21Word = facingM21;
                ownPlaceM22 = myTurnM22;
                curStage = *(int *)battleResources;
                if (IsStageFloorDepthTested(*(int *)curStage)) {
                    shadowHeight = -0x3ee00000;
                } else {
                    shadowHeight = -0x3f800000;
                }
                if (battleActorStates[actor].shadowOffsetZ == -1) {
                    thisShadowX = 0.0f;
                    placeYHeld = shadowHeight;
                    placeZKept = 0.0f;
                } else {
                    theShadowSizeX = 0.0f;
                    theShadowSizeY = 0;
                    myShadowSizeZ = (float)battleActorStates[actor].shadowOffsetZ;
                    TransformPoint((int)&turnM00Used, (int)&theShadowSizeX, (int)turnedOffsetNow);
                    thisShadowX += turnedOffsetNow[0];
                    placeYHeld = shadowHeight;
                    placeZKept += thisTurnedOffsetZ;
                }
                theShadowSizeX = (float)battleActorStates[actor].shadowScaleX / 4096.0f;
                theShadowSizeY = 0x3f800000;
                myShadowSizeZ = (float)battleActorStates[actor].shadowScaleZ / 4096.0f;
                theShadowSizeX = (float)sizeXHere / 4096.0f * theShadowSizeX;
                myShadowSizeZ = (float)sizeZ / 4096.0f * myShadowSizeZ;
                *(Block64 *)thisShadowPlaceCopy = *(Block64 *)&theShadowM00;
                MakeScaleMatrix((DrawVertex *)&theShadowSizeX, (Matrix4 *)sizeMatrix);
                MultiplyMoveMatrix((int)sizeMatrix, (int)thisShadowPlaceCopy, (int)&theShadowM00);
                MultiplyMatrix((int)&theShadowM00, actor * 0x1aec + (int)actorViewMatrices, (int)oneShadowView);
                shadowModel = *(int *)((char *)battleResources + 4);
                myShadowPolygons = (DrawnPolygonSet *)*(int *)((char *)shadowModel + 4);
                InitVertexEffect(16, look);
                look->drawHookOn = 1;
                shadowColour = PsxGetFarColour();
                look->colour = shadowColour;
                opacityHeld = FadeToAlpha(battleActorStates[actor].transparency);
                *(u8 *)((char *)look + 11) = opacityHeld;
                look->drawHook = (int)BeginShadowCorners;
                look->vertexHook = (int)ShadeShadowCorner;
                myShadowPolygons->effectOn = 1;
                myShadowPolygons->effect = look;
                SetModelMatrix((int)oneShadowView, (int *)shadowModel, oneGraphicsState);
                if (!oneGraphicsState->drawPass) {
                } else {
                    ApplyPolygonSetEffect(look, myShadowPolygons);
                }
                DrawModelPolygonSet(shadowModel, oneGraphicsState);
            }
        }
        if (!(battleActorStates[actor].displayFlags & 4)) {
            if (seeThroughNow) {
                UseBlendState(1, oneGraphicsState);
                ForceBlendState(1, oneGraphicsState);
                if (alwaysClear) {
                    SetRenderFeature(14, 1, oneGraphicsState);
                    DrawSkeletonParts(curSkeleton, oneGraphicsState);
                    SetRenderFeature(14, 0, oneGraphicsState);
                } else {
                    DrawSkeletonParts(curSkeleton, oneGraphicsState);
                }
                StopForcedBlendState(oneGraphicsState);
            } else {
                DrawSkeletonParts(curSkeleton, oneGraphicsState);
            }
        }
    }
}

/* WHAT IT DOES: Copies the matrix each body part of an actor hangs on into the shared work
 *      memory.
 * HOW: Every part overwrites the one before, so only the last one stays. Nothing in the source
 *      calls it by name.
 * Entry: the actor.
 * Exit: nothing; the shared work memory is changed. */
/* @implements 0x004301D6 ff7 CopyBoneParentMatrices */
void CopyBoneParentMatrices(int actor)
{
    int part;
    ActorBoneNode *boneNode;

    childMatrixWork = battleWorkArea;
    for (part = 0; part < battleActorStates[actor].partCount; part++) {
        boneNode = (ActorBoneNode *)((int)actorBoneRotations + actor * 0x1aec + part * 52);
        *childMatrixWork = boneNode->parent;
        *(Block30 *)((char *)childMatrixWork + 4) = *(Block30 *)*childMatrixWork;
    }
}

/* WHAT IT DOES: Joins a matrix to the one it hangs on and sets it for drawing.
 * HOW: Copies the parent matrix, multiplies the two, and moves the place of the child by the
 *      parent. The child's turn is replaced by the joined one.
 * Entry: the matrix.
 * Exit: nothing; the matrix and the present matrix of the library are set. */
/* @implements 0x00430258 ff7 ApplyChildMatrix */
void ApplyChildMatrix(PsxMatrixNode *node)
{
    int flags;

    childMatrixWork = battleWorkArea;
    *childMatrixWork = node->parent;
    *(Block30 *)((char *)childMatrixWork + 4) = *(Block30 *)*childMatrixWork;
    PsxMulMatrix2((PsxMatrix *)((int)childMatrixWork + 4), node);
    PsxSetRotMatrix((PsxTurnMatrix *)((int)childMatrixWork + 4));
    PsxSetTransMatrix((PsxMatrixNode *)((int)childMatrixWork + 4));
    PsxRotTrans((EffectScratchVector *)((int)node + 38), (EffectScratchWork *)((int)node + 18), &flags);
    PsxSetRotMatrix((PsxTurnMatrix *)node);
    PsxSetTransMatrix(node);
}

/* WHAT IT DOES: Scales a matrix and sets it for drawing.
 * HOW: Scales its columns, then sets the turn and the move.
 * Entry: the matrix and the scale.
 * Exit: nothing; the matrix and the present matrix of the library are set. */
/* @implements 0x00430301 ff7 ScaleAndUseMatrix */
void ScaleAndUseMatrix(PsxTurnMatrix *matrix, ScaleWork *scale)
{
    PsxScaleMatrix((PsxMatrix *)matrix, scale);
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
}

/* WHAT IT DOES: Sets one switch of a polygon set, used for the parts of Cloud's last weapon.
 * HOW: The switch is 1 when the weapon is solid and 0 when it fades; what it does in the
 *      drawing is not known.
 * Entry: the value and the polygon set.
 * Exit: nothing; the polygon set is changed. */
/* @implements 0x0043032E ff7 SetWeaponPartSolid */
void SetWeaponPartSolid(int isOn, WeaponPartPolygonSet *polygonSet)
{
    polygonSet->solidSwitch = isOn;
}

/* WHAT IT DOES: Draws the weapon in the hand of a party member.
 * HOW: Chooses the weapon model by the equipment and colours it as the actor. Weapon model 15
 *      of character model 0 changes with Cloud's HP: its colours are mixed by the ratio of HP
 *      left. The weapon takes the pose of the same animation, which stands 52 places further in
 *      the list, or 8 in the second list. At the end the matrix of the weapon is kept for
 *      effects.
 * Entry: the party member.
 * Exit: nothing; the weapon matrix of the actor is set. */
/* @implements 0x0043033C ff7 DrawActorWeapon */
void DrawActorWeapon(int member)
{
    int curFarColour;
    Matrix4 *weaponMatrix;
    WeaponPolygonSet *myWeaponSet;
    WeaponModelPlacement *onePlacement;
    int cloudHp;
    int switchOn;
    int drawMask;
    int weaponNumber;
    int weaponBones;
    int drawStateSpaceLocal[17];
    int hpWeapon;
    ModelDrawState *state;
    int actorModel;
    int animationShiftNow;
    int alpha;
    PartyMemberStats *oneStats;

    if (!IsPrimitiveDrawingOn()) {
    } else if (!(battleActorStates[member].displayFlags & 4)) {
        PsxSetFarColour(battleActorStates[member].red, battleActorStates[member].green, battleActorStates[member].blue);
        oneStats = GetMemberBattleRecord(member);
        if (oneStats) {
            weaponNumber = oneStats->weaponModel & 0xf;
            if (!battleActorStates[member].modelId && weaponNumber == 15) {
                hpWeapon = 1;
            } else {
                hpWeapon = 0;
            }
            actorModel = battleActorStates[member].model;
            if (actorModel && *(int *)((char *)actorModel + 28)) {
                weaponBones = *(int *)((char *)*(int *)((char *)actorModel + 28) + weaponNumber * 4);
                if (weaponBones) {
                    state = (ModelDrawState *)drawStateSpaceLocal;
                    InitVertexEffect(0, state);
                    curFarColour = PsxGetFarColour();
                    state->colour = curFarColour;
                    alpha = FadeToAlpha(battleActorStates[member].transparency);
                    *(u8 *)((char *)state + 11) = alpha;
                    if (battleActorStates[member].renderFlags & 8) {
                        if (battleActorStates[member].red || (battleActorStates[member].green || battleActorStates[member].blue)) {
                            state->lightMode = 9;
                        } else {
                            state->lightMode = 10;
                        }
                    } else if (battleActorStates[member].red || (battleActorStates[member].green || battleActorStates[member].blue)) {
                        state->lightMode = 9;
                    } else {
                        state->lightMode = 10;
                    }
                    if (hpWeapon) {
                        if (battleActorStates[member].renderFlags & 8) {
                            switchOn = 0;
                            UseSmoothRenderState(GetGraphicsState());
                        } else {
                            switchOn = 1;
                        }
                        ForEachSkeletonPart(switchOn, (int)SetWeaponPartSolid, (Skeleton *)weaponBones);
                        drawMask = -4;
                        MaskSkeletonDrawFlags(drawMask, weaponBones);
                        cloudHp = GetCloudHpRatio();
                        ForEachSkeletonPart(cloudHp, (int)SetPolygonSetGreyNoise, (Skeleton *)weaponBones);
                    }
                    SetSkeletonColourEffect(state, (Skeleton *)weaponBones);
                    onePlacement = (WeaponModelPlacement *)(actorModel + 32);
                    onePlacement->partPositions = 0;
                    onePlacement->boneMatrices = 0;
                    if (battleActorStates[member].weaponAnimationSet) {
                        animationShiftNow = 8;
                        SetBattleWeaponPose(battleActorStates[member].weaponAnimationSet, battleActorStates[member].animationIndex + animationShiftNow, battleActorStates[member].animationFrame, weaponNumber, actorModel);
                    } else {
                        animationShiftNow = 52;
                        SetBattleWeaponPose(battleActorStates[member].weaponAnimationSet, battleActorStates[member].animationIndex + animationShiftNow, battleActorStates[member].animationFrame, weaponNumber, actorModel);
                    }
                    myWeaponSet = (WeaponPolygonSet *)*(int *)((char *)*(int *)((char *)*(int *)((char *)*(int *)((char *)weaponBones + 20) + 24) + 4) + 4);
                    weaponMatrix = GetMatrixOfKind(0, myWeaponSet->matrixSet);
                    TransposedFloatMatrixToPsx((PsxTurnMatrix *)(member * 64 + (int)actorWeaponMatrices), weaponMatrix);
                }
            }
        }
    }
}

/* WHAT IT DOES: Draws the first weapon of a model a second time, as the second weapon of an
 *      actor.
 * HOW: Colours it as the actor and gives it the pose of the same animation, which stands 16
 *      places further in the list.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x004306DB ff7 DrawActorSecondWeapon */
void DrawActorSecondWeapon(int actor)
{
    int farColour;
    SecondWeaponPlacement *place;
    int weaponNumber;
    int weapon;
    int drawStateDataHere[17];
    ModelDrawState *state;
    int actorModel;
    int alpha;

    if (!IsPrimitiveDrawingOn()) {
    } else if (!(battleActorStates[actor].displayFlags & 4)) {
        PsxSetFarColour(battleActorStates[actor].red, battleActorStates[actor].green, battleActorStates[actor].blue);
        weaponNumber = 0;
        actorModel = battleActorStates[actor].model;
        if (actorModel) {
            weapon = *(int *)((char *)*(int *)((char *)actorModel + 28) + weaponNumber * 4);
            if (weapon) {
                state = (ModelDrawState *)drawStateDataHere;
                InitVertexEffect(0, state);
                farColour = PsxGetFarColour();
                state->colour = farColour;
                alpha = FadeToAlpha(battleActorStates[actor].transparency);
                *(u8 *)((char *)state + 11) = alpha;
                if (battleActorStates[actor].renderFlags & 8) {
                    if (battleActorStates[actor].red || (battleActorStates[actor].green || battleActorStates[actor].blue)) {
                        state->lightMode = 9;
                    } else {
                        state->lightMode = 10;
                    }
                } else if (battleActorStates[actor].red || (battleActorStates[actor].green || battleActorStates[actor].blue)) {
                    state->lightMode = 9;
                } else {
                    state->lightMode = 10;
                }
                SetSkeletonColourEffect(state, (Skeleton *)weapon);
                place = (SecondWeaponPlacement *)(actorModel + 32);
                place->partPositions = 0;
                SetBattleWeaponPose(battleActorStates[actor].weaponAnimationSet, battleActorStates[actor].animationIndex + 16, battleActorStates[actor].animationFrame, weaponNumber, actorModel);
            }
        }
    }
}

/* WHAT IT DOES: Does nothing.
 * HOW: Is called with an actor and a number from 0, 16, 17 or 18 on, once for each loaded
 *      model.
 * Entry: the actor and the number, neither of which is read.
 * Exit: nothing. */
/* @implements 0x004308EC ff7 SetActorPicturePlace */
void SetActorPicturePlace(s16 actor, int placeNumber)
{
}

/* WHAT IT DOES: Hangs the matrices of an actor on the stage or the camera.
 * HOW: The effect creature hangs on the camera and all others on the stage. On the stage with
 *      two platforms the enemies hang on the second one. The bones hang on the actor, the
 *      changes to its points are cleared, and so is the movement its last animation gave it.
 * Entry: the actor, a value for the last step, and 1 for an enemy.
 * Exit: nothing; the matrices are linked. */
/* @implements 0x004308F1 ff7 ResetActorMatrices */
void ResetActorMatrices(s16 actor, int rootFrame, int isEnemy)
{
    BattleStageHeader *stageHeader;

    stageHeader = GetStageHeader((int *)battleResources);
    ClearMemory(28, actor * 0x1aec + (int)&battleActorStates[0].vertexEffectOn);
    if (stageHeader->stageKind == 2) {
        if (!isEnemy) {
            SetMatrixParent((int)stagePartMatrices, (PsxMatrixNode *)(actor * 0x1aec + (int)actorRootMatrices));
        } else {
            SetMatrixParent((int)stageNode1Matrix, (PsxMatrixNode *)(actor * 0x1aec + (int)actorRootMatrices));
        }
    } else if (actor == 3) {
        SetMatrixParent((int)battleCameraMatrix, (PsxMatrixNode *)(actor * 0x1aec + (int)actorRootMatrices));
    } else {
        SetMatrixParent((int)stagePartMatrices, (PsxMatrixNode *)(actor * 0x1aec + (int)actorRootMatrices));
    }
    SetMatrixParent(actor * 0x1aec + (int)actorRootMatrices, (PsxMatrixNode *)(actor * 0x1aec + (int)actorBoneRotations));
    ResetActorRootMotion(actor * 0x1aec + (int)&battleActorStates[0].partCount, rootFrame, actor);
}

/* WHAT IT DOES: Hangs a matrix on another one.
 * HOW: Stores the address of the parent.
 * Entry: the parent and the matrix.
 * Exit: nothing; the matrix is linked. */
/* @implements 0x00430A09 ff7 SetMatrixParent */
void SetMatrixParent(int parentArg, PsxMatrixNode *node)
{
    node->parent = parentArg;
}

/* WHAT IT DOES: Starts the camera movement of the present animation record.
 * HOW: Movement -4 keeps the camera as it is. Otherwise the scripts of all four views are set
 *      to start, the camera tasks are dropped, and one of the three views is chosen by the
 *      frame counter.
 * Entry: nothing.
 * Exit: nothing; the camera movement is set. */
/* @implements 0x00430A17 ff7 StartRecordCamera */
void StartRecordCamera(void)
{
    int view;

    if (animRecords[animRecordPlace].camera != -4) {
        cameraMovement = animRecords[animRecordPlace].camera;
        cameraScriptsHeld = 0;
        targetScriptPlace3 = 255;
        targetScriptPlace2 = targetScriptPlace3;
        targetScriptPlace1 = targetScriptPlace2;
        cameraTargetTracks[0].scriptPlace = targetScriptPlace1;
        eyeScriptPlace3 = cameraTargetTracks[0].scriptPlace;
        eyeScriptPlace2 = eyeScriptPlace3;
        eyeScriptPlace1 = eyeScriptPlace2;
        cameraEyeTracks[0].scriptPlace = eyeScriptPlace1;
        ClearCameraTasks();
        if (cameraViewNumber != 3) {
            view = battleFrameCounter & 3;
            if (view != 3) {
                cameraViewNumber = view;
            }
        }
    }
}

/* WHAT IT DOES: Makes the matrix that takes the battle world to the camera.
 * HOW: Builds the view from the eye, the point looked at and the up direction, joins it with
 *      the turn and place of the camera node and scales the result by 1.
 * Entry: the camera node, the view matrix, the eye and the point looked at.
 * Exit: nothing; both matrices are set. */
/* @implements 0x00430AEB ff7 BuildBattleCameraMatrix */
void BuildBattleCameraMatrix(PsxMatrixNode *cameraNode, PsxTurnMatrix *viewMatrix, EffectScratchVector *eye, PointWork *target)
{
    int flags;

    BuildCameraMatrix(viewMatrix, eye, target, (ScaleWork *)cameraUpDirection);
    PsxRotMatrixYXZ((EffectScratchVector *)((int)cameraNode + 30), (PsxMatrix *)cameraNode);
    PsxTransMatrix(cameraNode, (EffectScratchWork *)((int)cameraNode + 38));
    PsxMulMatrix2((PsxMatrix *)viewMatrix, cameraNode);
    PsxSetRotMatrix(viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxRotTrans((EffectScratchVector *)((int)cameraNode + 38), (EffectScratchWork *)((int)cameraNode + 18), &flags);
    ScaleAndUseMatrix((PsxTurnMatrix *)cameraNode, (ScaleWork *)cameraMatrixScale);
}

/* WHAT IT DOES: Starts the music of the win.
 * HOW: Battles with flag 0x20 have none; for them only the requests are taken off.
 * Entry: nothing.
 * Exit: nothing; the requests for the pose and the music are cleared. */
/* @implements 0x00430B85 ff7 StartVictoryMusic */
void StartVictoryMusic(void)
{
    if (!(battleModeFlags & 0x20)) {
        CheckEffectThread();
        endMusicNumber = 46;
        PlayBattleEndMusic();
    } else {
        battleEndMusicPending = 0;
        victoryPosePending = 0;
    }
}

/* WHAT IT DOES: Starts the music for the end of a battle without a victory pose.
 * HOW: Takes piece 58.
 * Entry: nothing.
 * Exit: nothing; the requests for the pose and the music are cleared. */
/* @implements 0x00430BC1 ff7 StartEndMusic */
void StartEndMusic(void)
{
    CheckEffectThread();
    endMusicNumber = 58;
    PlayBattleEndMusic();
}

/* WHAT IT DOES: Plays the music chosen for the end of a battle.
 * HOW: Clears both requests and sends sound command 16.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00430BDA ff7 PlayBattleEndMusic */
void PlayBattleEndMusic(void)
{
    battleEndMusicPending = 0;
    victoryPosePending = 0;
    RunSoundCommand(16, endMusicNumber, 0, 0, 0, 0, 0, 0, 0);
}

/* WHAT IT DOES: Sets the first channel of the battle sounds to full volume.
 * HOW: Sets it to 127.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00430C0F ff7 ResetBattleSoundVolume */
void ResetBattleSoundVolume(void)
{
    SetSoundChannelVolume(127, 1);
}

/* WHAT IT DOES: Stops the sounds of the battle.
 * HOW: Sets the volume back to full and stops every effect.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00430C20 ff7 StopBattleSounds */
void StopBattleSounds(void)
{
    ResetBattleSoundVolume();
    StopAllSoundEffects();
}

/* WHAT IT DOES: Lets the music of the battle fade away.
 * HOW: Sends sound command 193 with a time of 300 and volume 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00430C2F ff7 FadeOutBattleMusic */
void FadeOutBattleMusic(void)
{
    RunSoundCommand(193, 300, 0, 0, 0, 0, 0, 0, 0);
}

/* WHAT IT DOES: Plays a sound in the middle on the fifth channel.
 * HOW: Passes the sound on.
 * Entry: number of the sound.
 * Exit: nothing. */
/* @implements 0x00430C54 ff7 PlayBattleSoundOnChannel5 */
void PlayBattleSoundOnChannel5(u16 sound)
{
    PlaySoundEffect(sound);
}

/* WHAT IT DOES: Plays a sound in the middle on the fourth channel.
 * HOW: Passes the sound on with the place 64.
 * Entry: number of the sound.
 * Exit: nothing. */
/* @implements 0x00430C6A ff7 PlayBattleSoundVoice4 */
void PlayBattleSoundVoice4(u16 sound)
{
    PlaySoundOnChannel(64, sound, 4);
}

/* WHAT IT DOES: Plays a sound in the middle.
 * HOW: Passes the sound on with the place 64 for the first channel.
 * Entry: number of the sound.
 * Exit: nothing. */
/* @implements 0x00430C84 ff7 PlayBattleSoundCentred */
void PlayBattleSoundCentred(u16 sound)
{
    PlaySoundOnChannels(64, sound, 0, 0, 0);
}

/* WHAT IT DOES: Plays a sound at the place of an actor or at a given place.
 * HOW: The place is the horizontal position of the actor on the screen scaled to 0 to 127, or
 *      the last parameter when the actor is -1.
 * Entry: the sound, the actor or -1, the place.
 * Exit: nothing. */
/* @implements 0x00430CA2 ff7 PlayBattleSoundAtActor */
void PlayBattleSoundAtActor(u16 sound, s16 actor, u8 place)
{
    s8 pan;

    if (actor == -1) {
        pan = place;
    } else {
        pan = actorScreenPlaces[actor].screenX / 5 * 2 & 0x7f;
    }
    PlaySoundOnChannels(pan, sound, 0, 0, 0);
}

/* WHAT IT DOES: Replaces the first animation record by a test spell.
 * HOW: The record becomes an action. When the first party member acts, it plays script 29 with
 *      the command and number set for the test. The switch for it is never set in the source.
 * Entry: nothing.
 * Exit: nothing; the first record is changed. */
/* @implements 0x00430CF3 ff7 SetTestAnimRecord */
void SetTestAnimRecord(void)
{
    animRecords[0].kind = 1;
    if (!animRecords[0].actor) {
        animRecords[0].animation = 29;
        animRecords[0].command = testAnimCommand;
        animRecords[0].action = testAnimAction;
        animRecords[0].camera = 0xffff;
    }
}
