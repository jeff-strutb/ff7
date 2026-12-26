/* One picture of the battle: what is moved and drawn, and what happens to it when the battle ends. */
#include "battle_pictures.h"

#define SHOW_OVER 5
#define DONE 100

extern u16 battleExitFlags;
extern u16 activeActorsCopy;
extern u8 actionEffectWaiting;
extern u8 endMusicStarted;
extern u8 defeatShown;
extern u8 escapeShown;
extern u8 entranceFramesLeft;
extern u8 battleShowState;
extern MATRIX battleCameraMatrix;

extern void StartWaitingActionEffect(s32 wanted);
extern void ReturnActorsToIdle(void);
extern void QueueActorModels(void);
extern void TintActorPalettes(void);
void CheckBattleEndPicture(void);

/*
 * @routine battle 800B8438 RunBattleScene
 * WHAT IT DOES: Moves and draws everything of the battle for one picture.
 * HOW: The stage comes first. The state of the show says whether the units' scripts run: not at all, the enemies'
 *      alone, or all of them with the messages of the effects. Then the camera is chosen and the lists of small
 *      tasks have their turn.
 * Entry: nothing. Exit: nothing.
 */
void RunBattleScene(void)
{
    DrawBattleStage();
    if (entranceFramesLeft != 0) {
        entranceFramesLeft--;
    }
    switch (battleShowState) {
    case 0:
    case 1:
    case 6:
        break;
    case 2:
        RunEnemyActorScripts();
        RunActorTasks();
        QueueEnemyModels();
        break;
    case 3:
    case 4:
    case 5:
    default:
        RunPartyActorScripts();
        RunEnemyActorScripts();
        StartWaitingActionEffect(actionEffectWaiting);
        RunActorTasks();
        CheckEffectThread();
        QueueActorModels();
        HandleEffectMessages();
        break;
    }
    CheckEffectThread();
    ActorScreenPlacesUpdate();
    activeActorsCopy = battleSetup.activeActors;
    CheckBattleEndPicture();
    RunCameraScripts(camera_script_number, battleModels[actingActor].actionIndex);
    ChooseBattleCamera(camera_script_number);
    ReturnActorsToIdle();
    SetFarColor(0, 0, 0);
    RunDrawTasks();
    RunEffectTasks();
    BuildBattleCameraMatrix(&battle_camera_matrix, &battleCameraMatrix, &camera_eye, &camera_target);
    TintActorPalettes();
}

/*
 * @routine battle 800B85E0 CheckBattleEndPicture
 * WHAT IT DOES: Changes the picture when the battle is over: the pose after a win, the way out, the music.
 * HOW: Each of the four cases is done once; its mark is then 100. The camera takes one of its fixed numbers, -3 for
 *      the pose and -1 for the others. After a win and after an escape the party shows its statuses as they are.
 * Entry: nothing. Exit: nothing; the state of the show is 5 when a case came up.
 */
void CheckBattleEndPicture(void)
{
    s32 i;

    if (victoryShown != DONE && victoryPosePending != 0) {
        StartVictoryMusic();
        battleShowState = SHOW_OVER;
        CancelBattlePause();
        victoryShown = DONE;
        animRecords[animRecordPlace].camera = -3;
        StartRecordCamera();
        for (i = 0; i < PARTY; i++) {
            battleModels[i].requestFlags |= ASK_STATUSES;
            actorLooks[i].statuses = shown_actors[i].statuses;
        }
    }
    if (defeatShown != DONE && battleExitFlags & 1) {
        battleShowState = SHOW_OVER;
        CancelBattlePause();
        defeatShown = DONE;
        animRecords[animRecordPlace].camera = -1;
        StartRecordCamera();
    }
    if (endMusicStarted == 0 && battleEndMusicPending != 0) {
        StartEndMusic();
        endMusicStarted = 1;
    }
    if (escapeShown != DONE && battleExitFlags & 8) {
        for (i = 0; i < PARTY; i++) {
            battleModels[i].requestFlags |= ASK_RESTART;
            battleModels[i].actionScript = shown_actors[i].idleAnimation;
            battleModels[i].requestFlags |= ASK_STATUSES;
            actorLooks[i].statuses = shown_actors[i].statuses;
        }
        escapeShown = DONE;
        battleShowState = SHOW_OVER;
        CancelBattlePause();
        animRecords[animRecordPlace].camera = -1;
        StartRecordCamera();
    }
}
