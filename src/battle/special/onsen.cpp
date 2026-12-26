#include "game.h"

/* WHAT IT DOES: Loads the sprite of the enemy attack that sprays up drops like a hot spring.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the one sprite of the folder SPECIAL/ONSEN with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the hot spring is loaded. */
/* @implements 0x0053D340 ff7 LoadHotSpringEffect */
void LoadHotSpringEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !hotSpringSet) {
        myDrawingCount = 1;
        drawings = hotSpringFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/ONSEN", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&hotSpringSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the enemy attack that sprays up drops like a hot spring.
 * HOW: Only passes on what it is given.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0053D3D0 ff7 StartHotSpringEffect */
void StartHotSpringEffect(int targets, int attacker)
{
    StartHotSpringOnTargets(targets, attacker);
}

/* WHAT IT DOES: Loads the hot spring, starts it for every target with its sound and frees all
 *      drops.
 * HOW: Starts the attack for each target four frames apart, then marks the 300 drops as not
 *      used.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0053D3E5 ff7 StartHotSpringOnTargets */
void StartHotSpringOnTargets(int targets, int attacker)
{
    s16 drop;

    LoadHotSpringEffect();
    ForEachTarget(targets, attacker, 4, (int)StartHotSpringOnTarget);
    PlayBattleSoundAtActor(267, attacker, 64);
    for (drop = 0; drop < 300; drop++) {
        hotSpringDrops[drop].used = 0;
    }
}

/* WHAT IT DOES: Starts the hot spring for one target.
 * HOW: Notes the point on the attacker where the drops come out; all targets share this one
 *      point.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0053D44F ff7 StartHotSpringOnTarget */
void StartHotSpringOnTarget(int target, int attacker)
{
    ShownEffectTask *newTask;

    newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunHotSpringEffect)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)&hotSpringSourceX);
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)newTask + 12));
    newTask->valueD = target;
}

/* WHAT IT DOES: Lights up the screen, starts the spray and shows the hit.
 * HOW: The screen gets brighter by 4 a frame for 16 frames and darker again after frame 54, in
 *      15 steps, so one step is left over each time. The spray starts on frame 0, the hit comes
 *      on frame 60. Ends on frame 70; halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053D4C3 ff7 RunHotSpringEffect */
void RunHotSpringEffect(void)
{
    int spray;
    int notUsed;
    ShownEffectTask *ownTask;

    ownTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
    battlePacketPointer = AddScreenColour(hotSpringScreenLight, hotSpringScreenLight, hotSpringScreenLight);
    if (battlePaused) {
    } else {
        if (!ownTask->frame) {
            spray = StartEffectTask((int)RunHotSpringDrops) * 32 + (int)&effectTasks[0].state;
        }
        if (ownTask->frame < 16) {
            hotSpringScreenLight += 4;
        }
        if (ownTask->frame > 54) {
            hotSpringScreenLight -= 4;
        }
        if (ownTask->frame == 60) {
            ShowTargetHit(ownTask->valueD);
        }
        ownTask->frame++;
        if (ownTask->frame == 70) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the drops of the hot spring, throws up new ones and moves them.
 * HOW: Up to frame 59 each frame adds as many drops as fit the time left, 13 at first and fewer
 *      later. They start in a circle of 200 around the point and fly up with a random drift and
 *      a push that swings with time. Each is pulled down by 20 a frame. Once it stops rising it
 *      fades in 16 frames and is freed. The task ends when no drop is left.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053D5B6 ff7 RunHotSpringDrops */
void RunHotSpringDrops(void)
{
    s16 liveCount;
    HotSpringDrop *newDrop;
    s16 i;
    s16 speedBeforeHere;
    EffectTask *ownTask;
    s16 thisReach;
    s16 angle;

    ownTask = &effectTasks[currentEffectTask];
    hotSpringDropAnimation = GetSecondOfSet(0, hotSpringSet);
    hotSpringDropTexture = GetSpriteOfSet(0, hotSpringSet);
    for (i = 0; i < 300; i++) {
        if (hotSpringDrops[i].used == 1) {
            hotSpringDropBlue = 128 - hotSpringDrops[i].fadeFrame * 8;
            hotSpringDropGreen = hotSpringDropBlue;
            hotSpringDropRed = hotSpringDropGreen;
            PlaceScaledBillboard((EffectScratchVector *)(i * 24 + (int)hotSpringDropPlaces), hotSpringDrops[i].size, 0);
            hotSpringPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&hotSpringDropAnimation, battleOrderingTable + 112, 12, hotSpringPacketPointer);
        }
    }
    if (battlePaused) {
    } else {
        if (ownTask->frame < 60) {
            for (i = 0; i < (60 - ownTask->frame) / 5 + 1; i++) {
                newDrop = TakeHotSpringDrop();
                if ((u32)newDrop > 0) {
                    angle = rand() % 0x1000;
                    thisReach = rand() % 200;
                    newDrop->x = hotSpringSourceX + (PsxCos(angle) * thisReach >> 12);
                    newDrop->z = hotSpringSourceZ + (PsxSin(angle) * thisReach >> 12);
                    newDrop->y = hotSpringSourceY;
                    angle = rand() % 0x1000;
                    thisReach = rand() % 100;
                    newDrop->stepX = PsxCos(angle) * thisReach >> 12;
                    newDrop->stepZ = PsxSin(angle) * thisReach >> 12;
                    newDrop->stepY = (PsxSin(ownTask->frame * 0x400) * 20 >> 12) + ownTask->frame * 2 + (-350);
                    newDrop->size = rand() % 4 * 512 + 0x800;
                }
            }
        }
        i = 0;
        liveCount = 0;
        for (newDrop = (HotSpringDrop *)&hotSpringDrops[0].used; i < 300; i++) {
            if (newDrop->used == 1) {
                newDrop->x += newDrop->stepX;
                newDrop->y += newDrop->stepY;
                newDrop->z += newDrop->stepZ;
                speedBeforeHere = newDrop->stepY;
                newDrop->stepY += 20;
                if (!newDrop->fadeFrame) {
                    if (speedBeforeHere < 0 && newDrop->stepY >= 0) {
                        newDrop->fadeFrame = 1;
                    }
                } else {
                    newDrop->fadeFrame++;
                    if (newDrop->fadeFrame == 16) {
                        newDrop->used = 0;
                    }
                }
                liveCount++;
            }
            newDrop++;
        }
        ownTask->frame++;
        if (ownTask->frame > 60 && !liveCount) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Finds a free drop of the hot spring and takes it.
 * HOW: Looks through the 300 drops from the start, marks the first free one as used and clears
 *      its age.
 * Entry: none.
 * Exit: the drop, or 0 when all are in use. */
/* @implements 0x0053D99B ff7 TakeHotSpringDrop */
HotSpringDrop *TakeHotSpringDrop(void)
{
    s16 drop;

    for (drop = 0; drop < 300; drop++) {
        if (!hotSpringDrops[drop].used) {
            hotSpringDrops[drop].used = 1;
            hotSpringDrops[drop].fadeFrame = 0;
            return &hotSpringDrops[drop];
        }
    }
    return 0;
}
