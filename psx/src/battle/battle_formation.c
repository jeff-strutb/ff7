/* What a battle starts from: the look of the actors, the enemies of the formation and the nodes of the stage. */
#include "ff7.h"
#include "battle_rules.h"
#include "battle_picture.h"

#define STAGE_WITHOUT_SHADOWS 57
#define STAGE_WITH_RAIN 58
#define STAGE_NODES 10

/* The kinds of a stage, as its file gives them. */
#define STAGE_LONG 0
#define STAGE_HIGH 2
#define STAGE_PLAIN 3
#define STAGE_WIDE 4

/* The file of the stage. It begins with the offsets of its parts; the first part says what kind of stage it is. */
typedef struct {
    s32 count;                          /* 0x0 */
    s32 parts[1];                       /* 0x4 */
} StageFile;

typedef struct {
    u8 kind;                            /* 0x0 */
} StageHeader;

/* The numbers of the scene's enemies lie in front of the place of the battle. */
typedef struct {
    s16 enemyIds[4];                    /* 0x0 */
    BattleView view;                    /* 0x8 */
} SceneView;

extern SceneView sceneView;
extern MotionNode stagePartMatrices[];
extern StageFile stageFile;
extern s32 memberStatusShown[];
extern u8 emptyCallMade;
extern u8 screenFlashOn;
extern u8 cameraViewNumber;
extern u8 cameraGlideOn;
extern u8 hitsShownStart;
extern u8 hitsShown;
extern u8 singleTargetActor;
extern u8 turnMarkerHideUsed;
extern u8 turnMarkerHidden;
extern u8 cinematicEffectActive;
extern u8 victoryShown;
extern u8 escapeShown;
extern u8 defeatShown;
extern u8 endMusicStarted;
extern u8 actorMoveDelay;
extern s16 readyMembersCopy;
extern u8 stage_hide_flags;
extern u8 fixedCameraNumber;
extern s16 stageShakeCounter;
extern s16 stageShakeCounter2;
extern u8 stage_colour_red;
extern u8 stage_colour_green;
extern u8 stage_colour_blue;
extern u8 stageCounterSpare;
extern s16 stage_fade_level;

extern void StaggerEnemyScripts(void);
extern void ClearEffectTasks(void);
extern void ClearBattleMessages(void);
extern void SetupStageRain(void);

/*
 * @routine battle 800B3D88 PrepareEnemyActors
 * WHAT IT DOES: Makes the enemies ready to be shown.
 * HOW: Puts them in place, resets their looks and lets their movements begin apart.
 * Entry: nothing. Exit: nothing.
 */
void PrepareEnemyActors(void)
{
    PutEnemiesAtPlaces();
    ResetActorLooks(FIRST_ENEMY, UNITS);
    StaggerEnemyScripts();
}

/*
 * @routine battle 800B3DBC PreparePartyActors
 * WHAT IT DOES: Makes the party ready to be shown.
 * HOW: Puts the members in place and resets their looks; the second call does nothing. One stage has no shadows.
 * Entry: nothing. Exit: nothing.
 */
void PreparePartyActors(void)
{
    s32 i;

    PlacePartyActorsAtStart();
    ResetActorLooks(0, PARTY);
    ResetActorLooks(PARTY, PARTY);
    if (battleSetup.stage == STAGE_WITHOUT_SHADOWS) {
        for (i = 0; i < UNITS; i++) {
            battleModels[i].displayFlags |= NO_SHADOW;
        }
    }
}

/*
 * @routine battle 800B3E2C ResetBattleShow
 * WHAT IT DOES: Brings the show of the battle into its first state.
 * HOW: Clears the flags, the lists of tasks and the messages.
 * Entry: nothing. Exit: nothing.
 */
