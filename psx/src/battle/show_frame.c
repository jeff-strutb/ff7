/* One picture of the battle: what it is drawn from, the order of its steps, the wait for the screen. */
#include "ff7.h"
#include "battle_rules.h"
#include "battle_picture.h"

extern PictureBuffer *battle_frame;
extern s32 battle_frame_side;
extern DR_MODE *battle_packet_pointer;
extern s16 effect_task_count;
extern volatile u8 battle_paused;
extern u8 isBattlePaused;
extern u8 emptyCallMade;
extern s32 frame_time_unread;
extern s32 drawBufferResult;
extern u8 battleFrameCounter;
extern u8 actionEffectWaiting;
extern u16 readyMembersShown;
extern u16 readyMembersCopy;

extern void ClearOTag(u32 *list, s32 count);
extern void ClearOTagR(u32 *list, s32 count);
extern s32 ResetGraph(s32 mode);
extern s32 VSync(s32 mode);
extern void SetGeomScreen(s32 distance);
extern void SetDrawMode(DR_MODE *mode, s32 shown, s32 dither, s32 page, void *window);
extern void AddPrim(void *list, void *packet);
extern s32 DiscStep(void);
extern void UpdateBattleTurnState(void);
extern void QueueMixingMode(s32 page);
extern void RunBattleScene(void);
extern void PublishActorScreenPlaces(void);
extern void QueuePartyModels(void);
extern void QueueEnemyModels(void);
extern void RunBattleMessages(void);
extern void StartActionEffect(u8 actor);
extern void ImageQueueRun(void);
extern s32 SwapBattleDrawBuffers(void);
extern void DrawBattleTopWindow(u32 *list);
extern void DrawBattleTimer(u32 *list, s32 x, s32 y, s32 time);

/*
 * @routine battle 800B7F6C WaitWhileBattlePaused
 * WHAT IT DOES: Waits for something that another part of the program reports.
 * HOW: Keeps the disc's reader going while a flag of the kernel is set, then clears the flag beside it.
 * Entry: nothing. Exit: nothing.
 */
void WaitWhileBattlePaused(void)
{
    s32 unused[2];

    while (isBattlePaused) {
        CheckEffectThread();
    }
    battle_paused = 0;
}

/*
 * @routine battle 800B7FB4 CheckEffectThread
 * WHAT IT DOES: Notes whether files are still being loaded.
 * HOW: Asks the disc's reader, which goes on with its work at the same time.
 * Entry: nothing. Exit: nothing; effectLoadRunning is 0 when nothing is left to load.
 */
void CheckEffectThread(void)
{
    effectLoadRunning = DiscStep();
}

/*
 * @routine battle 800B7FDC DrawBattleShowFrame
 * WHAT IT DOES: Makes and shows one picture of the battle.
 * HOW: Empties the drawing lists, moves and draws everything, and notes whether the show is idle: no script and no
 *      effect runs. The rules keep the time of the turns going. Then come the menu, the clock and the change of
 *      pictures.
 * Entry: nothing. Exit: nothing; battleShowIdle is 1 when the show is idle.
 */
void DrawBattleShowFrame(void)
{
    s32 i;

    CheckEffectThread();
    ClearOTagR(battle_frame->list40A4, 16);
    ClearOTag(battle_frame->list4070, 2);
    ClearOTag(battle_frame->modes, 2);
    ClearOTagR(battle_frame->scene, 4096);
    ClearOTagR(battle_frame->list4080, 9);
    ClearOTag(battle_frame->top, 2);
    ClearOTag(battle_frame->list40EC, 2);
    battle_packet_pointer = !battle_frame_side ? (DR_MODE *)0x80168000 : (DR_MODE *)0x80184000;
    QueueMixingMode(1);
    RunBattleMessages();
    RunBattleScene();
    for (i = 0; i < UNITS; i++) {
        if (!battleModels[i].scriptIdle) {
            battleShowIdle = 0;
            break;
        }
        if (!effect_task_count) {
            battleShowIdle = 1;
        } else {
            battleShowIdle = 0;
        }
    }
    UpdateBattleTurnState();
    QueueMixingMode(2);
    DrawBattleTopWindow(battle_frame->top);
    if (!emptyCallMade) {
        ResetGraph(1);
        emptyCallMade = 1;
    }
    if (battleSetup.battleModeFlags & 2) {
        DrawBattleTimer(battle_frame->top, 16, 16, savedGame.countdownTime);
    }
    frame_time_unread = VSync(1);
    ImageQueueRun();
    CheckEffectThread();
    drawBufferResult = SwapBattleDrawBuffers();
    SetGeomScreen(battleViewDistance);
    battleFrameCounter++;
    WaitWhileBattlePaused();
    PublishActorScreenPlaces();
    readyMembersCopy = readyMembersShown;
}

/*
 * @routine battle 800B8234 StartWaitingActionEffect
 * WHAT IT DOES: Starts the effect of the action that is shown, when one waits.
 * HOW: The actor at work brings it about.
 * Entry: 1 when an effect waits. Exit: nothing; none waits any more.
 */
void StartWaitingActionEffect(s32 waiting)
{
    if (waiting) {
        StartActionEffect(actingActor);
        actionEffectWaiting = 0;
    }
}

/*
 * @routine battle 800B8268 ReturnActorsToIdle
 * WHAT IT DOES: Lets every actor whose movement has ended go back to its idle movement.
 * HOW: The rules say which movement that is; it changes with the statuses. An actor that is being hit is left alone.
 * Entry: nothing. Exit: nothing.
 */
void ReturnActorsToIdle(void)
{
    s32 i;

    for (i = 0; i < UNITS; i++) {
        actorIdleAnimations[i] = battleSetup.shownActors[i].idleAnimation;
        if (!(actorLooks[i].flags & 8) && battleModels[i].actionScript != actorIdleAnimations[i] &&
            battleModels[i].scriptIdle == 1) {
            battleModels[i].requestFlags |= RESTART_SCRIPT;
            battleModels[i].actionScript = actorIdleAnimations[i];
        }
    }
    actorIdleAnimations[3] = 0;
}

/*
 * @routine battle 800B8360 QueueMixingMode
 * WHAT IT DOES: Sets the way see-through shapes are mixed with the picture for the list of modes.
 * HOW: Puts a packet with the drawing mode into that list.
 * Entry: the way of mixing, 0 to 3. Exit: nothing; the next free packet lies behind it.
 */
void QueueMixingMode(s32 mixing)
{
    SetDrawMode(battle_packet_pointer, 1, 1, (mixing & 3) << 5, 0);
    AddPrim(battle_frame->modes, battle_packet_pointer++);
}

/*
 * @routine battle 800B83C4 QueueActorModels
 * WHAT IT DOES: Draws the actors of both sides in the right order.
 * HOW: The party comes first, unless one of it hangs on another actor; then the enemies do.
 * Entry: nothing. Exit: nothing.
 */
void QueueActorModels(void)
{
    s32 i;

    for (i = 0; i < PARTY; i++) {
        if (actorLooks[i].flags & 1) {
            QueueEnemyModels();
            QueuePartyModels();
            return;
        }
    }
    QueuePartyModels();
    QueueEnemyModels();
}
