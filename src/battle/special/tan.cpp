#include "game.h"

/* WHAT IT DOES: Loads the pictures of the attack Refuse of the Brain Pod.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for two sprites of the folder special/tan with keep kind 0: the lump that is spat and
 *      its splash.
 * Entry: nothing.
 * Exit: the set of the attack is loaded. */
/* @implements 0x0055C320 ff7 LoadRefuseEffect */
void LoadRefuseEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !refuseSet) {
        myDrawingCount = 2;
        drawings = refuseFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("special/tan", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&refuseSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the attack Refuse, in which the Brain Pod spits at its
 *      target.
 * HOW: Loads the set if needed, starts one spit for each target with four frames between them,
 *      and plays the sound at the attacker.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0055C3B0 ff7 StartRefuseEffect */
void StartRefuseEffect(int targets, int user)
{
    LoadRefuseEffect();
    ForEachTarget(targets, user, 4, (int)SpitRefuseAtTarget);
    PlayBattleSoundAtActor(102, user, 64);
}

/* WHAT IT DOES: Starts the spit at one target.
 * HOW: The spit begins at the ninth attach part of the attacker and is given a twelfth of the
 *      way to the middle of the target for each frame.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0055C3E2 ff7 SpitRefuseAtTarget */
void SpitRefuseAtTarget(int target, int user)
{
    MovingEffectTask *task;
    s16 aimPoint[2];
    s16 targetZ;

    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunRefuseSpit)];
    GetActorBonePosition(user, battleActorStates[user].attachPart8, (PointWork *)((int)task + 4));
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)aimPoint);
    task->stepX = (aimPoint[0] - task->x) / 12;
    task->stepY = (aimPoint[1] - task->y) / 12;
    task->stepZ = (targetZ - task->z) / 12;
    task->valueD = target;
}

/* WHAT IT DOES: Runs the spit at one target: the lumps, the hit and the splashes.
 * HOW: In each of the first three frames two lumps leave, the second one half a step behind;
 *      the later a lump, the smaller it mostly is. On frame 12 the target shows its hit. From
 *      frame 11 to 19 one splash a frame appears within 400 units of the target. The body part
 *      for the splashes is looked up in the record of the single target, so with several
 *      targets, when that number is 15, it is read from behind the ten actors. Ends on frame
 *      40. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055C4AB ff7 RunRefuseSpit */
void RunRefuseSpit(void)
{
    MovingEffectTask *child;
    int notUsed;
    s16 i;
    MovingEffectTask *spit;

    spit = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    if (spit->frame < 3) {
        for (i = 0; i < 2; i++) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawRefuseLump)];
            child->x = spit->x - spit->stepX / 2 * i;
            child->y = spit->y - spit->stepY / 2 * i;
            child->z = spit->z - spit->stepZ / 2 * i;
            child->stepX = spit->stepX;
            child->stepY = spit->stepY;
            child->stepZ = spit->stepZ;
            child->valueC = spit->frame * 2 + i;
        }
    }
    if (spit->frame == 12) {
        ShowTargetHit(spit->valueD);
    }
    if (spit->frame > 10 && spit->frame < 20) {
        child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawRefuseSplash)];
        GetActorBonePosition(spit->valueD, battleActorStates[singleTargetActor].centerPart, (PointWork *)((int)child + 4));
        child->x += rand() % 800 - 400;
        child->y += rand() % 800 - 400;
        child->z += rand() % 800 - 400;
    }
    spit->frame++;
    if (spit->frame == 40) {
        spit->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws one splash on the target.
 * HOW: A sprite that faces the camera at 1.75 times its size. It ends after its last picture.
 *      Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055C6E7 ff7 DrawRefuseSplash */
void DrawRefuseSplash(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    refuseSplashTexture = GetSpriteOfSet(1, refuseSet);
    refuseSplashAnimation = GetSecondOfSet(1, refuseSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1c00, 0);
    refuseSplashFrame = task->frame;
    refusePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&refuseSplashAnimation, battleOrderingTable + 112, 12, refusePacketPointer);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == refuseSplashAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws one lump of the spit.
 * HOW: A sprite that faces the camera; its number picks the size from a table. It flies for 12
 *      frames, which brings it to the target. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055C7B1 ff7 DrawRefuseLump */
void DrawRefuseLump(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    refuseLumpTexture = GetSpriteOfSet(0, refuseSet);
    refuseLumpAnimation = GetSecondOfSet(0, refuseSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), refuseLumpSizes[task->valueC], 0);
    refusePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&refuseLumpAnimation, battleOrderingTable + 112, 12, refusePacketPointer);
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->frame++;
        if (task->frame == 12) {
            task->state = 0xffff;
        }
    }
}