void ResetBattleShow(void)
{
    s32 i;

    battleShowState = 0;
    emptyCallMade = 0;
    screenFlashOn = 0;
    battleShowIdle = 1;
    cameraViewNumber = 0;
    cameraGlideOn = 1;
    animRecordPlace = 0;
    hitsShown = hitsShownStart = 0;
    actingActor = 0;
    singleTargetActor = 0;
    turnMarkerHidden = turnMarkerHideUsed = 0;
    cinematicEffectActive = 0;
    endMusicStarted = defeatShown = escapeShown = victoryShown = 0;
    actorMoveDelay = 0;
    readyMembersCopy = 0;
    stage_hide_flags = 0;
    for (i = 0; i < UNITS; i++) {
        battleModels[i].scriptIdle = 1;
    }
    for (i = 0; i < PARTY; i++) {
        memberStatusShown[i] = 0;
    }
    battleModels[actingActor].actionIndex = 0;
    actorFadeFrames = 14;
    animRecords[animRecordPlace].camera = -2;
    ClearEffectTasks();
    ClearBattleMessages();
}

/*
 * @routine battle 800B3FAC CountUsedEnemyKind
 * WHAT IT DOES: Finds out whether a kind of enemy of the scene appears in the formation, and counts it.
 * HOW: Looks through the six places.
 * Entry: the kind, 0 to 2. Exit: 0 when it appears, otherwise -1.
 */
s32 CountUsedEnemyKind(s32 kind)
{
    s32 i;

    for (i = 0; i < ENEMIES; i++) {
        if (sceneView.view.formationEnemies[i].enemy == kind) {
            formationShown.kindCount++;
            return 0;
        }
    }
    return -1;
}

/*
 * @routine battle 800B3FFC ReadBattleFormation
 * WHAT IT DOES: Reads the formation of the battle: which models have to be loaded and where each enemy stands.
 * HOW: A kind that does not appear is taken out, and the numbers of the kinds after it go down by one. The models of
 *      the enemies come after the three of the party in the list of models.
 * Entry: nothing. Exit: nothing; the kinds, the enemies and their places are set.
 */
void ReadBattleFormation(void)
{
    s32 i;

    shownFormation = sceneView.view.battleFormation;
    openingMovement = sceneView.view.openingCamera;
    fixedCameraNumber = 0;
    formationShown.kindCount = 0;
    for (i = 0; i < ENEMY_KINDS; i++) {
        if (CountUsedEnemyKind(i) == -1) {
            formationShown.modelNumbers[i] = -1;
        } else {
            formationShown.modelNumbers[i] = sceneView.enemyIds[i] + 20;
        }
    }
    formationShown.enemyCount = 0;
    for (i = 0; i < ENEMIES; i++) {
        if (sceneView.view.formationEnemies[i].enemy != -1) {
            formationShown.enemyCount++;
        }
    }
    for (i = 0; i < ENEMIES; i++) {
        formationShown.places[i].modelIndex = sceneView.view.formationEnemies[i].enemy;
        formationShown.places[i].x = sceneView.view.formationEnemies[i].x;
        formationShown.places[i].y = sceneView.view.formationEnemies[i].y;
        formationShown.places[i].z = sceneView.view.formationEnemies[i].placeZ;
        formationShown.places[i].startFlags = sceneView.view.formationEnemies[i].startFlags;
    }
    if (formationShown.modelNumbers[0] == -1) {
        for (i = 0; i < ENEMIES; i++) {
            if (formationShown.places[i].modelIndex != -1) {
                formationShown.places[i].modelIndex -= 1;
            }
        }
    }
    if (formationShown.modelNumbers[1] == -1) {
        for (i = 0; i < ENEMIES; i++) {
            if (formationShown.places[i].modelIndex != -1) {
                if (formationShown.places[i].modelIndex) {
                    formationShown.places[i].modelIndex -= 1;
                }
            }
        }
    }
    for (i = 0; i < 3; i++) {
        if (formationShown.modelNumbers[0] == -1) {
            formationShown.modelNumbers[0] = formationShown.modelNumbers[1];
            formationShown.modelNumbers[1] = formationShown.modelNumbers[2];
            formationShown.modelNumbers[2] = -1;
        }
    }
    for (i = 0; i < 2; i++) {
        if (formationShown.modelNumbers[1] == -1) {
            formationShown.modelNumbers[1] = formationShown.modelNumbers[2];
            formationShown.modelNumbers[2] = -1;
        }
    }
    for (i = 0; i < ENEMIES; i++) {
        if (formationShown.places[i].modelIndex != -1) {
            formationShown.places[i].modelIndex += 3;
        }
    }
}

