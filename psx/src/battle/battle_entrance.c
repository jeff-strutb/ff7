/* The way into a battle: from the closed screen to the moment when everybody stands in place. */
#include "ff7.h"
#include "battle_rules.h"
#include "battle_picture.h"

/* States of the show, battleShowState. */
#define START_ENEMY_MODELS 0
#define WAIT_FOR_ENEMIES 1
#define WAIT_FOR_PARTY 2
#define WALK_IN 3
#define FIGHTING 4
#define BETWEEN_BATTLES 5
#define SHOW_ENEMIES 6
#define NEXT_ENEMY_MODELS 7
#define WAIT_FOR_NEXT_ENEMIES 8
#define SHOW_NEXT_ENEMIES 9
#define NEXT_WALK_IN 10

#define CAMERA_SCRIPTS ((void *)0x801A0000)
#define STAGE_SIZE 36100

extern PictureBuffer battle_frames[];
extern PictureBuffer *battle_frame;
extern s32 drawBufferStart;
extern s32 battle_frame_side;
extern u8 battleMenuBackBlue;
extern u8 battleMenuBackGreen;
extern u8 battleMenuBackRed;
extern volatile u16 blank_picture;
extern u8 entranceFramesLeft;
extern u8 victoryShown;
extern u8 escapeShown;
extern u8 defeatShown;
extern u8 battleMenuRate;
extern s32 cameraScriptFiles[];
extern s32 stageFiles[];
extern u8 stageFile[];

extern s32 VSync(s32 mode);
extern void SetDispMask(s32 on);
extern s32 DrawSync(s32 mode);
extern void DiscReadPackedWait(s32 sector, s32 size, void *to, s32 done);
extern void StagePictureLoad(void);
extern void CloseScreenBandsTask(void);
extern void LoadGuestPalettes(void);
extern void RunActorScript(s32 actor, s32 *scripts, s32 *parts, ModelFile *model);
extern void SetBattleMenuRate(s32 rate);
extern void CancelBattlePause(void);
extern void SetBattleMenuScreen(s32 width, s32 height, s32 distance, s32 red, s32 green, s32 blue);
extern void OpenBattleWindow(s32 window, s32 member, s32 mode);
extern void InitBattleMenu(void);

/*
 * @routine battle 800B30E4 RunBattleEntrance
 * WHAT IT DOES: Shows the entrance of a battle, from the dark screen to the actors standing in place.
 * HOW: Sets the stage up and draws two pictures behind the closed screen. Then a state number leads through the
 *      loading of the enemies, their fading in, the loading of the party and its fading in. Every step draws one
 *      picture, so the screen moves while the disc is read.
 * Entry: nothing. Exit: nothing; the state is 4, the battle can begin. The battle's loop takes its address.
 */
void RunBattleEntrance(void)
{
    s32 i;

    battle_frame = battle_frames;
    battle_frame_side = drawBufferStart = 0;
    battleViewDistance = 512;
    LoadStageAndCameras();
    SetupStageMatrices();
    VSync(0);
    SetDispMask(0);
    battleMenuBackRed = battleMenuBackGreen = battleMenuBackBlue = 0;
    SetBattleMenuBackground();
    ResetBattleShow();
    StartRecordCamera();
    StartDrawTask(CloseScreenBandsTask);
    DrawBattleShowFrame();
    DrawBattleShowFrame();
    while (blank_picture) {
    }
    OpenBattleMenuAtStart();
    SetDispMask(1);
    for (;;) {
        switch (battleShowState) {
        case START_ENEMY_MODELS:
            entranceFramesLeft = 61;
            LoadEnemyModels();
            DrawBattleShowFrame();
            battleShowState = WAIT_FOR_ENEMIES;
            break;
        case WAIT_FOR_ENEMIES:
            DrawBattleShowFrame();
            if (formationShown.kindCount == battleModelsReady && !effectLoadRunning) {
                StartLoadingPartyModels();
                PlaceEnemyActorsAtStart();
                battleShowState = SHOW_ENEMIES;
            }
            break;
        case SHOW_ENEMIES:
            DrawBattleShowFrame();
            PrepareEnemyActors();
            for (i = 4; i < formationShown.enemyCount + 4; i++) {
                battleModels[i].requestFlags |= FADE_IN;
            }
            battleShowState = WAIT_FOR_PARTY;
            break;
        case WAIT_FOR_PARTY:
            DrawBattleShowFrame();
            if (battleModelsReady == 3 && !effectLoadRunning) {
                PreparePartyActors();
                battleModels[0].requestFlags |= FADE_IN;
                battleModels[1].requestFlags |= FADE_IN;
                battleModels[2].requestFlags |= FADE_IN;
                battleShowState = WALK_IN;
            }
            break;
        case WALK_IN:
            DrawBattleShowFrame();
            if (!entranceFramesLeft) {
                battleShowState = FIGHTING;
                LoadGuestPalettes();
            }
            break;
        default:
            return;
        }
    }
}

