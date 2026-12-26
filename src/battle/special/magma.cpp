#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named MAGMA,
 *      unless they are there already.
 * HOW: Asks for the one file of the folder SPECIAL/MAGMA with keep kind 0. Does nothing while
 *      the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x0053CC40 ff7 LoadMagmaDrawings */
void LoadMagmaDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !magmaSet) {
        fileCount = 1;
        drawings = magmaFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/MAGMA", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&magmaSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack that throws up a fountain of magma. The
 *      game's name for its files is MAGMA.
 * HOW: Only calls the next routine.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0053CCD0 ff7 StartMagmaEffect */
void StartMagmaEffect(int targets, int attacker)
{
    StartMagmaTargets(targets, attacker);
}

/* WHAT IT DOES: Starts the Magma attack on all its targets.
 * HOW: Loads the drawing, starts the effect on each target with 4 frames between them, plays
 *      sound 357 where the attacker stands and marks all 300 drops as free.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0053CCE5 ff7 StartMagmaTargets */
void StartMagmaTargets(int targets, int attacker)
{
    s16 i;

    LoadMagmaDrawings();
    ForEachTarget(targets, attacker, 4, (int)StartMagmaOnTarget);
    PlayBattleSoundAtActor(357, attacker, 64);
    for (i = 0; i < 300; i++) {
        magmaDrops[i].inUse = 0;
    }
}

/* WHAT IT DOES: Starts the fountain of the Magma attack for one target.
 * HOW: Notes the place of the attacker's tenth attach part as the start of the fountain; the
 *      task gets the middle of the target and its number.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0053CD4F ff7 StartMagmaOnTarget */
void StartMagmaOnTarget(int target, int attacker)
{
    ShownEffectTask *started;

    started = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunMagma)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)&magmaStartX);
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)started + 12));
    started->valueD = target;
}

/* WHAT IT DOES: Runs the Magma attack on one target frame by frame.
 * HOW: Frame 0 starts the fountain. A red light over the screen grows by 4 a frame for 16
 *      frames and goes again from frame 65, one step less than it grew; nothing sets it back.
 *      The point the camera looks at jumps by 32 up and down. The target is hit on frame 60 and
 *      the task ends after 80. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053CDC3 ff7 RunMagma */
void RunMagma(void)
{
    int started;
    int spare;
    ShownEffectTask *current;

    current = (ShownEffectTask *)&effectTasks[currentEffectTask];
    battlePacketPointer = AddScreenColour(magmaLight, 0, 0);
    if (battlePaused) {
    } else {
        if (!current->frame) {
            started = StartEffectTask((int)RunMagmaFountain) * 32 + (int)&effectTasks[0].state;
        }
        if (current->frame < 16) {
            magmaLight += 4;
        }
        if (current->frame > 64) {
            magmaLight -= 4;
        }
        if (current->frame == 60) {
            ShowTargetHit(current->valueD);
        }
        cameraTargetY += 32 - current->frame % 2 * 64;
        current->frame++;
        if (current->frame == 80) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the drops of the Magma attack and moves them on.
 * HOW: Until frame 59 new drops are thrown up from the start point, 13 a frame at first and 1
 *      at last. Each falls by 20 more a frame, starts to get darker when it turns back down and
 *      is gone 15 frames later. Ends after frame 60 when no drop is left. Stands still while
 *      the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053CED9 ff7 RunMagmaFountain */
void RunMagmaFountain(void)
{
    s16 dropsInUse;
    MagmaDrop *dropUsed;
    s16 i;
    s16 oldStepYNow;
    EffectTask *effect;
    s16 distance;
    s16 oneAngle;

    effect = &effectTasks[currentEffectTask];
    magmaDropSprite = GetSecondOfSet(0, magmaSet);
    magmaDropTexture = GetSpriteOfSet(0, magmaSet);
    for (i = 0; i < 300; i++) {
        if (magmaDrops[i].inUse == 1) {
            magmaDropBlue = 128 - magmaDrops[i].fallFrames * 8;
            magmaDropGreen = magmaDropBlue;
            magmaDropRed = magmaDropGreen;
            PlaceScaledBillboard((EffectScratchVector *)(i * 24 + (int)magmaDropPlaces), magmaDrops[i].size, 0);
            magmaPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&magmaDropSprite, battleOrderingTable + 112, 12, magmaPacketPointer);
        }
    }
    if (battlePaused) {
    } else {
        if (effect->frame < 60) {
            for (i = 0; i < (60 - effect->frame) / 5 + 1; i++) {
                dropUsed = TakeMagmaDrop();
                if ((u32)dropUsed > 0) {
                    oneAngle = rand() % 0x1000;
                    distance = rand() % 200;
                    dropUsed->x = magmaStartX + (PsxCos(oneAngle) * distance >> 12);
                    dropUsed->z = magmaStartZ + (PsxSin(oneAngle) * distance >> 12);
                    dropUsed->y = magmaStartY;
                    oneAngle = rand() % 0x1000;
                    distance = rand() % 100;
                    dropUsed->stepX = PsxCos(oneAngle) * distance >> 12;
                    dropUsed->stepZ = PsxSin(oneAngle) * distance >> 12;
                    dropUsed->stepY = (PsxSin(effect->frame * 0x400) * 20 >> 12) + effect->frame * 2 + (-350);
                    dropUsed->size = 0xc00 - effect->frame * 30 + rand() % 4 * 512;
                }
            }
        }
        i = 0;
        dropsInUse = 0;
        for (dropUsed = (MagmaDrop *)&magmaDrops[0].inUse; i < 300; i++) {
            if (dropUsed->inUse == 1) {
                dropUsed->x += dropUsed->stepX;
                dropUsed->y += dropUsed->stepY;
                dropUsed->z += dropUsed->stepZ;
                oldStepYNow = dropUsed->stepY;
                dropUsed->stepY += 20;
                if (!dropUsed->fallFrames) {
                    if (oldStepYNow < 0 && dropUsed->stepY >= 0) {
                        dropUsed->fallFrames = 1;
                    }
                } else {
                    dropUsed->fallFrames++;
                    if (dropUsed->fallFrames == 16) {
                        dropUsed->inUse = 0;
                    }
                }
                dropsInUse++;
            }
            dropUsed++;
        }
        effect->frame++;
        if (effect->frame > 60 && !dropsInUse) {
            effect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Takes a free drop for the fountain of the Magma attack.
 * HOW: Looks for the first of 300 that is free and marks it as in use.
 * Entry: nothing.
 * Exit: the drop, or 0 when all are in use. */
/* @implements 0x0053D2CD ff7 TakeMagmaDrop */
MagmaDrop *TakeMagmaDrop(void)
{
    s16 i;

    for (i = 0; i < 300; i++) {
        if (!magmaDrops[i].inUse) {
            magmaDrops[i].inUse = 1;
            magmaDrops[i].fallFrames = 0;
            return &magmaDrops[i];
        }
    }
    return 0;
}