/*
 * @routine battle 800B430C SetupStageMatrices
 * WHAT IT DOES: Puts the matrices of the stage and of the camera into their first state.
 * HOW: The kind of the stage in its file says how many parts hang on the camera's matrix and how far apart they are.
 *      The actors go to the middle of the stage, and its colour stays unchanged.
 * Entry: nothing. Exit: nothing.
 */
void SetupStageMatrices(void)
{
    StageHeader *stage;
    s32 i;

    stageShakeCounter = 0;
    stageShakeCounter2 = 16;
    battle_camera_matrix.place.vx = battle_camera_matrix.place.vy = battle_camera_matrix.place.vz = 0;
    battle_camera_matrix.turn.vx = battle_camera_matrix.turn.vy = battle_camera_matrix.turn.vz = 0;
    for (i = 0; i < STAGE_NODES; i++) {
        stagePartMatrices[i].turn.vx = stagePartMatrices[i].turn.vy = stagePartMatrices[i].turn.vz = 0;
        stagePartMatrices[i].place.vx = stagePartMatrices[i].place.vy = stagePartMatrices[i].place.vz = 0;
    }
    SetMatrixParent(&battle_camera_matrix, &stagePartMatrices[0]);
    stage = (StageHeader *)(stageFile.parts[0] + (s32)&stageFile);
    switch (stage->kind) {
    case STAGE_HIGH:
        SetMatrixParent(&battle_camera_matrix, &stagePartMatrices[1]);
        SetMatrixParent(&battle_camera_matrix, &stagePartMatrices[2]);
        SetMatrixParent(&battle_camera_matrix, &stagePartMatrices[3]);
        SetMatrixParent(&battle_camera_matrix, &stagePartMatrices[4]);
        stagePartMatrices[4].place.vy = 12500;
        break;
    case STAGE_LONG:
        for (i = 0; i < STAGE_NODES; i++) {
            SetMatrixParent(&battle_camera_matrix, &stagePartMatrices[i]);
        }
        stagePartMatrices[2].place.vz = 30000;
        stagePartMatrices[3].place.vz = 20000;
        stagePartMatrices[4].place.vz = 10000;
        stagePartMatrices[5].place.vz = 0;
        stagePartMatrices[6].place.vz = -10000;
        stagePartMatrices[7].place.vz = -20000;
        stagePartMatrices[8].place.vz = -30000;
        stagePartMatrices[8].place.vz = 25536;
        break;
    case STAGE_WIDE:
        SetMatrixParent(&battle_camera_matrix, &stagePartMatrices[6]);
        SetMatrixParent(&battle_camera_matrix, &stagePartMatrices[5]);
        SetMatrixParent(&battle_camera_matrix, &stagePartMatrices[4]);
    case STAGE_PLAIN:
        SetMatrixParent(&battle_camera_matrix, &stagePartMatrices[1]);
        SetMatrixParent(&battle_camera_matrix, &stagePartMatrices[2]);
        SetMatrixParent(&battle_camera_matrix, &stagePartMatrices[3]);
    }
    for (i = 0; i < UNITS; i++) {
        battleModels[i].root.place.vx = battleModels[i].root.place.vy = battleModels[i].root.place.vz = 0;
        actorLooks[i].textureScrollRun = 0;
    }
    stage_colour_red = stage_colour_green = stage_colour_blue = 0;
    stage_fade_level = 0;
    stageCounterSpare = 31;
    if (battleSetup.stage == STAGE_WITH_RAIN) {
        SetupStageRain();
    }
}