/*
 * @routine battle 800B33A4 RunNextBattleEntrance
 * WHAT IT DOES: Brings the enemies of the next battle in when battles follow each other without a break.
 * HOW: Takes the old enemies away and reads the new formation. It then waits until no enemy is still at work, puts
 *      the enemies back to their places and leads through the loading and the fading in like the first entrance.
 * Entry: nothing. Exit: nothing; the state is 4, the battle can begin. The battle's loop takes its address.
 */
void RunNextBattleEntrance(void)
{
    volatile s32 wait;
    s32 i;

    battleShowState = BETWEEN_BATTLES;
    for (i = 4; i < UNITS; i++) {
        battleModels[i].displayFlags |= REMOVED;
        battleModels[i].displayFlags &= ~DRAWN;
    }
    CancelBattlePause();
    ReadBattleFormation();
    openingMovement = 84;
    animRecords[animRecordPlace].camera = -2;
    StartRecordCamera();
    defeatShown = escapeShown = victoryShown = 0;
    wait = 1;
    while (wait) {
        wait = 1;
        if (!(actorLooks[4].flags & 0x20) && !(actorLooks[5].flags & 0x20) && !(actorLooks[6].flags & 0x20) &&
            !(actorLooks[7].flags & 0x20) && !(actorLooks[8].flags & 0x20) && !(actorLooks[9].flags & 0x20)) {
            wait = 0;
        }
        DrawBattleShowFrame();
    }
    for (i = 4; i < UNITS; i++) {
        ResetActorPlace(i);
    }
    battleShowState = NEXT_ENEMY_MODELS;
    for (;;) {
        switch (battleShowState) {
        case NEXT_ENEMY_MODELS:
            entranceFramesLeft = 30;
            LoadEnemyModels();
            DrawBattleShowFrame();
            battleShowState = WAIT_FOR_NEXT_ENEMIES;
            break;
        case WAIT_FOR_NEXT_ENEMIES:
            DrawBattleShowFrame();
            if (formationShown.kindCount == battleModelsReady && !effectLoadRunning) {
                PlaceEnemyActorsAtStart();
                battleShowState = SHOW_NEXT_ENEMIES;
            }
            break;
        case SHOW_NEXT_ENEMIES:
            DrawBattleShowFrame();
            PrepareEnemyActors();
            for (i = 4; i < formationShown.enemyCount + 4; i++) {
                battleModels[i].requestFlags |= FADE_IN;
            }
            battleShowState = NEXT_WALK_IN;
            break;
        case NEXT_WALK_IN:
            DrawBattleShowFrame();
            if (!entranceFramesLeft) {
                battleShowState = FIGHTING;
            }
            break;
        default:
            return;
        }
    }
}

/*
 * @routine battle 800B36B4 StaggerEnemyScripts
 * WHAT IT DOES: Lets the enemies begin their idle movement at different points, so they do not move in step.
 * HOW: Runs the script of each enemy after the first a few steps ahead, four more for each. A formation can turn
 *      this off.
 * Entry: nothing. Exit: nothing.
 */
void StaggerEnemyScripts(void)
{
    s32 i;
    s32 j;
    s32 steps;
    ModelFile *model;

    if (!(battleSetup.formationFlags & 2)) {
        steps = 4;
        for (i = 5; i < formationShown.enemyCount + 4; i++) {
            for (j = 0; j < steps; j++) {
                model = loadedModels[formationShown.places[i - 4].modelIndex];
                RunActorScript(i, ((ModelHeader *)model->header)->scripts, model->parts, model);
            }
            steps += 4;
        }
    }
}

/*
 * @routine battle 800B37A0 SetBattleMenuBackground
 * WHAT IT DOES: Hands the size of the picture and its background colour to the battle menu.
 * HOW: Passes the values on.
 * Entry: nothing. Exit: nothing.
 */
void SetBattleMenuBackground(void)
{
    SetBattleMenuScreen(320, 240, battleViewDistance, battleMenuBackRed, battleMenuBackGreen, battleMenuBackBlue);
}

/*
 * @routine battle 800B37EC OpenBattleMenuAtStart
 * WHAT IT DOES: Starts the battle menu and closes the change of screens.
 * HOW: The menu moves at a rate of four.
 * Entry: nothing. Exit: nothing; the change of screens stands at step 2.
 */
void OpenBattleMenuAtStart(void)
{
    battleMenuRate = 4;
    SetBattleMenuRate(4);
    InitBattleMenu();
    OpenBattleWindow(-1, -1, 0);
    blank_picture = 2;
}

/*
 * @routine battle 800B383C LoadStageAndCameras
 * WHAT IT DOES: Loads the camera scripts of the formation and the stage of the battle.
 * HOW: The formation has to be read first, because it chooses the scripts. The pictures of the stage go to the video
 *      memory, then the rest of the stage is unpacked.
 * Entry: nothing. Exit: nothing.
 */
void LoadStageAndCameras(void)
{
    ReadBattleFormation();
    DiscReadPackedWait(DISC_FILE(cameraScriptFiles, shownFormation), CAMERA_SCRIPTS, 0);
    DiscReadPackedWait(DISC_FILE(stageFiles, battleSetup.stage), OVERLAY, 0);
    StagePictureLoad();
    MemoryCopyFast(stageFile, OVERLAY, STAGE_SIZE);
    DrawSync(0);
}
