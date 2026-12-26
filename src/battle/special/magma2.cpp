#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named MAGMA2,
 *      unless they are there already.
 * HOW: Asks for the one file of the folder SPECIAL/MAGMA2 with keep kind 0. Does nothing while
 *      the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x00533890 ff7 LoadMagma2Drawings */
void LoadMagma2Drawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !magma2Set) {
        fileCount = 1;
        drawings = magma2Files;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/MAGMA2", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&magma2Set, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack that throws up a large fountain of magma
 *      over all targets. The game's name for its files is MAGMA2.
 * HOW: Only calls the next routine.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00533920 ff7 StartMagma2Effect */
void StartMagma2Effect(int targets, int attacker)
{
    StartMagma2Task(targets, attacker);
}

/* WHAT IT DOES: Starts the task of the Magma2 attack and notes its targets.
 * HOW: Loads the drawing, plays sound 357 where the attacker stands, marks all 300 drops as
 *      free and notes the place of the attacker's ninth attach part as the start of the
 *      fountain.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00533935 ff7 StartMagma2Task */
void StartMagma2Task(int targets, int attacker)
{
    int notUsed;
    s16 i;

    magma2Targets = targets;
    LoadMagma2Drawings();
    PlayBattleSoundAtActor(357, attacker, 64);
    for (i = 0; i < 300; i++) {
        magma2Drops[i].inUse = 0;
    }
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart8, (PointWork *)&magma2StartX);
    StartEffectTask((int)RunMagma2);
}

/* WHAT IT DOES: Runs the Magma2 attack frame by frame.
 * HOW: Frame 0 starts the fountain. A red light over the screen grows by 8 a frame for 16
 *      frames and goes again from frame 65, one step less than it grew; nothing sets it back.
 *      The point the camera looks at jumps by 64 up and down. All targets are hit on frame 60
 *      and the task ends after 80. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005339C2 ff7 RunMagma2 */
void RunMagma2(void)
{
    int child;
    int notUsed;
    s16 i;
    EffectTask *effect;

    effect = &effectTasks[currentEffectTask];
    battlePacketPointer = AddScreenColour(magma2Light, 0, 0);
    if (battlePaused) {
    } else {
        if (!effect->frame) {
            child = StartEffectTask((int)RunMagma2Fountain) * 32 + (int)&effectTasks[0].state;
        }
        if (effect->frame < 16) {
            magma2Light += 8;
        }
        if (effect->frame > 64) {
            magma2Light -= 8;
        }
        if (effect->frame == 60) {
            for (i = 0; i < 10; i++) {
                if (magma2Targets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        cameraTargetY += 64 - effect->frame % 2 * 128;
        effect->frame++;
        if (effect->frame == 80) {
            effect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the drops of the Magma2 attack and moves them on.
 * HOW: Until frame 59 new drops are thrown up from the start point, 13 a frame at first and 1
 *      at last. Where a drop starts goes by the direction of the one before it, and for the
 *      first of a frame by numbers that nothing fills in. Each falls by 20 more a frame, starts
 *      to get darker when it turns back down and is gone 15 frames later. Ends after frame 60
 *      when no drop is left. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00533B0E ff7 RunMagma2Fountain */
void RunMagma2Fountain(void)
{
    s16 dropsInUse;
    Magma2Drop *dropUsed;
    s16 i;
    s16 oldStepYNow;
    EffectTask *effect;
    s16 distance;
    s16 oneAngle;

    effect = &effectTasks[currentEffectTask];
    magma2DropSprite = GetSecondOfSet(0, magma2Set);
    magma2DropTexture = GetSpriteOfSet(0, magma2Set);
    for (i = 0; i < 300; i++) {
        if (magma2Drops[i].inUse == 1) {
            magma2DropBlue = 128 - magma2Drops[i].fallFrames * 8;
            magma2DropGreen = magma2DropBlue;
            magma2DropRed = magma2DropGreen;
            PlaceScaledBillboard((EffectScratchVector *)(i * 24 + (int)magma2DropPlaces), magma2Drops[i].size, 0);
            magma2PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&magma2DropSprite, battleOrderingTable + 112, 12, magma2PacketPointer);
        }
    }
    if (battlePaused) {
    } else {
        if (effect->frame < 60) {
            for (i = 0; i < (60 - effect->frame) / 5 + 1; i++) {
                dropUsed = TakeMagma2Drop();
                if ((u32)dropUsed > 0) {
                    dropUsed->x = magma2StartX + (PsxCos(oneAngle) * distance >> 12);
                    dropUsed->z = magma2StartZ + (PsxSin(oneAngle) * distance >> 12);
                    dropUsed->y = magma2StartY;
                    oneAngle = rand() % 0x1000;
                    distance = rand() % 200;
                    dropUsed->stepX = PsxCos(oneAngle) * distance >> 12;
                    dropUsed->stepZ = PsxSin(oneAngle) * distance >> 12;
                    dropUsed->stepY = (PsxSin(effect->frame * 0x400) * 20 >> 12) + effect->frame * 2 + (-350);
                    dropUsed->size = 0x1800 - effect->frame * 30 + rand() % 4 * 512;
                }
            }
        }
        i = 0;
        dropsInUse = 0;
        for (dropUsed = (Magma2Drop *)&magma2Drops[0].inUse; i < 300; i++) {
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

/* WHAT IT DOES: Takes a free drop for the fountain of the Magma2 attack.
 * HOW: Looks for the first of 300 that is free and marks it as in use.
 * Entry: nothing.
 * Exit: the drop, or 0 when all are in use. */
/* @implements 0x00533EDA ff7 TakeMagma2Drop */
Magma2Drop *TakeMagma2Drop(void)
{
    s16 i;

    for (i = 0; i < 300; i++) {
        if (!magma2Drops[i].inUse) {
            magma2Drops[i].inUse = 1;
            magma2Drops[i].fallFrames = 0;
            return &magma2Drops[i];
        }
    }
    return 0;
}
